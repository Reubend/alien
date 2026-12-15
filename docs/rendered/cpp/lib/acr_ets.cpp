// [Alien pure view (cpp) | 93 fns, 3 structs | 79 effectful]
// effects: spawn=2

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
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }
inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
}
inline AlVal al_recv() { return nullptr; }
inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline int64_t al_sys_time_ns() { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}

namespace acr_ets {

// export: etstable, etsshardcmd, etsshardreply, ets-new, ets-new-cap, ets-put, ets-put-ttl, ets-get, ets-has, ets-del, ets-ttl, ets-expire-now, ets-update-counter, ets-get-many, ets-put-many, ets-size, ets-keys, ets-delete-table, etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, ets-self-check-stale

// namespace ref = acr_ref  (import acr_ref)
// namespace core = acr_ets_core  (import acr_ets_core)
// namespace wh = acr_ets_wheel  (import acr_ets_wheel)
// namespace i64m = acr_ets_i64  (import acr_ets_i64)

/// Re-exported packed i64->i64 ETS table types.
using EtsI64Table = i64m::Etsi64table;

using EtsI64Cmd = i64m::Etsi64cmd;

using EtsI64Reply = i64m::Etsi64reply;

/// Reply messages sent from a string ETS shard actor back to the calling actor.
struct EtsReplyOk {
  int64_t ref;
};

struct EtsReplyVal {
  int64_t ref;
  std::optional<std::string> val;
};

struct EtsReplyBool {
  int64_t ref;
  bool flag;
};

struct EtsReplyInt {
  int64_t ref;
  int64_t num;
};

struct EtsReplyKeys {
  int64_t ref;
  std::vector<std::string> ks;
};

struct EtsReplyMany {
  int64_t ref;
  std::vector<std::pair<std::string, std::string>> entries;
};

struct EtsReplyErr {
  int64_t ref;
  AlSym reason;
};

using EtsShardReply = std::variant<EtsReplyOk, EtsReplyVal, EtsReplyBool, EtsReplyInt, EtsReplyKeys, EtsReplyMany, EtsReplyErr>;

/// Command messages accepted by each string ETS shard actor.
struct EtsCmdPut {
  std::string key;
  std::string val;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdPutTtl {
  std::string key;
  std::string val;
  int64_t ttl_ms;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdGet {
  std::string key;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdHas {
  std::string key;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdDel {
  std::string key;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdTtl {
  std::string key;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdExpireNow {
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdUpdateCounter {
  std::string key;
  int64_t delta;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdGetMany {
  std::vector<std::string> keys;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdPutMany {
  std::vector<std::pair<std::string, std::string>> entries;
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdSize {
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdKeys {
  AlPid<EtsShardReply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsCmdStop {};

using EtsShardCmd = std::variant<EtsCmdPut, EtsCmdPutTtl, EtsCmdGet, EtsCmdHas, EtsCmdDel, EtsCmdTtl, EtsCmdExpireNow, EtsCmdUpdateCounter, EtsCmdGetMany, EtsCmdPutMany, EtsCmdSize, EtsCmdKeys, EtsCmdStop>;

/// Sharded string ETS table handle keeping shards/n-shards compatible while adding O(1) vec + HashDoS seed.
struct EtsTable {
  std::vector<AlPid<EtsShardCmd>> shards;
  int64_t n_shards;
  std::vector<AlPid<EtsShardCmd>> shard_vec;
  int64_t seed;
};

[[nodiscard]] inline EtsTable make_etstable(std::vector<AlPid<EtsShardCmd>> shards, int64_t n_shards, std::vector<AlPid<EtsShardCmd>> shard_vec, int64_t seed) {
  return EtsTable{std::move(shards), std::move(n_shards), std::move(shard_vec), std::move(seed)};
}

struct EtsTable;
[[nodiscard]] AlSym str_fast_put_many(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<std::pair<std::string, std::string>> entries, AlPid<EtsShardReply> from, int64_t ref);
[[nodiscard]] AlSym ets_shard_loop_fast(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree);
[[nodiscard]] AlSym str_ttl_put(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::string key, std::string val, bool with_ttl, int64_t exp_ms, AlPid<EtsShardReply> from, int64_t ref);
[[nodiscard]] AlSym str_ttl_put_many(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::vector<std::pair<std::string, std::string>> entries, AlPid<EtsShardReply> from, int64_t ref);
[[nodiscard]] AlSym str_ttl_dispatch(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, EtsShardCmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted);
[[nodiscard]] AlSym ets_shard_loop_ttl(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w);

/// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
// local
// effects: !actors
template <typename M = AlVal>
[[nodiscard]] bool _x_acr_rt_pid_alive(AlPid<M> p) {
  [[maybe_unused]] const auto _s = al_self();
  if (al_eq(p, _s)) {
    return true;
  } else {
    return al_is_pid(p);
  }
}

/// Allocate a process-wide unique correlation reference (falling back to clock only on stock runtime).
// local
// effects: (!io !actors)
[[nodiscard]] int64_t ets_fresh_ref() {
  const auto r = ref::acr_make_ref();
  if (al_is_null(r)) {
    return al_sys_time_ns();
  } else {
    return r;
  }
}

/// Build a 32-key HAMT map whose traversal order exposes the runtime's getrandom HashDoS seed.
// local
// !unique: m: (!map i64 i64)
[[nodiscard]] std::unordered_map<int64_t, int64_t> ets_seed_map(int64_t i, std::unordered_map<int64_t, int64_t> m) {
  if (i >= int64_t{32}) {
    return m;
  } else {
    return ets_seed_map(al_fx_add(i, int64_t{1}), al_put(m, i, i));
  }
}

/// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
// local
// effects: (!io !actors)
[[nodiscard]] int64_t ets_fresh_seed() {
  const auto perm = al_map_fold([=](int64_t acc, int64_t k, [[maybe_unused]] int64_t _v) -> int64_t {
    return (al_fx_add(al_fx_mul(acc, int64_t{1105712113983612345LL}), al_fx_add(k, int64_t{31})) & int64_t{1152921504606846975LL});
  }, int64_t{17}, ets_seed_map(int64_t{0}, {}));
  const auto d = al_sha256(al_cat(al_bytes_u64(perm), al_bytes_u64(al_sys_time_ns()), al_bytes_u64(ets_fresh_ref())));
  const auto s = ((bytes_u56_at(d, int64_t{0}) | al_shl((al_at_c<7>(d) & int64_t{15}), int64_t{56})) & int64_t{1152921504606846975LL});
  if (s == int64_t{0}) {
    return int64_t{712545724962285505LL};
  } else {
    return s;
  }
}

/// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
// local
[[nodiscard]] int64_t ets_timeout_ms() {
  return int64_t{10000};
}

/// Absolute deadline for a new request in nanoseconds.
// local
// effects: !io
[[nodiscard]] int64_t ets_deadline() {
  return al_fx_add(al_sys_time_ns(), al_fx_mul(ets_timeout_ms(), int64_t{1000000}));
}

/// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
// local
[[nodiscard]] int64_t ets_wait_ms() {
  return al_fx_add(ets_timeout_ms(), int64_t{2000});
}

/// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
// local
// effects: !io
[[nodiscard]] int64_t ets_batch_wait(int64_t deadline) {
  const auto left = al_fx_sub(al_fx_add(deadline, int64_t{2000000000}), al_sys_time_ns());
  if (left <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_add(al_fx_div(left, int64_t{1000000}), int64_t{1});
  }
}

/// True when a request deadline has passed (no cached clock).
// local
// effects: !io
[[nodiscard]] bool ets_expired_p(int64_t deadline) {
  return ((deadline > int64_t{0}) && (al_sys_time_ns() > deadline));
}

/// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
// local
// effects: !io
[[nodiscard]] bool ets_expired_with_p(int64_t deadline, int64_t now_ns) {
  if (deadline <= int64_t{0}) {
    return false;
  } else {
    const auto t_ns = al_if((now_ns > int64_t{0}), [&]() { return now_ns; }, [&]() { return al_sys_time_ns(); });
    return (t_ns > deadline);
  }
}

/// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
// local
[[nodiscard]] int64_t ets_calc_exp(int64_t now_ms, int64_t ttl_ms) {
  const auto mx = core::ets_fx_max();
  if (ttl_ms > al_fx_sub(mx, now_ms)) {
    return mx;
  } else {
    return al_fx_add(now_ms, ttl_ms);
  }
}

/// Compute the shard-seeded 31-bit non-zero hash tag for key.
// local
[[nodiscard]] int64_t str_hash(const std::vector<int64_t>& meta, std::string key) {
  return core::hash_str31(core::hash_str60_seeded(key, core::strt_seed(meta)));
}

/// Validate at runtime that xs is a proper list of strings (guards decoded parse-lisp input).
// local
[[nodiscard]] bool ets_valid_keys_p(std::vector<std::string> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!al_is_str(al_head(xs))) {
    return false;
  } else {
    const auto tl = al_tail(xs);
    if (al_list_empty(tl)) {
      return true;
    } else if (al_is_pair(tl)) {
      return ets_valid_keys_p(tl);
    } else {
      return false;
    }
  }
}

/// Validate at runtime that xs is a proper list of (str . str) pairs (guards decoded parse-lisp input).
// local
[[nodiscard]] bool ets_valid_entries_p(std::vector<std::pair<std::string, std::string>> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto e = al_head(xs);
    if (!(al_is_pair(e) && al_is_str(al_head(e)) && al_is_str(al_tail(e)))) {
      return false;
    } else {
      const auto tl = al_tail(xs);
      if (al_list_empty(tl)) {
        return true;
      } else if (al_is_pair(tl)) {
        return ets_valid_entries_p(tl);
      } else {
        return false;
      }
    }
  }
}

/// Shrink meta and/or slab in fast mode after deletion if occupancy fell below hysteresis thresholds.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_shrink_core(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree) {
  const std::vector<int64_t> m1 = al_if(al_truthy(core::strt_should_shrink_meta_p(meta)), [&]() { return core::strt_meta_resize_copy(meta, core::strt_shrink_meta_target(meta)); }, [&]() { return meta; }); // !unique
  if (al_truthy(core::strt_should_shrink_slab_p(m1, slab))) {
    const std::vector<uint8_t> ns = core::strt_shrink_slab(m1, slab); // !unique
    const std::vector<int64_t> m2 = core::strt_compact_meta(m1, slab); // !unique
    return ets_shard_loop_fast(m2, ns, bigs, bfree);
  } else {
    return ets_shard_loop_fast(m1, slab, bigs, bfree);
  }
}

/// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in fast mode.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_maybe_shrink(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree) {
  if (al_truthy(core::strt_should_reset_bigs_p(meta, bigs))) {
    return str_fast_shrink_core(
      core::strt_meta_reset_bigs(meta),
      slab,
      al_vec_make(int64_t{0}, ""),
      al_i32_vec_make(int64_t{0}, int64_t{0})
    );
  } else {
    return str_fast_shrink_core(meta, slab, bigs, bfree);
  }
}

/// Append inline (<1 KiB) string entry into slab (compact at 1.25x or grow at 1.5x if full), then loop.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_write_inline(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, int64_t s, std::string key, std::string val, int64_t h31, int64_t old_bytes, bool is_new) {
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto need = core::strt_entry_need(kl, vl);
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(slab, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    return str_fast_maybe_shrink(m1, s1, bigs, bfree);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    return str_fast_maybe_shrink(m1, s1, bigs, bfree);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    return str_fast_maybe_shrink(m1, s1, bigs, bfree);
  }
}

/// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab after vid was placed in bigs, then loop.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_write_side_slab(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, int64_t s, std::string key, int64_t vid, int64_t h31, int64_t old_bytes, bool is_new) {
  const auto kl = al_len(key);
  const auto need = core::strt_entry_need(kl, core::strt_side_thresh());
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return ets_shard_loop_fast(m1, s1, bigs, bfree);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return ets_shard_loop_fast(m1, s1, bigs, bfree);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return ets_shard_loop_fast(m1, s1, bigs, bfree);
  }
}

/// Allocate a side-arena slot in bigs (reusing bfree or growing 1.5x) and write [key][u32 vid] in slab.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_write_side(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, int64_t s, std::string key, std::string val, int64_t h31, int64_t old_bytes, bool is_new) {
  const auto bfl = core::strt_bfree_len(meta);
  if (bfl > int64_t{0}) {
    const auto vid = al_vec_ref(bfree, al_fx_sub(bfl, int64_t{1}));
    const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
    const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, true); // !unique
    return str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new);
  } else {
    const auto vid = core::strt_big_len(meta);
    const auto bcap = al_len(bigs);
    if (vid < bcap) {
      const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
      return str_fast_write_side_slab(m0, slab, b1, bfree, s, key, vid, h31, old_bytes, is_new);
    } else {
      const std::vector<std::string> nb = core::strt_grow_bigs(bigs); // !unique
      const auto ncap = al_len(nb);
      const std::vector<int32_t> nbf = core::strt_grow_bfree(bfree, int64_t{0}, ncap); // !unique
      const std::vector<std::string> b1 = al_vec_set(nb, vid, val); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
      return str_fast_write_side_slab(m0, slab, b1, nbf, s, key, vid, h31, old_bytes, is_new);
    }
  }
}

/// Execute non-TTL string put: zero-copy side arena for >=1 KiB, compact slab for <1 KiB, atomic cap check.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_put(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::string key, std::string val, AlPid<EtsShardReply> from, int64_t ref) {
  const auto h31 = str_hash(meta, key);
  const auto r = core::strt_find_slot(meta, slab, key, h31);
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto is_big = (vl >= core::strt_side_thresh());
  const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
  if ((old_vid >= int64_t{0}) && al_truthy(is_big)) {
    (void)(al_send(from, EtsReplyOk{ref}));
    return ets_shard_loop_fast(meta, slab, al_vec_set(bigs, old_vid, val), bfree);
  } else if ((r >= int64_t{0}) && al_truthy(core::strt_slot_inplace_ok_p(meta, r, vl))) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
    return ets_shard_loop_fast(m1, s1, bigs, bfree);
  } else if (((r < int64_t{0}) &&
      al_truthy(core::strt_needs_grow_p(meta)) &&
      (!al_truthy(core::strt_can_grow_meta_p(meta)))) ||
    (al_truthy(is_big) && (!al_truthy(core::strt_can_alloc_big_p(meta)))) ||
    (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
    (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  } else if (old_vid >= int64_t{0}) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
    const auto bfl = core::strt_bfree_len(meta);
    const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
    const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
    const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
    return str_fast_write_inline(m0, slab, b1, bf1, r, key, val, h31, ob, false);
  } else if (r >= int64_t{0}) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
    if (al_truthy(is_big)) {
      return str_fast_write_side(meta, slab, bigs, bfree, r, key, val, h31, ob, false);
    } else {
      return str_fast_write_inline(meta, slab, bigs, bfree, r, key, val, h31, ob, false);
    }
  } else if (al_truthy(core::strt_needs_grow_p(meta))) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const std::vector<int64_t> m1 = core::strt_meta_grow_copy(meta); // !unique
    const auto s2 = al_fx_sub(int64_t{-1}, core::strt_find_slot(m1, slab, key, h31));
    if (al_truthy(is_big)) {
      return str_fast_write_side(m1, slab, bigs, bfree, s2, key, val, h31, int64_t{0}, true);
    } else {
      return str_fast_write_inline(m1, slab, bigs, bfree, s2, key, val, h31, int64_t{0}, true);
    }
  } else {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto s2 = al_fx_sub(int64_t{-1}, r);
    if (al_truthy(is_big)) {
      return str_fast_write_side(meta, slab, bigs, bfree, s2, key, val, h31, int64_t{0}, true);
    } else {
      return str_fast_write_inline(meta, slab, bigs, bfree, s2, key, val, h31, int64_t{0}, true);
    }
  }
}

