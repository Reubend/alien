// [Alien pure view (cpp) | 65 fns, 3 structs | 47 effectful]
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
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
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
template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {
  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range("Index out of bounds");
  return std::vector<E>(v.begin() + lo, v.begin() + hi);
}

namespace acr_ets_i64 {

// export: etsi64table, etsi64cmd, etsi64reply, ets-i64-new, ets-i64-new-cap, ets-i64-put, ets-i64-put-ttl, ets-i64-get, ets-i64-has, ets-i64-del, ets-i64-ttl, ets-i64-incr, ets-i64-put-many, ets-i64-get-many, ets-i64-size, ets-i64-expire-now, ets-i64-delete-table, i64-self-check-stale

// namespace ref = acr_ref  (import acr_ref)
// namespace core = acr_ets_core  (import acr_ets_core)
// namespace wh = acr_ets_wheel  (import acr_ets_wheel)

/// Reply messages sent from a packed i64 ETS shard actor back to the calling actor.
struct EtsI64ReplyOk {
  int64_t ref;
};

struct EtsI64ReplyVal {
  int64_t ref;
  std::optional<int64_t> val;
};

struct EtsI64ReplyBool {
  int64_t ref;
  bool flag;
};

struct EtsI64ReplyInt {
  int64_t ref;
  int64_t num;
};

struct EtsI64ReplyMany {
  int64_t ref;
  std::vector<int64_t> ks;
  std::vector<int64_t> vs;
};

struct EtsI64ReplyErr {
  int64_t ref;
  AlSym reason;
};

using EtsI64Reply = std::variant<EtsI64ReplyOk, EtsI64ReplyVal, EtsI64ReplyBool, EtsI64ReplyInt, EtsI64ReplyMany, EtsI64ReplyErr>;

/// Command messages accepted by each packed i64 ETS shard actor.
struct EtsI64CmdPut {
  int64_t key;
  int64_t val;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdPutTtl {
  int64_t key;
  int64_t val;
  int64_t ttl_ms;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdGet {
  int64_t key;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdHas {
  int64_t key;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdDel {
  int64_t key;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdTtl {
  int64_t key;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdIncr {
  int64_t key;
  int64_t delta;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdSize {
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdExpireNow {
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdPutMany {
  std::vector<int64_t> ks;
  std::vector<int64_t> vs;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdGetMany {
  std::vector<int64_t> ks;
  AlPid<EtsI64Reply> reply_to;
  int64_t ref;
  int64_t deadline;
};

struct EtsI64CmdStop {};

using EtsI64Cmd = std::variant<EtsI64CmdPut, EtsI64CmdPutTtl, EtsI64CmdGet, EtsI64CmdHas, EtsI64CmdDel, EtsI64CmdTtl, EtsI64CmdIncr, EtsI64CmdSize, EtsI64CmdExpireNow, EtsI64CmdPutMany, EtsI64CmdGetMany, EtsI64CmdStop>;

/// Sharded packed i64->i64 ETS table handle with O(1) flat shard vector and per-table HashDoS seed.
struct EtsI64Table {
  std::vector<AlPid<EtsI64Cmd>> shards;
  int64_t n_shards;
  int64_t seed;
};

[[nodiscard]] inline EtsI64Table make_etsi64table(std::vector<AlPid<EtsI64Cmd>> shards, int64_t n_shards, int64_t seed) {
  return EtsI64Table{std::move(shards), std::move(n_shards), std::move(seed)};
}

struct EtsI64Table;
[[nodiscard]] AlSym i64_shard_loop_fast(std::vector<int64_t> tab);
[[nodiscard]] AlSym i64_ttl_put(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t key, int64_t val, bool with_ttl, int64_t exp_ms, AlPid<EtsI64Reply> from, int64_t ref);
[[nodiscard]] AlSym i64_ttl_dispatch(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, EtsI64Cmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted);
[[nodiscard]] AlSym i64_shard_loop_ttl(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w);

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
[[nodiscard]] int64_t i64_fresh_ref() {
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
[[nodiscard]] std::unordered_map<int64_t, int64_t> i64_seed_map(int64_t i, std::unordered_map<int64_t, int64_t> m) {
  if (i >= int64_t{32}) {
    return m;
  } else {
    return i64_seed_map(al_fx_add(i, int64_t{1}), al_put(m, i, i));
  }
}

/// Derive an unpredictable non-zero 60-bit per-table HashDoS seed using only !io !actors.
// local
// effects: (!io !actors)
[[nodiscard]] int64_t i64_fresh_seed() {
  const auto perm = al_map_fold([=](int64_t acc, int64_t k, [[maybe_unused]] int64_t _v) -> int64_t {
    return (al_fx_add(al_fx_mul(acc, int64_t{1105712113983612345LL}), al_fx_add(k, int64_t{31})) & int64_t{1152921504606846975LL});
  }, int64_t{17}, i64_seed_map(int64_t{0}, {}));
  const auto d = al_sha256(al_cat(al_bytes_u64(perm), al_bytes_u64(al_sys_time_ns()), al_bytes_u64(i64_fresh_ref())));
  const auto s = ((bytes_u56_at(d, int64_t{0}) | al_shl((al_at_c<7>(d) & int64_t{15}), int64_t{56})) & int64_t{1152921504606846975LL});
  if (s == int64_t{0}) {
    return int64_t{712545724962285505LL};
  } else {
    return s;
  }
}

/// Milliseconds a request may wait in a shard queue before it is dropped unapplied.
// local
[[nodiscard]] int64_t i64_timeout_ms() {
  return int64_t{10000};
}

/// Absolute deadline for a new request in nanoseconds.
// local
// effects: !io
[[nodiscard]] int64_t i64_deadline() {
  return al_fx_add(al_sys_time_ns(), al_fx_mul(i64_timeout_ms(), int64_t{1000000}));
}

/// Caller wait: request deadline plus a 2 s grace period for replies sent just before expiry.
// local
[[nodiscard]] int64_t i64_wait_ms() {
  return al_fx_add(i64_timeout_ms(), int64_t{2000});
}

/// Remaining wait in milliseconds against deadline plus the 2 s reply grace period.
// local
// effects: !io
[[nodiscard]] int64_t i64_batch_wait(int64_t deadline) {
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
[[nodiscard]] bool i64_expired_p(int64_t deadline) {
  return ((deadline > int64_t{0}) && (al_sys_time_ns() > deadline));
}

/// Check request deadline reusing cached now-ns (> 0) when already fetched for TTL advancement.
// local
// effects: !io
[[nodiscard]] bool i64_expired_with_p(int64_t deadline, int64_t now_ns) {
  if (deadline <= int64_t{0}) {
    return false;
  } else {
    const auto t_ns = al_if((now_ns > int64_t{0}), [&]() { return now_ns; }, [&]() { return al_sys_time_ns(); });
    return (t_ns > deadline);
  }
}

/// Overflow-safe absolute expiration tick (now-ms + ttl-ms, clamped to ets-fx-max).
// local
[[nodiscard]] int64_t i64_calc_exp(int64_t now_ms, int64_t ttl_ms) {
  const auto mx = core::ets_fx_max();
  if (ttl_ms > al_fx_sub(mx, now_ms)) {
    return mx;
  } else {
    return al_fx_add(now_ms, ttl_ms);
  }
}

/// Count how many keys in ks are currently present in tab.
// local
[[nodiscard]] int64_t i64_count_hits(const std::vector<int64_t>& tab, std::vector<int64_t> ks, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else {
    return i64_count_hits(
      tab,
      ks,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(core::i64t_has(tab, al_vec_ref(ks, i))), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Fill found-keys vector from present keys in ks.
// local
// !unique: dst: !i64-vec
[[nodiscard]] std::vector<int64_t> i64_fill_fkeys(const std::vector<int64_t>& tab, std::vector<int64_t> ks, int64_t i, int64_t n, std::vector<int64_t> dst, int64_t j) {
  if (i >= n) {
    return dst;
  } else {
    const auto k = al_vec_ref(ks, i);
    if (al_truthy(core::i64t_has(tab, k))) {
      return i64_fill_fkeys(
        tab,
        ks,
        al_fx_add(i, int64_t{1}),
        n,
        al_vec_set(dst, j, k),
        al_fx_add(j, int64_t{1})
      );
    } else {
      return i64_fill_fkeys(tab, ks, al_fx_add(i, int64_t{1}), n, dst, j);
    }
  }
}

/// Fill found-vals vector matching found-keys.
// local
// !unique: dst: !i64-vec
[[nodiscard]] std::vector<int64_t> i64_fill_fvals(const std::vector<int64_t>& tab, std::vector<int64_t> fks, int64_t i, int64_t n, std::vector<int64_t> dst) {
  if (i >= n) {
    return dst;
  } else {
    const auto v = core::i64t_get(tab, al_vec_ref(fks, i));
    return i64_fill_fvals(
      tab,
      fks,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, i, al_if(al_is_null(v), [&]() { return int64_t{0}; }, [&]() { return v; }))
    );
  }
}

/// True iff inserting key into tab can succeed without exceeding the 8,388,608-slot shard cap.
// local
[[nodiscard]] bool i64_can_insert_p(const std::vector<int64_t>& tab, int64_t key) {
  return ((key == int64_t{0}) ||
    (!al_truthy(core::i64t_needs_grow_p(tab))) ||
    (core::i64t_find_slot(tab, key) >= int64_t{0}) ||
    al_truthy(core::i64t_can_grow_p(tab)));
}

/// Apply packed i64-vec batch in fast non-TTL mode with capacity check per entry.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec
[[nodiscard]] AlSym i64_fast_put_many(std::vector<int64_t> tab, std::vector<int64_t> ks, std::vector<int64_t> vs, int64_t i, int64_t n, AlPid<EtsI64Reply> from, int64_t ref) {
  if (i >= n) {
    (void)(al_send(from, EtsI64ReplyOk{ref}));
    return i64_shard_loop_fast(tab);
  } else {
    const auto k = al_vec_ref(ks, i);
    if (!(i64_can_insert_p(tab, k))) {
      (void)(al_send(from, EtsI64ReplyErr{ref, al_sym("capacity")}));
      return i64_shard_loop_fast(tab);
    } else {
      return i64_fast_put_many(
        core::i64t_put(tab, k, al_vec_ref(vs, i)),
        ks,
        vs,
        al_fx_add(i, int64_t{1}),
        n,
        from,
        ref
      );
    }
  }
}

/// Zero-TTL-overhead packed i64 shard TCO loop (1 register); promotes on first EtsI64CmdPutTtl.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec
[[nodiscard]] AlSym i64_shard_loop_fast(std::vector<int64_t> tab) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<EtsI64CmdGet>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyVal{ref_2, core::i64t_get(tab, key)}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdPut>(xar_msg)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      return i64_shard_loop_fast(tab);
    } else if (!(i64_can_insert_p(tab, key))) {
      (void)(al_send(from, EtsI64ReplyErr{ref_2, al_sym("capacity")}));
      return i64_shard_loop_fast(tab);
    } else {
      (void)(al_send(from, EtsI64ReplyOk{ref_2}));
      return i64_shard_loop_fast(core::i64t_put(tab, key, val));
    }
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdHas>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyBool{ref_2, al_truthy(core::i64t_has(tab, key))}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdDel>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      return i64_shard_loop_fast(tab);
    } else {
      (void)(al_send(from, EtsI64ReplyOk{ref_2}));
      return i64_shard_loop_fast(core::i64t_del(tab, key));
    }
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdIncr>(xar_msg)) {
    const auto key = xar_v->key;
    const auto delta = xar_v->delta;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      return i64_shard_loop_fast(tab);
    } else {
      const auto cur_opt = core::i64t_get(tab, key);
      const auto nxt = core::ets_i64_checked_add(
        al_if(al_is_null(cur_opt), [&]() { return int64_t{0}; }, [&]() { return cur_opt; }),
        delta
      );
      if (al_is_null(nxt)) {
        (void)(al_send(from, EtsI64ReplyErr{ref_2, al_sym("overflow")}));
        return i64_shard_loop_fast(tab);
      } else if (al_is_null(cur_opt) && (!(i64_can_insert_p(tab, key)))) {
        (void)(al_send(from, EtsI64ReplyErr{ref_2, al_sym("capacity")}));
        return i64_shard_loop_fast(tab);
      } else {
        (void)(al_send(from, EtsI64ReplyInt{ref_2, nxt}));
        return i64_shard_loop_fast(core::i64t_put(tab, key, nxt));
      }
    }
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdPutMany>(xar_msg)) {
    const auto ks = xar_v->ks;
    const auto vs = xar_v->vs;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      return i64_shard_loop_fast(tab);
    } else {
      return i64_fast_put_many(tab, ks, vs, int64_t{0}, al_len(ks), from, ref_2);
    }
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdGetMany>(xar_msg)) {
    const auto ks = xar_v->ks;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      const auto kn = al_len(ks);
      const auto hits = i64_count_hits(tab, ks, int64_t{0}, kn, int64_t{0});
      const auto fks = i64_fill_fkeys(tab, ks, int64_t{0}, kn, al_i64_vec_make(hits, int64_t{0}), int64_t{0});
      const auto fvs = i64_fill_fvals(tab, fks, int64_t{0}, hits, al_i64_vec_make(hits, int64_t{0}));
      (void)(al_send(from, EtsI64ReplyMany{ref_2, fks, fvs}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdSize>(xar_msg)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyInt{ref_2, core::i64t_size(tab)}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdTtl>(xar_msg)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyInt{ref_2, (al_truthy(core::i64t_has(tab, key)) ? int64_t{-1} : int64_t{-2})}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdExpireNow>(xar_msg)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyInt{ref_2, int64_t{0}}));
    }
    return i64_shard_loop_fast(tab);
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdPutTtl>(xar_msg)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto ttl_ms = xar_v->ttl_ms;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_p(dl)) {
      return i64_shard_loop_fast(tab);
    } else if (ttl_ms <= int64_t{0}) {
      (void)(al_send(from, EtsI64ReplyOk{ref_2}));
      return i64_shard_loop_fast(core::i64t_del(tab, key));
    } else {
      const auto nms = al_fx_div(al_sys_time_ns(), int64_t{1000000});
      const auto tcap = core::i64t_cap(tab);
      return i64_ttl_put(
        tab,
        al_i32_vec_make(tcap, int64_t{-1}),
        wh::wheel_new(nms, int64_t{16}),
        key,
        val,
        true,
        i64_calc_exp(nms, ttl_ms),
        from,
        ref_2
      );
    }
  }
  if (const auto* xar_v = al_get_if<EtsI64CmdStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  return i64_shard_loop_fast(tab);
}

/// Shrink i64 TTL-mode shard if load fell to <= 12.5%, remapping tnodes and wheel back-pointers.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_maybe_shrink(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w) {
  if (al_truthy(core::i64t_should_shrink_p(tab))) {
    const auto ocap = core::i64t_cap(tab);
    const auto ncap = core::i64t_shrink_target(tab);
    const std::vector<int64_t> ntab = core::i64t_resize_copy(tab, ncap); // !unique
    const std::vector<int32_t> ntn = core::i64t_remap_tnodes(
      tab,
      ntab,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::i64t_remap_wheel(tab, ntab, tn, w, int64_t{0}, ocap); // !unique
    return i64_shard_loop_ttl(ntab, ntn, nw);
  } else {
    return i64_shard_loop_ttl(tab, tn, w);
  }
}

/// Drain all due entries from wheel W-EXP-HEAD in an i64 TTL shard, shrink if needed, then dispatch cmd.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_drain(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, EtsI64Cmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted) {
  if (wh::wheel_exp_head(w) < int64_t{0}) {
    if (al_truthy(core::i64t_should_shrink_p(tab))) {
      const auto ocap = core::i64t_cap(tab);
      const auto ncap = core::i64t_shrink_target(tab);
      const std::vector<int64_t> ntab = core::i64t_resize_copy(tab, ncap); // !unique
      const std::vector<int32_t> ntn = core::i64t_remap_tnodes(
        tab,
        ntab,
        tn,
        al_i32_vec_make(ncap, int64_t{-1}),
        int64_t{0},
        ocap
      ); // !unique
      const std::vector<int64_t> nw = core::i64t_remap_wheel(tab, ntab, tn, w, int64_t{0}, ocap); // !unique
      return i64_ttl_dispatch(ntab, ntn, nw, cmd, now_ns, now_ms, evicted);
    } else {
      return i64_ttl_dispatch(tab, tn, w, cmd, now_ns, now_ms, evicted);
    }
  } else {
    const std::vector<int64_t> w1 = wh::wheel_pop_expired(w); // !unique
    const auto hole = wh::wheel_ret0(w1);
    if (hole == int64_t{-2}) {
      return i64_ttl_drain(
        core::i64t_del_zero(tab),
        tn,
        w1,
        cmd,
        now_ns,
        now_ms,
        al_fx_add(evicted, int64_t{1})
      );
    } else if ((hole < int64_t{0}) || (hole >= core::i64t_cap(tab))) {
      return i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, evicted);
    } else {
      const std::vector<int32_t> tn0 = al_vec_set(tn, hole, int64_t{-1}); // !unique
      const std::vector<int64_t> w2 = core::i64t_shift_wheel(tab, tn0, w1, hole); // !unique
      const std::vector<int32_t> tn1 = core::i64t_shift_tnodes(tab, tn0, hole); // !unique
      const std::vector<int64_t> tab1 = core::i64t_del_slot(tab, hole); // !unique
      return i64_ttl_drain(tab1, tn1, w2, cmd, now_ns, now_ms, al_fx_add(evicted, int64_t{1}));
    }
  }
}

/// Complete an i64 TTL-mode put after any needed growth, reply Ok, and loop.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_put_finish(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t key, int64_t val, bool with_ttl, int64_t exp_ms, AlPid<EtsI64Reply> from, int64_t ref) {
  const std::vector<int64_t> tab1 = core::i64t_put_no_grow(tab, key, val); // !unique
  const auto slot = core::i64t_ret0(tab1);
  (void)(al_send(from, EtsI64ReplyOk{ref}));
  if (slot == int64_t{-2}) {
    const auto old_nid = core::i64t_nid0(tab1);
    if (with_ttl) {
      const std::vector<int64_t> w1 = wh::wheel_schedule(w, old_nid, int64_t{-2}, exp_ms); // !unique
      const std::vector<int64_t> tab2 = core::i64t_set_nid0(tab1, wh::wheel_ret0(w1)); // !unique
      return i64_shard_loop_ttl(tab2, tn, w1);
    } else if (old_nid >= int64_t{0}) {
      const std::vector<int64_t> w1 = wh::wheel_cancel(w, old_nid); // !unique
      const std::vector<int64_t> tab2 = core::i64t_set_nid0(tab1, int64_t{-1}); // !unique
      return i64_shard_loop_ttl(tab2, tn, w1);
    } else {
      return i64_shard_loop_ttl(tab1, tn, w);
    }
  } else if (with_ttl) {
    const auto old_nid = al_vec_ref(tn, slot);
    const std::vector<int64_t> w1 = wh::wheel_schedule(w, old_nid, slot, exp_ms); // !unique
    const std::vector<int32_t> tn1 = al_vec_set(tn, slot, wh::wheel_ret0(w1)); // !unique
    return i64_shard_loop_ttl(tab1, tn1, w1);
  } else if (al_vec_ref(tn, slot) >= int64_t{0}) {
    const auto old_nid = al_vec_ref(tn, slot);
    const std::vector<int64_t> w1 = wh::wheel_cancel(w, old_nid); // !unique
    const std::vector<int32_t> tn1 = al_vec_set(tn, slot, int64_t{-1}); // !unique
    return i64_shard_loop_ttl(tab1, tn1, w1);
  } else {
    return i64_shard_loop_ttl(tab1, tn, w);
  }
}

/// Put or put-ttl in i64 TTL mode with atomic capacity pre-check, 2x growth, and wheel/tnodes remap.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_put(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t key, int64_t val, bool with_ttl, int64_t exp_ms, AlPid<EtsI64Reply> from, int64_t ref) {
  const auto hit = core::i64t_find_slot(tab, key);
  const auto has_nid = [&]() -> AlVal {
    if (hit == int64_t{-2}) {
      return (core::i64t_nid0(tab) >= int64_t{0});
    } else if (hit >= int64_t{0}) {
      return (al_vec_ref(tn, hit) >= int64_t{0});
    } else {
      return nullptr;
    }
  }();
  const auto needs_grow = al_and(
    (!(key == int64_t{0})),
    [&]() -> AlVal {
      return al_and(core::i64t_needs_grow_p(tab), [&]() -> AlVal { return (hit == int64_t{-1}); });
    }
  );
  if ((with_ttl && (!al_truthy(has_nid)) && (!al_truthy(wh::wheel_can_alloc_p(w)))) ||
    (al_truthy(needs_grow) && (!al_truthy(core::i64t_can_grow_p(tab))))) {
    (void)(al_send(from, EtsI64ReplyErr{ref, al_sym("capacity")}));
    return i64_shard_loop_ttl(tab, tn, w);
  } else if (al_truthy(needs_grow)) {
    const auto ocap = core::i64t_cap(tab);
    const std::vector<int64_t> ntab = core::i64t_grow_copy(tab); // !unique
    const auto ncap = core::i64t_cap(ntab);
    const std::vector<int32_t> ntn = core::i64t_remap_tnodes(
      tab,
      ntab,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::i64t_remap_wheel(tab, ntab, tn, w, int64_t{0}, ocap); // !unique
    return i64_ttl_put_finish(ntab, ntn, nw, key, val, with_ttl, exp_ms, from, ref);
  } else {
    return i64_ttl_put_finish(tab, tn, w, key, val, with_ttl, exp_ms, from, ref);
  }
}

/// Delete i64 key in TTL mode via backward-shift, cancelling any active TTL and shrinking if sparse.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_del(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t key, AlPid<EtsI64Reply> from, int64_t ref) {
  const auto slot = core::i64t_find_slot(tab, key);
  (void)(al_send(from, EtsI64ReplyOk{ref}));
  if (slot == int64_t{-1}) {
    return i64_shard_loop_ttl(tab, tn, w);
  } else if (slot == int64_t{-2}) {
    const auto old_nid = core::i64t_nid0(tab);
    if (old_nid >= int64_t{0}) {
      return i64_ttl_maybe_shrink(core::i64t_del_zero(tab), tn, wh::wheel_cancel(w, old_nid));
    } else {
      return i64_ttl_maybe_shrink(core::i64t_del_zero(tab), tn, w);
    }
  } else {
    const auto old_nid = al_vec_ref(tn, slot);
    const std::vector<int64_t> w1 = al_if((old_nid >= int64_t{0}), [&]() { return wh::wheel_cancel(w, old_nid); }, [&]() { return w; }); // !unique
    const std::vector<int32_t> tn0 = al_vec_set(tn, slot, int64_t{-1}); // !unique
    const std::vector<int64_t> w2 = core::i64t_shift_wheel(tab, tn0, w1, slot); // !unique
    const std::vector<int32_t> tn1 = core::i64t_shift_tnodes(tab, tn0, slot); // !unique
    const std::vector<int64_t> tab1 = core::i64t_del_slot(tab, slot); // !unique
    return i64_ttl_maybe_shrink(tab1, tn1, w2);
  }
}

/// Atomically increment i64 counter in TTL mode with capacity pre-check, preserving any existing TTL.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_incr(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, int64_t key, int64_t delta, AlPid<EtsI64Reply> from, int64_t ref) {
  const auto cur_opt = core::i64t_get(tab, key);
  const auto nxt = core::ets_i64_checked_add(
    al_if(al_is_null(cur_opt), [&]() { return int64_t{0}; }, [&]() { return cur_opt; }),
    delta
  );
  const auto needs_grow = al_and(
    al_is_null(cur_opt),
    [&]() -> AlVal {
      return al_and((!(key == int64_t{0})), [&]() -> AlVal { return core::i64t_needs_grow_p(tab); });
    }
  );
  if (al_is_null(nxt)) {
    (void)(al_send(from, EtsI64ReplyErr{ref, al_sym("overflow")}));
    return i64_shard_loop_ttl(tab, tn, w);
  } else if (al_truthy(needs_grow) && (!al_truthy(core::i64t_can_grow_p(tab)))) {
    (void)(al_send(from, EtsI64ReplyErr{ref, al_sym("capacity")}));
    return i64_shard_loop_ttl(tab, tn, w);
  } else if (al_truthy(needs_grow)) {
    (void)(al_send(from, EtsI64ReplyInt{ref, nxt}));
    const auto ocap = core::i64t_cap(tab);
    const std::vector<int64_t> ntab = core::i64t_grow_copy(tab); // !unique
    const auto ncap = core::i64t_cap(ntab);
    const std::vector<int32_t> ntn = core::i64t_remap_tnodes(
      tab,
      ntab,
      tn,
      al_i32_vec_make(ncap, int64_t{-1}),
      int64_t{0},
      ocap
    ); // !unique
    const std::vector<int64_t> nw = core::i64t_remap_wheel(tab, ntab, tn, w, int64_t{0}, ocap); // !unique
    return i64_shard_loop_ttl(core::i64t_put_no_grow(ntab, key, nxt), ntn, nw);
  } else {
    (void)(al_send(from, EtsI64ReplyInt{ref, nxt}));
    return i64_shard_loop_ttl(core::i64t_put_no_grow(tab, key, nxt), tn, w);
  }
}

/// Apply packed i64-vec batch in TTL mode (cancelling overwritten TTLs), then reply Ok.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_put_many(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, std::vector<int64_t> ks, std::vector<int64_t> vs, int64_t i, int64_t n, AlPid<EtsI64Reply> from, int64_t ref) {
  if (i >= n) {
    (void)(al_send(from, EtsI64ReplyOk{ref}));
    return i64_shard_loop_ttl(tab, tn, w);
  } else {
    const auto k = al_vec_ref(ks, i);
    const auto v = al_vec_ref(vs, i);
    if ((!(k == int64_t{0})) &&
      al_truthy(core::i64t_needs_grow_p(tab)) &&
      (core::i64t_find_slot(tab, k) < int64_t{0})) {
      if (!al_truthy(core::i64t_can_grow_p(tab))) {
        (void)(al_send(from, EtsI64ReplyErr{ref, al_sym("capacity")}));
        return i64_shard_loop_ttl(tab, tn, w);
      } else {
        const auto ocap = core::i64t_cap(tab);
        const std::vector<int64_t> ntab = core::i64t_grow_copy(tab); // !unique
        const auto ncap = core::i64t_cap(ntab);
        const std::vector<int32_t> ntn = core::i64t_remap_tnodes(
          tab,
          ntab,
          tn,
          al_i32_vec_make(ncap, int64_t{-1}),
          int64_t{0},
          ocap
        ); // !unique
        const std::vector<int64_t> nw = core::i64t_remap_wheel(tab, ntab, tn, w, int64_t{0}, ocap); // !unique
        return i64_ttl_put_many(ntab, ntn, nw, ks, vs, i, n, from, ref);
      }
    } else {
      const std::vector<int64_t> tab1 = core::i64t_put_no_grow(tab, k, v); // !unique
      const auto slot = core::i64t_ret0(tab1);
      if ((slot == int64_t{-2}) && (core::i64t_nid0(tab1) >= int64_t{0})) {
        const auto nid = core::i64t_nid0(tab1);
        const std::vector<int64_t> w1 = wh::wheel_cancel(w, nid); // !unique
        const std::vector<int64_t> tab2 = core::i64t_set_nid0(tab1, int64_t{-1}); // !unique
        return i64_ttl_put_many(tab2, tn, w1, ks, vs, al_fx_add(i, int64_t{1}), n, from, ref);
      } else if ((slot >= int64_t{0}) && (al_vec_ref(tn, slot) >= int64_t{0})) {
        const auto nid = al_vec_ref(tn, slot);
        const std::vector<int64_t> w1 = wh::wheel_cancel(w, nid); // !unique
        const std::vector<int32_t> tn1 = al_vec_set(tn, slot, int64_t{-1}); // !unique
        return i64_ttl_put_many(tab1, tn1, w1, ks, vs, al_fx_add(i, int64_t{1}), n, from, ref);
      } else {
        return i64_ttl_put_many(tab1, tn, w, ks, vs, al_fx_add(i, int64_t{1}), n, from, ref);
      }
    }
  }
}

/// Compute remaining TTL in ms for an i64 key in TTL mode (>0 expiring, -1 persistent, -2 absent).
// local
[[nodiscard]] int64_t i64_ttl_of(const std::vector<int64_t>& tab, const std::vector<int32_t>& tn, const std::vector<int64_t>& w, int64_t key, int64_t now_ms) {
  const auto slot = core::i64t_find_slot(tab, key);
  if (slot == int64_t{-1}) {
    return int64_t{-2};
  } else {
    const auto nid = al_if((slot == int64_t{-2}), [&]() { return core::i64t_nid0(tab); }, [&]() { return al_vec_ref(tn, slot); });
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

/// Dispatch one validated packed i64 shard command in TTL mode after due expirations have drained.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_ttl_dispatch(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w, EtsI64Cmd cmd, int64_t now_ns, int64_t now_ms, int64_t evicted) {
  const auto xar_m = cmd;
  if (const auto* xar_v = std::get_if<EtsI64CmdPut>(&xar_m)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      return i64_shard_loop_ttl(tab, tn, w);
    } else {
      return i64_ttl_put(tab, tn, w, key, val, false, int64_t{0}, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdPutTtl>(&xar_m)) {
    const auto key = xar_v->key;
    const auto val = xar_v->val;
    const auto ttl_ms = xar_v->ttl_ms;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      return i64_shard_loop_ttl(tab, tn, w);
    } else if (ttl_ms <= int64_t{0}) {
      return i64_ttl_del(tab, tn, w, key, from, ref_2);
    } else {
      const auto nms = al_if((now_ns > int64_t{0}), [&]() { return now_ms; }, [&]() { return al_fx_div(al_sys_time_ns(), int64_t{1000000}); });
      const std::vector<int64_t> w1 = wh::wheel_advance(w, nms); // !unique
      const auto wcur = wh::wheel_cur(w1);
      const auto eff_ms = al_if((nms < wcur), [&]() { return wcur; }, [&]() { return nms; });
      return i64_ttl_put(tab, tn, w1, key, val, true, i64_calc_exp(eff_ms, ttl_ms), from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdGet>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyVal{ref_2, core::i64t_get(tab, key)}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdHas>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyBool{ref_2, al_truthy(core::i64t_has(tab, key))}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdDel>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      return i64_shard_loop_ttl(tab, tn, w);
    } else {
      return i64_ttl_del(tab, tn, w, key, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdTtl>(&xar_m)) {
    const auto key = xar_v->key;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      const auto nms = al_if((now_ns > int64_t{0}), [&]() { return now_ms; }, [&]() { return al_fx_div(al_sys_time_ns(), int64_t{1000000}); });
      (void)(al_send(from, EtsI64ReplyInt{ref_2, i64_ttl_of(tab, tn, w, key, nms)}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdIncr>(&xar_m)) {
    const auto key = xar_v->key;
    const auto delta = xar_v->delta;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      return i64_shard_loop_ttl(tab, tn, w);
    } else {
      return i64_ttl_incr(tab, tn, w, key, delta, from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdSize>(&xar_m)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyInt{ref_2, core::i64t_size(tab)}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdExpireNow>(&xar_m)) {
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      (void)(al_send(from, EtsI64ReplyInt{ref_2, evicted}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdPutMany>(&xar_m)) {
    const auto ks = xar_v->ks;
    const auto vs = xar_v->vs;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      return i64_shard_loop_ttl(tab, tn, w);
    } else {
      return i64_ttl_put_many(tab, tn, w, ks, vs, int64_t{0}, al_len(ks), from, ref_2);
    }
  }
  if (const auto* xar_v = std::get_if<EtsI64CmdGetMany>(&xar_m)) {
    const auto ks = xar_v->ks;
    const auto from = xar_v->reply_to;
    const auto ref_2 = xar_v->ref;
    const auto dl = xar_v->deadline;
    if (i64_expired_with_p(dl, now_ns)) {
      (void)(nullptr);
    } else {
      const auto kn = al_len(ks);
      const auto hits = i64_count_hits(tab, ks, int64_t{0}, kn, int64_t{0});
      const auto fks = i64_fill_fkeys(tab, ks, int64_t{0}, kn, al_i64_vec_make(hits, int64_t{0}), int64_t{0});
      const auto fvs = i64_fill_fvals(tab, fks, int64_t{0}, hits, al_i64_vec_make(hits, int64_t{0}));
      (void)(al_send(from, EtsI64ReplyMany{ref_2, fks, fvs}));
    }
    return i64_shard_loop_ttl(tab, tn, w);
  }
  return i64_shard_loop_ttl(tab, tn, w);
}

/// TTL-mode packed i64 shard TCO loop; advances the O(1) wheel whenever live TTLs exist.
// local
// effects: (!io !actors)
// !unique: tab: !i64-vec, tn: !i32-vec, w: !i64-vec
[[nodiscard]] AlSym i64_shard_loop_ttl(std::vector<int64_t> tab, std::vector<int32_t> tn, std::vector<int64_t> w) {
  const auto xar_msg = al_recv(); // recv-match
  if (const auto* xar_v = al_get_if<EtsI64CmdStop>(xar_msg)) {
    (void)xar_v;
    return al_sym("stopped");
  }
  const auto cmd = xar_msg;
  if (wh::wheel_live(w) > int64_t{0}) {
    const auto now_ns = al_sys_time_ns();
    const auto now_ms = al_fx_div(now_ns, int64_t{1000000});
    const std::vector<int64_t> w1 = wh::wheel_advance(w, now_ms); // !unique
    if (wh::wheel_exp_cnt(w1) > int64_t{0}) {
      return i64_ttl_drain(tab, tn, w1, cmd, now_ns, now_ms, int64_t{0});
    } else {
      return i64_ttl_dispatch(tab, tn, w1, cmd, now_ns, now_ms, int64_t{0});
    }
  } else {
    return i64_ttl_dispatch(tab, tn, w, cmd, int64_t{0}, int64_t{0}, int64_t{0});
  }
}

/// Spawn keyed packed i64 shard actors into a flat vector.
// local
// effects: (!io !actors)
// !unique: sv: (!vec (pid etsi64cmd))
[[nodiscard]] std::vector<AlPid<EtsI64Cmd>> i64_spawn_shards(int64_t i, int64_t n, int64_t cap, int64_t sseed, std::vector<AlPid<EtsI64Cmd>> sv) {
  if (i >= n) {
    return sv;
  } else {
    const AlPid<EtsI64Cmd> p = al_spawn([=]() -> AlVal {
      return i64_shard_loop_fast(core::i64t_new_seeded(cap, sseed));
    }, nullptr);
    return i64_spawn_shards(al_fx_add(i, int64_t{1}), n, cap, sseed, al_vec_set(sv, i, p));
  }
}

/// Create a keyed packed i64->i64 sharded ETS table with explicit initial per-shard slot capacity.
// effects: (!io !actors)
[[nodiscard]] EtsI64Table ets_i64_new_cap(int64_t n_shards, int64_t init_shard_cap) {
  const auto n = ((n_shards < int64_t{1}) ? int64_t{1} : n_shards);
  const auto cap = core::ets_pow2_cap(init_shard_cap, int64_t{8388608});
  const auto seed = i64_fresh_seed();
  const auto sseed = core::splitmix61_seeded(seed, int64_t{712545724962285505LL});
  const AlPid<EtsI64Cmd> p0 = al_spawn([=]() -> AlVal {
    return i64_shard_loop_fast(core::i64t_new_seeded(cap, sseed));
  }, nullptr);
  const auto sv = i64_spawn_shards(int64_t{1}, n, cap, sseed, al_vec_make(n, p0));
  return make_etsi64table(sv, n, seed);
}

/// Create a packed i64->i64 sharded ETS table with default 16 initial slots per shard.
// effects: (!io !actors)
[[nodiscard]] EtsI64Table ets_i64_new(int64_t n_shards) {
  return ets_i64_new_cap(n_shards, int64_t{16});
}

/// Route an i64 key to its shard actor pid in O(1) via keyed SplitMix61 + Lemire fastrange.
// local
[[nodiscard]] AlPid<EtsI64Cmd> i64_shard_for(EtsI64Table tbl, int64_t key) {
  return al_vec_ref(tbl.shards, core::ets_shard_idx_i64_seeded(key, tbl.n_shards, tbl.seed));
}

/// Clamp one liveness-probe receive slice against remaining deadline ms.
// local
[[nodiscard]] int64_t i64_slice_ms(int64_t rem, int64_t slice) {
  if (rem <= int64_t{0}) {
    return int64_t{0};
  } else if (rem < slice) {
    return rem;
  } else {
    return slice;
  }
}

/// Await EtsI64ReplyOk matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] bool i64_await_ok(AlPid<EtsI64Cmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return false;
    } else {
      const auto rem = i64_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return false;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return i64_await_ok(sh, ref, dl, ns, i64_slice_ms(rem, ns));
      } else {
        return i64_await_ok(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return true;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_ok(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    return false;
  }
}

/// Await EtsI64ReplyVal matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> i64_await_val(AlPid<EtsI64Cmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return std::nullopt;
    } else {
      const auto rem = i64_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return std::nullopt;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return i64_await_val(sh, ref, dl, ns, i64_slice_ms(rem, ns));
      } else {
        return i64_await_val(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto val = xar_v->val;
      if (r2 == ref) {
        return val;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_val(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    return std::nullopt;
  }
}

/// Await EtsI64ReplyBool matching ref from sh, discarding stale replies and fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] bool i64_await_bool(AlPid<EtsI64Cmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return false;
    } else {
      const auto rem = i64_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return false;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return i64_await_bool(sh, ref, dl, ns, i64_slice_ms(rem, ns));
      } else {
        return i64_await_bool(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto flag = xar_v->flag;
      if (r2 == ref) {
        return al_truthy(flag);
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return false;
      } else {
        return i64_await_bool(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    return false;
  }
}

/// Await EtsI64ReplyInt (or EtsI64ReplyErr -> nil) matching ref from sh, fast-failing if sh exits.
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> i64_await_int(AlPid<EtsI64Cmd> sh, int64_t ref, int64_t dl, int64_t slice, int64_t wait_ms) {
  const auto xar_msg = al_recv_timeout(wait_ms); // recv-match
  if (al_is_null(xar_msg)) {
    if (slice <= int64_t{0}) {
      return std::nullopt;
    } else {
      const auto rem = i64_batch_wait(dl);
      if (rem <= int64_t{0}) {
        return std::nullopt;
      } else if (_x_acr_rt_pid_alive(sh)) {
        const auto ns = al_if((slice < int64_t{250}), [&]() { return al_fx_mul(slice, int64_t{2}); }, [&]() { return int64_t{250}; });
        return i64_await_int(sh, ref, dl, ns, i64_slice_ms(rem, ns));
      } else {
        return i64_await_int(sh, ref, dl, int64_t{0}, int64_t{0});
      }
    }
  } else {
    const auto xar_m = al_at_c<1>(xar_msg);
    if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
      const auto r2 = xar_v->ref;
      const auto num = xar_v->num;
      if (r2 == ref) {
        return num;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
      const auto r2 = xar_v->ref;
      if (r2 == ref) {
        return std::nullopt;
      } else {
        return i64_await_int(sh, ref, dl, slice, i64_slice_ms(i64_batch_wait(dl), slice));
      }
    }
    return std::nullopt;
  }
}

/// Insert or update a persistent i64 key-value pair (cancels any prior TTL).
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put(EtsI64Table tbl, int64_t key, int64_t val) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return false;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdPut{key, val, me, ref_2, dl}));
    return i64_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Insert or update an i64 key-value pair expiring after ttl-ms ms (ttl-ms <= 0 deletes).
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put_ttl(EtsI64Table tbl, int64_t key, int64_t val, int64_t ttl_ms) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return false;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdPutTtl{key, val, ttl_ms, me, ref_2, dl}));
    return i64_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Retrieve the i64 value for key, or nil if absent, expired, or dead shard.
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_i64_get(EtsI64Table tbl, int64_t key) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return std::nullopt;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdGet{key, me, ref_2, dl}));
    return i64_await_val(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Check whether a live i64 key exists in the packed table.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_has(EtsI64Table tbl, int64_t key) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return false;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdHas{key, me, ref_2, dl}));
    return i64_await_bool(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Delete an i64 key via backward-shift deletion.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_del(EtsI64Table tbl, int64_t key) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return false;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdDel{key, me, ref_2, dl}));
    return i64_await_ok(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Query remaining TTL in ms for an i64 key (>0 expiring, -1 persistent, -2 absent/dead).
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_ttl(EtsI64Table tbl, int64_t key) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return int64_t{-2};
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    [[maybe_unused]] const auto _s = al_send(sh, EtsI64CmdTtl{key, me, ref_2, dl});
    const auto res = i64_await_int(sh, ref_2, dl, int64_t{25}, int64_t{25});
    if (al_is_null(res)) {
      return int64_t{-2};
    } else {
      return (*res);
    }
  }
}

/// Atomically add delta to an i64 counter key, returning nil on 61-bit overflow or timeout.
// effects: (!io !actors)
[[nodiscard]] std::optional<int64_t> ets_i64_incr(EtsI64Table tbl, int64_t key, int64_t delta) {
  const auto sh = i64_shard_for(tbl, key);
  if (!_x_acr_rt_pid_alive(sh)) {
    return std::nullopt;
  } else {
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    (void)(al_send(sh, EtsI64CmdIncr{key, delta, me, ref_2, dl}));
    return i64_await_int(sh, ref_2, dl, int64_t{25}, int64_t{25});
  }
}

/// Compute keyed shard index for each key in O(N) into sids[i].
// local
// !unique: sids: !i32-vec
[[nodiscard]] std::vector<int32_t> i64_assign_sids(std::vector<int64_t> ks, int64_t i, int64_t n, int64_t ns, int64_t seed, std::vector<int32_t> sids) {
  if (i >= n) {
    return sids;
  } else {
    return i64_assign_sids(
      ks,
      al_fx_add(i, int64_t{1}),
      n,
      ns,
      seed,
      al_vec_set(sids, i, core::ets_shard_idx_i64_seeded(al_vec_ref(ks, i), ns, seed))
    );
  }
}

/// Tally per-shard counts from precomputed sids in O(N).
// local
// !unique: cnts: !i32-vec
[[nodiscard]] std::vector<int32_t> i64_tally_sids(std::vector<int32_t> sids, int64_t i, int64_t n, std::vector<int32_t> cnts) {
  if (i >= n) {
    return cnts;
  } else {
    const auto s = al_vec_ref(sids, i);
    const auto c = al_vec_ref(cnts, s);
    return i64_tally_sids(
      sids,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(cnts, s, al_fx_add(c, int64_t{1}))
    );
  }
}

/// Compute exclusive prefix sums of cnts[0..ns) into offs[0..ns] in O(ns).
// local
// !unique: offs: !i32-vec
[[nodiscard]] std::vector<int32_t> i64_prefix_sums(std::vector<int32_t> cnts, int64_t i, int64_t ns, int64_t acc, std::vector<int32_t> offs) {
  if (i >= ns) {
    return al_vec_set(offs, ns, acc);
  } else {
    return i64_prefix_sums(
      cnts,
      al_fx_add(i, int64_t{1}),
      ns,
      al_fx_add(acc, al_vec_ref(cnts, i)),
      al_vec_set(offs, i, acc)
    );
  }
}

/// Compute write destination index for each input slot in O(N) into pos[0..n) preserving input order.
// local
// !unique: cur: !i32-vec, pos: !i32-vec
[[nodiscard]] std::vector<int32_t> i64_plan_pos(std::vector<int32_t> sids, int64_t i, int64_t n, std::vector<int32_t> cur, std::vector<int32_t> pos) {
  if (i >= n) {
    return pos;
  } else {
    const auto s = al_vec_ref(sids, i);
    const auto p = al_vec_ref(cur, s);
    return i64_plan_pos(
      sids,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(cur, s, al_fx_add(p, int64_t{1})),
      al_vec_set(pos, i, p)
    );
  }
}

/// Scatter src i64-vec into dst according to precomputed destination positions pos in O(N).
// local
// !unique: dst: !i64-vec
[[nodiscard]] std::vector<int64_t> i64_scatter_vec(std::vector<int64_t> src, std::vector<int32_t> pos, int64_t i, int64_t n, std::vector<int64_t> dst) {
  if (i >= n) {
    return dst;
  } else {
    return i64_scatter_vec(
      src,
      pos,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, al_vec_ref(pos, i), al_vec_ref(src, i))
    );
  }
}

/// Send one shard's [lo..hi) range as <= 65536-lane put-many chunks to stay under ACR message caps.
// local
// effects: !actors
[[nodiscard]] int64_t i64_send_put_range(AlPid<EtsI64Cmd> sh, std::vector<int64_t> pks, std::vector<int64_t> pvs, int64_t lo, int64_t hi, AlPid<EtsI64Reply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (lo >= hi) {
    return sent;
  } else {
    const auto end = al_if((al_fx_sub(hi, lo) > int64_t{65536}), [&]() { return al_fx_add(lo, int64_t{65536}); }, [&]() { return hi; });
    (void)(al_send(sh, EtsI64CmdPutMany{al_vec_sub(pks, lo, end), al_vec_sub(pvs, lo, end), me, ref, dl}));
    return i64_send_put_range(sh, pks, pvs, end, hi, me, ref, dl, al_fx_add(sent, int64_t{1}));
  }
}

/// Send packed put-many slices from pre-partitioned flat buffers; returns sent count or -1 if dead.
// local
// effects: !actors
[[nodiscard]] int64_t i64_send_put_slices(std::vector<AlPid<EtsI64Cmd>> svec, std::vector<int64_t> pks, std::vector<int64_t> pvs, std::vector<int32_t> offs, int64_t sid, int64_t ns, AlPid<EtsI64Reply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (sid >= ns) {
    return sent;
  } else {
    const auto lo = al_vec_ref(offs, sid);
    const auto hi = al_vec_ref(offs, al_fx_add(sid, int64_t{1}));
    if (lo >= hi) {
      return i64_send_put_slices(
        svec,
        pks,
        pvs,
        offs,
        al_fx_add(sid, int64_t{1}),
        ns,
        me,
        ref,
        dl,
        sent
      );
    } else {
      const auto sh = al_vec_ref(svec, sid);
      if (!_x_acr_rt_pid_alive(sh)) {
        return int64_t{-1};
      } else {
        const auto s1 = i64_send_put_range(sh, pks, pvs, lo, hi, me, ref, dl, sent);
        return i64_send_put_slices(
          svec,
          pks,
          pvs,
          offs,
          al_fx_add(sid, int64_t{1}),
          ns,
          me,
          ref,
          dl,
          s1
        );
      }
    }
  }
}

/// Await n EtsI64ReplyOk acknowledgements from a batch put.
// local
// effects: (!io !actors)
[[nodiscard]] bool i64_await_writes(int64_t n, int64_t ref, int64_t dl) {
  if (n <= int64_t{0}) {
    return true;
  } else {
    const auto xar_msg = al_recv_timeout(i64_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return false;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return i64_await_writes(al_fx_sub(n, int64_t{1}), ref, dl);
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return false;
        } else {
          return i64_await_writes(n, ref, dl);
        }
      }
      return false;
    }
  }
}

/// Write packed i64-vec (keys, vals) across shards in parallel via O(N) scatter; failure may leave partial writes.
// effects: (!io !actors)
[[nodiscard]] bool ets_i64_put_many(EtsI64Table tbl, std::vector<int64_t> keys, std::vector<int64_t> vals) {
  const auto n = al_len(keys);
  if (!(n == al_len(vals))) {
    return false;
  } else if (n == int64_t{0}) {
    return true;
  } else {
    const auto ns = tbl.n_shards;
    const auto svec = tbl.shards;
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    if (ns == int64_t{1}) {
      const auto sh = al_at_c<0>(svec);
      if (!_x_acr_rt_pid_alive(sh)) {
        return false;
      } else {
        const auto sent = [&]() -> AlVal {
          if (n <= int64_t{65536}) {
            (void)(al_send(sh, EtsI64CmdPutMany{keys, vals, me, ref_2, dl}));
            return int64_t{1};
          } else {
            return i64_send_put_range(sh, keys, vals, int64_t{0}, n, me, ref_2, dl, int64_t{0});
          }
        }();
        return i64_await_writes(sent, ref_2, dl);
      }
    } else {
      const auto sids = i64_assign_sids(keys, int64_t{0}, n, ns, tbl.seed, al_i32_vec_make(n, int64_t{0}));
      const auto cnts = i64_tally_sids(sids, int64_t{0}, n, al_i32_vec_make(ns, int64_t{0}));
      const auto offs = i64_prefix_sums(
        cnts,
        int64_t{0},
        ns,
        int64_t{0},
        al_i32_vec_make(al_fx_add(ns, int64_t{1}), int64_t{0})
      );
      const auto pos = i64_plan_pos(
        sids,
        int64_t{0},
        n,
        al_vec_sub(offs, int64_t{0}, ns),
        al_i32_vec_make(n, int64_t{0})
      );
      const auto pks = i64_scatter_vec(keys, pos, int64_t{0}, n, al_i64_vec_make(n, int64_t{0}));
      const auto pvs = i64_scatter_vec(vals, pos, int64_t{0}, n, al_i64_vec_make(n, int64_t{0}));
      const auto sent = i64_send_put_slices(svec, pks, pvs, offs, int64_t{0}, ns, me, ref_2, dl, int64_t{0});
      if (sent < int64_t{0}) {
        return false;
      } else {
        return i64_await_writes(sent, ref_2, dl);
      }
    }
  }
}