/// Execute non-TTL string counter update atomically with capacity pre-check and loop.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_counter(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::string key, int64_t delta, AlPid<EtsShardReply> from, int64_t ref) {
  const auto h31 = str_hash(meta, key);
  const auto r = core::strt_find_slot(meta, slab, key, h31);
  const auto cur_text = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_val_at(meta, slab, bigs, r); }, [&]() { return nullptr; });
  const auto res = core::ets_counter_add(cur_text, delta);
  if (al_is_sym(res)) {
    (void)(al_send(from, EtsReplyErr{ref, res}));
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  } else {
    const int64_t nv = res;
    const auto ns = al_str(nv);
    const auto kl = al_len(key);
    const auto vl = al_len(ns);
    const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
    if ((r >= int64_t{0}) && al_truthy(core::strt_slot_inplace_ok_p(meta, r, vl))) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, ns); // !unique
      const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
      return ets_shard_loop_fast(m1, s1, bigs, bfree);
    } else if (((r < int64_t{0}) &&
        al_truthy(core::strt_needs_grow_p(meta)) &&
        (!al_truthy(core::strt_can_grow_meta_p(meta)))) ||
      (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
      (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (old_vid >= int64_t{0}) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
      const auto bfl = core::strt_bfree_len(meta);
      const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
      const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
      return str_fast_write_inline(m0, slab, b1, bf1, r, key, ns, h31, ob, false);
    } else if (r >= int64_t{0}) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
      return str_fast_write_inline(meta, slab, bigs, bfree, r, key, ns, h31, ob, false);
    } else if (al_truthy(core::strt_needs_grow_p(meta))) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const std::vector<int64_t> m1 = core::strt_meta_grow_copy(meta); // !unique
      const auto s2 = al_fx_sub(int64_t{-1}, core::strt_find_slot(m1, slab, key, h31));
      return str_fast_write_inline(m1, slab, bigs, bfree, s2, key, ns, h31, int64_t{0}, true);
    } else {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      return str_fast_write_inline(
        meta,
        slab,
        bigs,
        bfree,
        al_fx_sub(int64_t{-1}, r),
        key,
        ns,
        h31,
        int64_t{0},
        true
      );
    }
  }
}

/// Delete string key in fast mode, releasing any side large value and auto-shrinking sparse arenas.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_del(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::string key, AlPid<EtsShardReply> from, int64_t ref) {
  const auto hole = core::strt_find_slot(meta, slab, key, str_hash(meta, key));
  (void)(al_send(from, EtsReplyOk{ref}));
  if (hole < int64_t{0}) {
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  } else {
    const auto vid = core::strt_slot_side_vid(meta, slab, hole);
    if (vid >= int64_t{0}) {
      const auto bfl = core::strt_bfree_len(meta);
      const std::vector<std::string> b1 = al_vec_set(bigs, vid, ""); // !unique
      const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, vid); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
      const std::vector<int64_t> m1 = core::strt_del_slot(m0, slab, hole); // !unique
      return str_fast_maybe_shrink(m1, slab, b1, bf1);
    } else {
      return str_fast_maybe_shrink(core::strt_del_slot(meta, slab, hole), slab, bigs, bfree);
    }
  }
}

/// Write one side-val batch item in fast mode into slab and continue batch.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_pm_side_slab(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, int64_t slot, std::string key, int64_t vid, int64_t h31, int64_t ob, bool is_new, std::vector<std::pair<std::string, std::string>> rest, AlPid<EtsShardReply> from, int64_t ref) {
  const auto kl = al_len(key);
  const auto need = core::strt_entry_need(kl, core::strt_side_thresh());
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  }
}

/// Write one inline batch item in fast mode into slab and continue batch.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_pm_inline(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, int64_t slot, std::string key, std::string val, int64_t h31, int64_t ob, bool is_new, std::vector<std::pair<std::string, std::string>> rest, AlPid<EtsShardReply> from, int64_t ref) {
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto need = core::strt_entry_need(kl, vl);
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(slab, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
  }
}

/// Apply one validated ordered batch of string writes in non-TTL fast mode, then reply Ok.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym str_fast_put_many(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<std::pair<std::string, std::string>> entries, AlPid<EtsShardReply> from, int64_t ref) {
  if (al_list_empty(entries)) {
    (void)(al_send(from, EtsReplyOk{ref}));
    return str_fast_maybe_shrink(meta, slab, bigs, bfree);
  } else {
    const auto entry = al_head(entries);
    const auto rest = al_tail(entries);
    const auto key = al_head(entry);
    const auto val = al_tail(entry);
    const auto kl = al_len(key);
    const auto vl = al_len(val);
    const auto is_big = (vl >= core::strt_side_thresh());
    const auto h31 = str_hash(meta, key);
    const auto r = core::strt_find_slot(meta, slab, key, h31);
    const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
    if ((old_vid >= int64_t{0}) && al_truthy(is_big)) {
      return str_fast_put_many(meta, slab, al_vec_set(bigs, old_vid, val), bfree, rest, from, ref);
    } else if ((r >= int64_t{0}) && al_truthy(core::strt_slot_inplace_ok_p(meta, r, vl))) {
      const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
      const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
      return str_fast_put_many(m1, s1, bigs, bfree, rest, from, ref);
    } else if ((r < int64_t{0}) && al_truthy(core::strt_needs_grow_p(meta))) {
      if (!al_truthy(core::strt_can_grow_meta_p(meta))) {
        (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
        return ets_shard_loop_fast(meta, slab, bigs, bfree);
      } else {
        return str_fast_put_many(
          core::strt_meta_grow_copy(meta),
          slab,
          bigs,
          bfree,
          entries,
          from,
          ref
        );
      }
    } else if ((al_truthy(is_big) && (!al_truthy(core::strt_can_alloc_big_p(meta)))) ||
      (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
      (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (old_vid >= int64_t{0}) {
      const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
      const auto bfl = core::strt_bfree_len(meta);
      const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
      const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
      return str_fast_pm_inline(m0, slab, b1, bf1, r, key, val, h31, ob, false, rest, from, ref);
    } else if (al_truthy(is_big)) {
      const auto is_new = (r < int64_t{0});
      const auto slot = al_if(al_truthy(is_new), [&]() { return al_fx_sub(int64_t{-1}, r); }, [&]() { return r; });
      const auto ob = al_if(al_truthy(is_new), [&]() { return int64_t{0}; }, [&]() { return core::strt_slot_entry_bytes(meta, slab, slot); });
      const auto bfl = core::strt_bfree_len(meta);
      if (bfl > int64_t{0}) {
        const auto vid = al_vec_ref(bfree, al_fx_sub(bfl, int64_t{1}));
        const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
        const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, true); // !unique
        return str_fast_pm_side_slab(
          m0,
          slab,
          b1,
          bfree,
          slot,
          key,
          vid,
          h31,
          ob,
          al_truthy(is_new),
          rest,
          from,
          ref
        );
      } else {
        const auto vid = core::strt_big_len(meta);
        const auto bcap = al_len(bigs);
        if (vid < bcap) {
          const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
          const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
          return str_fast_pm_side_slab(
            m0,
            slab,
            b1,
            bfree,
            slot,
            key,
            vid,
            h31,
            ob,
            al_truthy(is_new),
            rest,
            from,
            ref
          );
        } else {
          const std::vector<std::string> nb = core::strt_grow_bigs(bigs); // !unique
          const auto ncap = al_len(nb);
          const std::vector<int32_t> nbf = core::strt_grow_bfree(bfree, int64_t{0}, ncap); // !unique
          const std::vector<std::string> b1 = al_vec_set(nb, vid, val); // !unique
          const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
          return str_fast_pm_side_slab(
            m0,
            slab,
            b1,
            nbf,
            slot,
            key,
            vid,
            h31,
            ob,
            al_truthy(is_new),
            rest,
            from,
            ref
          );
        }
      }
    } else {
      const auto is_new = (r < int64_t{0});
      const auto slot = al_if(al_truthy(is_new), [&]() { return al_fx_sub(int64_t{-1}, r); }, [&]() { return r; });
      const auto ob = al_if(al_truthy(is_new), [&]() { return int64_t{0}; }, [&]() { return core::strt_slot_entry_bytes(meta, slab, slot); });
      return str_fast_pm_inline(
        meta,
        slab,
        bigs,
        bfree,
        slot,
        key,
        val,
        h31,
        ob,
        al_truthy(is_new),
        rest,
        from,
        ref
      );
    }
  }
}

/// Zero-TTL-overhead string shard TCO loop; promotes seamlessly to TTL mode on first EtsCmdPutTtl.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec
[[nodiscard]] AlSym ets_shard_loop_fast(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<EtsCmdGet>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyVal{ref_2, core::strt_get(meta, slab, bigs, key, str_hash(meta, key))}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdPut>(xar_msg)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (!(al_is_str(key) && al_is_str(val))) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else {
      return str_fast_put(meta, slab, bigs, bfree, key, val, from, ref_2);
    }
  }
  if (const auto* xar_v = al_get_if<EtsCmdHas>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyBool{ref_2, al_truthy(core::strt_has(meta, slab, key, str_hash(meta, key)))}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdDel>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else {
      return str_fast_del(meta, slab, bigs, bfree, key, from, ref_2);
    }
  }
  if (const auto* xar_v = al_get_if<EtsCmdPutMany>(xar_msg)) {
    const auto entries = xar_v->entries;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (!ets_valid_entries_p(entries)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else {
      return str_fast_put_many(meta, slab, bigs, bfree, entries, from, ref_2);
    }
  }
  if (const auto* xar_v = al_get_if<EtsCmdGetMany>(xar_msg)) {
    const auto keys = xar_v->keys;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else if (!ets_valid_keys_p(keys)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyMany{ref_2, core::strt_read_many(meta, slab, bigs, keys, nullptr)}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdUpdateCounter>(xar_msg)) {
    const auto key = xar_v->key;
    const auto delta = xar_v->delta;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else {
      return str_fast_counter(meta, slab, bigs, bfree, key, delta, from, ref_2);
    }
  }
  if (const auto* xar_v = al_get_if<EtsCmdSize>(xar_msg)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyInt{ref_2, core::strt_size(meta)}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdKeys>(xar_msg)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyKeys{ref_2, core::strt_keys(meta, slab)}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdTtl>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      const auto hit = core::strt_has(meta, slab, key, str_hash(meta, key));
      (void)(al_send(from, EtsReplyInt{ref_2, (al_truthy(hit) ? int64_t{-1} : int64_t{-2})}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdExpireNow>(xar_msg)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyInt{ref_2, int64_t{0}}));
    }
    return ets_shard_loop_fast(meta, slab, bigs, bfree);
  }
  if (const auto* xar_v = al_get_if<EtsCmdPutTtl>(xar_msg)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto ttl_ms = xar_v->ttl_ms;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_p(dl)) {
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (!(al_is_str(key) && al_is_str(val))) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_fast(meta, slab, bigs, bfree);
    } else if (ttl_ms <= int64_t{0}) {
      return str_fast_del(meta, slab, bigs, bfree, key, from, ref_2);
    } else {
      const auto nms = al_fx_div(al_sys_time_ns(), int64_t{1000000});
      const auto cap = core::strt_cap(meta);
      return str_ttl_put(
        meta,
        slab,
        bigs,
        bfree,
        al_i32_vec_make(cap, int64_t{-1}),
        wh::wheel_new(nms, int64_t{16}),
        key,
        val,
        true,
        ets_calc_exp(nms, ttl_ms),
        from,
        ref_2
      );
    }
  }
  if (const auto* xar_v = al_get_if<EtsCmdStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  return ets_shard_loop_fast(meta, slab, bigs, bfree);
}

/// Shrink meta (remapping tn/w) and/or slab in TTL mode if occupancy fell below hysteresis thresholds.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_shrink_core(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w) {
  if (al_truthy(core::strt_should_shrink_meta_p(meta))) {
    const auto ocap = core::strt_cap(meta);
    const auto ncap = core::strt_shrink_meta_target(meta);
    const std::vector<int64_t> nm = core::strt_meta_resize_copy(meta, ncap); // !unique
    const std::vector<int32_t> ntn = core::strt_remap_tnodes(
      meta,
      nm,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::strt_remap_wheel(meta, nm, tn, w, int64_t{0}, ocap); // !unique
    if (al_truthy(core::strt_should_shrink_slab_p(nm, slab))) {
      const std::vector<uint8_t> ns = core::strt_shrink_slab(nm, slab); // !unique
      const std::vector<int64_t> nm2 = core::strt_compact_meta(nm, slab); // !unique
      return ets_shard_loop_ttl(nm2, ns, bigs, bfree, ntn, nw);
    } else {
      return ets_shard_loop_ttl(nm, slab, bigs, bfree, ntn, nw);
    }
  } else if (al_truthy(core::strt_should_shrink_slab_p(meta, slab))) {
    const std::vector<uint8_t> ns = core::strt_shrink_slab(meta, slab); // !unique
    const std::vector<int64_t> m2 = core::strt_compact_meta(meta, slab); // !unique
    return ets_shard_loop_ttl(m2, ns, bigs, bfree, tn, w);
  } else {
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
}

/// Reclaim empty side bigs vector if big-live hit 0, then check meta/slab shrink in TTL mode.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_maybe_shrink(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w) {
  if (al_truthy(core::strt_should_reset_bigs_p(meta, bigs))) {
    return str_ttl_shrink_core(
      core::strt_meta_reset_bigs(meta),
      slab,
      al_vec_make(int64_t{0}, ""),
      al_i32_vec_make(int64_t{0}, int64_t{0}),
      tn,
      w
    );
  } else {
    return str_ttl_shrink_core(meta, slab, bigs, bfree, tn, w);
  }
}

/// After draining expired TTL entries, shrink sparse arenas before dispatching cmd.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_drain_done(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, EtsShardCmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted) {
  const auto rst = core::strt_should_reset_bigs_p(meta, bigs);
  const std::vector<int64_t> m0 = al_if(al_truthy(rst), [&]() { return core::strt_meta_reset_bigs(meta); }, [&]() { return meta; }); // !unique
  const std::vector<std::string> b0 = al_if(al_truthy(rst), [&]() { return al_vec_make(int64_t{0}, ""); }, [&]() { return bigs; }); // !unique
  const std::vector<int32_t> bf0 = al_if(al_truthy(rst), [&]() { return al_i32_vec_make(int64_t{0}, int64_t{0}); }, [&]() { return bfree; }); // !unique
  if (al_truthy(core::strt_should_shrink_meta_p(m0))) {
    const auto ocap = core::strt_cap(m0);
    const auto ncap = core::strt_shrink_meta_target(m0);
    const std::vector<int64_t> nm = core::strt_meta_resize_copy(m0, ncap); // !unique
    const std::vector<int32_t> ntn = core::strt_remap_tnodes(
      m0,
      nm,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::strt_remap_wheel(m0, nm, tn, w, int64_t{0}, ocap); // !unique
    if (al_truthy(core::strt_should_shrink_slab_p(nm, slab))) {
      const std::vector<uint8_t> ns = core::strt_shrink_slab(nm, slab); // !unique
      const std::vector<int64_t> nm2 = core::strt_compact_meta(nm, slab); // !unique
      return str_ttl_dispatch(nm2, ns, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted);
    } else {
      return str_ttl_dispatch(nm, slab, b0, bf0, ntn, nw, cmd, now_ns, now_ms, evicted);
    }
  } else if (al_truthy(core::strt_should_shrink_slab_p(m0, slab))) {
    const std::vector<uint8_t> ns = core::strt_shrink_slab(m0, slab); // !unique
    const std::vector<int64_t> m2 = core::strt_compact_meta(m0, slab); // !unique
    return str_ttl_dispatch(m2, ns, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted);
  } else {
    return str_ttl_dispatch(m0, slab, b0, bf0, tn, w, cmd, now_ns, now_ms, evicted);
  }
}

/// Drain all due entries from wheel W-EXP-HEAD via 3-pass backward-shift (freeing side bigs), then dispatch.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_drain(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, EtsShardCmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted) {
  if (wh::wheel_exp_head(w) < int64_t{0}) {
    return str_ttl_drain_done(meta, slab, bigs, bfree, tn, w, cmd, now_ns, now_ms, evicted);
  } else {
    const std::vector<int64_t> w1 = wh::wheel_pop_expired(w); // !unique
    const auto hole = wh::wheel_ret0(w1);
    if ((hole < int64_t{0}) || (hole >= core::strt_cap(meta))) {
      return str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, evicted);
    } else {
      const auto vid = core::strt_slot_side_vid(meta, slab, hole);
      const std::vector<int32_t> tn0 = al_vec_set(tn, hole, int64_t{-1}); // !unique
      const std::vector<int64_t> w2 = core::strt_shift_wheel(meta, tn0, w1, hole); // !unique
      const std::vector<int32_t> tn1 = core::strt_shift_tnodes(meta, tn0, hole); // !unique
      if (vid >= int64_t{0}) {
        const auto bfl = core::strt_bfree_len(meta);
        const std::vector<std::string> b1 = al_vec_set(bigs, vid, ""); // !unique
        const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, vid); // !unique
        const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
        const std::vector<int64_t> m1 = core::strt_del_slot(m0, slab, hole); // !unique
        return str_ttl_drain(
          m1,
          slab,
          b1,
          bf1,
          tn1,
          w2,
          cmd,
          now_ns,
          now_ms,
          al_fx_add(evicted, int64_t{1})
        );
      } else {
        return str_ttl_drain(
          core::strt_del_slot(meta, slab, hole),
          slab,
          bigs,
          bfree,
          tn1,
          w2,
          cmd,
          now_ns,
          now_ms,
          al_fx_add(evicted, int64_t{1})
        );
      }
    }
  }
}