/// Send one shard's [lo..hi) range as <= 65536-lane get-many chunks to stay under ACR message caps.
// local
// effects: !actors
[[nodiscard]] int64_t i64_send_get_range(AlPid<EtsI64Cmd> sh, std::vector<int64_t> pks, int64_t lo, int64_t hi, AlPid<EtsI64Reply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (lo >= hi) {
    return sent;
  } else {
    const auto end = al_if((al_fx_sub(hi, lo) > int64_t{65536}), [&]() { return al_fx_add(lo, int64_t{65536}); }, [&]() { return hi; });
    (void)(al_send(sh, EtsI64CmdGetMany{al_vec_sub(pks, lo, end), me, ref, dl}));
    return i64_send_get_range(sh, pks, end, hi, me, ref, dl, al_fx_add(sent, int64_t{1}));
  }
}

/// Send packed get-many slices from pre-partitioned flat buffer; returns sent count or -1 if dead.
// local
// effects: !actors
[[nodiscard]] int64_t i64_send_get_slices(std::vector<AlPid<EtsI64Cmd>> svec, std::vector<int64_t> pks, std::vector<int32_t> offs, int64_t sid, int64_t ns, AlPid<EtsI64Reply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (sid >= ns) {
    return sent;
  } else {
    const auto lo = al_vec_ref(offs, sid);
    const auto hi = al_vec_ref(offs, al_fx_add(sid, int64_t{1}));
    if (lo >= hi) {
      return i64_send_get_slices(svec, pks, offs, al_fx_add(sid, int64_t{1}), ns, me, ref, dl, sent);
    } else {
      const auto sh = al_vec_ref(svec, sid);
      if (!_x_acr_rt_pid_alive(sh)) {
        return int64_t{-1};
      } else {
        const auto s1 = i64_send_get_range(sh, pks, lo, hi, me, ref, dl, sent);
        return i64_send_get_slices(svec, pks, offs, al_fx_add(sid, int64_t{1}), ns, me, ref, dl, s1);
      }
    }
  }
}