/// Schedule or cancel wheel node for slot s after a TTL-mode string write, then loop.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_finish_link(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t s, bool with_ttl, int64_t exp_ms) {
  const auto old_nid = al_vec_ref(tn, s);
  if (with_ttl) {
    const std::vector<int64_t> w1 = wh::wheel_schedule(w, old_nid, s, exp_ms); // !unique
    const std::vector<int32_t> tn1 = al_vec_set(tn, s, wh::wheel_ret0(w1)); // !unique
    return str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1);
  } else if (old_nid >= int64_t{0}) {
    const std::vector<int64_t> w1 = wh::wheel_cancel(w, old_nid); // !unique
    const std::vector<int32_t> tn1 = al_vec_set(tn, s, int64_t{-1}); // !unique
    return str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn1, w1);
  } else {
    return str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w);
  }
}

/// Append inline string entry in TTL mode and finish wheel scheduling (or preserve TTL for counters).
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_write_inline(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t s, std::string key, std::string val, int64_t h31, int64_t old_bytes, bool is_new, bool with_ttl, int64_t exp_ms, bool preserve_ttl) {
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto need = core::strt_entry_need(kl, vl);
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(slab, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    if (preserve_ttl) {
      return str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
    }
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(m0, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    if (preserve_ttl) {
      return str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
    }
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, s, h31, kl, vl, u, need, old_bytes, is_new); // !unique
    if (preserve_ttl) {
      return str_ttl_maybe_shrink(m1, s1, bigs, bfree, tn, w);
    } else {
      return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
    }
  }
}

/// Append side-arena (>=1 KiB) entry [key][u32 vid] into slab in TTL mode, then finish wheel link.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_write_side_slab(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t s, std::string key, int64_t vid, int64_t h31, int64_t old_bytes, bool is_new, bool with_ttl, int64_t exp_ms) {
  const auto kl = al_len(key);
  const auto need = core::strt_entry_need(kl, core::strt_side_thresh());
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(m0, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, s, h31, kl, u, need, old_bytes, is_new); // !unique
    return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, s, with_ttl, exp_ms);
  }
}

/// Allocate a side-arena slot in TTL mode and write [key][u32 vid] into slab.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_write_side(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t s, std::string key, std::string val, int64_t h31, int64_t old_bytes, bool is_new, bool with_ttl, int64_t exp_ms) {
  const auto bfl = core::strt_bfree_len(meta);
  if (bfl > int64_t{0}) {
    const auto vid = al_vec_ref(bfree, al_fx_sub(bfl, int64_t{1}));
    const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
    const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, true); // !unique
    return str_ttl_write_side_slab(
      m0,
      slab,
      b1,
      bfree,
      tn,
      w,
      s,
      key,
      vid,
      h31,
      old_bytes,
      is_new,
      with_ttl,
      exp_ms
    );
  } else {
    const auto vid = core::strt_big_len(meta);
    const auto bcap = al_len(bigs);
    if (vid < bcap) {
      const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
      return str_ttl_write_side_slab(
        m0,
        slab,
        b1,
        bfree,
        tn,
        w,
        s,
        key,
        vid,
        h31,
        old_bytes,
        is_new,
        with_ttl,
        exp_ms
      );
    } else {
      const std::vector<std::string> nb = core::strt_grow_bigs(bigs); // !unique
      const auto ncap = al_len(nb);
      const std::vector<int32_t> nbf = core::strt_grow_bfree(bfree, int64_t{0}, ncap); // !unique
      const std::vector<std::string> b1 = al_vec_set(nb, vid, val); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
      return str_ttl_write_side_slab(
        m0,
        slab,
        b1,
        nbf,
        tn,
        w,
        s,
        key,
        vid,
        h31,
        old_bytes,
        is_new,
        with_ttl,
        exp_ms
      );
    }
  }
}

/// Put or put-ttl in TTL mode with atomic capacity pre-check, zero-copy side arena, and 2x growth/remap.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_put(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::string key, std::string val, bool with_ttl, int64_t exp_ms, AlPid<EtsShardReply> from, int64_t ref) {
  const auto h31 = str_hash(meta, key);
  const auto r = core::strt_find_slot(meta, slab, key, h31);
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto is_big = (vl >= core::strt_side_thresh());
  const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
  const auto needs_wn = al_and(
    with_ttl,
    [&]() -> AlVal {
      return ((r < int64_t{0}) || (al_vec_ref(tn, r) < int64_t{0}));
    }
  );
  const auto inpl = al_and(
    (r >= int64_t{0}),
    [&]() -> AlVal {
      return core::strt_slot_inplace_ok_p(meta, r, vl);
    }
  );
  if (al_truthy(needs_wn) && (!al_truthy(wh::wheel_can_alloc_p(w)))) {
    (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  } else if ((old_vid >= int64_t{0}) && al_truthy(is_big)) {
    (void)(al_send(from, EtsReplyOk{ref}));
    return str_ttl_finish_link(
      meta,
      slab,
      al_vec_set(bigs, old_vid, val),
      bfree,
      tn,
      w,
      r,
      with_ttl,
      exp_ms
    );
  } else if (al_truthy(inpl)) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
    return str_ttl_finish_link(m1, s1, bigs, bfree, tn, w, r, with_ttl, exp_ms);
  } else if (((r < int64_t{0}) &&
      al_truthy(core::strt_needs_grow_p(meta)) &&
      (!al_truthy(core::strt_can_grow_meta_p(meta)))) ||
    (al_truthy(is_big) && (!al_truthy(core::strt_can_alloc_big_p(meta)))) ||
    (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
    (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  } else if (old_vid >= int64_t{0}) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
    const auto bfl = core::strt_bfree_len(meta);
    const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
    const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
    const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
    return str_ttl_write_inline(
      m0,
      slab,
      b1,
      bf1,
      tn,
      w,
      r,
      key,
      val,
      h31,
      ob,
      false,
      with_ttl,
      exp_ms,
      false
    );
  } else if (r >= int64_t{0}) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
    if (al_truthy(is_big)) {
      return str_ttl_write_side(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        r,
        key,
        val,
        h31,
        ob,
        false,
        with_ttl,
        exp_ms
      );
    } else {
      return str_ttl_write_inline(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        r,
        key,
        val,
        h31,
        ob,
        false,
        with_ttl,
        exp_ms,
        false
      );
    }
  } else if (al_truthy(core::strt_needs_grow_p(meta))) {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto ocap = core::strt_cap(meta);
    const std::vector<int64_t> nm = core::strt_meta_grow_copy(meta); // !unique
    const auto ncap = core::strt_cap(nm);
    const std::vector<int32_t> ntn = core::strt_remap_tnodes(
      meta,
      nm,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::strt_remap_wheel(meta, nm, tn, w, int64_t{0}, ocap); // !unique
    const auto s2 = al_fx_sub(int64_t{-1}, core::strt_find_slot(nm, slab, key, h31));
    if (al_truthy(is_big)) {
      return str_ttl_write_side(
        nm,
        slab,
        bigs,
        bfree,
        ntn,
        nw,
        s2,
        key,
        val,
        h31,
        int64_t{0},
        true,
        with_ttl,
        exp_ms
      );
    } else {
      return str_ttl_write_inline(
        nm,
        slab,
        bigs,
        bfree,
        ntn,
        nw,
        s2,
        key,
        val,
        h31,
        int64_t{0},
        true,
        with_ttl,
        exp_ms,
        false
      );
    }
  } else {
    (void)(al_send(from, EtsReplyOk{ref}));
    const auto s2 = al_fx_sub(int64_t{-1}, r);
    if (al_truthy(is_big)) {
      return str_ttl_write_side(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        s2,
        key,
        val,
        h31,
        int64_t{0},
        true,
        with_ttl,
        exp_ms
      );
    } else {
      return str_ttl_write_inline(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        s2,
        key,
        val,
        h31,
        int64_t{0},
        true,
        with_ttl,
        exp_ms,
        false
      );
    }
  }
}

/// Delete string key in TTL mode via 3-pass backward-shift, freeing any side value and shrinking if sparse.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_del(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::string key, AlPid<EtsShardReply> from, int64_t ref) {
  const auto hole = core::strt_find_slot(meta, slab, key, str_hash(meta, key));
  (void)(al_send(from, EtsReplyOk{ref}));
  if (hole < int64_t{0}) {
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  } else {
    const auto old_nid = al_vec_ref(tn, hole);
    const auto vid = core::strt_slot_side_vid(meta, slab, hole);
    const std::vector<int64_t> w1 = al_if((old_nid >= int64_t{0}), [&]() { return wh::wheel_cancel(w, old_nid); }, [&]() { return w; }); // !unique
    const std::vector<int32_t> tn0 = al_vec_set(tn, hole, int64_t{-1}); // !unique
    const std::vector<int64_t> w2 = core::strt_shift_wheel(meta, tn0, w1, hole); // !unique
    const std::vector<int32_t> tn1 = core::strt_shift_tnodes(meta, tn0, hole); // !unique
    if (vid >= int64_t{0}) {
      const auto bfl = core::strt_bfree_len(meta);
      const std::vector<std::string> b1 = al_vec_set(bigs, vid, ""); // !unique
      const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, vid); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
      const std::vector<int64_t> m1 = core::strt_del_slot(m0, slab, hole); // !unique
      return str_ttl_maybe_shrink(m1, slab, b1, bf1, tn1, w2);
    } else {
      return str_ttl_maybe_shrink(core::strt_del_slot(meta, slab, hole), slab, bigs, bfree, tn1, w2);
    }
  }
}