/// Copy all lanes of src into dst starting at off.
// local
// !unique: dst: !i64-vec, -> !i64-vec
[[nodiscard]] std::vector<int64_t> i64_blit(std::vector<int64_t> src, int64_t i, int64_t n, std::vector<int64_t> dst, int64_t off) {
  if (i >= n) {
    return dst;
  } else {
    return i64_blit(
      src,
      al_fx_add(i, int64_t{1}),
      n,
      al_vec_set(dst, al_fx_add(off, i), al_vec_ref(src, i)),
      off
    );
  }
}

/// Concatenate a list of packed i64-vec chunks into one flat i64-vec.
// local
// !unique: dst: !i64-vec
[[nodiscard]] std::vector<int64_t> i64_concat_chunks(std::vector<std::vector<int64_t>> chunks, std::vector<int64_t> dst, int64_t off) {
  if (al_list_empty(chunks)) {
    return dst;
  } else {
    const auto c = al_head(chunks);
    const auto cn = al_len(c);
    return i64_concat_chunks(
      al_tail(chunks),
      i64_blit(c, int64_t{0}, cn, dst, off),
      al_fx_add(off, cn)
    );
  }
}

/// Await n EtsI64ReplyMany chunks and merge into (found-keys . found-vals).
// local
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, std::vector<int64_t>>> i64_await_reads(int64_t n, int64_t ref, int64_t dl, std::vector<std::vector<int64_t>> kcs, std::vector<std::vector<int64_t>> vcs, int64_t tot) {
  if (n <= int64_t{0}) {
    return al_cons(i64_concat_chunks(kcs, al_i64_vec_make(tot, int64_t{0}), int64_t{0}), i64_concat_chunks(vcs, al_i64_vec_make(tot, int64_t{0}), int64_t{0}));
  } else {
    const auto xar_msg = al_recv_timeout(i64_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return std::nullopt;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        const auto fks = xar_v->ks;
        const auto fvs = xar_v->vs;
        if (r2 == ref) {
          return i64_await_reads(
            al_fx_sub(n, int64_t{1}),
            ref,
            dl,
            al_cons(fks, kcs),
            al_cons(fvs, vcs),
            al_fx_add(tot, al_len(fks))
          );
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return std::nullopt;
        } else {
          return i64_await_reads(n, ref, dl, kcs, vcs, tot);
        }
      }
      return std::nullopt;
    }
  }
}

/// Read packed i64-vec keys across shards in parallel via O(N) scatter, returning (found-keys . found-vals).
// effects: (!io !actors)
[[nodiscard]] std::optional<std::pair<std::vector<int64_t>, std::vector<int64_t>>> ets_i64_get_many(EtsI64Table tbl, std::vector<int64_t> keys) {
  const auto n = al_len(keys);
  if (n == int64_t{0}) {
    return al_cons(al_i64_vec_make(int64_t{0}, int64_t{0}), al_i64_vec_make(int64_t{0}, int64_t{0}));
  } else {
    const auto ns = tbl.n_shards;
    const auto svec = tbl.shards;
    const AlPid<EtsI64Reply> me = al_self();
    const auto ref_2 = i64_fresh_ref();
    const auto dl = i64_deadline();
    if (ns == int64_t{1}) {
      const auto sh = al_at_c<0>(svec);
      if (!_x_acr_rt_pid_alive(sh)) {
        return std::nullopt;
      } else {
        const auto sent = [&]() -> AlVal {
          if (n <= int64_t{65536}) {
            (void)(al_send(sh, EtsI64CmdGetMany{keys, me, ref_2, dl}));
            return int64_t{1};
          } else {
            return i64_send_get_range(sh, keys, int64_t{0}, n, me, ref_2, dl, int64_t{0});
          }
        }();
        return i64_await_reads(sent, ref_2, dl, {}, {}, int64_t{0});
      }
    } else {
      const auto sids = i64_assign_sids(keys, int64_t{0}, n, ns, tbl.seed, al_i32_vec_make(n, int64_t{0}));
      const auto cnts = i64_tally_sids(sids, int64_t{0}, n, al_i32_vec_make(ns, int64_t{0}));
      const auto offs = i64_prefix_sums(
        cnts,
        int64_t{0},
        ns,
        int64_t{0},
        al_i32_vec_make(al_fx_add(ns, int64_t{1}), int64_t{0})
      );
      const auto pos = i64_plan_pos(
        sids,
        int64_t{0},
        n,
        al_vec_sub(offs, int64_t{0}, ns),
        al_i32_vec_make(n, int64_t{0})
      );
      const auto pks = i64_scatter_vec(keys, pos, int64_t{0}, n, al_i64_vec_make(n, int64_t{0}));
      const auto sent = i64_send_get_slices(svec, pks, offs, int64_t{0}, ns, me, ref_2, dl, int64_t{0});
      if (sent < int64_t{0}) {
        return std::nullopt;
      } else {
        return i64_await_reads(sent, ref_2, dl, {}, {}, int64_t{0});
      }
    }
  }
}