/// Update counter in TTL mode with capacity pre-check, preserving any existing TTL on live keys.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_counter(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::string key, int64_t delta, AlPid<EtsShardReply> from, int64_t ref) {
  const auto h31 = str_hash(meta, key);
  const auto r = core::strt_find_slot(meta, slab, key, h31);
  const auto cur_text = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_val_at(meta, slab, bigs, r); }, [&]() { return nullptr; });
  const auto res = core::ets_counter_add(cur_text, delta);
  if (al_is_sym(res)) {
    (void)(al_send(from, EtsReplyErr{ref, res}));
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  } else {
    const int64_t nv = res;
    const auto ns = al_str(nv);
    const auto kl = al_len(key);
    const auto vl = al_len(ns);
    const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
    if ((r >= int64_t{0}) && al_truthy(core::strt_slot_inplace_ok_p(meta, r, vl))) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, ns); // !unique
      const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
      return ets_shard_loop_ttl(m1, s1, bigs, bfree, tn, w);
    } else if (((r < int64_t{0}) &&
        al_truthy(core::strt_needs_grow_p(meta)) &&
        (!al_truthy(core::strt_can_grow_meta_p(meta)))) ||
      (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
      (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (old_vid >= int64_t{0}) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
      const auto bfl = core::strt_bfree_len(meta);
      const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
      const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
      const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
      return str_ttl_write_inline(
        m0,
        slab,
        b1,
        bf1,
        tn,
        w,
        r,
        key,
        ns,
        h31,
        ob,
        false,
        false,
        int64_t{0},
        true
      );
    } else if (r >= int64_t{0}) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const auto ob = core::strt_slot_entry_bytes(meta, slab, r);
      return str_ttl_write_inline(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        r,
        key,
        ns,
        h31,
        ob,
        false,
        false,
        int64_t{0},
        true
      );
    } else if (al_truthy(core::strt_needs_grow_p(meta))) {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      const auto ocap = core::strt_cap(meta);
      const std::vector<int64_t> nm = core::strt_meta_grow_copy(meta); // !unique
      const auto ncap = core::strt_cap(nm);
      const std::vector<int32_t> ntn = core::strt_remap_tnodes(
        meta,
        nm,
        tn,
        al_i32_vec_make(ncap, int64_t{-1}),
        int64_t{0},
        ocap
      ); // !unique
      const std::vector<int64_t> nw = core::strt_remap_wheel(meta, nm, tn, w, int64_t{0}, ocap); // !unique
      const auto s2 = al_fx_sub(int64_t{-1}, core::strt_find_slot(nm, slab, key, h31));
      return str_ttl_write_inline(
        nm,
        slab,
        bigs,
        bfree,
        ntn,
        nw,
        s2,
        key,
        ns,
        h31,
        int64_t{0},
        true,
        false,
        int64_t{0},
        true
      );
    } else {
      (void)(al_send(from, EtsReplyInt{ref, nv}));
      return str_ttl_write_inline(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w,
        al_fx_sub(int64_t{-1}, r),
        key,
        ns,
        h31,
        int64_t{0},
        true,
        false,
        int64_t{0},
        true
      );
    }
  }
}