/// Fan out an integer query (kind 0 = size, 1 = expire-now) across all live i64 shards.
// local
// effects: !actors
[[nodiscard]] int64_t i64_fanout_int(std::vector<AlPid<EtsI64Cmd>> svec, int64_t i, int64_t n, int64_t kind, AlPid<EtsI64Reply> me, int64_t ref, int64_t dl, int64_t sent) {
  if (i >= n) {
    return sent;
  } else {
    const auto sh = al_vec_ref(svec, i);
    if (!_x_acr_rt_pid_alive(sh)) {
      return i64_fanout_int(svec, al_fx_add(i, int64_t{1}), n, kind, me, ref, dl, sent);
    } else {
      (void)(al_send(sh, al_if((kind == int64_t{0}), [&]() { return EtsI64CmdSize{me, ref, dl}; }, [&]() { return EtsI64CmdExpireNow{me, ref, dl}; })));
      return i64_fanout_int(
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

/// Collect and sum n EtsI64ReplyInt responses.
// local
// effects: (!io !actors)
[[nodiscard]] int64_t i64_await_sum(int64_t n, int64_t ref, int64_t dl, int64_t acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto xar_msg = al_recv_timeout(i64_batch_wait(dl)); // recv-match
    if (al_is_null(xar_msg)) {
      return acc;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (const auto* xar_v = al_get_if<EtsI64ReplyInt>(xar_m)) {
        const auto r2 = xar_v->ref;
        const auto val = xar_v->num;
        if (r2 == ref) {
          return i64_await_sum(al_fx_sub(n, int64_t{1}), ref, dl, al_fx_add(acc, val));
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyOk>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyVal>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyBool>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyMany>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      if (const auto* xar_v = al_get_if<EtsI64ReplyErr>(xar_m)) {
        const auto r2 = xar_v->ref;
        if (r2 == ref) {
          return acc;
        } else {
          return i64_await_sum(n, ref, dl, acc);
        }
      }
      return {};
    }
  }
}

/// Return the total number of live entries across all packed i64 shards via 1-RTT parallel fan-out.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_size(EtsI64Table tbl) {
  const AlPid<EtsI64Reply> me = al_self();
  const auto ref_2 = i64_fresh_ref();
  const auto dl = i64_deadline();
  const auto sent = i64_fanout_int(
    tbl.shards,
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
    return i64_await_sum(sent, ref_2, dl, int64_t{0});
  }
}

/// Advance every live i64 shard's timing wheel to now and return total expired entries evicted.
// effects: (!io !actors)
[[nodiscard]] int64_t ets_i64_expire_now(EtsI64Table tbl) {
  const AlPid<EtsI64Reply> me = al_self();
  const auto ref_2 = i64_fresh_ref();
  const auto dl = i64_deadline();
  const auto sent = i64_fanout_int(
    tbl.shards,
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
    return i64_await_sum(sent, ref_2, dl, int64_t{0});
  }
}

/// Send stop signal to each packed i64 shard actor.
// local
// effects: !actors
[[nodiscard]] bool i64_stop_vec(std::vector<AlPid<EtsI64Cmd>> svec, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    (void)(al_send(al_vec_ref(svec, i), EtsI64CmdStop{}));
    return i64_stop_vec(svec, al_fx_add(i, int64_t{1}), n);
  }
}

/// Delete the entire packed i64 ETS table by stopping every shard actor asynchronously.
// effects: !actors
[[nodiscard]] bool ets_i64_delete_table(EtsI64Table tbl) {
  return i64_stop_vec(tbl.shards, int64_t{0}, tbl.n_shards);
}

/// Self-check: stale EtsI64Reply* messages are discarded inline while unrelated messages stay queued.
// effects: (!io !actors)
[[nodiscard]] bool i64_self_check_stale() {
  const AlPid<EtsI64Reply> me_i = al_self();
  const AlPid<AlSym> me_t = al_self();
  const auto it = ets_i64_new(int64_t{2});
  (void)(ets_i64_put(it, int64_t{7}, int64_t{777}));
  (void)(al_send(me_t, al_sym("keep-i64")));
  (void)(al_send(me_i, EtsI64ReplyVal{int64_t{3}, int64_t{999}}));
  const auto g = al_equal(ets_i64_get(it, int64_t{7}), int64_t{777});
  const auto kept = [&]() -> AlVal {
    const auto xar_msg = al_recv_timeout(int64_t{500}); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    } else {
      const auto xar_m = al_at_c<1>(xar_msg);
      if (al_eq(xar_m, al_sym("keep-i64"))) {
        return true;
      }
      return nullptr;
    }
  }();
  (void)(ets_i64_delete_table(it));
  return (al_truthy(g) && al_truthy(kept));
}

}  // namespace acr_ets_i64