/// Write one side-val batch item in TTL mode into slab (TTL already cancelled) and continue batch.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_pm_side_slab(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t slot, std::string key, int64_t vid, int64_t h31, int64_t ob, bool is_new, std::vector<std::pair<std::string, std::string>> rest, AlPid<EtsShardReply> from, int64_t ref) {
  const auto kl = al_len(key);
  const auto need = core::strt_entry_need(kl, core::strt_side_thresh());
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(slab, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(m0, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_side_entry(ns0, u, key, vid); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_side_slot(meta, slot, h31, kl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  }
}

/// Write one inline batch item in TTL mode into slab (TTL already cancelled) and continue batch.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_pm_inline(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t slot, std::string key, std::string val, int64_t h31, int64_t ob, bool is_new, std::vector<std::pair<std::string, std::string>> rest, AlPid<EtsShardReply> from, int64_t ref) {
  const auto kl = al_len(key);
  const auto vl = al_len(val);
  const auto need = core::strt_entry_need(kl, vl);
  if (al_truthy(core::strt_slab_fits_p(meta, slab, need))) {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(slab, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else if (al_truthy(core::strt_slab_should_compact_p(meta, slab, need))) {
    const std::vector<uint8_t> ns0 = core::strt_compact_slab(meta, slab, need); // !unique
    const std::vector<int64_t> m0 = core::strt_compact_meta(meta, slab); // !unique
    const auto u = core::strt_used(m0);
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(m0, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  } else {
    const auto u = core::strt_used(meta);
    const std::vector<uint8_t> ns0 = core::strt_grow_slab(slab, u, need); // !unique
    const std::vector<uint8_t> s1 = core::strt_write_slab_entry(ns0, u, key, val); // !unique
    const std::vector<int64_t> m1 = core::strt_meta_write_slot(meta, slot, h31, kl, vl, u, need, ob, is_new); // !unique
    return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
  }
}

/// Apply one validated ordered write batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_put_many(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, std::vector<std::pair<std::string, std::string>> entries, AlPid<EtsShardReply> from, int64_t ref) {
  if (al_list_empty(entries)) {
    (void)(al_send(from, EtsReplyOk{ref}));
    return str_ttl_maybe_shrink(meta, slab, bigs, bfree, tn, w);
  } else {
    const auto entry = al_head(entries);
    const auto rest = al_tail(entries);
    const auto key = al_head(entry);
    const auto val = al_tail(entry);
    const auto kl = al_len(key);
    const auto vl = al_len(val);
    const auto is_big = (vl >= core::strt_side_thresh());
    const auto h31 = str_hash(meta, key);
    const auto r = core::strt_find_slot(meta, slab, key, h31);
    const auto old_vid = al_if((r >= int64_t{0}), [&]() { return core::strt_slot_side_vid(meta, slab, r); }, [&]() { return int64_t{-1}; });
    if ((r < int64_t{0}) && al_truthy(core::strt_needs_grow_p(meta))) {
      if (!al_truthy(core::strt_can_grow_meta_p(meta))) {
        (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
        return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
      } else {
        const auto ocap = core::strt_cap(meta);
        const std::vector<int64_t> nm = core::strt_meta_grow_copy(meta); // !unique
        const auto ncap = core::strt_cap(nm);
        const std::vector<int32_t> ntn = core::strt_remap_tnodes(
          meta,
          nm,
          tn,
          al_i32_vec_make(ncap, int64_t{-1}),
          int64_t{0},
          ocap
        ); // !unique
        const std::vector<int64_t> nw = core::strt_remap_wheel(meta, nm, tn, w, int64_t{0}, ocap); // !unique
        return str_ttl_put_many(nm, slab, bigs, bfree, ntn, nw, entries, from, ref);
      }
    } else if ((old_vid >= int64_t{0}) && al_truthy(is_big)) {
      const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, val); // !unique
      const auto old_nid = al_vec_ref(tn, r);
      if (old_nid >= int64_t{0}) {
        return str_ttl_put_many(
          meta,
          slab,
          b1,
          bfree,
          al_vec_set(tn, r, int64_t{-1}),
          wh::wheel_cancel(w, old_nid),
          rest,
          from,
          ref
        );
      } else {
        return str_ttl_put_many(meta, slab, b1, bfree, tn, w, rest, from, ref);
      }
    } else if ((r >= int64_t{0}) && al_truthy(core::strt_slot_inplace_ok_p(meta, r, vl))) {
      const std::vector<uint8_t> s1 = core::strt_write_slab_val_inplace(meta, slab, r, val); // !unique
      const std::vector<int64_t> m1 = core::strt_meta_update_inplace(meta, r, h31, vl); // !unique
      const auto old_nid = al_vec_ref(tn, r);
      if (old_nid >= int64_t{0}) {
        return str_ttl_put_many(
          m1,
          s1,
          bigs,
          bfree,
          al_vec_set(tn, r, int64_t{-1}),
          wh::wheel_cancel(w, old_nid),
          rest,
          from,
          ref
        );
      } else {
        return str_ttl_put_many(m1, s1, bigs, bfree, tn, w, rest, from, ref);
      }
    } else if ((al_truthy(is_big) && (!al_truthy(core::strt_can_alloc_big_p(meta)))) ||
      (!(al_truthy(core::strt_can_fit_slab_p(meta, slab, core::strt_entry_need(kl, vl)))))) {
      (void)(al_send(from, EtsReplyErr{ref, al_sym("capacity")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else {
      const auto is_new = (r < int64_t{0});
      const auto slot = al_if(al_truthy(is_new), [&]() { return al_fx_sub(int64_t{-1}, r); }, [&]() { return r; });
      const auto ob = al_if(al_truthy(is_new), [&]() { return int64_t{0}; }, [&]() { return core::strt_slot_entry_bytes(meta, slab, slot); });
      const auto old_nid = al_if(al_truthy(is_new), [&]() { return int64_t{-1}; }, [&]() { return al_vec_ref(tn, slot); });
      const std::vector<int64_t> w1 = al_if((old_nid >= int64_t{0}), [&]() { return wh::wheel_cancel(w, old_nid); }, [&]() { return w; }); // !unique
      const std::vector<int32_t> tn1 = al_if((old_nid >= int64_t{0}), [&]() { return al_vec_set(tn, slot, int64_t{-1}); }, [&]() { return tn; }); // !unique
      if (old_vid >= int64_t{0}) {
        const auto bfl = core::strt_bfree_len(meta);
        const std::vector<std::string> b1 = al_vec_set(bigs, old_vid, ""); // !unique
        const std::vector<int32_t> bf1 = al_vec_set(bfree, bfl, old_vid); // !unique
        const std::vector<int64_t> m0 = core::strt_meta_free_big(meta); // !unique
        return str_ttl_pm_inline(
          m0,
          slab,
          b1,
          bf1,
          tn1,
          w1,
          slot,
          key,
          val,
          h31,
          ob,
          false,
          rest,
          from,
          ref
        );
      } else if (al_truthy(is_big)) {
        const auto bfl = core::strt_bfree_len(meta);
        if (bfl > int64_t{0}) {
          const auto vid = al_vec_ref(bfree, al_fx_sub(bfl, int64_t{1}));
          const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
          const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, true); // !unique
          return str_ttl_pm_side_slab(
            m0,
            slab,
            b1,
            bfree,
            tn1,
            w1,
            slot,
            key,
            vid,
            h31,
            ob,
            al_truthy(is_new),
            rest,
            from,
            ref
          );
        } else {
          const auto vid = core::strt_big_len(meta);
          const auto bcap = al_len(bigs);
          if (vid < bcap) {
            const std::vector<std::string> b1 = al_vec_set(bigs, vid, val); // !unique
            const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
            return str_ttl_pm_side_slab(
              m0,
              slab,
              b1,
              bfree,
              tn1,
              w1,
              slot,
              key,
              vid,
              h31,
              ob,
              al_truthy(is_new),
              rest,
              from,
              ref
            );
          } else {
            const std::vector<std::string> nb = core::strt_grow_bigs(bigs); // !unique
            const auto ncap = al_len(nb);
            const std::vector<int32_t> nbf = core::strt_grow_bfree(bfree, int64_t{0}, ncap); // !unique
            const std::vector<std::string> b1 = al_vec_set(nb, vid, val); // !unique
            const std::vector<int64_t> m0 = core::strt_meta_alloc_big(meta, nullptr); // !unique
            return str_ttl_pm_side_slab(
              m0,
              slab,
              b1,
              nbf,
              tn1,
              w1,
              slot,
              key,
              vid,
              h31,
              ob,
              al_truthy(is_new),
              rest,
              from,
              ref
            );
          }
        }
      } else {
        return str_ttl_pm_inline(
          meta,
          slab,
          bigs,
          bfree,
          tn1,
          w1,
          slot,
          key,
          val,
          h31,
          ob,
          al_truthy(is_new),
          rest,
          from,
          ref
        );
      }
    }
  }
}

/// Compute remaining TTL in ms for a string key in TTL mode (>0 expiring, -1 persistent, -2 absent).
// local
[[nodiscard]] int64_t str_ttl_of(const std::vector<int64_t>& meta, const std::vector<uint8_t>& slab, const std::vector<int32_t>& tn, const std::vector<int64_t>& w, std::string key, int64_t now_ms) {
  const auto r = core::strt_find_slot(meta, slab, key, str_hash(meta, key));
  if (r < int64_t{0}) {
    return int64_t{-2};
  } else {
    const auto nid = al_vec_ref(tn, r);
    if (nid < int64_t{0}) {
      return int64_t{-1};
    } else {
      const auto rem = al_fx_sub(wh::wheel_node_exp(w, nid), now_ms);
      if (rem > int64_t{0}) {
        return rem;
      } else {
        return int64_t{1};
      }
    }
  }
}

/// Dispatch one string shard command in TTL mode after due expirations have been drained.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym str_ttl_dispatch(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w, EtsShardCmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted) {
  const auto xar_m = cmd;
  if (const auto* xar_v = std::get_if<EtsCmdPut>(&xar_m)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (!(al_is_str(key) && al_is_str(val))) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else {
      return str_ttl_put(meta, slab, bigs, bfree, tn, w, key, val, false, int64_t{0}, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsCmdPutTtl>(&xar_m)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto ttl_ms = xar_v->ttl_ms;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (!(al_is_str(key) && al_is_str(val))) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (ttl_ms <= int64_t{0}) {
      return str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
    } else {
      const auto nms = al_if((now_ns > int64_t{0}), [&]() { return now_ms; }, [&]() { return al_fx_div(al_sys_time_ns(), int64_t{1000000}); });
      const std::vector<int64_t> w1 = wh::wheel_advance(w, nms); // !unique
      const auto wcur = wh::wheel_cur(w1);
      const auto eff_ms = al_if((nms < wcur), [&]() { return wcur; }, [&]() { return nms; });
      return str_ttl_put(
        meta,
        slab,
        bigs,
        bfree,
        tn,
        w1,
        key,
        val,
        true,
        ets_calc_exp(eff_ms, ttl_ms),
        from,
        ref_2
      );
    }
  }
  if (const auto* xar_v = std::get_if<EtsCmdGet>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyVal{ref_2, core::strt_get(meta, slab, bigs, key, str_hash(meta, key))}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdHas>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyBool{ref_2, al_truthy(core::strt_has(meta, slab, key, str_hash(meta, key)))}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdDel>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else {
      return str_ttl_del(meta, slab, bigs, bfree, tn, w, key, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsCmdUpdateCounter>(&xar_m)) {
    const auto key = xar_v->key;
    const auto delta = xar_v->delta;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else {
      return str_ttl_counter(meta, slab, bigs, bfree, tn, w, key, delta, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsCmdSize>(&xar_m)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyInt{ref_2, core::strt_size(meta)}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdKeys>(&xar_m)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyKeys{ref_2, core::strt_keys(meta, slab)}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdGetMany>(&xar_m)) {
    const auto keys = xar_v->keys;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else if (!ets_valid_keys_p(keys)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      (void)(al_send(from, EtsReplyMany{ref_2, core::strt_read_many(meta, slab, bigs, keys, nullptr)}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdPutMany>(&xar_m)) {
    const auto entries = xar_v->entries;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else if (!ets_valid_entries_p(entries)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
      return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
    } else {
      return str_ttl_put_many(meta, slab, bigs, bfree, tn, w, entries, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsCmdTtl>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else if (!al_is_str(key)) {
      (void)(al_send(from, EtsReplyErr{ref_2, al_sym("badarg")}));
    } else {
      const auto nms = al_if((now_ns > int64_t{0}), [&]() { return now_ms; }, [&]() { return al_fx_div(al_sys_time_ns(), int64_t{1000000}); });
      (void)(al_send(from, EtsReplyInt{ref_2, str_ttl_of(meta, slab, tn, w, key, nms)}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsCmdExpireNow>(&xar_m)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (ets_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsReplyInt{ref_2, evicted}));
    }
    return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
  }
  return ets_shard_loop_ttl(meta, slab, bigs, bfree, tn, w);
}

/// TTL-mode string shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
// local
// effects: (!io !actors)
// !unique: meta: !i64-vec, slab: !u8-vec, bigs: (!vec str), bfree: !i32-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym ets_shard_loop_ttl(std::vector<int64_t> meta, std::vector<uint8_t> slab, std::vector<std::string> bigs, std::vector<int32_t> bfree, std::vector<int32_t> tn, std::vector<int64_t> w) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<EtsCmdStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  const auto cmd = xar_msg;
  if (wh::wheel_live(w) > int64_t{0}) {
    const auto now_ns = al_sys_time_ns();
    const auto now_ms = al_fx_div(now_ns, int64_t{1000000});
    const std::vector<int64_t> w1 = wh::wheel_advance(w, now_ms); // !unique
    if (wh::wheel_exp_cnt(w1) > int64_t{0}) {
      return str_ttl_drain(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, int64_t{0});
    } else {
      return str_ttl_dispatch(meta, slab, bigs, bfree, tn, w1, cmd, now_ns, now_ms, int64_t{0});
    }
  } else {
    return str_ttl_dispatch(
      meta,
      slab,
      bigs,
      bfree,
      tn,
      w,
      cmd,
      int64_t{0},
      int64_t{0},
      int64_t{0}
    );
  }
}

/// Spawn n string shard actors with initial capacity init-cap, capped initial slab, and HashDoS seed.
// local
// effects: (!io !actors)
// !unique: sv: (!vec (pid etsshardcmd))
[[nodiscard]] EtsTable ets_spawn_shards(int64_t n, int64_t i, int64_t init_cap, int64_t init_slab, int64_t seed, int64_t sseed, std::vector<AlPid<EtsShardCmd>> sv, std::vector<AlPid<EtsShardCmd>> acc) {
  if (i < int64_t{0}) {
    return make_etstable(acc, n, sv, seed);
  } else {
    const AlPid<EtsShardCmd> p = al_spawn([=]() -> AlVal {
      return ets_shard_loop_fast(
        core::strt_new_meta_seeded(init_cap, init_slab, sseed),
        core::strt_new_slab(init_slab),
        al_vec_make(int64_t{0}, ""),
        al_i32_vec_make(int64_t{0}, int64_t{0})
      );
    }, nullptr);
    const std::vector<AlPid<EtsShardCmd>> sv1 = al_vec_set(sv, i, p); // !unique
    return ets_spawn_shards(
      n,
      al_fx_sub(i, int64_t{1}),
      init_cap,
      init_slab,
      seed,
      sseed,
      sv1,
      al_cons(p, acc)
    );
  }
}

/// Create a new sharded string ETS table with explicit initial per-shard slot capacity (slab capped <= 4 MiB).
// effects: (!io !actors)
[[nodiscard]] EtsTable ets_new_cap(int64_t n_shards, int64_t init_shard_cap) {
  const auto n = ((n_shards < int64_t{1}) ? int64_t{1} : n_shards);
  const auto cap = core::ets_pow2_cap(init_shard_cap, int64_t{8388608});
  const auto raw_slab = al_shl(cap, int64_t{4});
  const auto init_slab = al_if((raw_slab > int64_t{4194304}), [&]() { return int64_t{4194304}; }, [&]() { return raw_slab; });
  const auto seed = ets_fresh_seed();
  const auto sseed = core::splitmix61_seeded(seed, int64_t{712545724962285505LL});
  const AlPid<EtsShardCmd> p0 = al_spawn([=]() -> AlVal {
    return ets_shard_loop_fast(
      core::strt_new_meta_seeded(cap, init_slab, sseed),
      core::strt_new_slab(init_slab),
      al_vec_make(int64_t{0}, ""),
      al_i32_vec_make(int64_t{0}, int64_t{0})
    );
  }, nullptr);
  const std::vector<AlPid<EtsShardCmd>> sv0 = al_vec_make(n, p0); // !unique
  return ets_spawn_shards(
    n,
    al_fx_sub(n, int64_t{2}),
    cap,
    init_slab,
    seed,
    sseed,
    sv0,
    std::vector<AlPid<EtsShardCmd>>{p0}
  );
}

/// Create a new sharded string ETS table with at least 1 actor shard (16 initial slots/shard).
// effects: (!io !actors)
[[nodiscard]] EtsTable ets_new(int64_t n_shards) {
  return ets_new_cap(n_shards, int64_t{16});
}

/// Route a string key to its shard actor pid in O(1) via keyed Lemire fastrange + flat vector lookup.
// local
[[nodiscard]] AlPid<EtsShardCmd> ets_shard_for(EtsTable tbl, std::string key) {
  return al_vec_ref(tbl.shard_vec, core::ets_shard_idx_str_seeded(key, tbl.n_shards, tbl.seed));
}

/// Clamp one liveness-probe receive slice against remaining deadline ms.
// local
[[nodiscard]] int64_t ets_slice_ms(int64_t rem, int64_t slice) {
  if (rem <= int64_t{0}) {
    return int64_t{0};
  } else if (rem < slice) {
    return rem;
  } else {
    return slice;
  }
}

/// Await EtsReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] bool ets_await_ok(AlPid<EtsShardCmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return false;
    } else {
      const auto rem = ets_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return false;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return ets_await_ok(sh, ref, dl, ns, ets_slice_ms(rem, ns));
      } else {
        return ets_await_ok(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return true;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_ok(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    return false;
  }
}

/// Await EtsReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<std::string> ets_await_val(AlPid<EtsShardCmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return std::nullopt;
    } else {
      const auto rem = ets_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return std::nullopt;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return ets_await_val(sh, ref, dl, ns, ets_slice_ms(rem, ns));
      } else {
        return ets_await_val(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto val = xar_v->val;
      if (r2 == ref) {
        return val;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_val(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    return std::nullopt;
  }
}

/// Await EtsReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] bool ets_await_bool(AlPid<EtsShardCmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return false;
    } else {
      const auto rem = ets_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return false;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return ets_await_bool(sh, ref, dl, ns, ets_slice_ms(rem, ns));
      } else {
        return ets_await_bool(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto flag = xar_v->flag;
      if (r2 == ref) {
        return al_truthy(flag);
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return ets_await_bool(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    return false;
  }
}

/// Await EtsReplyInt (or EtsReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_await_int(AlPid<EtsShardCmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return std::nullopt;
    } else {
      const auto rem = ets_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return std::nullopt;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return ets_await_int(sh, ref, dl, ns, ets_slice_ms(rem, ns));
      } else {
        return ets_await_int(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto num = xar_v->num;
      if (r2 == ref) {
        return num;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return ets_await_int(sh, ref, dl, slice, ets_slice_ms(ets_batch_wait(dl), slice));
      }
    }
    return std::nullopt;
  }
}

/// Insert or update a persistent string key-value pair (cancels any prior TTL); returns nil on dead/badarg.
// effects: (!io !actors)
[[nodiscard]] bool ets_put(EtsTable tbl, std::string key, std::string val) {
  if (!(al_is_str(key) && al_is_str(val))) {
    return false;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return false;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdPut{key, val, me, ref_2, dl}));
      return ets_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Insert or update a string key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// effects: (!io !actors)
[[nodiscard]] bool ets_put_ttl(EtsTable tbl, std::string key, std::string val, int64_t ttl_ms) {
  if (!(al_is_str(key) && al_is_str(val))) {
    return false;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return false;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdPutTtl{key, val, ttl_ms, me, ref_2, dl}));
      return ets_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Retrieve the value for key, or nil if absent, expired, malformed, or dead shard (zero-copy for >=1 KiB).
// effects: (!io !actors)
[[nodiscard]] std::optional<std::string> ets_get(EtsTable tbl, std::string key) {
  if (!al_is_str(key)) {
    return std::nullopt;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return std::nullopt;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdGet{key, me, ref_2, dl}));
      return ets_await_val(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Check whether a live string key exists in the table.
// effects: (!io !actors)
[[nodiscard]] bool ets_has(EtsTable tbl, std::string key) {
  if (!al_is_str(key)) {
    return false;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return false;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdHas{key, me, ref_2, dl}));
      return ets_await_bool(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Delete a string key from the table via backward-shift deletion.
// effects: (!io !actors)
[[nodiscard]] bool ets_del(EtsTable tbl, std::string key) {
  if (!al_is_str(key)) {
    return false;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return false;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdDel{key, me, ref_2, dl}));
      return ets_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Query remaining TTL in ms for a string key (>0 expiring, -1 persistent, -2 absent/dead/badarg).
// effects: (!io !actors)
[[nodiscard]] int64_t ets_ttl(EtsTable tbl, std::string key) {
  if (!al_is_str(key)) {
    return int64_t{-2};
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return int64_t{-2};
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      [[maybe_unused]] const auto _s = al_send(sh, EtsCmdTtl{key, me, ref_2, dl});
      const auto res = ets_await_int(sh, ref_2, dl, int64_t{25}, int64_t{25});
      if (al_is_null(res)) {
        return int64_t{-2};
      } else {
        return (*res);
      }
    }
  }
}

/// Atomically add delta to a decimal counter key, returning nil on invalid input, overflow or timeout.
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_update_counter(EtsTable tbl, std::string key, int64_t delta) {
  if (!al_is_str(key)) {
    return std::nullopt;
  } else {
    const auto sh = ets_shard_for(tbl, key);
    if (!_x_acr_rt_pid_alive(sh)) {
      return std::nullopt;
    } else {
      const AlPid<EtsShardReply> me = al_self();
      const auto ref_2 = ets_fresh_ref();
      const auto dl = ets_deadline();
      (void)(al_send(sh, EtsCmdUpdateCounter{key, delta, me, ref_2, dl}));
      return ets_await_int(sh, ref_2, dl, int64_t{25}, int64_t{25});
    }
  }
}

/// Group validated read keys into a flat affine vector of per-shard lists using the table's HashDoS seed.
// local
// !unique: groups: (!vec (list str))
[[nodiscard]] std::vector<std::vector<std::string>> ets_group_keys(std::vector<std::string> keys, int64_t n, int64_t seed, std::vector<std::vector<std::string>> groups) {
  if (al_list_empty(keys)) {
    return groups;
  } else {
    const auto key = al_head(keys);
    const auto idx = core::ets_shard_idx_str_seeded(key, n, seed);
    const auto cur = al_vec_ref(groups, idx);
    return ets_group_keys(al_tail(keys), n, seed, al_vec_set(groups, idx, al_cons(key, cur)));
  }
}

/// Group validated write entries into a flat affine vector of per-shard reversed lists.
// local
// !unique: groups: (!vec (list (pair str str)))
[[nodiscard]] std::vector<std::vector<std::pair<std::string, std::string>>> ets_group_entries(std::vector<std::pair<std::string, std::string>> entries, int64_t n, int64_t seed, std::vector<std::vector<std::pair<std::string, std::string>>> groups) {
  if (al_list_empty(entries)) {
    return groups;
  } else {
    const auto entry = al_head(entries);
    const auto idx = core::ets_shard_idx_str_seeded(al_head(entry), n, seed);
    const auto cur = al_vec_ref(groups, idx);
    return ets_group_entries(
      al_tail(entries),
      n,
      seed,
      al_vec_set(groups, idx, al_cons(entry, cur))
    );
  }
}

/// Send one read batch per occupied shard; returns sent count or -1 if any target shard is dead.
// local
// effects: !actors
[[nodiscard]] int64_t ets_send_reads(std::vector<AlPid<EtsShardCmd>> svec, std::vector<std::vector<std::string>> groups, int64_t i, int64_t n, AlPid<EtsShardReply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (i >= n) {
    return sent;
  } else {
    const auto ks = al_vec_ref(groups, i);
    if (al_is_null(ks)) {
      return ets_send_reads(svec, groups, al_fx_add(i, int64_t{1}), n, me, ref, dl, sent);
    } else {
      const auto sh = al_vec_ref(svec, i);
      if (!_x_acr_rt_pid_alive(sh)) {
        return int64_t{-1};
      } else {
        (void)(al_send(sh, EtsCmdGetMany{ks, me, ref, dl}));
        return ets_send_reads(
          svec,
          groups,
          al_fx_add(i, int64_t{1}),
          n,
          me,
          ref,
          dl,
          al_fx_add(sent, int64_t{1})
        );
      }
    }
  }
}

/// Send one ordered write batch per occupied shard; returns sent count or -1 if any target shard is dead.
// local
// effects: !actors
[[nodiscard]] int64_t ets_send_writes(std::vector<AlPid<EtsShardCmd>> svec, std::vector<std::vector<std::pair<std::string, std::string>>> groups, int64_t i, int64_t n, AlPid<EtsShardReply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (i >= n) {
    return sent;
  } else {
    const auto es = al_vec_ref(groups, i);
    if (al_is_null(es)) {
      return ets_send_writes(svec, groups, al_fx_add(i, int64_t{1}), n, me, ref, dl, sent);
    } else {
      const auto sh = al_vec_ref(svec, i);
      if (!_x_acr_rt_pid_alive(sh)) {
        return int64_t{-1};
      } else {
        (void)(al_send(sh, EtsCmdPutMany{al_reverse(es), me, ref, dl}));
        return ets_send_writes(
          svec,
          groups,
          al_fx_add(i, int64_t{1}),
          n,
          me,
          ref,
          dl,
          al_fx_add(sent, int64_t{1})
        );
      }
    }
  }
}

/// Merge (key . val) pairs into an affine !map in place via FBIP.
// local
// !unique: acc: (!map str str), -> (!map str str)
[[nodiscard]] std::unordered_map<std::string, std::string> ets_merge_pairs(std::unordered_map<std::string, std::string> acc, std::vector<std::pair<std::string, std::string>> entries) {
  if (al_list_empty(entries)) {
    return acc;
  } else {
    const auto e = al_head(entries);
    return ets_merge_pairs(al_put(acc, al_head(e), al_tail(e)), al_tail(entries));
  }
}

/// Await n EtsReplyMany batch responses, discarding stale EtsReply* messages inline.
// local
// effects: (!io !actors)
// !unique: acc: (!map str str)
[[nodiscard]] std::optional<std::unordered_map<std::string, std::string>> ets_await_reads(int64_t n, int64_t ref, int64_t dl, std::unordered_map<std::string, std::string> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto xar_msg = al_recv_timeout(ets_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        const auto entries = xar_v->entries;
        if (r2 == ref) {
          return ets_await_reads(al_fx_sub(n, int64_t{1}), ref, dl, ets_merge_pairs(acc, entries));
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return ets_await_reads(n, ref, dl, acc);
        }
      }
      return std::nullopt;
    }
  }
}

/// Await n EtsReplyOk batch acknowledgements, discarding stale EtsReply* messages inline.
// local
// effects: (!io !actors)
[[nodiscard]] bool ets_await_writes(int64_t n, int64_t ref, int64_t dl) {
  if (n <= int64_t{0}) {
    return true;
  } else {
    const auto xar_msg = al_recv_timeout(ets_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return ets_await_writes(al_fx_sub(n, int64_t{1}), ref, dl);
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return ets_await_writes(n, ref, dl);
        }
      }
      return false;
    }
  }
}

/// Read one snapshot per occupied shard in parallel, omitting missing keys; nil on malformed/dead/timeout.
// effects: (!io !actors)
[[nodiscard]] std::optional<std::unordered_map<std::string, std::string>> ets_get_many(EtsTable tbl, std::vector<std::string> keys) {
  if (al_list_empty(keys)) {
    return AlMap{};
  } else if (!ets_valid_keys_p(keys)) {
    return std::nullopt;
  } else {
    const auto n = tbl.n_shards;
    const auto svec = tbl.shard_vec;
    const AlPid<EtsShardReply> me = al_self();
    const auto ref_2 = ets_fresh_ref();
    const auto dl = ets_deadline();
    if (n == int64_t{1}) {
      const auto sh = al_at_c<0>(svec);
      if (!_x_acr_rt_pid_alive(sh)) {
        return std::nullopt;
      } else {
        (void)(al_send(sh, EtsCmdGetMany{keys, me, ref_2, dl}));
        return ets_await_reads(int64_t{1}, ref_2, dl, {});
      }
    } else {
      const auto groups = ets_group_keys(keys, n, tbl.seed, al_vec_make(n, nullptr));
      const auto sent = ets_send_reads(svec, groups, int64_t{0}, n, me, ref_2, dl, int64_t{0});
      if (sent < int64_t{0}) {
        return std::nullopt;
      } else {
        return ets_await_reads(sent, ref_2, dl, {});
      }
    }
  }
}

/// Write independently across shards in parallel; last duplicate wins. Failure may leave partial writes.
// effects: (!io !actors)
[[nodiscard]] bool ets_put_many(EtsTable tbl, std::vector<std::pair<std::string, std::string>> entries) {
  if (al_list_empty(entries)) {
    return true;
  } else if (!ets_valid_entries_p(entries)) {
    return false;
  } else {
    const auto n = tbl.n_shards;
    const auto svec = tbl.shard_vec;
    const AlPid<EtsShardReply> me = al_self();
    const auto ref_2 = ets_fresh_ref();
    const auto dl = ets_deadline();
    if (n == int64_t{1}) {
      const auto sh = al_at_c<0>(svec);
      if (!_x_acr_rt_pid_alive(sh)) {
        return false;
      } else {
        (void)(al_send(sh, EtsCmdPutMany{entries, me, ref_2, dl}));
        return ets_await_writes(int64_t{1}, ref_2, dl);
      }
    } else {
      const auto groups = ets_group_entries(entries, n, tbl.seed, al_vec_make(n, nullptr));
      const auto sent = ets_send_writes(svec, groups, int64_t{0}, n, me, ref_2, dl, int64_t{0});
      if (sent < int64_t{0}) {
        return false;
      } else {
        return ets_await_writes(sent, ref_2, dl);
      }
    }
  }
}

/// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live string shards in parallel.
// local
// effects: !actors
[[nodiscard]] int64_t ets_fanout_int(std::vector<AlPid<EtsShardCmd>> svec, int64_t i, int64_t n, int64_t kind, AlPid<EtsShardReply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (i >= n) {
    return sent;
  } else {
    const auto sh = al_vec_ref(svec, i);
    if (!_x_acr_rt_pid_alive(sh)) {
      return ets_fanout_int(svec, al_fx_add(i, int64_t{1}), n, kind, me, ref, dl, sent);
    } else {
      (void)(al_send(sh, al_if((kind == int64_t{0}), [&]() { return EtsCmdSize{me, ref, dl}; }, [&]() { return EtsCmdExpireNow{me, ref, dl}; })));
      return ets_fanout_int(
        svec,
        al_fx_add(i, int64_t{1}),
        n,
        kind,
        me,
        ref,
        dl,
        al_fx_add(sent, int64_t{1})
      );
    }
  }
}

/// Collect and sum n EtsReplyInt responses, discarding stale EtsReply* messages inline.
// local
// effects: (!io !actors)
[[nodiscard]] int64_t ets_await_sum(int64_t n, int64_t ref, int64_t dl, int64_t acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto xar_msg = al_recv_timeout(ets_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return acc;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        const auto val = xar_v->num;
        if (r2 == ref) {
          return ets_await_sum(al_fx_sub(n, int64_t{1}), ref, dl, al_fx_add(acc, val));
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_sum(n, ref, dl, acc);
        }
      }
      return {};
    }
  }
}

/// Return the total number of live entries across all string shards via 1-RTT parallel fan-out.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_size(EtsTable tbl) {
  const AlPid<EtsShardReply> me = al_self();
  const auto ref_2 = ets_fresh_ref();
  const auto dl = ets_deadline();
  const auto sent = ets_fanout_int(
    tbl.shard_vec,
    int64_t{0},
    tbl.n_shards,
    int64_t{0},
    me,
    ref_2,
    dl,
    int64_t{0}
  );
  if (sent <= int64_t{0}) {
    return int64_t{0};
  } else {
    return ets_await_sum(sent, ref_2, dl, int64_t{0});
  }
}

/// Advance every live string shard's timing wheel to now and return total expired entries evicted.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_expire_now(EtsTable tbl) {
  const AlPid<EtsShardReply> me = al_self();
  const auto ref_2 = ets_fresh_ref();
  const auto dl = ets_deadline();
  const auto sent = ets_fanout_int(
    tbl.shard_vec,
    int64_t{0},
    tbl.n_shards,
    int64_t{1},
    me,
    ref_2,
    dl,
    int64_t{0}
  );
  if (sent <= int64_t{0}) {
    return int64_t{0};
  } else {
    return ets_await_sum(sent, ref_2, dl, int64_t{0});
  }
}

/// Fan out EtsCmdKeys across all live string shards in parallel.
// local
// effects: !actors
[[nodiscard]] int64_t ets_fanout_keys(std::vector<AlPid<EtsShardCmd>> svec, int64_t i, int64_t n, AlPid<EtsShardReply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (i >= n) {
    return sent;
  } else {
    const auto sh = al_vec_ref(svec, i);
    if (!_x_acr_rt_pid_alive(sh)) {
      return ets_fanout_keys(svec, al_fx_add(i, int64_t{1}), n, me, ref, dl, sent);
    } else {
      (void)(al_send(sh, EtsCmdKeys{me, ref, dl}));
      return ets_fanout_keys(
        svec,
        al_fx_add(i, int64_t{1}),
        n,
        me,
        ref,
        dl,
        al_fx_add(sent, int64_t{1})
      );
    }
  }
}

/// Prepend every element of ks onto acc in O(len ks) without intermediate list copies.
// local
[[nodiscard]] std::vector<std::string> ets_prepend_keys(std::vector<std::string> ks, std::vector<std::string> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return ets_prepend_keys(al_tail(ks), al_cons(al_head(ks), acc));
  }
}

/// Collect n EtsReplyKeys responses in parallel, discarding stale EtsReply* messages inline.
// local
// effects: (!io !actors)
[[nodiscard]] std::vector<std::string> ets_await_keys(int64_t n, int64_t ref, int64_t dl, std::vector<std::string> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto xar_msg = al_recv_timeout(ets_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return acc;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsReplyKeys>(xar_m)) {
        const auto r2 = xar_v->ref;
        const auto ks = xar_v->ks;
        if (r2 == ref) {
          return ets_await_keys(al_fx_sub(n, int64_t{1}), ref, dl, ets_prepend_keys(ks, acc));
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return ets_await_keys(n, ref, dl, acc);
        }
      }
      return {};
    }
  }
}

/// Collect all live string keys across all shards via 1-RTT parallel fan-out.
// effects: (!io !actors)
[[nodiscard]] std::vector<std::string> ets_keys(EtsTable tbl) {
  const AlPid<EtsShardReply> me = al_self();
  const auto ref_2 = ets_fresh_ref();
  const auto dl = ets_deadline();
  const auto sent = ets_fanout_keys(tbl.shard_vec, int64_t{0}, tbl.n_shards, me, ref_2, dl, int64_t{0});
  if (sent <= int64_t{0}) {
    return {};
  } else {
    return ets_await_keys(sent, ref_2, dl, {});
  }
}

/// Send stop signal to each string shard actor.
// local
// effects: !actors
[[nodiscard]] bool ets_stop_vec(std::vector<AlPid<EtsShardCmd>> svec, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    (void)(al_send(al_vec_ref(svec, i), EtsCmdStop{}));
    return ets_stop_vec(svec, al_fx_add(i, int64_t{1}), n);
  }
}

/// Delete the entire string ETS table by stopping every shard actor asynchronously.
// effects: !actors
[[nodiscard]] bool ets_delete_table(EtsTable tbl) {
  return ets_stop_vec(tbl.shard_vec, int64_t{0}, tbl.n_shards);
}

/// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
// effects: (!io !actors)
[[nodiscard]] EtsI64Table ets_i64_new_cap(int64_t n_shards, int64_t init_shard_cap) {
  return i64m::ets_i64_new_cap(n_shards, init_shard_cap);
}

/// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
// effects: (!io !actors)
[[nodiscard]] EtsI64Table ets_i64_new(int64_t n_shards) {
  return i64m::ets_i64_new(n_shards);
}

/// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put(EtsI64Table tbl, int64_t key, int64_t val) {
  return al_truthy(i64m::ets_i64_put(tbl, key, val));
}

/// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put_ttl(EtsI64Table tbl, int64_t key, int64_t val, int64_t ttl_ms) {
  return al_truthy(i64m::ets_i64_put_ttl(tbl, key, val, ttl_ms));
}

/// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_i64_get(EtsI64Table tbl, int64_t key) {
  return i64m::ets_i64_get(tbl, key);
}

/// Check whether a live i64 key exists in the packed table.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_has(EtsI64Table tbl, int64_t key) {
  return al_truthy(i64m::ets_i64_has(tbl, key));
}

/// Delete an i64 key via backward-shift deletion with hysteresis auto-shrink.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_del(EtsI64Table tbl, int64_t key) {
  return al_truthy(i64m::ets_i64_del(tbl, key));
}

/// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_ttl(EtsI64Table tbl, int64_t key) {
  return i64m::ets_i64_ttl(tbl, key);
}

/// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_i64_incr(EtsI64Table tbl, int64_t key, int64_t delta) {
  return i64m::ets_i64_incr(tbl, key, delta);
}

/// Write packed i64-vec (keys, vals) across shards in parallel via O(N) chunked scatter.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put_many(EtsI64Table tbl, std::vector<int64_t> keys, std::vector<int64_t> vals) {
  return al_truthy(i64m::ets_i64_put_many(tbl, keys, vals));
}

/// Read packed i64-vec keys across shards in parallel via O(N) chunked scatter.
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, std::vector<int64_t>>> ets_i64_get_many(EtsI64Table tbl, std::vector<int64_t> keys) {
  return i64m::ets_i64_get_many(tbl, keys);
}

/// Return the total number of live entries across all packed i64 shards via 1-RTT fan-out.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_size(EtsI64Table tbl) {
  return i64m::ets_i64_size(tbl);
}

/// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_expire_now(EtsI64Table tbl) {
  return i64m::ets_i64_expire_now(tbl);
}

/// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
// effects: !actors
[[nodiscard]] bool ets_i64_delete_table(EtsI64Table tbl) {
  return al_truthy(i64m::ets_i64_delete_table(tbl));
}

/// Self-check: stale EtsReply* / EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
// effects: (!io !actors)
[[nodiscard]] bool ets_self_check_stale() {
  const AlPid<EtsShardReply> me_s = al_self();
  const AlPid<AlSym> me_t = al_self();
  const auto st = ets_new(int64_t{2});
  (void)(ets_put(st, "k", "real"));
  (void)(al_send(me_t, al_sym("keep-str")));
  (void)(al_send(me_s, EtsReplyVal{int64_t{1}, "stale-1"}));
  (void)(al_send(me_s, EtsReplyOk{int64_t{2}}));
  const auto g1 = al_equal(ets_get(st, "k"), "real");
  const auto kept = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{500}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_eq(xar_m, al_sym("keep-str"))) {
        return true;
      }
      return nullptr;
    }
  }();
  (void)(ets_delete_table(st));
  return (al_truthy(g1) && al_truthy(kept) && al_truthy(i64m::i64_self_check_stale()));
}

}  // namespace acr_ets

