// [Alien pure view (cpp) | 173 fns, 0 structs | 19 effectful]
// effects: sys-exec=1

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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }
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
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] AlVal xa_xao_text_jcc_ext(auto cc, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels);
[[nodiscard]] AlVal xa_xao_text_ripop_ext(auto opc, auto r, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels);
[[nodiscard]] AlVal xa_xao_text_loop(auto insts, auto pos, auto tbl, auto chs, auto defs, auto rels);
[[nodiscard]] AlVal xa_xao_text_lbl(auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels);
[[nodiscard]] AlVal xa_xao_data_lbl(auto lbl, auto pos, auto rem, auto chs, auto defs, auto rels);
[[nodiscard]] AlVal xa_xao_seed_externs(auto extlist, auto mod);
[[nodiscard]] AlVal xa_xao_ext_name(auto sym);
[[nodiscard]] AlVal xa_chunks_to_bytes(auto xs);
[[nodiscard]] AlVal xa_xao_eta_cond_start(auto cls, auto shad, auto done, auto funs, auto globs, auto stypes, auto kstk);
[[nodiscard]] AlVal xa_xao_eta_cont(auto val, auto funs, auto globs, auto stypes, auto kstk);
[[nodiscard]] AlVal xa_xao_has_xa_def_p(auto forms);
[[nodiscard]] AlVal xa_cli_fp_contract_loop(auto av, auto v);
[[nodiscard]] AlVal xa_xao_cmod_fp_contract(auto cmod);
[[nodiscard]] AlVal xa_xao_cflags_put11(auto cf, auto i, auto k, auto acc);
[[nodiscard]] AlVal xa_xao_abi_desc_emit(auto cmod, auto lmod, auto xao7_p, auto obj);
[[nodiscard]] AlVal xa_xao_abi_entry_stale_rebuild(auto items);

/// Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external.
[[nodiscard]] AlVal xa_xao_text_rel5(auto opc, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  if (!(al_truthy(xa_sb_has_p(lbl, tbl)))) {
    return xa_xao_text_loop(
      rem,
      (pos + int64_t{5}),
      tbl,
      al_cons(xa_pk1_u32(opc, int64_t{0}), chs),
      defs,
      al_cons(al_cons((pos + int64_t{1}), lbl), rels)
    );
  } else {
    return xa_xao_text_loop(
      rem,
      (pos + int64_t{5}),
      tbl,
      xa_enc_rel5_raw(opc, lbl, pos, tbl, chs),
      defs,
      rels
    );
  }
}

/// Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations.
[[nodiscard]] AlVal xa_xao_text_jcc(auto cc, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  if (!(al_truthy(xa_sb_has_p(lbl, tbl)))) {
    return xa_xao_text_jcc_ext(cc, lbl, pos, rem, tbl, chs, defs, rels);
  } else {
    return xa_xao_text_loop(
      rem,
      (pos + int64_t{6}),
      tbl,
      xa_enc_jcc_raw(cc, lbl, pos, tbl, chs),
      defs,
      rels
    );
  }
}

/// Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry.
[[nodiscard]] AlVal xa_xao_text_jcc_ext(auto cc, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  const auto ccnum = xa_cc_code(cc);
  const auto opc2 = (int64_t{128} + ccnum);
  const auto pk = xa_pk2_u32(int64_t{15}, opc2, int64_t{0});
  return xa_xao_text_loop(
    rem,
    (pos + int64_t{6}),
    tbl,
    al_cons(pk, chs),
    defs,
    al_cons(al_cons((pos + int64_t{2}), lbl), rels)
  );
}

/// Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external.
[[nodiscard]] AlVal xa_xao_text_ripop(auto opc, auto r, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  if (!(al_truthy(xa_sb_has_p(lbl, tbl)))) {
    return xa_xao_text_ripop_ext(opc, r, lbl, pos, rem, tbl, chs, defs, rels);
  } else {
    return xa_xao_text_loop(
      rem,
      (pos + int64_t{7}),
      tbl,
      xa_enc_ripop_raw(opc, r, lbl, pos, tbl, chs),
      defs,
      rels
    );
  }
}

/// Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry.
[[nodiscard]] AlVal xa_xao_text_ripop_ext(auto opc, auto r, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  const auto rex = xa_rex(int64_t{1}, xa_reg_hi(r), int64_t{0}, int64_t{0});
  const auto mrm = xa_modrm(int64_t{0}, xa_reg_lo(r), int64_t{5});
  const auto pk = xa_pk3_u32(rex, opc, mrm, int64_t{0});
  return xa_xao_text_loop(
    rem,
    (pos + int64_t{7}),
    tbl,
    al_cons(pk, chs),
    defs,
    al_cons(al_cons((pos + int64_t{3}), lbl), rels)
  );
}

/// Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external.
[[nodiscard]] AlVal xa_xao_text_movdqu_xrip(auto xmm, auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  const auto sz = ((xa_reg_hi(xa_chk_reg16(xmm, "movdqu-xrip")) == int64_t{1}) ? int64_t{9} : int64_t{8});
  if (!(al_truthy(xa_sb_has_p(lbl, tbl)))) {
    return xa_xao_text_loop(
      rem,
      (pos + sz),
      tbl,
      xa_enc_movdqu_xrip_ext(xmm, chs),
      defs,
      al_cons(al_cons((pos + (sz - int64_t{4})), lbl), rels)
    );
  } else {
    return xa_xao_text_loop(
      rem,
      (pos + sz),
      tbl,
      xa_enc_movdqu_xrip_raw(xmm, lbl, pos, tbl, chs),
      defs,
      rels
    );
  }
}

/// Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations.
[[nodiscard]] AlVal xa_xao_text_loop(auto insts, auto pos, auto tbl, auto chs, auto defs, auto rels) {
  if (al_is_null(insts)) {
    return al_list(pos, al_reverse(chs), al_reverse(defs), al_reverse(rels));
  } else {
    const auto ins = al_head(insts);
    const auto rem = al_tail(insts);
    const auto op = al_head(ins);
    if (al_equal(op, int64_t{0})) {
      return xa_xao_text_lbl(al_nth(int64_t{1}, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, int64_t{7})) {
      return xa_xao_text_rel5(int64_t{233}, al_nth(int64_t{1}, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, int64_t{9})) {
      return xa_xao_text_rel5(int64_t{232}, al_nth(int64_t{1}, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, int64_t{5})) {
      return xa_xao_text_jcc(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        rem,
        tbl,
        chs,
        defs,
        rels
      );
    } else if (al_equal(op, int64_t{15})) {
      return xa_xao_text_ripop(
        int64_t{141},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        rem,
        tbl,
        chs,
        defs,
        rels
      );
    } else if (al_equal(op, int64_t{16})) {
      return xa_xao_text_ripop(
        int64_t{139},
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        rem,
        tbl,
        chs,
        defs,
        rels
      );
    } else if (al_equal(op, int64_t{17})) {
      return xa_xao_text_ripop(
        int64_t{137},
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{1}, ins),
        pos,
        rem,
        tbl,
        chs,
        defs,
        rels
      );
    } else if (al_equal(op, int64_t{180})) {
      return xa_xao_text_movdqu_xrip(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        pos,
        rem,
        tbl,
        chs,
        defs,
        rels
      );
    } else {
      const auto sz = xa_inst_size(ins, pos);
      const auto nchs = xa_enc_inst_raw(ins, pos, tbl, chs);
      return xa_xao_text_loop(rem, (pos + sz), tbl, nchs, defs, rels);
    }
  }
}

/// Record a string-named label's `.text` byte offset into the XAO symbol-definition list.
[[nodiscard]] AlVal xa_xao_text_lbl(auto lbl, auto pos, auto rem, auto tbl, auto chs, auto defs, auto rels) {
  if (al_is_str(lbl)) {
    return xa_xao_text_loop(rem, pos, tbl, chs, al_cons(al_cons(lbl, pos), defs), rels);
  } else {
    return xa_xao_text_loop(rem, pos, tbl, chs, defs, rels);
  }
}

/// Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations.
[[nodiscard]] AlVal xa_xao_enc_text_chs(auto codeinsts) {
  const auto rel = xa_relax_code_chunk(codeinsts, int64_t{0}, int64_t{0}, nullptr);
  const auto tbl = al_nth(int64_t{1}, rel);
  const auto rcode = al_nth(int64_t{2}, rel);
  return xa_xao_text_loop(rcode, int64_t{0}, tbl, nullptr, nullptr, nullptr);
}

/// Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
[[nodiscard]] AlVal xa_xao_enc_text(auto codeinsts) {
  const auto r = xa_xao_enc_text_chs(codeinsts);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_hex_loop(al_nth(int64_t{1}, r), nullptr),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
[[nodiscard]] AlVal xa_xao_enc_text_bin(auto codeinsts) {
  const auto r = xa_xao_enc_text_chs(codeinsts);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_bytes(al_nth(int64_t{1}, r)),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations.
[[nodiscard]] AlVal xa_xao_data_loop(auto insts, auto pos, auto chs, auto defs, auto rels) {
  if (al_is_null(insts)) {
    return al_list(pos, al_reverse(chs), al_reverse(defs), al_reverse(rels));
  } else {
    const auto ins = al_head(insts);
    const auto rem = al_tail(insts);
    const auto op = al_head(ins);
    if (al_equal(op, int64_t{0})) {
      return xa_xao_data_lbl(al_nth(int64_t{1}, ins), pos, rem, chs, defs, rels);
    } else if (al_equal(op, int64_t{47})) {
      return xa_xao_data_loop(
        rem,
        (pos + int64_t{8}),
        al_cons(int64_t{-8}, chs),
        defs,
        al_cons(al_cons(pos, al_nth(int64_t{1}, ins)), rels)
      );
    } else {
      const auto sz = xa_inst_size(ins, pos);
      const auto nchs = xa_enc_inst_raw(ins, pos, nullptr, chs);
      return xa_xao_data_loop(rem, (pos + sz), nchs, defs, rels);
    }
  }
}

/// Record a string-named label's data-section byte offset into the XAO symbol-definition list.
[[nodiscard]] AlVal xa_xao_data_lbl(auto lbl, auto pos, auto rem, auto chs, auto defs, auto rels) {
  if (al_is_str(lbl)) {
    return xa_xao_data_loop(rem, pos, chs, al_cons(al_cons(lbl, pos), defs), rels);
  } else {
    return xa_xao_data_loop(rem, pos, chs, defs, rels);
  }
}

/// Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations.
[[nodiscard]] AlVal xa_xao_enc_data_chs(auto datainsts) {
  const auto dnorm = xa_norm_insts(datainsts);
  return xa_xao_data_loop(dnorm, int64_t{0}, nullptr, nullptr, nullptr);
}

/// Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
[[nodiscard]] AlVal xa_xao_enc_data(auto datainsts) {
  const auto r = xa_xao_enc_data_chs(datainsts);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_hex_loop(al_nth(int64_t{1}, r), nullptr),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
[[nodiscard]] AlVal xa_xao_enc_data_bin(auto datainsts) {
  const auto r = xa_xao_enc_data_chs(datainsts);
  return al_list(
    al_nth(int64_t{0}, r),
    xa_chunks_to_bytes(al_nth(int64_t{1}, r)),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
/// (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
[[nodiscard]] AlVal xa_xao_esc_rep(auto c) {
  if (al_equal(c, int64_t{92})) {
    return "\\\\";
  } else if (al_equal(c, int64_t{32})) {
    return "\\s";
  } else if (al_equal(c, int64_t{9})) {
    return "\\t";
  } else if (al_equal(c, int64_t{10})) {
    return "\\n";
  } else if (al_equal(c, int64_t{13})) {
    return "\\r";
  } else {
    return nullptr;
  }
}

/// Iteratively escape whitespace/backslash characters in an XAO1 symbol token.
[[nodiscard]] AlVal xa_xao_esc_loop(auto s, auto i, auto n, auto start, auto acc) {
  if (i >= n) {
    return xa_join_rev(al_cons(al_sub(s, start, n), acc));
  } else {
    const auto r = xa_xao_esc_rep(al_at(s, i));
    if (al_is_null(r)) {
      return xa_xao_esc_loop(s, (i + int64_t{1}), n, start, acc);
    } else {
      return xa_xao_esc_loop(
        s,
        (i + int64_t{1}),
        n,
        (i + int64_t{1}),
        al_cons(r, al_cons(al_sub(s, start, i), acc))
      );
    }
  }
}

/// Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`).
[[nodiscard]] AlVal xa_xao_esc(auto s) {
  if (al_equal(al_len(s), int64_t{0})) {
    return "\\e";
  } else {
    return xa_xao_esc_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
  }
}

/// Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines.
[[nodiscard]] AlVal xa_xao_fmt_defs(auto tag, auto defs, auto acc) {
  if (al_is_null(defs)) {
    return acc;
  } else {
    const auto d = al_head(defs);
    const auto ln = xa_cat5(tag, " ", xa_xao_esc(al_head(d)), " ", al_cat(al_str(al_tail(d)), "\n"));
    return xa_xao_fmt_defs(tag, al_tail(defs), al_cons(ln, acc));
  }
}

/// Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines.
[[nodiscard]] AlVal xa_xao_fmt_rels(auto tag, auto rels, auto acc) {
  if (al_is_null(rels)) {
    return acc;
  } else {
    const auto r = al_head(rels);
    const auto ln = xa_cat5(tag, " ", al_str(al_head(r)), " ", al_cat(xa_xao_esc(al_tail(r)), "\n"));
    return xa_xao_fmt_rels(tag, al_tail(rels), al_cons(ln, acc));
  }
}

/// Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines.
[[nodiscard]] AlVal xa_xao_fmt_exports(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto arity = al_nth(int64_t{1}, frec);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    const auto p1 = xa_cat4("EXPORT ", xa_xao_esc(fname), " ", xa_xao_esc(clbl));
    const auto p2 = xa_cat5(" ", xa_xao_esc(elbl), " ", al_str(arity), "\n");
    return xa_xao_fmt_exports(al_tail(names), mod, al_cons(al_cat(p1, p2), acc));
  }
}

/// Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs.
[[nodiscard]] AlVal xa_xao_extract_user_text_end(auto defs, auto lbl, auto acc) {
  if (al_is_null(defs)) {
    return al_cons(nullptr, al_reverse(acc));
  } else {
    const auto d = al_head(defs);
    if (al_equal(al_head(d), lbl)) {
      return al_cons(al_tail(d), xa_rev_prepend(acc, al_tail(defs)));
    } else {
      return xa_xao_extract_user_text_end(al_tail(defs), lbl, al_cons(d, acc));
    }
  }
}

/// Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`).
[[nodiscard]] AlVal xa_xao_fmt_btbl_funs(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    const auto ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n");
    return xa_xao_fmt_btbl_funs(al_tail(names), mod, al_cons(ln, acc));
  }
}

/// Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions.
[[nodiscard]] AlVal xa_xao_fmt_btbl_lams(auto items, auto mod, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_equal(al_head(it), int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      const auto clbl = al_nth(int64_t{1}, it);
      const auto fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod));
      if (al_is_null(fid)) {
        return xa_xao_fmt_btbl_lams(al_tail(items), mod, acc);
      } else {
        const auto elbl = xa_obj_sym("xen_", fid, mod);
        const auto ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n");
        return xa_xao_fmt_btbl_lams(al_tail(items), mod, al_cons(ln, acc));
      }
    } else {
      return xa_xao_fmt_btbl_lams(al_tail(items), mod, acc);
    }
  }
}

/// Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded.
[[nodiscard]] AlVal xa_xao_fmt_user_text_end(auto ute, auto acc) {
  if (al_is_null(ute)) {
    return acc;
  } else {
    return al_cons(xa_cat3("USER_TEXT_END ", al_str(ute), "\n"), acc);
  }
}

/// Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
/// `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
[[nodiscard]] AlVal xa_xao_pu_mask(auto pu, auto idx, auto acc) {
  if (al_is_null(pu)) {
    return acc;
  } else {
    const auto nacc = al_if(((idx < int64_t{60}) && al_is_str(al_head(pu))), [&]() { return (acc | al_shl(int64_t{1}, idx)); }, [&]() { return acc; });
    return xa_xao_pu_mask(al_tail(pu), (idx + int64_t{1}), nacc);
  }
}

/// Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters.
[[nodiscard]] AlVal xa_xao_fmt_uniq_exports(auto names, auto utbl, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto uhit = [&]() -> AlVal {
      if (al_is_null(utbl)) {
        return nullptr;
      } else {
        const auto h1 = xa_sb_get(fname, utbl);
        if (al_is_null(h1)) {
          return xa_sb_get(al_string_downcase(fname), utbl);
        } else {
          return h1;
        }
      }
    }();
    if (al_is_null(uhit) || al_is_null(al_tail(uhit))) {
      return xa_xao_fmt_uniq_exports(al_tail(names), utbl, acc);
    } else {
      const auto umask = xa_xao_pu_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0});
      if (umask > int64_t{0}) {
        const auto ln = xa_cat5("UNIQ_EXPORT ", xa_xao_esc(al_string_downcase(fname)), " ", al_str(umask), "\n");
        return xa_xao_fmt_uniq_exports(al_tail(names), utbl, al_cons(ln, acc));
      } else {
        return xa_xao_fmt_uniq_exports(al_tail(names), utbl, acc);
      }
    }
  }
}

/// Insertion-sort helper placing a `(key . val)` pair in lexicographical key order.
template <typename V = AlVal>
[[nodiscard]] XaCompStrAlist<V> xa_xao_ins_pair_loop(std::pair<std::string, V> p, XaCompStrAlist<V> xs, XaCompStrAlist<V> revpfx) {
  if (al_is_null(xs) || (xa_str_cmp(al_head(p), al_head(al_head(xs))) <= int64_t{0})) {
    return xa_rev_prepend(revpfx, al_cons(p, xs));
  } else {
    return xa_xao_ins_pair_loop(p, al_tail(xs), al_cons(al_head(xs), revpfx));
  }
}

/// Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible.
template <typename V = AlVal>
[[nodiscard]] XaCompStrAlist<V> xa_xao_sort_pairs(XaCompStrAlist<V> xs, XaCompStrAlist<V> acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_xao_sort_pairs(al_tail(xs), xa_xao_ins_pair_loop(al_head(xs), acc, nullptr));
  }
}

/// Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map.
[[nodiscard]] AlVal xa_xao_collect_checked_uniq(auto ks, auto globs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if ((al_len(k) >= int64_t{6}) && al_equal(al_sub(k, int64_t{0}, int64_t{5}), " ?xu ")) {
      const auto vhit = xa_sb_get(k, globs);
      const auto umask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      if (al_is_int(umask) && (umask > int64_t{0})) {
        return xa_xao_collect_checked_uniq(
          al_tail(ks),
          globs,
          al_cons(al_cons(al_sub(k, int64_t{5}, al_len(k)), umask), acc)
        );
      } else {
        return xa_xao_collect_checked_uniq(al_tail(ks), globs, acc);
      }
    } else {
      return xa_xao_collect_checked_uniq(al_tail(ks), globs, acc);
    }
  }
}

/// Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines.
[[nodiscard]] AlVal xa_xao_emit_uniq_checked(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    const auto ln = xa_cat5("UNIQ_CHECKED ", xa_xao_esc(al_head(p)), " ", al_str(al_tail(p)), "\n");
    return xa_xao_emit_uniq_checked(al_tail(pairs), al_cons(ln, acc));
  }
}

/// Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs.
[[nodiscard]] AlVal xa_xao_fmt_uniq_checked(auto mod, auto acc) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return acc;
  } else {
    const auto pairs = xa_xao_collect_checked_uniq(al_map_keys(globs), globs, nullptr);
    if (al_is_null(pairs)) {
      return acc;
    } else {
      return xa_xao_emit_uniq_checked(xa_xao_sort_pairs(pairs, nullptr), acc);
    }
  }
}

/// Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask.
[[nodiscard]] AlVal xa_xao_fmt_cap_exports(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto low = al_string_downcase(fname);
    const auto globs = xa_cmod_xcmglobs(mod);
    const auto xhit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_cat(" ?xf ", low), globs); });
    const auto xmask = al_if(al_is_null(xhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(xhit); });
    const auto fchit = xa_sb_get(fname, xa_cmod_fncaps(mod));
    const auto dcaps = al_if((al_is_null(fchit) || al_is_null(al_tail(fchit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(fchit)); });
    const auto cmask = (xmask | xa_caps_to_mask(dcaps));
    if (cmask > int64_t{0}) {
      const auto ln = xa_cat5("CAP_EXPORT ", xa_xao_esc(low), " ", al_str(cmask), "\n");
      return xa_xao_fmt_cap_exports(al_tail(names), mod, al_cons(ln, acc));
    } else {
      return xa_xao_fmt_cap_exports(al_tail(names), mod, acc);
    }
  }
}

/// Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map.
[[nodiscard]] AlVal xa_xao_collect_checked_caps_map(auto ks, auto globs, auto mp) {
  if (al_is_null(ks)) {
    return mp;
  } else {
    const auto k = al_head(ks);
    if ((al_len(k) >= int64_t{6}) && al_equal(al_sub(k, int64_t{0}, int64_t{5}), " ?xc ")) {
      const auto vhit = xa_sb_get(k, globs);
      const auto cmask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      if (al_is_int(cmask) && (cmask > int64_t{0})) {
        const auto nm = al_sub(k, int64_t{5}, al_len(k));
        const auto prev = al_get(mp, nm);
        const auto nv = al_if(al_is_null(prev), [&]() { return cmask; }, [&]() { return (prev | cmask); });
        return xa_xao_collect_checked_caps_map(al_tail(ks), globs, al_put(mp, nm, nv));
      } else {
        return xa_xao_collect_checked_caps_map(al_tail(ks), globs, mp);
      }
    } else if ((al_len(k) >= int64_t{8}) && al_equal(al_sub(k, int64_t{0}, int64_t{7}), " ?xcok ")) {
      const auto vhit = xa_sb_get(k, globs);
      const auto cmask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      if (al_is_int(cmask) && (cmask > int64_t{0})) {
        const auto nm = al_sub(k, int64_t{7}, al_len(k));
        const auto prev = al_get(mp, nm);
        const auto nv = (int64_t{65536} | al_if(al_is_null(prev), [&]() { return cmask; }, [&]() { return (prev | cmask); }));
        return xa_xao_collect_checked_caps_map(al_tail(ks), globs, al_put(mp, nm, nv));
      } else {
        return xa_xao_collect_checked_caps_map(al_tail(ks), globs, mp);
      }
    } else {
      return xa_xao_collect_checked_caps_map(al_tail(ks), globs, mp);
    }
  }
}

/// Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization.
[[nodiscard]] AlVal xa_xao_map_to_pairs(auto ks, auto mp, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_xao_map_to_pairs(al_tail(ks), mp, al_cons(al_cons(k, al_get(mp, k)), acc));
  }
}

/// Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs.
[[nodiscard]] AlVal xa_xao_collect_checked_caps(auto ks, auto globs, auto acc) {
  const auto mp = xa_xao_collect_checked_caps_map(ks, globs, AlMap{});
  return xa_xao_map_to_pairs(al_map_keys(mp), mp, acc);
}

/// Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines.
[[nodiscard]] AlVal xa_xao_emit_cap_checked(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    const auto ln = xa_cat5("CAP_CHECKED ", xa_xao_esc(al_head(p)), " ", al_str(al_tail(p)), "\n");
    return xa_xao_emit_cap_checked(al_tail(pairs), al_cons(ln, acc));
  }
}

/// Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees.
[[nodiscard]] AlVal xa_xao_fmt_cap_checked(auto mod, auto acc) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return acc;
  } else {
    const auto pairs = xa_xao_collect_checked_caps(al_map_keys(globs), globs, nullptr);
    if (al_is_null(pairs)) {
      return acc;
    } else {
      return xa_xao_emit_cap_checked(xa_xao_sort_pairs(pairs, nullptr), acc);
    }
  }
}

/// Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals.
[[nodiscard]] AlVal xa_xao_fmt_glob_flag(auto mod, auto key, auto line, auto acc) {
  const auto globs = xa_cmod_xcmglobs(mod);
  const auto hit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(key, globs); });
  if ((!al_is_null(hit)) && al_equal(al_tail(hit), int64_t{1})) {
    return al_cons(line, acc);
  } else {
    return acc;
  }
}

/// Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`.
[[nodiscard]] AlVal xa_xao_format(auto objid, auto initsym, auto tres, auto gres, auto mres, auto cres, auto expnames, auto mod, auto user_text_end) {
  const auto a0 = al_cons(xa_cat3("XAO1 ", objid, "\n"), nullptr);
  const auto a1 = al_cons(xa_cat3("INIT ", initsym, "\n"), a0);
  const auto a2 = al_cons(xa_cat3("TEXT_LEN ", al_str(al_head(tres)), "\n"), a1);
  const auto a3 = al_cons(xa_cat3("TEXT_HEX ", al_nth(int64_t{1}, tres), "\n"), a2);
  const auto a4 = xa_xao_fmt_defs("TEXT_DEF", al_nth(int64_t{2}, tres), a3);
  const auto a5 = xa_xao_fmt_rels("TEXT_REL32", al_nth(int64_t{3}, tres), a4);
  const auto a6 = al_cons(xa_cat3("GDATA_LEN ", al_str(al_head(gres)), "\n"), a5);
  const auto a7 = al_cons(xa_cat3("GDATA_HEX ", al_nth(int64_t{1}, gres), "\n"), a6);
  const auto a8 = xa_xao_fmt_defs("GDATA_DEF", al_nth(int64_t{2}, gres), a7);
  const auto a8b = al_cons(xa_cat3("MDATA_LEN ", al_str(al_head(mres)), "\n"), a8);
  const auto a8c = al_cons(xa_cat3("MDATA_HEX ", al_nth(int64_t{1}, mres), "\n"), a8b);
  const auto a8d = xa_xao_fmt_defs("MDATA_DEF", al_nth(int64_t{2}, mres), a8c);
  const auto a9 = al_cons(xa_cat3("CDATA_LEN ", al_str(al_head(cres)), "\n"), a8d);
  const auto a10 = al_cons(xa_cat3("CDATA_HEX ", al_nth(int64_t{1}, cres), "\n"), a9);
  const auto a11 = xa_xao_fmt_defs("CDATA_DEF", al_nth(int64_t{2}, cres), a10);
  const auto a12 = xa_xao_fmt_rels("CDATA_REL64", al_nth(int64_t{3}, cres), a11);
  const auto a13 = xa_xao_fmt_exports(expnames, mod, a12);
  const auto a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod), mod, a13);
  const auto a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod), mod, a13b);
  const auto a13d = xa_xao_fmt_user_text_end(user_text_end, a13c);
  const auto pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr);
  [[maybe_unused]] const auto _x_th_1 = a13d;
  [[maybe_unused]] const auto _x_th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_xao_fmt_uniq_checked(mod, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_bor_fmt_xao(pubs, mod, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_trmp_fmt_cap_gid(pubs, mod, objid, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_xao_fmt_cap_checked(mod, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_xao_fmt_glob_flag(mod, " ?xe ", "EFF_ESCAPE 1\n", _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_xao_fmt_glob_flag(mod, " ?xi ", "PURE_IND_CALL 1\n", _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons("END\n", _x_th_8);
  return xa_join_rev(_x_th_9);
}

/// Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
/// `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
/// `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
/// private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
[[nodiscard]] AlVal xa_xao_gen_std_refs(auto funs) {
  const auto plp = al_list(al_cons("xa-std-proper-list-p", int64_t{1}));
  if (al_is_null(xa_sb_get("__xa_ref_all_pvec_l", funs))) {
    return plp;
  } else {
    return al_cons(al_cons("xa-pvec-len", int64_t{1}), al_cons(al_cons("xa-pvec-ref", int64_t{2}), plp));
  }
}

/// Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
/// imports as an extern.
[[nodiscard]] AlVal xa_xao_seed_gen_refs(auto refs, auto mod) {
  if (al_is_null(refs)) {
    return mod;
  } else if (!(al_is_null(xa_sb_get(al_head(al_head(refs)), xa_cmod_xcmfuns(mod))))) {
    return xa_xao_seed_gen_refs(al_tail(refs), mod);
  } else {
    return xa_xao_seed_gen_refs(al_tail(refs), xa_xao_seed_externs(al_list(al_head(refs)), mod));
  }
}

/// `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front.
[[nodiscard]] AlVal xa_xao_gen_ref_externs(auto refs, auto local_set, auto extalist) {
  if (al_is_null(refs)) {
    return extalist;
  } else if (!(al_is_null(xa_sb_get(al_head(al_head(refs)), local_set)))) {
    return xa_xao_gen_ref_externs(al_tail(refs), local_set, extalist);
  } else {
    return xa_xao_gen_ref_externs(al_tail(refs), local_set, al_cons(al_head(refs), extalist));
  }
}

/// Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
/// An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
/// mask is recorded under ` ?xb <name>` (cmask may then be 0).
[[nodiscard]] AlVal xa_xao_seed_externs(auto extlist, auto mod) {
  if (al_is_null(extlist)) {
    return mod;
  } else {
    const auto ent = al_head(extlist);
    const auto sym = al_head(ent);
    const auto raw = al_tail(ent);
    const auto ar = al_if(al_is_pair(raw), [&]() { return al_head(raw); }, [&]() { return raw; });
    const auto rest = al_if(al_is_pair(raw), [&]() { return al_tail(raw); }, [&]() { return int64_t{0}; });
    const auto umask = al_if(al_is_pair(rest), [&]() { return al_head(rest); }, [&]() { return rest; });
    const auto crest = al_if(al_is_pair(rest), [&]() { return al_tail(rest); }, [&]() { return int64_t{0}; });
    const auto cmask0 = al_if(al_is_pair(crest), [&]() { return al_head(crest); }, [&]() { return crest; });
    const auto cmask = al_if(al_is_int(cmask0), [&]() { return cmask0; }, [&]() { return int64_t{0}; });
    const auto bmask0 = al_if(al_is_pair(crest), [&]() { return al_tail(crest); }, [&]() { return int64_t{0}; });
    const auto bmask = al_if(al_is_int(bmask0), [&]() { return bmask0; }, [&]() { return int64_t{0}; });
    const auto nm = xa_xao_ext_name(sym);
    if (al_equal(ar, int64_t{-2})) {
      throw std::runtime_error(al_str(al_cat("Pure error: extern mutable globals are not supported: ", nm)));
    } else {
      const auto rec = al_list(int64_t{0}, ar, nullptr, nullptr);
      const auto nfuns = xa_sb_put(nm, rec, xa_cmod_xcmfuns(mod));
      const auto nglobs0 = al_if(((ar > int64_t{0}) && al_is_int(umask) && (umask > int64_t{0})), [&]() { return xa_sb_put(al_cat(" ?xu ", nm), umask, xa_cmod_xcmglobs(mod)); }, [&]() { return xa_cmod_xcmglobs(mod); });
      const auto nglobs1 = xa_sb_put(al_cat(" ?xc ", nm), cmask, nglobs0);
      const auto nglobs = al_if(((ar > int64_t{0}) && (bmask > int64_t{0})), [&]() { return xa_sb_put(al_cat(" ?xb ", nm), bmask, nglobs1); }, [&]() { return nglobs1; });
      const auto mod2 = xa_cmod_upd(mod, al_sym(":funs"), nfuns, al_sym(":globs"), nglobs);
      return xa_xao_seed_externs(al_tail(extlist), mod2);
    }
  }
}

/// Normalize an external symbol or string name to lowercase for XAO extern table lookup.
[[nodiscard]] AlVal xa_xao_ext_name(auto sym) {
  if (al_is_sym(sym)) {
    return al_string_downcase(al_str(sym));
  } else {
    return al_string_downcase(sym);
  }
}

/// Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads.
[[nodiscard]] AlVal xa_zero_bytes_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else if (n >= int64_t{8}) {
    return xa_zero_bytes_loop(al_fx_sub(n, int64_t{8}), al_cons(al_bytes_u64(int64_t{0}), acc));
  } else if (n >= int64_t{4}) {
    return xa_zero_bytes_loop(al_fx_sub(n, int64_t{4}), al_cons(al_bytes_u32(int64_t{0}), acc));
  } else {
    return xa_zero_bytes_loop(al_fx_sub(n, int64_t{1}), al_cons(al_bytes_byte(int64_t{0}), acc));
  }
}

/// Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks.
[[nodiscard]] AlVal xa_pk_bytes_loop(auto val, auto cnt, auto acc) {
  if (cnt <= int64_t{0}) {
    return acc;
  } else if (cnt >= int64_t{4}) {
    return xa_pk_bytes_loop(
      al_shr(val, int64_t{32}),
      al_fx_sub(cnt, int64_t{4}),
      al_cons(al_bytes_u32((val & int64_t{4294967295LL})), acc)
    );
  } else {
    return xa_pk_bytes_loop(
      al_shr(val, int64_t{8}),
      al_fx_sub(cnt, int64_t{1}),
      al_cons(al_bytes_byte((val & int64_t{255})), acc)
    );
  }
}

/// Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order.
// local
[[nodiscard]] AlVal xa_pvec_chunk_bytes_loop(auto pvec, auto plen, auto rvec, auto rlen, auto pi, auto ri, auto acc) {
  if (pi >= plen) {
    return acc;
  } else {
    const auto has_rel = ((ri < rlen) && (pi == al_vec_ref(rvec, ri)));
    const auto v = al_if(al_truthy(has_rel), [&]() { return al_vec_ref(rvec, al_fx_add(ri, int64_t{1})); }, [&]() { return al_vec_ref(pvec, pi); });
    const auto nri = al_if(al_truthy(has_rel), [&]() { return al_fx_add(ri, int64_t{2}); }, [&]() { return ri; });
    const auto acc1 = al_if((v < int64_t{0}), [&]() { return xa_zero_bytes_loop((int64_t{0} - v), acc); }, [&]() { return xa_pk_bytes_loop(v, al_shr(v, int64_t{56}), acc); });
    return xa_pvec_chunk_bytes_loop(pvec, plen, rvec, rlen, al_fx_add(pi, int64_t{1}), nri, acc1);
  }
}

/// Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string.
[[nodiscard]] AlVal xa_chunks_to_bytes_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto ch = al_head(xs);
    if (al_is_str(ch)) {
      return xa_chunks_to_bytes_loop(al_tail(xs), al_cons(ch, acc));
    } else if (al_is_vec(ch)) {
      const auto pvec = al_at_c<0>(ch);
      const auto rvec = al_at_c<1>(ch);
      return xa_chunks_to_bytes_loop(
        al_tail(xs),
        xa_pvec_chunk_bytes_loop(
          pvec,
          al_len(pvec),
          rvec,
          al_len(rvec),
          int64_t{0},
          int64_t{0},
          acc
        )
      );
    } else if (ch < int64_t{0}) {
      return xa_chunks_to_bytes_loop(al_tail(xs), xa_zero_bytes_loop((int64_t{0} - ch), acc));
    } else {
      const auto cnt = al_shr(ch, int64_t{56});
      if (cnt == int64_t{4}) {
        return xa_chunks_to_bytes_loop(
          al_tail(xs),
          al_cons(al_bytes_u32((ch & int64_t{4294967295LL})), acc)
        );
      } else {
        return xa_chunks_to_bytes_loop(al_tail(xs), xa_pk_bytes_loop(ch, cnt, acc));
      }
    }
  }
}

/// Entry point materializing an assembler chunk list into a contiguous raw binary string.
[[nodiscard]] AlVal xa_chunks_to_bytes(auto xs) {
  return xa_chunks_to_bytes_loop(xs, nullptr);
}

/// Lexicographically compare two strings byte-by-byte up to `lim`.
[[nodiscard]] AlVal xa_xao6_str_cmp_loop(auto a, auto b, auto i, auto lim) {
  if (i >= lim) {
    return int64_t{0};
  } else {
    const auto ca = al_at(a, i);
    const auto cb = al_at(b, i);
    if (ca == cb) {
      return xa_xao6_str_cmp_loop(a, b, al_fx_add(i, int64_t{1}), lim);
    } else if (ca < cb) {
      return int64_t{-1};
    } else {
      return int64_t{1};
    }
  }
}

/// Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting.
[[nodiscard]] AlVal xa_xao6_str_lt_(auto a, auto b) {
  const auto la = al_len(a);
  const auto lb = al_len(b);
  const auto lim = al_if((la < lb), [&]() { return la; }, [&]() { return lb; });
  const auto c = xa_xao6_str_cmp_loop(a, b, int64_t{0}, lim);
  if (c == int64_t{0}) {
    return (la < lb);
  } else {
    return (c < int64_t{0});
  }
}

/// Merge two sorted lists of strings in ascending lexicographical order.
[[nodiscard]] XaCompStrList xa_xao6_merge_str(XaCompStrList a, XaCompStrList b, XaCompStrList acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_truthy(xa_xao6_str_lt_(al_head(b), al_head(a)))) {
    return xa_xao6_merge_str(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_xao6_merge_str(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Perform one bottom-up natural merge-sort pass over sorted string runs.
[[nodiscard]] std::vector<XaCompStrList> xa_xao6_merge_str_pass(std::vector<XaCompStrList> runs, std::vector<XaCompStrList> acc) {
  if (al_list_empty(runs)) {
    return al_reverse(acc);
  } else if (al_list_empty(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_xao6_merge_str_pass(
      al_tail(al_tail(runs)),
      al_cons(xa_xao6_merge_str(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Partition a string list into ascending runs for bottom-up natural merge sort.
[[nodiscard]] std::vector<XaCompStrList> xa_xao6_runs_str(XaCompStrList xs, XaCompStrList cur_rev, std::vector<XaCompStrList> runs) {
  if (al_is_null(xs)) {
    return al_reverse(al_if(al_is_null(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
  } else {
    const auto x = al_head(xs);
    if (al_is_null(cur_rev) || (!(al_truthy(xa_xao6_str_lt_(x, al_head(cur_rev)))))) {
      return xa_xao6_runs_str(al_tail(xs), al_cons(x, cur_rev), runs);
    } else {
      return xa_xao6_runs_str(al_tail(xs), al_list(x), al_cons(al_reverse(cur_rev), runs));
    }
  }
}

/// Repeatedly merge string runs until a single sorted list remains.
[[nodiscard]] XaCompStrList xa_xao6_msort_str_runs(std::vector<XaCompStrList> runs) {
  if (al_list_empty(runs)) {
    return nullptr;
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_xao6_msort_str_runs(xa_xao6_merge_str_pass(runs, {}));
  }
}

/// Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps.
[[nodiscard]] XaCompStrList xa_xao6_sort_str_list(XaCompStrList xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_xao6_msort_str_runs(xa_xao6_runs_str(xs, nullptr, {}));
  }
}

/// Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`.
template <typename V = AlVal>
[[nodiscard]] XaCompFxAlist<V> xa_xao6_merge_fx(XaCompFxAlist<V> a, XaCompFxAlist<V> b, XaCompFxAlist<V> acc) {
  if (al_is_null(a)) {
    return xa_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xa_rev_prepend(acc, a);
  } else if (al_head(al_head(b)) < al_head(al_head(a))) {
    return xa_xao6_merge_fx(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_xao6_merge_fx(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Perform one pairwise merge pass over sorted fixnum-keyed runs.
template <typename V = AlVal>
[[nodiscard]] std::vector<AlVal> xa_xao6_merge_fx_pass(std::vector<XaCompFxAlist<V>> runs, std::vector<XaCompFxAlist<V>> acc) {
  const std::vector<AlVal> result = [&]() -> std::vector<AlVal> {
    if (al_list_empty(runs)) {
      return al_reverse(acc);
    } else if (al_list_empty(al_tail(runs))) {
      return al_reverse(al_cons(al_head(runs), acc));
    } else {
      return xa_xao6_merge_fx_pass(
        al_tail(al_tail(runs)),
        al_cons(xa_xao6_merge_fx(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
      );
    }
  }();
  al_assert(al_truthy(xa_comp_fx_alist(v)), "ensures");
  return result;
}

/// Split a fixnum-keyed pair list into ascending runs for natural merge sort.
template <typename V = AlVal>
[[nodiscard]] std::vector<AlVal> xa_xao6_runs_fx(XaCompFxAlist<V> xs, XaCompFxAlist<V> cur_rev, std::vector<XaCompFxAlist<V>> runs) {
  const std::vector<AlVal> result = [&]() -> std::vector<AlVal> {
    if (al_is_null(xs)) {
      return al_reverse(al_if(al_is_null(cur_rev), [&]() { return runs; }, [&]() { return al_cons(al_reverse(cur_rev), runs); }));
    } else {
      const auto x = al_head(xs);
      if (al_is_null(cur_rev) || (al_head(x) >= al_head(al_head(cur_rev)))) {
        return xa_xao6_runs_fx(al_tail(xs), al_cons(x, cur_rev), runs);
      } else {
        return xa_xao6_runs_fx(al_tail(xs), al_list(x), al_cons(al_reverse(cur_rev), runs));
      }
    }
  }();
  al_assert(al_truthy(xa_comp_fx_alist(v)), "ensures");
  return result;
}

/// Iteratively merge fixnum-keyed runs until one sorted list remains.
template <typename V = AlVal>
[[nodiscard]] XaCompFxAlist<V> xa_xao6_msort_fx_runs(std::vector<XaCompFxAlist<V>> runs) {
  if (al_list_empty(runs)) {
    return nullptr;
  } else if (al_list_empty(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_xao6_msort_fx_runs(xa_xao6_merge_fx_pass(runs, {}));
  }
}

/// Sort relocation pairs ascending by byte offset via natural merge sort.
template <typename V = AlVal>
[[nodiscard]] XaCompFxAlist<V> xa_xao6_sort_by_car_fx(XaCompFxAlist<V> xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_xao6_msort_fx_runs(xa_xao6_runs_fx(xs, nullptr, {}));
  }
}

/// Detect whether a `.text` symbol table defines `_start` (identifying the runtime object).
[[nodiscard]] AlVal xa_xao6_has_start_def(auto defs) {
  if (al_is_null(defs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(defs)), "_start")) {
    return true;
  } else {
    return xa_xao6_has_start_def(al_tail(defs));
  }
}

/// Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`.
[[nodiscard]] AlVal xa_xao6_obj_has_local_pfx(auto obj_id) {
  const auto n = al_len(obj_id);
  return ((n >= int64_t{3}) &&
    (!(al_equal(obj_id, "_runtime"))) &&
    (al_at_c<0>(obj_id) == int64_t{111}) &&
    (al_at(obj_id, al_fx_sub(n, int64_t{1})) == int64_t{95}));
}

/// Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label).
[[nodiscard]] AlVal xa_xao6_is_private_sym(auto sym, auto obj_id, auto has_pfx, auto is_text) {
  return al_or(
    al_and(has_pfx, [&]() -> AlVal { return al_string_eq_at(sym, int64_t{0}, obj_id); }),
    [&]() -> AlVal {
      return al_and(is_text, [&]() -> AlVal { return al_string_eq_at(sym, int64_t{0}, "xbody:"); });
    }
  );
}

/// Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`.
[[nodiscard]] AlVal xa_xao6_split_defs_loop(auto defs, auto obj_id, auto has_pfx, auto sec, auto sec_len, auto loc_map, auto gacc) {
  if (al_is_null(defs)) {
    return al_cons(al_if(al_is_null(gacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(gacc)); }), loc_map);
  } else {
    const auto d = al_head(defs);
    const auto sym = al_head(d);
    const auto off = al_tail(d);
    if ((off < int64_t{0}) ||
      (off > sec_len) ||
      (off >= int64_t{536870912}) ||
      (((sec == int64_t{1}) || (sec == int64_t{2})) && (sec_len == int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("Object ", al_cat(obj_id, al_cat(": def ", al_cat(sym, al_cat(" offset ", al_cat(al_str(off), " out of range"))))))));
    } else if (al_truthy(xa_xao6_is_private_sym(sym, obj_id, has_pfx, (sec == int64_t{0})))) {
      const auto code = (int64_t{2147483648LL} | (al_shl(sec, int64_t{29}) | off));
      return xa_xao6_split_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        sec,
        sec_len,
        al_put(loc_map, sym, code),
        gacc
      );
    } else {
      return xa_xao6_split_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        sec,
        sec_len,
        loc_map,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), gacc)))
      );
    }
  }
}

/// Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs.
[[nodiscard]] AlVal xa_xao6_split_cdata_defs_loop(auto defs, auto obj_id, auto has_pfx, auto clen, auto loc_map, auto xclo_map, auto gacc, auto xacc) {
  if (al_is_null(defs)) {
    return al_list(
      al_if(al_is_null(gacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(gacc)); }),
      al_if(al_is_null(xacc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(xacc)); }),
      loc_map,
      xclo_map
    );
  } else {
    const auto d = al_head(defs);
    const auto sym = al_head(d);
    const auto off = al_tail(d);
    if ((off < int64_t{0}) || (off > clen) || (off >= int64_t{536870912}) || (clen == int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Object ", al_cat(obj_id, al_cat(": CDATA_DEF ", al_cat(sym, al_cat(" offset ", al_cat(al_str(off), " out of range"))))))));
    } else if (al_truthy(xa_xao6_is_private_sym(sym, obj_id, has_pfx, nullptr))) {
      const auto code = (int64_t{2147483648LL} | (int64_t{1610612736} | off));
      return xa_xao6_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        al_put(loc_map, sym, code),
        xclo_map,
        gacc,
        xacc
      );
    } else if ((al_len(sym) >= int64_t{5}) && al_string_eq_at(sym, int64_t{0}, "xclo:")) {
      return xa_xao6_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        loc_map,
        al_put(xclo_map, sym, off),
        gacc,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), xacc)))
      );
    } else {
      return xa_xao6_split_cdata_defs_loop(
        al_tail(defs),
        obj_id,
        has_pfx,
        clen,
        loc_map,
        xclo_map,
        al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(off), gacc))),
        xacc
      );
    }
  }
}

/// Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3).
[[nodiscard]] AlVal xa_xao6_a64_rel_kind(auto tag) {
  if (al_equal(tag, "TEXT_REL_A64_CALL26")) {
    return int64_t{0};
  } else if (al_equal(tag, "TEXT_REL_A64_JUMP26")) {
    return int64_t{1};
  } else if (al_equal(tag, "TEXT_REL_A64_ADR21")) {
    return int64_t{2};
  } else if (al_equal(tag, "TEXT_REL_A64_ABS64")) {
    return int64_t{3};
  } else {
    throw std::runtime_error(al_str(al_cat("Unknown AArch64 reloc tag: ", tag)));
  }
}

/// Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`.
[[nodiscard]] AlVal xa_xao6_pack_a64_trels(auto rels, auto acc) {
  if (al_is_null(rels)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(rels);
    const auto kind = xa_xao6_a64_rel_kind(al_nth(int64_t{0}, r));
    const auto off = al_nth(int64_t{1}, r);
    const auto sym = al_nth(int64_t{2}, r);
    if ((off >= int64_t{0}) &&
      (off < int64_t{536870912}) &&
      ((kind == int64_t{3}) || ((off & int64_t{3}) == int64_t{0}))) {
      return xa_xao6_pack_a64_trels(
        al_tail(rels),
        al_cons(al_cons((al_shl(kind, int64_t{29}) | off), sym), acc)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Malformed AArch64 XAO7 text reloc offset: ", al_str(off))));
    }
  }
}

/// Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`.
[[nodiscard]] AlVal xa_xao6_intern_rels_loop(auto rels, auto loc_map, auto smap, auto srev, auto cnt, auto out) {
  if (al_is_null(rels)) {
    return al_list(al_reverse(out), smap, srev, cnt);
  } else {
    const auto r = al_head(rels);
    const auto off = al_head(r);
    const auto sym = al_tail(r);
    const auto lv = al_get(loc_map, sym);
    if (al_truthy(lv)) {
      return xa_xao6_intern_rels_loop(
        al_tail(rels),
        loc_map,
        smap,
        srev,
        cnt,
        al_cons(al_cons(off, lv), out)
      );
    } else {
      const auto sv = al_get(smap, sym);
      if (al_truthy(sv)) {
        return xa_xao6_intern_rels_loop(
          al_tail(rels),
          loc_map,
          smap,
          srev,
          cnt,
          al_cons(al_cons(off, sv), out)
        );
      } else {
        return xa_xao6_intern_rels_loop(
          al_tail(rels),
          loc_map,
          al_put(smap, sym, cnt),
          al_cons(sym, srev),
          al_fx_add(cnt, int64_t{1}),
          al_cons(al_cons(off, cnt), out)
        );
      }
    }
  }
}

/// Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records.
[[nodiscard]] AlVal xa_xao6_pack_rel_pairs_loop(auto rps, auto acc) {
  if (al_is_null(rps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto p = al_head(rps);
    return xa_xao6_pack_rel_pairs_loop(
      al_tail(rps),
      al_cons(al_bytes_u32(al_tail(p)), al_cons(al_bytes_u32(al_head(p)), acc))
    );
  }
}

/// Sort x86-64 relocations by offset and serialize them into `XAO7` binary format.
[[nodiscard]] AlVal xa_xao6_pack_rel_pairs(auto rps) {
  if (al_is_null(rps)) {
    return "";
  } else {
    return xa_xao6_pack_rel_pairs_loop(xa_xao6_sort_by_car_fx(rps), nullptr);
  }
}

/// Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key.
[[nodiscard]] AlVal xa_xao6_tag_off29(auto rps, auto acc) {
  if (al_is_null(rps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(rps);
    return xa_xao6_tag_off29(
      al_tail(rps),
      al_cons(al_cons((al_head(p) & int64_t{536870911}), p), acc)
    );
  }
}

/// Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations.
[[nodiscard]] AlVal xa_xao6_untag_rel_pairs(auto tagged, auto acc) {
  if (al_is_null(tagged)) {
    return al_reverse(acc);
  } else {
    return xa_xao6_untag_rel_pairs(al_tail(tagged), al_cons(al_tail(al_head(tagged)), acc));
  }
}

/// Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format.
[[nodiscard]] AlVal xa_xao6_pack_rel_pairs_a64(auto rps) {
  if (al_is_null(rps)) {
    return "";
  } else {
    return xa_xao6_pack_rel_pairs_loop(
      xa_xao6_untag_rel_pairs(
        xa_xao6_sort_by_car_fx(xa_xao6_tag_off29(rps, nullptr)),
        nullptr
      ),
      nullptr
    );
  }
}

/// Serialize the deduplicated external relocation symbol table as length-prefixed binary strings.
[[nodiscard]] AlVal xa_xao6_pack_syms_loop(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = al_head(syms);
    return xa_xao6_pack_syms_loop(al_tail(syms), al_cons(s, al_cons(al_bytes_u32(al_len(s)), acc)));
  }
}

/// Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible.
[[nodiscard]] AlVal xa_xao6_pack_exports_loop(auto names, auto mod, auto loc_map, auto xclo_map, auto acc) {
  if (al_is_null(names)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto fn = al_head(names);
    const auto frec = al_tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto ar = al_nth(int64_t{1}, frec);
    const auto clo = xa_clo_lbl_of(fid, fn, mod);
    const auto cstr = xa_obj_sym("xen_", fid, mod);
    const auto a0 = al_cons(fn, al_cons(al_bytes_u32(al_len(fn)), acc));
    const auto xoff = al_get(xclo_map, clo);
    const auto a1 = al_if(al_truthy(xoff), [&]() { return al_cons(al_bytes_u32(xoff), a0); }, [&]() { return al_cons(clo, al_cons(al_bytes_u32(al_len(clo)), al_cons(al_bytes_u32(int64_t{4294967295LL}), a0))); });
    const auto lv = al_get(loc_map, cstr);
    if (al_truthy(lv) && ((al_shr(lv, int64_t{29}) & int64_t{3}) == int64_t{3})) {
      const auto coff = (lv & int64_t{536870911});
      return xa_xao6_pack_exports_loop(
        al_tail(names),
        mod,
        loc_map,
        xclo_map,
        al_cons(al_bytes_u32(ar), al_cons(al_bytes_u32(coff), a1))
      );
    } else {
      return xa_xao6_pack_exports_loop(
        al_tail(names),
        mod,
        loc_map,
        xclo_map,
        al_cons(al_bytes_u32(ar), al_cons(cstr, al_cons(al_bytes_u32(al_len(cstr)), al_cons(al_bytes_u32(int64_t{4294967295LL}), a1))))
      );
    }
  }
}

/// Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records.
[[nodiscard]] std::string xa_xao6_pack_u64_map_loop(XaCompStrList keys, XaCompU64Map mp, XaCompStrList acc) {
  if (al_is_null(keys)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else {
    const auto k = al_head(keys);
    return xa_xao6_pack_u64_map_loop(
      al_tail(keys),
      mp,
      al_cons(al_bytes_u64(al_get(mp, k)), al_cons(k, al_cons(al_bytes_u32(al_len(k)), acc)))
    );
  }
}

/// Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections.
[[nodiscard]] std::string xa_xao6_pack_u64_map(XaCompU64Map mp) {
  const auto keys = al_map_keys(mp);
  if (al_list_empty(keys)) {
    return "";
  } else {
    return xa_xao6_pack_u64_map_loop(xa_xao6_sort_str_list(keys), mp, nullptr);
  }
}

/// Collect exported functions' unique-parameter bitmasks into a map for `XAO7`.
[[nodiscard]] AlVal xa_xao6_collect_uexp(auto names, auto utbl, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto uhit = [&]() -> AlVal {
      if (al_is_null(utbl)) {
        return nullptr;
      } else {
        const auto h1 = xa_sb_get(fname, utbl);
        if (al_is_null(h1)) {
          return xa_sb_get(al_string_downcase(fname), utbl);
        } else {
          return h1;
        }
      }
    }();
    if (al_is_null(uhit) || al_is_null(al_tail(uhit))) {
      return xa_xao6_collect_uexp(al_tail(names), utbl, acc);
    } else {
      const auto umask = xa_xao_pu_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0});
      return xa_xao6_collect_uexp(
        al_tail(names),
        utbl,
        al_if((umask > int64_t{0}), [&]() { return al_put(acc, al_string_downcase(fname), umask); }, [&]() { return acc; })
      );
    }
  }
}

/// Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization.
template <typename V = AlVal>
[[nodiscard]] std::unordered_map<std::string, V> xa_xao6_pairs_to_map(XaCompStrAlist<V> pairs, std::unordered_map<std::string, V> mp) {
  if (al_is_null(pairs)) {
    return mp;
  } else {
    const auto p = al_head(pairs);
    return xa_xao6_pairs_to_map(
      al_tail(pairs),
      al_put(mp, al_string_downcase(al_head(p)), al_tail(p))
    );
  }
}

/// Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`.
[[nodiscard]] AlVal xa_xao6_collect_uchk(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return AlMap{};
  } else {
    return xa_xao6_pairs_to_map(
      xa_xao_collect_checked_uniq(al_map_keys(globs), globs, nullptr),
      AlMap{}
    );
  }
}

/// Collect exported functions' required capability bitmasks into a map for `XAO7`.
[[nodiscard]] AlVal xa_xao6_collect_cexp(auto names, auto mod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto low = al_string_downcase(fname);
    const auto globs = xa_cmod_xcmglobs(mod);
    const auto xhit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_cat(" ?xf ", low), globs); });
    const auto xmask = al_if(al_is_null(xhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(xhit); });
    const auto fchit = xa_sb_get(fname, xa_cmod_fncaps(mod));
    const auto dcaps = al_if((al_is_null(fchit) || al_is_null(al_tail(fchit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(fchit)); });
    const auto cmask = (xmask | xa_caps_to_mask(dcaps));
    return xa_xao6_collect_cexp(
      al_tail(names),
      mod,
      al_if((cmask > int64_t{0}), [&]() { return al_put(acc, low, cmask); }, [&]() { return acc; })
    );
  }
}

/// Collect caller-checked extern capability bitmasks into a map for `XAO7`.
[[nodiscard]] AlVal xa_xao6_collect_cchk(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return AlMap{};
  } else {
    return xa_xao6_pairs_to_map(
      xa_xao_collect_checked_caps(al_map_keys(globs), globs, nullptr),
      AlMap{}
    );
  }
}

/// Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map.
[[nodiscard]] AlVal xa_xao6_glob_flag_p(auto mod, auto key) {
  const auto globs = xa_cmod_xcmglobs(mod);
  const auto hit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(key, globs); });
  return ((!al_is_null(hit)) && al_equal(al_tail(hit), int64_t{1}));
}

/// Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing.
[[nodiscard]] AlVal xa_xao7_build_cdata_map(auto defs, auto mp) {
  if (al_is_null(defs)) {
    return mp;
  } else {
    const auto d = al_head(defs);
    return xa_xao7_build_cdata_map(al_tail(defs), al_put(mp, al_head(d), al_tail(d)));
  }
}

/// Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name.
[[nodiscard]] AlVal xa_xao7_pack_btbl_field(auto sym, auto cmap, auto clen, auto need, auto acc) {
  const auto off = al_get(cmap, sym);
  if (!al_is_null(off)) {
    if ((off >= int64_t{0}) && (al_fx_add(off, need) <= clen)) {
      return al_cons(al_bytes_u32(off), acc);
    } else {
      throw std::runtime_error(al_str(al_cat("Malformed XAO7 BTBL local .cdata offset: ", sym)));
    }
  } else {
    return al_cons(sym, al_cons(al_bytes_u32(al_len(sym)), al_cons(al_bytes_u32(int64_t{4294967295LL}), acc)));
  }
}

/// Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks.
[[nodiscard]] AlVal xa_xao7_pack_btbl_funs(auto names, auto mod, auto cmap, auto clen, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto frec = al_tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)));
    const auto fid = al_head(frec);
    const auto clbl = xa_clo_lbl_of(fid, fname, mod);
    const auto elbl = xa_obj_sym("xen_", fid, mod);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, int64_t{16}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, int64_t{1}, _x_th_2);
    return xa_xao7_pack_btbl_funs(al_tail(names), mod, cmap, clen, _x_th_3);
  }
}

/// Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks.
[[nodiscard]] AlVal xa_xao7_pack_btbl_lams(auto items, auto mod, auto cmap, auto clen, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) &&
      al_equal(al_head(it), int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it))) {
      const auto clbl = al_nth(int64_t{1}, it);
      const auto fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod));
      if (al_is_null(fid)) {
        return xa_xao7_pack_btbl_lams(al_tail(items), mod, cmap, clen, acc);
      } else {
        const auto elbl = xa_obj_sym("xen_", fid, mod);
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, int64_t{16}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, int64_t{1}, _x_th_2);
        return xa_xao7_pack_btbl_lams(al_tail(items), mod, cmap, clen, _x_th_3);
      }
    } else {
      return xa_xao7_pack_btbl_lams(al_tail(items), mod, cmap, clen, acc);
    }
  }
}

/// Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps).
[[nodiscard]] AlVal xa_xao7_format(auto objid, auto initsym, auto is_rt, auto tres, auto gres, auto mres, auto cres, auto expnames, auto mod, auto is_a64, auto user_text_end) {
  const auto tb = al_nth(int64_t{1}, tres);
  const auto tdefs = al_nth(int64_t{2}, tres);
  const auto trels0 = al_nth(int64_t{3}, tres);
  const auto gb = al_nth(int64_t{1}, gres);
  const auto gdefs = al_nth(int64_t{2}, gres);
  const auto mb = al_nth(int64_t{1}, mres);
  const auto mdefs = al_nth(int64_t{2}, mres);
  const auto cb = al_nth(int64_t{1}, cres);
  const auto cdefs = al_nth(int64_t{2}, cres);
  const auto crels = al_nth(int64_t{3}, cres);
  const auto rt = al_or(
    is_rt,
    [&]() -> AlVal {
      return al_or(
        al_equal(objid, "_runtime"),
        [&]() -> AlVal {
          return al_or(
            al_equal(objid, "rt"),
            [&]() -> AlVal {
              return al_or(al_equal(objid, "runtime"), [&]() -> AlVal { return xa_xao6_has_start_def(tdefs); });
            }
          );
        }
      );
    }
  );
  const auto has_pfx = al_and((!al_truthy(rt)), [&]() -> AlVal { return xa_xao6_obj_has_local_pfx(objid); });
  const auto td_pr = xa_xao6_split_defs_loop(tdefs, objid, has_pfx, int64_t{0}, al_len(tb), AlMap{}, nullptr);
  const auto gd_pr = xa_xao6_split_defs_loop(
    gdefs,
    objid,
    has_pfx,
    int64_t{1},
    al_len(gb),
    al_tail(td_pr),
    nullptr
  );
  const auto md_pr = xa_xao6_split_defs_loop(
    mdefs,
    objid,
    has_pfx,
    int64_t{2},
    al_len(mb),
    al_tail(gd_pr),
    nullptr
  );
  const auto cd_res = xa_xao6_split_cdata_defs_loop(
    cdefs,
    objid,
    has_pfx,
    al_len(cb),
    al_tail(md_pr),
    AlMap{},
    nullptr,
    nullptr
  );
  const auto lm4 = al_nth(int64_t{2}, cd_res);
  const auto xclo_map = al_nth(int64_t{3}, cd_res);
  const auto trels = al_if(al_truthy(is_a64), [&]() { return xa_xao6_pack_a64_trels(trels0, nullptr); }, [&]() { return trels0; });
  const auto ir1 = xa_xao6_intern_rels_loop(trels, lm4, AlMap{}, nullptr, int64_t{0}, nullptr);
  const auto ir2 = xa_xao6_intern_rels_loop(
    crels,
    lm4,
    al_nth(int64_t{1}, ir1),
    al_nth(int64_t{2}, ir1),
    al_nth(int64_t{3}, ir1),
    nullptr
  );
  const auto tr_bin = al_if(al_truthy(is_a64), [&]() { return xa_xao6_pack_rel_pairs_a64(al_nth(int64_t{0}, ir1)); }, [&]() { return xa_xao6_pack_rel_pairs(al_nth(int64_t{0}, ir1)); });
  const auto cr_bin = xa_xao6_pack_rel_pairs(al_nth(int64_t{0}, ir2));
  const auto srev2 = al_nth(int64_t{2}, ir2);
  const auto rs_bin = al_if(al_is_null(srev2), [&]() { return ""; }, [&]() { return xa_xao6_pack_syms_loop(al_reverse(srev2), nullptr); });
  const auto ex_bin = al_if(al_is_null(expnames), [&]() { return ""; }, [&]() { return xa_xao6_pack_exports_loop(expnames, mod, lm4, xclo_map, nullptr); });
  const auto cmap = xa_xao7_build_cdata_map(cdefs, AlMap{});
  const auto bt_acc0 = xa_xao7_pack_btbl_funs(xa_cmod_xcmfunord(mod), mod, cmap, al_len(cb), nullptr);
  const auto bt_acc1 = xa_xao7_pack_btbl_lams(xa_cmod_xcmdata(mod), mod, cmap, al_len(cb), bt_acc0);
  const auto bt_bin = al_if(al_is_null(bt_acc1), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(bt_acc1)); });
  const auto ute_u32 = al_if(al_is_null(user_text_end), [&]() { return int64_t{4294967295LL}; }, [&]() { return user_text_end; });
  const auto td_bin = al_head(td_pr);
  const auto gd_bin = al_head(gd_pr);
  const auto md_bin = al_head(md_pr);
  const auto cd_bin = al_nth(int64_t{0}, cd_res);
  const auto xc_bin = al_nth(int64_t{1}, cd_res);
  const auto pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr);
  const auto ue_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uexp(pubs, xa_cmod_utbl(mod), AlMap{}));
  const auto uc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uchk(mod));
  const auto ce_bin = xa_xao6_pack_u64_map(xa_trmp_cexp_gid(pubs, mod, objid));
  const auto cc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_cchk(mod));
  const auto be_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod), nullptr), AlMap{}));
  const auto bc_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_mod_bchk(mod), AlMap{}));
  const auto is8 = ((al_len(be_bin) > int64_t{0}) || (al_len(bc_bin) > int64_t{0}));
  const auto eff_esc = xa_xao6_glob_flag_p(mod, " ?xe ");
  const auto pure_ind = xa_xao6_glob_flag_p(mod, " ?xi ");
  const auto init_s = al_if(al_truthy(initsym), [&]() { return initsym; }, [&]() { return ""; });
  const auto flags = ((al_truthy(rt) ? int64_t{1} : int64_t{0}) | ((al_truthy(initsym) ? int64_t{2} : int64_t{0}) | ((al_truthy(eff_esc) ? int64_t{4} : int64_t{0}) | ((al_truthy(pure_ind) ? int64_t{8} : int64_t{0}) | (al_truthy(is_a64) ? int64_t{16} : int64_t{0})))));
  return al_bytes_concat(al_list(
    (al_truthy(is8) ? "XAO8" : "XAO7"),
    al_bytes_u32(flags),
    al_bytes_u32(al_len(objid)),
    al_bytes_u32(al_len(init_s)),
    al_bytes_u32(al_len(tb)),
    al_bytes_u32(al_len(gb)),
    al_bytes_u32(al_len(mb)),
    al_bytes_u32(al_len(cb)),
    al_bytes_u32(al_len(td_bin)),
    al_bytes_u32(al_len(gd_bin)),
    al_bytes_u32(al_len(md_bin)),
    al_bytes_u32(al_len(cd_bin)),
    al_bytes_u32(al_len(tr_bin)),
    al_bytes_u32(al_len(cr_bin)),
    al_bytes_u32(al_len(rs_bin)),
    al_bytes_u32(al_len(ex_bin)),
    al_bytes_u32(al_len(xc_bin)),
    al_bytes_u32(al_len(ue_bin)),
    al_bytes_u32(al_len(uc_bin)),
    al_bytes_u32(al_len(ce_bin)),
    al_bytes_u32(al_len(cc_bin)),
    al_bytes_u32(al_len(bt_bin)),
    al_if(al_truthy(is8), [&]() { return al_bytes_concat(al_list(al_bytes_u32(al_len(be_bin)), al_bytes_u32(al_len(bc_bin)))); }, [&]() { return ""; }),
    al_bytes_u32(ute_u32),
    objid,
    init_s,
    tb,
    gb,
    mb,
    cb,
    td_bin,
    gd_bin,
    md_bin,
    cd_bin,
    tr_bin,
    cr_bin,
    rs_bin,
    ex_bin,
    xc_bin,
    ue_bin,
    uc_bin,
    ce_bin,
    cc_bin,
    bt_bin,
    be_bin,
    bc_bin
  ));
}

/// Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders).
[[nodiscard]] AlVal xa_xao_mv_bnd_names(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bnds);
    if (al_is_sym(b) && (!al_is_null(b))) {
      return xa_xao_mv_bnd_names(al_tail(bnds), al_cons(b, acc));
    } else if (al_is_pair(b) && al_is_sym(al_head(b)) && (!al_is_null(al_head(b)))) {
      return xa_xao_mv_bnd_names(al_tail(bnds), al_cons(al_head(b), acc));
    } else {
      return xa_xao_mv_bnd_names(al_tail(bnds), acc);
    }
  }
}

/// Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping.
[[nodiscard]] AlVal xa_xao_mk_eta_params(auto idx, auto n, auto acc) {
  if (idx >= n) {
    return al_reverse(acc);
  } else {
    return xa_xao_mk_eta_params(
      (idx + int64_t{1}),
      n,
      al_cons(al_sym(al_cat("__xa_ep", al_str(idx))), acc)
    );
  }
}

/// Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none.
[[nodiscard]] AlVal xa_xao_effpoly_param_mask(auto rawps, auto anyp, auto acc) {
  if (al_is_null(rawps)) {
    if (al_truthy(anyp)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto ef = xa_fncap_rawt_fn_eff(al_head(rawps));
    const auto isep = ((!al_is_null(ef)) &&
      ((al_nth(int64_t{1}, ef) > int64_t{0}) || (!(al_is_null(al_nth(int64_t{2}, ef))))));
    return xa_xao_effpoly_param_mask(
      al_tail(rawps),
      al_or(anyp, [&]() -> AlVal { return isep; }),
      al_cons(isep, acc)
    );
  }
}

/// Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern).
[[nodiscard]] AlVal xa_xao_fn_cap_mask(auto nm, auto globs) {
  const auto low = al_string_downcase(nm);
  const auto lh = xa_sb_get(al_cat(" ?xf ", low), globs);
  if (!al_is_null(lh)) {
    return al_tail(lh);
  } else {
    const auto xh = xa_fncap_ext_lookup(nm, globs);
    if (al_is_null(xh)) {
      return int64_t{0};
    } else {
      return al_tail(xh);
    }
  }
}

/// Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible.
[[nodiscard]] AlVal xa_xao_eff_fn_arity(auto arg, auto shad, auto funs, auto globs) {
  if (al_is_null(al_is_sym(arg)) || al_is_null(arg) || al_eq(arg, true)) {
    return int64_t{-1};
  } else {
    const auto nm = al_str(arg);
    const auto low = al_string_downcase(nm);
    if (al_truthy(xa_sb_has_p(nm, shad)) || al_truthy(xa_sb_has_p(low, shad))) {
      return int64_t{-1};
    } else {
      const auto frec = [&]() -> AlVal {
        const auto h = xa_sb_get_val(nm, funs);
        if (al_is_null(h)) {
          return xa_sb_get_val(low, funs);
        } else {
          return h;
        }
      }();
      if (al_is_null(frec) ||
        al_is_null(al_is_int(al_nth(int64_t{1}, frec))) ||
        (al_nth(int64_t{1}, frec) < int64_t{0})) {
        return int64_t{-1};
      } else if (xa_xao_fn_cap_mask(nm, globs) > int64_t{0}) {
        return al_nth(int64_t{1}, frec);
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`.
[[nodiscard]] AlVal xa_xao_eta_wrap_fn(auto arg, auto shad, auto funs, auto globs) {
  const auto ar = xa_xao_eff_fn_arity(arg, shad, funs, globs);
  if (ar >= int64_t{0}) {
    const auto ps = xa_xao_mk_eta_params(int64_t{0}, ar, nullptr);
    return al_list(al_sym("lambda"), ps, al_cons(arg, ps));
  } else {
    return arg;
  }
}

/// Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`.
[[nodiscard]] AlVal xa_xao_eta_wrap_call_args(auto args, auto epmask, auto shad, auto funs, auto globs, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto isep = al_and(al_is_pair(epmask), [&]() -> AlVal { return al_head(epmask); });
    const auto na = al_if(al_truthy(isep), [&]() { return xa_xao_eta_wrap_fn(a, shad, funs, globs); }, [&]() { return a; });
    return xa_xao_eta_wrap_call_args(
      al_tail(args),
      al_if(al_is_pair(epmask), [&]() { return al_tail(epmask); }, [&]() { return nullptr; }),
      shad,
      funs,
      globs,
      al_cons(na, acc)
    );
  }
}

/// Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched).
[[nodiscard]] AlVal xa_xao_eta_wrap_apply_args(auto args, auto npos, auto epmask, auto shad, auto funs, auto globs, auto acc) {
  if (al_is_null(args) || (npos <= int64_t{0})) {
    return xa_rev_prepend(acc, args);
  } else {
    const auto a = al_head(args);
    const auto isep = al_and(al_is_pair(epmask), [&]() -> AlVal { return al_head(epmask); });
    const auto na = al_if(al_truthy(isep), [&]() { return xa_xao_eta_wrap_fn(a, shad, funs, globs); }, [&]() { return a; });
    return xa_xao_eta_wrap_apply_args(
      al_tail(args),
      (npos - int64_t{1}),
      al_if(al_is_pair(epmask), [&]() { return al_tail(epmask); }, [&]() { return nullptr; }),
      shad,
      funs,
      globs,
      al_cons(na, acc)
    );
  }
}

/// Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`).
[[nodiscard]] AlVal xa_xao_callee_eff_mask(auto cname, auto nargs, auto is_apply, auto shad, auto stypes) {
  const auto low = al_string_downcase(cname);
  if (al_truthy(xa_sb_has_p(cname, shad)) ||
    al_truthy(xa_sb_has_p(low, shad)) ||
    al_is_null(stypes)) {
    return nullptr;
  } else {
    const auto gh = xa_sb_get_val(al_cat(" ?gfn:", low), stypes);
    if ((!al_is_null(gh)) &&
      al_truthy((al_truthy(is_apply) ? (nargs <= xa_list_len(al_head(gh))) : al_equal(nargs, xa_list_len(al_head(gh)))))) {
      return xa_xao_effpoly_param_mask(al_head(gh), nullptr, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units.
[[nodiscard]] AlVal xa_xao_eta_eval(auto expr, auto shad, auto funs, auto globs, auto stypes, auto kstk) {
  if (al_is_null(al_is_pair(expr))) {
    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_xao_eta_eval(
        hd,
        shad,
        funs,
        globs,
        stypes,
        al_cons(al_list(int64_t{0}, shad, nullptr, args, nullptr), kstk)
      );
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
      } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
        if (al_is_null(al_is_pair(args)) ||
          al_is_null(al_is_pair(al_tail(args))) ||
          al_is_null(xa_proper_list_p(al_head(args)))) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          const auto bnds = al_head(args);
          const auto bnames = xa_o2_let_bnd_names(bnds, nullptr);
          const auto nshad = xa_sym_set_add_list(bnames, shad);
          if (al_is_null(bnds)) {
            return xa_xao_eta_eval(
              al_head(al_tail(args)),
              nshad,
              funs,
              globs,
              stypes,
              al_cons(al_list(int64_t{2}, hd, nullptr, nshad, nullptr, al_tail(al_tail(args))), kstk)
            );
          } else {
            const auto b0 = al_head(bnds);
            if (al_is_pair(b0) && al_is_pair(al_tail(b0))) {
              return xa_xao_eta_eval(
                al_nth(int64_t{1}, b0),
                shad,
                funs,
                globs,
                stypes,
                al_cons(al_list(
                  int64_t{1},
                  hd,
                  nullptr,
                  al_head(b0),
                  al_tail(bnds),
                  shad,
                  nshad,
                  al_tail(args),
                  nullptr
                ), kstk)
              );
            } else {
              return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
            }
          }
        }
      } else if (al_equal(hn, "let*")) {
        if (al_is_null(al_is_pair(args)) ||
          al_is_null(al_is_pair(al_tail(args))) ||
          al_is_null(xa_proper_list_p(al_head(args)))) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          const auto bnds = al_head(args);
          if (al_is_null(bnds)) {
            return xa_xao_eta_eval(
              al_head(al_tail(args)),
              shad,
              funs,
              globs,
              stypes,
              al_cons(al_list(int64_t{2}, hd, nullptr, shad, nullptr, al_tail(al_tail(args))), kstk)
            );
          } else {
            const auto b0 = al_head(bnds);
            if (al_is_pair(b0) && al_is_pair(al_tail(b0))) {
              return xa_xao_eta_eval(
                al_nth(int64_t{1}, b0),
                shad,
                funs,
                globs,
                stypes,
                al_cons(al_list(
                  int64_t{1},
                  hd,
                  nullptr,
                  al_head(b0),
                  al_tail(bnds),
                  shad,
                  shad,
                  al_tail(args),
                  true
                ), kstk)
              );
            } else {
              return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
            }
          }
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if (al_is_null(al_is_pair(args)) ||
          al_is_null(al_is_pair(al_tail(args))) ||
          al_is_null(al_is_pair(al_tail(al_tail(args))))) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          const auto bvars = al_head(args);
          const auto bnames = al_if(al_truthy(xa_proper_list_p(bvars)), [&]() { return xa_xao_mv_bnd_names(bvars, nullptr); }, [&]() { return nullptr; });
          const auto nshad = xa_sym_set_add_list(bnames, shad);
          return xa_xao_eta_eval(
            al_nth(int64_t{1}, args),
            shad,
            funs,
            globs,
            stypes,
            al_cons(al_list(int64_t{3}, hd, bvars, nshad, al_tail(al_tail(args))), kstk)
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          const auto lh = xa_parse_lambda_hdr(args);
          const auto nshad = xa_sym_set_add_list(al_nth(int64_t{1}, lh), shad);
          const auto body = al_nth(int64_t{4}, lh);
          const auto pfx = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return al_list(hd, al_head(args), al_sym("->"), al_nth(int64_t{3}, lh)); }, [&]() { return al_list(hd, al_head(args)); });
          if (al_is_null(body)) {
            return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
          } else {
            return xa_xao_eta_eval(
              al_head(body),
              nshad,
              funs,
              globs,
              stypes,
              al_cons(al_list(int64_t{4}, pfx, nshad, nullptr, al_tail(body)), kstk)
            );
          }
        }
      } else if (al_equal(hn, "cond")) {
        if (al_is_null(args)) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          return xa_xao_eta_cond_start(args, shad, nullptr, funs, globs, stypes, kstk);
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          return xa_xao_eta_eval(
            al_head(args),
            shad,
            funs,
            globs,
            stypes,
            al_cons(al_list(int64_t{6}, hd, shad, al_tail(args)), kstk)
          );
        }
      } else {
        const auto lowhn = al_string_downcase(hn);
        const auto args1 = [&]() -> AlVal {
          if ((al_equal(lowhn, "funcall") || al_equal(lowhn, "__xa_b_funcall")) &&
            al_is_null(xa_sb_has_p(hn, shad)) &&
            al_is_null(xa_sb_has_p(lowhn, shad)) &&
            al_is_pair(args) &&
            al_is_sym(al_head(args)) &&
            (!al_is_null(al_head(args)))) {
            const auto callee = al_head(args);
            const auto cargs = al_tail(args);
            const auto epmask = xa_xao_callee_eff_mask(al_str(callee), xa_list_len(cargs), nullptr, shad, stypes);
            const auto wcallee = xa_xao_eta_wrap_fn(callee, shad, funs, globs);
            const auto wcargs = al_if(al_is_null(epmask), [&]() { return cargs; }, [&]() { return xa_xao_eta_wrap_call_args(cargs, epmask, shad, funs, globs, nullptr); });
            return al_cons(wcallee, wcargs);
          } else if ((al_equal(lowhn, "apply") || al_equal(lowhn, "__xa_b_apply")) &&
            al_is_null(xa_sb_has_p(hn, shad)) &&
            al_is_null(xa_sb_has_p(lowhn, shad)) &&
            al_is_pair(args) &&
            al_is_pair(al_tail(args)) &&
            al_is_sym(al_head(args)) &&
            (!al_is_null(al_head(args)))) {
            const auto callee = al_head(args);
            const auto cargs = al_tail(args);
            const auto npos = (xa_list_len(cargs) - int64_t{1});
            const auto epmask = al_if((npos > int64_t{0}), [&]() { return xa_xao_callee_eff_mask(al_str(callee), npos, true, shad, stypes); }, [&]() { return nullptr; });
            const auto wcallee = xa_xao_eta_wrap_fn(callee, shad, funs, globs);
            const auto wcargs = al_if(al_is_null(epmask), [&]() { return cargs; }, [&]() { return xa_xao_eta_wrap_apply_args(cargs, npos, epmask, shad, funs, globs, nullptr); });
            return al_cons(wcallee, wcargs);
          } else {
            const auto epmask = xa_xao_callee_eff_mask(hn, xa_list_len(args), nullptr, shad, stypes);
            if (al_is_null(epmask)) {
              return args;
            } else {
              return xa_xao_eta_wrap_call_args(args, epmask, shad, funs, globs, nullptr);
            }
          }
        }();
        if (al_is_null(args1)) {
          return xa_xao_eta_cont(expr, funs, globs, stypes, kstk);
        } else {
          return xa_xao_eta_eval(
            al_head(args1),
            shad,
            funs,
            globs,
            stypes,
            al_cons(al_list(int64_t{0}, shad, al_list(hd), al_tail(args1), true), kstk)
          );
        }
      }
    }
  }
}

/// Starts rewriting the next `cond` clause in `xa-xao-eta-eval`.
[[nodiscard]] AlVal xa_xao_eta_cond_start(auto cls, auto shad, auto done, auto funs, auto globs, auto stypes, auto kstk) {
  if (al_is_null(cls)) {
    return xa_xao_eta_cont(al_cons(al_sym("cond"), al_reverse(done)), funs, globs, stypes, kstk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xa_proper_list_p(cl))) {
      return xa_xao_eta_eval(
        al_head(cl),
        shad,
        funs,
        globs,
        stypes,
        al_cons(al_list(int64_t{5}, shad, done, al_tail(cls), nullptr, al_tail(cl)), kstk)
      );
    } else {
      return xa_xao_eta_cond_start(al_tail(cls), shad, al_cons(cl, done), funs, globs, stypes, kstk);
    }
  }
}

/// Starts rewriting the next `case` clause body while leaving its datum keys untouched.
[[nodiscard]] AlVal xa_xao_eta_case_start(auto hd, auto scrut, auto cls, auto shad, auto done, auto funs, auto globs, auto stypes, auto kstk) {
  if (al_is_null(cls)) {
    return xa_xao_eta_cont(
      al_cons(hd, al_cons(scrut, al_reverse(done))),
      funs,
      globs,
      stypes,
      kstk
    );
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_is_pair(al_tail(cl))) {
      return xa_xao_eta_eval(
        al_nth(int64_t{1}, cl),
        shad,
        funs,
        globs,
        stypes,
        al_cons(al_list(
          int64_t{7},
          hd,
          scrut,
          shad,
          done,
          al_tail(cls),
          al_head(cl),
          nullptr,
          al_tail(al_tail(cl))
        ), kstk)
      );
    } else {
      return xa_xao_eta_case_start(
        hd,
        scrut,
        al_tail(cls),
        shad,
        al_cons(cl, done),
        funs,
        globs,
        stypes,
        kstk
      );
    }
  }
}

/// Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up.
[[nodiscard]] AlVal xa_xao_eta_cont(auto val, auto funs, auto globs, auto stypes, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (al_equal(k, int64_t{0})) {
      const auto shad = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_xao_eta_cont(al_reverse(ndone), funs, globs, stypes, rem);
      } else {
        return xa_xao_eta_eval(
          al_head(todo),
          shad,
          funs,
          globs,
          stypes,
          al_cons(al_list(int64_t{0}, shad, ndone, al_tail(todo), al_nth(int64_t{4}, fr)), rem)
        );
      }
    } else if (al_equal(k, int64_t{1})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto bdone = al_cons(al_list(al_nth(int64_t{3}, fr), val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{4}, fr);
      const auto isstar = al_nth(int64_t{8}, fr);
      const auto evalshad = [&]() -> AlVal {
        if (al_truthy(isstar)) {
          return xa_sym_set_add_list(
            xa_o2_let_bnd_names(al_list(al_list(al_nth(int64_t{3}, fr), nullptr)), nullptr),
            al_nth(int64_t{5}, fr)
          );
        } else {
          return al_nth(int64_t{5}, fr);
        }
      }();
      const auto nshad = al_if(al_truthy(isstar), [&]() { return evalshad; }, [&]() { return al_nth(int64_t{6}, fr); });
      const auto body = al_nth(int64_t{7}, fr);
      if (al_is_null(btodo)) {
        return xa_xao_eta_eval(
          al_head(body),
          nshad,
          funs,
          globs,
          stypes,
          al_cons(al_list(int64_t{2}, hd, al_reverse(bdone), nshad, nullptr, al_tail(body)), rem)
        );
      } else {
        const auto b0 = al_head(btodo);
        if (al_is_pair(b0) && al_is_pair(al_tail(b0))) {
          return xa_xao_eta_eval(
            al_nth(int64_t{1}, b0),
            evalshad,
            funs,
            globs,
            stypes,
            al_cons(al_list(
              int64_t{1},
              hd,
              bdone,
              al_head(b0),
              al_tail(btodo),
              evalshad,
              nshad,
              body,
              isstar
            ), rem)
          );
        } else {
          return xa_xao_eta_cont(al_cons(hd, al_cons(al_reverse(bdone), body)), funs, globs, stypes, rem);
        }
      }
    } else if (al_equal(k, int64_t{2})) {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto todo = al_nth(int64_t{5}, fr);
      if (al_is_null(todo)) {
        return xa_xao_eta_cont(
          al_cons(al_nth(int64_t{1}, fr), al_cons(al_nth(int64_t{2}, fr), al_reverse(ndone))),
          funs,
          globs,
          stypes,
          rem
        );
      } else {
        return xa_xao_eta_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          funs,
          globs,
          stypes,
          al_cons(al_list(
            int64_t{2},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(todo)
          ), rem)
        );
      }
    } else if (al_equal(k, int64_t{3})) {
      const auto body = al_nth(int64_t{4}, fr);
      return xa_xao_eta_eval(
        al_head(body),
        al_nth(int64_t{3}, fr),
        funs,
        globs,
        stypes,
        al_cons(al_list(
          int64_t{4},
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val),
          al_nth(int64_t{3}, fr),
          nullptr,
          al_tail(body)
        ), rem)
      );
    } else if (al_equal(k, int64_t{4})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_xao_eta_cont(
          xa_append_fast(al_nth(int64_t{1}, fr), al_reverse(ndone)),
          funs,
          globs,
          stypes,
          rem
        );
      } else {
        return xa_xao_eta_eval(
          al_head(todo),
          al_nth(int64_t{2}, fr),
          funs,
          globs,
          stypes,
          al_cons(al_list(
            int64_t{4},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo)
          ), rem)
        );
      }
    } else if (al_equal(k, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto todo = al_nth(int64_t{5}, fr);
      if (al_is_null(todo)) {
        return xa_xao_eta_cond_start(
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{1}, fr),
          al_cons(al_reverse(ndone), al_nth(int64_t{2}, fr)),
          funs,
          globs,
          stypes,
          rem
        );
      } else {
        return xa_xao_eta_eval(
          al_head(todo),
          al_nth(int64_t{1}, fr),
          funs,
          globs,
          stypes,
          al_cons(al_list(
            int64_t{5},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(todo)
          ), rem)
        );
      }
    } else if (al_equal(k, int64_t{6})) {
      return xa_xao_eta_case_start(
        al_nth(int64_t{1}, fr),
        val,
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{2}, fr),
        nullptr,
        funs,
        globs,
        stypes,
        rem
      );
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{7}, fr));
      const auto todo = al_nth(int64_t{8}, fr);
      if (al_is_null(todo)) {
        return xa_xao_eta_case_start(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{3}, fr),
          al_cons(al_cons(al_nth(int64_t{6}, fr), al_reverse(ndone)), al_nth(int64_t{4}, fr)),
          funs,
          globs,
          stypes,
          rem
        );
      } else {
        return xa_xao_eta_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          funs,
          globs,
          stypes,
          al_cons(al_list(
            int64_t{7},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            al_nth(int64_t{6}, fr),
            ndone,
            al_tail(todo)
          ), rem)
        );
      }
    }
  }
}

/// Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`.
[[nodiscard]] AlVal xa_xao_eta_expr_list(auto exprs, auto shad, auto funs, auto globs, auto stypes, auto acc) {
  if (al_is_null(exprs)) {
    return al_reverse(acc);
  } else {
    return xa_xao_eta_expr_list(
      al_tail(exprs),
      shad,
      funs,
      globs,
      stypes,
      al_cons(xa_xao_eta_eval(al_head(exprs), shad, funs, globs, stypes, nullptr), acc)
    );
  }
}

/// Applies `xa-xao-eta-expr-list` across every local function body in `names`.
[[nodiscard]] AlVal xa_xao_eta_funs_loop(auto names, auto funs, auto globs, auto stypes, auto nfuns) {
  if (al_is_null(names)) {
    return nfuns;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
      return xa_xao_eta_funs_loop(al_tail(names), funs, globs, stypes, nfuns);
    } else {
      const auto shad = xa_sym_set_add_list(al_nth(int64_t{2}, frec), nullptr);
      const auto nbody = xa_xao_eta_expr_list(al_nth(int64_t{3}, frec), shad, funs, globs, stypes, nullptr);
      const auto nrec = al_list(
        al_nth(int64_t{0}, frec),
        al_nth(int64_t{1}, frec),
        al_nth(int64_t{2}, frec),
        nbody
      );
      return xa_xao_eta_funs_loop(al_tail(names), funs, globs, stypes, xa_sb_put(fn, nrec, nfuns));
    }
  }
}

/// Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`.
[[nodiscard]] AlVal xa_xao_eta_wrap_effpoly_mod(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(stypes)) {
    return mod;
  } else {
    const auto funs = xa_cmod_xcmfuns(mod);
    const auto globs = xa_cmod_xcmglobs(mod);
    const auto nfuns = xa_xao_eta_funs_loop(xa_cmod_xcmfunord(mod), funs, globs, stypes, funs);
    const auto ntops = xa_xao_eta_expr_list(xa_cmod_xcmtops(mod), nullptr, funs, globs, stypes, nullptr);
    return xa_cmod_upd(mod, al_sym(":funs"), nfuns, al_sym(":tops"), ntops);
  }
}

/// Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix.
[[nodiscard]] AlVal xa_xao_std_conflict(auto std_, auto defs) {
  if (al_is_null(std_)) {
    return nullptr;
  } else {
    const auto f = al_head(std_);
    if (al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_sym(al_nth(int64_t{1}, f))) {
      const auto nm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      if (al_truthy(xa_prep_std_name_p(nm)) && al_truthy(xa_sb_has_p(nm, defs))) {
        return nm;
      } else {
        return xa_xao_std_conflict(al_tail(std_), defs);
      }
    } else {
      return xa_xao_std_conflict(al_tail(std_), defs);
    }
  }
}

/// Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
/// self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
[[nodiscard]] AlVal xa_xao_chk_reserved_defs(auto forms) {
  if (al_is_null(xa_xao_has_xa_def_p(forms))) {
    return true;
  } else {
    const auto defs = xa_prep_user_std_defs(forms, nullptr);
    const auto std_ = xa_std_embedded_forms();
    const auto pdef = xa_prep_first_private_def(forms, xa_prep_std_private_names(std_, nullptr));
    const auto conflict = al_if(al_is_null(defs), [&]() { return nullptr; }, [&]() { return xa_xao_std_conflict(std_, defs); });
    if (al_truthy(pdef)) {
      throw std::runtime_error(al_str(al_cat("Reserved internal name: ", pdef)));
    } else if (al_truthy(conflict) && al_truthy(xa_prep_std_missing(std_, defs))) {
      throw std::runtime_error(al_str(al_cat("Reserved internal name: ", conflict)));
    } else {
      return true;
    }
  }
}

/// Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`?
[[nodiscard]] AlVal xa_xao_has_xa_def_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f)))))) {
        return xa_def_hdr_name(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    const auto ns = al_if(al_is_null(nm), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(nm)); });
    if ((al_len(ns) >= int64_t{3}) && al_equal(al_sub(ns, int64_t{0}, int64_t{3}), "xa-")) {
      return true;
    } else {
      return xa_xao_has_xa_def_p(al_tail(forms));
    }
  }
}

/// Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair.
[[nodiscard]] AlVal xa_xao_chk_extalist(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    throw std::runtime_error(al_str("Malformed XAO externs list"));
  } else {
    const auto e = al_head(xs);
    if (!al_is_pair(e)) {
      throw std::runtime_error(al_str("Malformed XAO externs entry"));
    } else {
      const auto k = al_head(e);
      const auto v = al_tail(e);
      const auto kok = ((al_is_sym(k) && (!al_is_null(k))) || al_is_str(k));
      const auto vok = [&]() -> AlVal {
        if (al_is_int(v)) {
          return true;
        } else if (al_is_pair(v) && al_is_int(al_head(v))) {
          const auto r = al_tail(v);
          return (al_is_int(r) ||
            (al_is_pair(r) && al_is_int(al_head(r)) && al_is_int(al_tail(r))) ||
            (al_is_pair(r) &&
              al_is_int(al_head(r)) &&
              al_is_pair(al_tail(r)) &&
              al_is_int(al_head(al_tail(r))) &&
              al_is_int(al_tail(al_tail(r)))));
        } else {
          return nullptr;
        }
      }();
      if (al_truthy(kok) && al_truthy(vok)) {
        return xa_xao_chk_extalist(al_tail(xs));
      } else {
        throw std::runtime_error(al_str("Malformed XAO externs entry"));
      }
    }
  }
}

/// Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
/// (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
[[nodiscard]] AlVal xa_xao_dbase_pin_ok_p(auto m) {
  return al_and(
    al_is_pair(al_tail(m)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(al_tail(m))),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(al_tail(al_tail(m)))),
            [&]() -> AlVal {
              return al_and(
                al_is_str(al_nth(int64_t{1}, m)),
                [&]() -> AlVal {
                  return al_and(
                    (al_len(al_nth(int64_t{1}, m)) > int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_int(al_nth(int64_t{2}, m)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_fixnum_fits(al_nth(int64_t{2}, m)),
                            [&]() -> AlVal {
                              return ((al_nth(int64_t{2}, m) >= int64_t{1000}) &&
                                (al_nth(int64_t{2}, m) < int64_t{6401000}) &&
                                al_equal(al_mod((al_nth(int64_t{2}, m) - int64_t{1000}), int64_t{64}), int64_t{0}));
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

/// Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot.
[[nodiscard]] AlVal xa_xao_t21_vec_head_p(auto hs) {
  return (al_equal(hs, "vec") || al_equal(hs, "!vec") || al_equal(hs, "&vec"));
}

/// Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings.
[[nodiscard]] AlVal xa_xao_t21_lenvec_head_p(auto hs) {
  return (al_equal(hs, "f64-vec") ||
    al_equal(hs, "i64-vec") ||
    al_equal(hs, "f32-vec") ||
    al_equal(hs, "i32-vec") ||
    al_equal(hs, "u8-vec") ||
    al_equal(hs, "!f64-vec") ||
    al_equal(hs, "!i64-vec") ||
    al_equal(hs, "!f32-vec") ||
    al_equal(hs, "!i32-vec") ||
    al_equal(hs, "!u8-vec") ||
    al_equal(hs, "&f64-vec") ||
    al_equal(hs, "&i64-vec") ||
    al_equal(hs, "&f32-vec") ||
    al_equal(hs, "&i32-vec") ||
    al_equal(hs, "&u8-vec"));
}

/// Recognizes structural record type heads (bare, unique `!`, borrowed `&`).
[[nodiscard]] AlVal xa_xao_t21_rec_head_p(auto hs) {
  return (al_equal(hs, "record") || al_equal(hs, "!record") || al_equal(hs, "&record"));
}

/// Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type.
[[nodiscard]] AlVal xa_xao_t21_direct_vlin_len(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    const auto hs = al_string_downcase(al_str(al_head(ty)));
    if (al_truthy(xa_xao_t21_vec_head_p(hs)) &&
      al_equal(xa_list_len(ty), int64_t{3}) &&
      al_is_pair(al_nth(int64_t{2}, ty))) {
      return al_nth(int64_t{2}, ty);
    } else if (al_truthy(xa_xao_t21_lenvec_head_p(hs)) &&
      al_equal(xa_list_len(ty), int64_t{2}) &&
      al_is_pair(al_nth(int64_t{1}, ty))) {
      return al_nth(int64_t{1}, ty);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9.
[[nodiscard]] AlVal xa_xao_t21_rec_fields_push(auto items, auto stk) {
  if (al_is_null(al_is_pair(items))) {
    return stk;
  } else if (al_is_sym(al_head(items)) &&
    (!al_is_null(al_head(items))) &&
    al_equal(al_string_downcase(al_str(al_head(items))), "&open")) {
    return stk;
  } else {
    const auto it = al_head(items);
    const auto fty = [&]() -> AlVal {
      if (al_is_null((al_is_pair(it) && al_is_pair(al_tail(it))))) {
        return nullptr;
      } else if (al_is_pair(al_tail(al_tail(it)))) {
        return al_nth(int64_t{2}, it);
      } else {
        return al_nth(int64_t{1}, it);
      }
    }();
    const auto bad = xa_xao_t21_direct_vlin_len(fty);
    if (!al_is_null(bad)) {
      throw std::runtime_error(al_str(al_cat("Type error: record field length ", al_cat(xa_std_format_sexp(bad), " must be a length variable or a literal"))));
    } else {
      return xa_xao_t21_rec_fields_push(
        al_tail(items),
        al_if(al_is_null(fty), [&]() { return stk; }, [&]() { return al_cons(fty, stk); })
      );
    }
  }
}

/// Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`.
[[nodiscard]] AlVal xa_xao_t21_dyn_push(auto items, auto stk) {
  if (al_is_null(al_is_pair(items))) {
    return stk;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{3}) &&
    al_is_sym(al_head(al_head(items))) &&
    al_equal(al_str(al_head(al_head(items))), "=")) {
    return xa_xao_t21_dyn_push(al_tail(items), al_cons(al_nth(int64_t{2}, al_head(items)), stk));
  } else {
    return xa_xao_t21_dyn_push(al_tail(items), stk);
  }
}

/// Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix.
[[nodiscard]] AlVal xa_xao_t21_desc_str_p(auto s) {
  const auto idx = al_string_find(s, "#L:", int64_t{0});
  if (idx < int64_t{0}) {
    return nullptr;
  } else {
    const auto slot = xa_vlin_desc_parse(al_sub(s, idx, al_len(s)));
    if (al_is_null(slot)) {
      throw std::runtime_error(al_str("Malformed XAO interface meta item"));
    } else {
      return true;
    }
  }
}

/// Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs.
[[nodiscard]] AlVal xa_xao_t21_types_chk(auto stk, auto found) {
  if (al_is_null(stk)) {
    return found;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_str(x)) {
      return xa_xao_t21_types_chk(
        rem,
        al_or(found, [&]() -> AlVal { return xa_xao_t21_desc_str_p(x); })
      );
    } else if (al_is_null(al_and(al_is_pair(x), [&]() -> AlVal { return xa_proper_list_p(x); }))) {
      return xa_xao_t21_types_chk(rem, found);
    } else if (al_is_null((al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))))) {
      return xa_xao_t21_types_chk(xa_append_fast(x, rem), found);
    } else {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      if (al_equal(hs, "quote")) {
        return xa_xao_t21_types_chk(rem, found);
      } else if (al_truthy(xa_xao_t21_vec_head_p(hs)) && al_equal(xa_list_len(x), int64_t{3})) {
        if (al_is_pair(al_nth(int64_t{2}, x))) {
          [[maybe_unused]] const auto _v = xa_vlin_parse(al_nth(int64_t{2}, x));
          return xa_xao_t21_types_chk(al_cons(al_nth(int64_t{1}, x), rem), true);
        } else {
          return xa_xao_t21_types_chk(al_cons(al_nth(int64_t{1}, x), rem), found);
        }
      } else if (al_truthy(xa_xao_t21_lenvec_head_p(hs)) && al_equal(xa_list_len(x), int64_t{2})) {
        if (al_is_pair(al_nth(int64_t{1}, x))) {
          [[maybe_unused]] const auto _v = xa_vlin_parse(al_nth(int64_t{1}, x));
          return xa_xao_t21_types_chk(rem, true);
        } else {
          return xa_xao_t21_types_chk(rem, found);
        }
      } else if (al_truthy(xa_xao_t21_rec_head_p(hs))) {
        return xa_xao_t21_types_chk(xa_xao_t21_rec_fields_push(al_tail(x), rem), found);
      } else if (al_equal(hs, "fn") && al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))) {
        const auto rem1 = al_cons(al_nth(int64_t{2}, x), rem);
        return xa_xao_t21_types_chk(
          al_if(al_truthy(xa_proper_list_p(al_nth(int64_t{1}, x))), [&]() { return xa_append_fast(al_nth(int64_t{1}, x), rem1); }, [&]() { return rem1; }),
          found
        );
      } else if (al_equal(hs, "dyn") && al_is_pair(al_tail(x)) && al_is_pair(al_nth(int64_t{1}, x))) {
        return xa_xao_t21_types_chk(xa_xao_t21_dyn_push(al_tail(al_nth(int64_t{1}, x)), rem), found);
      } else {
        return xa_xao_t21_types_chk(xa_append_fast(al_tail(x), rem), found);
      }
    }
  }
}

/// Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`.
[[nodiscard]] AlVal xa_xao_t21_where_types(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return xa_append_fast(al_tail(xs), acc);
  } else {
    return xa_xao_t21_where_types(al_tail(xs), acc);
  }
}

/// Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`.
[[nodiscard]] AlVal xa_xao_t21_def_types(auto f, auto acc) {
  if (al_is_null((al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))))) {
    return acc;
  } else {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto a1 = al_if(al_is_pair(hdr), [&]() { return xa_xao_t21_where_types(al_tail(hdr), acc); }, [&]() { return acc; });
    const auto a2 = xa_xif_param_raw_types(al_nth(int64_t{2}, f), a1);
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    if (al_truthy(al_head(sig)) && (!(al_is_str(al_nth(int64_t{1}, sig))))) {
      return al_cons(al_nth(int64_t{1}, sig), a2);
    } else {
      return a2;
    }
  }
}

/// Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record.
[[nodiscard]] AlVal xa_xao_t21_tmethods_types(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return acc;
  } else {
    const auto m = al_head(ms);
    return xa_xao_t21_tmethods_types(
      al_tail(ms),
      al_if((al_is_pair(m) && al_is_pair(al_tail(m)) && al_is_pair(al_tail(al_tail(m)))), [&]() { return xa_xif_param_raw_types(al_nth(int64_t{1}, m), al_cons(al_nth(int64_t{2}, m), acc)); }, [&]() { return acc; })
    );
  }
}

/// Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`.
[[nodiscard]] AlVal xa_xao_t21_binds_types(auto bs, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return acc;
  } else {
    return xa_xao_t21_binds_types(
      al_tail(bs),
      al_if((al_is_pair(al_head(bs)) && al_is_pair(al_tail(al_head(bs)))), [&]() { return al_cons(al_nth(int64_t{1}, al_head(bs)), acc); }, [&]() { return acc; })
    );
  }
}

/// Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`.
[[nodiscard]] AlVal xa_xao_t21_data_types(auto vmeta, auto rawvars, auto acc) {
  if (al_is_pair(vmeta)) {
    const auto v = al_head(vmeta);
    return xa_xao_t21_data_types(
      al_tail(vmeta),
      rawvars,
      al_if((al_is_pair(v) && (xa_list_len(v) >= int64_t{4}) && al_is_pair(al_nth(int64_t{3}, v))), [&]() { return xa_append_fast(al_nth(int64_t{3}, v), acc); }, [&]() { return acc; })
    );
  } else if (al_is_pair(rawvars)) {
    const auto v = al_head(rawvars);
    return xa_xao_t21_data_types(
      nullptr,
      al_tail(rawvars),
      al_if((al_is_pair(v) && al_is_pair(al_tail(v))), [&]() { return xa_append_fast(al_tail(v), acc); }, [&]() { return acc; })
    );
  } else {
    return acc;
  }
}

/// Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`.
[[nodiscard]] AlVal xa_xao_t21_defs_links_types(auto defs, auto links, auto acc) {
  if (al_is_pair(defs)) {
    return xa_xao_t21_defs_links_types(
      al_tail(defs),
      links,
      xa_xao_t21_def_types(al_head(defs), acc)
    );
  } else if (al_is_pair(links)) {
    const auto e = al_head(links);
    return xa_xao_t21_defs_links_types(
      nullptr,
      al_tail(links),
      al_if((al_is_pair(e) && (xa_list_len(e) >= int64_t{6}) && al_is_pair(al_nth(int64_t{5}, e))), [&]() { return xa_xao_t21_def_types(al_nth(int64_t{5}, e), acc); }, [&]() { return acc; })
    );
  } else {
    return acc;
  }
}

/// Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks.
[[nodiscard]] AlVal xa_xao_t21_meta_types(auto m) {
  const auto mh = al_string_downcase(al_str(al_head(m)));
  const auto ml = xa_list_len(m);
  if (al_equal(mh, "__xa_type_meta")) {
    const auto a0 = al_if((ml >= int64_t{5}), [&]() { return al_list(al_nth(int64_t{4}, m)); }, [&]() { return nullptr; });
    if (al_equal(ml, int64_t{6}) &&
      al_is_pair(al_nth(int64_t{5}, m)) &&
      al_is_sym(al_head(al_nth(int64_t{5}, m))) &&
      al_equal(al_string_downcase(al_str(al_head(al_nth(int64_t{5}, m)))), "ctr") &&
      al_is_pair(al_tail(al_nth(int64_t{5}, m)))) {
      return al_cons(al_nth(int64_t{1}, al_nth(int64_t{5}, m)), a0);
    } else {
      return a0;
    }
  } else if (al_equal(mh, "__xa_struct_meta")) {
    const auto a0 = al_if(((ml >= int64_t{4}) && al_is_pair(al_nth(int64_t{3}, m))), [&]() { return al_nth(int64_t{3}, m); }, [&]() { return nullptr; });
    if ((ml >= int64_t{6}) && al_is_pair(al_nth(int64_t{5}, m))) {
      return xa_append_fast(al_nth(int64_t{5}, m), a0);
    } else {
      return a0;
    }
  } else if (al_equal(mh, "__xa_data_meta")) {
    return xa_xao_t21_data_types(
      al_if((ml >= int64_t{4}), [&]() { return al_nth(int64_t{3}, m); }, [&]() { return nullptr; }),
      al_if((ml >= int64_t{7}), [&]() { return al_nth(int64_t{6}, m); }, [&]() { return nullptr; }),
      nullptr
    );
  } else if (al_equal(mh, "__xa_trait_meta") || al_equal(mh, "__xa_trait_meta2")) {
    if (ml >= int64_t{5}) {
      return xa_xao_t21_tmethods_types(al_nth(int64_t{4}, m), nullptr);
    } else {
      return nullptr;
    }
  } else if (al_equal(mh, "__xa_impl_meta2")) {
    if (ml >= int64_t{6}) {
      return xa_xao_t21_binds_types(al_nth(int64_t{5}, m), nullptr);
    } else {
      return nullptr;
    }
  } else if (al_equal(mh, "__xa_tgen_meta")) {
    return xa_xao_t21_defs_links_types(
      al_if((ml >= int64_t{4}), [&]() { return al_list(al_nth(int64_t{3}, m)); }, [&]() { return nullptr; }),
      al_if((ml >= int64_t{5}), [&]() { return al_nth(int64_t{4}, m); }, [&]() { return nullptr; }),
      nullptr
    );
  } else if (al_equal(mh, "__xa_pimpl_meta")) {
    return xa_xao_t21_defs_links_types(
      al_if((ml >= int64_t{7}), [&]() { return al_nth(int64_t{6}, m); }, [&]() { return nullptr; }),
      al_if((ml >= int64_t{8}), [&]() { return al_nth(int64_t{7}, m); }, [&]() { return nullptr; }),
      nullptr
    );
  } else if (al_equal(mh, "__xa_tdef_meta")) {
    return xa_xao_t21_defs_links_types(
      al_if((ml >= int64_t{5}), [&]() { return al_list(al_nth(int64_t{4}, m)); }, [&]() { return nullptr; }),
      al_if((ml >= int64_t{6}), [&]() { return al_nth(int64_t{5}, m); }, [&]() { return nullptr; }),
      nullptr
    );
  } else if (al_equal(mh, "__xa_newtype_meta")) {
    if (ml >= int64_t{5}) {
      return al_list(al_nth(int64_t{4}, m));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker.
[[nodiscard]] AlVal xa_xao_t21_meta_needs_p(auto m) {
  return xa_xao_t21_types_chk(xa_xao_t21_meta_types(m), nullptr);
}

/// Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker.
[[nodiscard]] AlVal xa_xao_t21_stub_needs_p(auto st) {
  return xa_xao_t21_types_chk(xa_xao_t21_def_types(st, nullptr), nullptr);
}

/// Validates a `(xif-unit <index> <t21-p>)` producer boundary item.
[[nodiscard]] AlVal xa_xao_t21_unit_ok_p(auto it) {
  return (al_is_pair(al_tail(it)) &&
    al_is_pair(al_tail(al_tail(it))) &&
    al_is_null(al_tail(al_tail(al_tail(it)))) &&
    al_is_int(al_nth(int64_t{1}, it)) &&
    al_is_null(al_is_f64(al_nth(int64_t{1}, it))) &&
    (al_nth(int64_t{1}, it) >= int64_t{0}) &&
    (al_eq(al_nth(int64_t{2}, it), true) || al_is_null(al_nth(int64_t{2}, it))));
}

/// Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group.
[[nodiscard]] AlVal xa_xao_t21_chk_marker(auto need, auto in_grp, auto grp_id, auto grp_t21) {
  if (al_truthy(need) && (al_is_null(in_grp) || al_is_null(grp_t21))) {
    throw std::runtime_error(al_str(al_cat("cross-unit interface of ", al_cat(al_if(al_truthy(in_grp), [&]() { return grp_id; }, [&]() { return "unknown"; }), " uses Wave-T21 records without the t21 marker"))));
  } else {
    return true;
  }
}

/// Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group.
[[nodiscard]] AlVal xa_xao_chk_meta_item_p(auto it, auto in_grp, auto grp_t21) {
  return al_and(
    al_is_pair(al_tail(it)),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(al_tail(it))),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto m = al_nth(int64_t{1}, it);
            return al_and(
              al_is_pair(m),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(m)),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto mh = al_string_downcase(al_str(al_head(m)));
                      return al_and(
                        (!(al_truthy(in_grp) &&
                          al_is_null(grp_t21) &&
                          al_equal(mh, "__xa_xif_feat") &&
                          al_equal(al_tail(m), al_list("t21")))),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(mh, "__xa_struct_meta"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(mh, "__xa_data_meta"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_and(al_equal(mh, "__xa_data_base"), [&]() -> AlVal { return xa_xao_dbase_pin_ok_p(m); }),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_and(al_equal(mh, "__xa_type_meta"), [&]() -> AlVal { return xa_ta_valid_meta_p(m); }),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_and(al_equal(mh, "__xa_mod_meta"), [&]() -> AlVal { return xa_mod_valid_meta_p(m); }),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_and(xa_trmp_trait_meta_head_p(mh), [&]() -> AlVal { return xa_tr_valid_meta_p(m); }),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_and(al_equal(mh, "__xa_tgen_meta"), [&]() -> AlVal { return xa_tgx_valid_meta_p(m); }),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_and(al_equal(mh, "__xa_tgen_none"), [&]() -> AlVal { return xa_tgx_valid_none_p(m); }),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_and(xa_trxu_meta_p(m), [&]() -> AlVal { return xa_trxu_valid_meta_p(m); }),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_and(al_equal(mh, "__xa_newtype_meta"), [&]() -> AlVal { return xa_nte_valid_meta_p(m); }),
                                                                [&]() -> AlVal {
                                                                  return (al_equal(mh, "__xa_xif_feat") &&
                                                                    (al_equal(al_tail(m), al_list("t15")) ||
                                                                      al_equal(al_tail(m), al_list("t18")) ||
                                                                      al_equal(al_tail(m), al_list("t21"))));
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

/// Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance.
[[nodiscard]] AlVal xa_xao_chk_ifitems_grp(auto xs, auto in_grp, auto grp_id, auto grp_t21, auto seen_pre) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    throw std::runtime_error(al_str("Malformed XAO interface items"));
  } else {
    const auto it = al_head(xs);
    if (al_truthy(xa_xif_item_kind_p(it, "xif-unit"))) {
      if (al_is_null(xa_xao_t21_unit_ok_p(it))) {
        throw std::runtime_error(al_str("Malformed XAO interface unit item"));
      } else if (al_truthy(seen_pre)) {
        throw std::runtime_error(al_str("Malformed XAO interface items: item before first xif-unit boundary"));
      } else {
        return xa_xao_chk_ifitems_grp(
          al_tail(xs),
          true,
          al_str(al_nth(int64_t{1}, it)),
          (!(al_is_null(al_nth(int64_t{2}, it)))),
          nullptr
        );
      }
    } else if (al_truthy(xa_xif_item_kind_p(it, "xif-meta"))) {
      if (al_truthy(xa_xao_chk_meta_item_p(it, in_grp, grp_t21))) {
        const auto neutral = xa_xif_dbase_pin_item_p(it);
        [[maybe_unused]] const auto _t21 = [&]() -> AlVal {
          if (al_truthy(neutral)) {
            return true;
          } else {
            return xa_xao_t21_chk_marker(
              xa_xao_t21_meta_needs_p(al_nth(int64_t{1}, it)),
              in_grp,
              grp_id,
              grp_t21
            );
          }
        }();
        return xa_xao_chk_ifitems_grp(
          al_tail(xs),
          in_grp,
          grp_id,
          grp_t21,
          al_if((al_truthy(in_grp) || al_truthy(neutral)), [&]() { return seen_pre; }, [&]() { return true; })
        );
      } else {
        throw std::runtime_error(al_str("Malformed XAO interface meta item"));
      }
    } else if (al_truthy(xa_xif_item_kind_p(it, "xif-sig"))) {
      if (al_is_pair(al_tail(it)) &&
        al_is_pair(al_tail(al_tail(it))) &&
        al_is_pair(al_tail(al_tail(al_tail(it)))) &&
        al_is_null(al_tail(al_tail(al_tail(al_tail(it))))) &&
        al_is_str(al_nth(int64_t{1}, it)) &&
        al_is_int(al_nth(int64_t{2}, it)) &&
        al_truthy([&]() -> AlVal {
          const auto st = al_nth(int64_t{3}, it);
          return al_and(
            al_is_pair(st),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(st)),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto sh = al_string_downcase(al_str(al_head(st)));
                      return (al_equal(sh, "def") || al_equal(sh, "defun"));
                    }(),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(st)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_tail(al_tail(st))),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto hdn = xa_def_hdr_name(al_nth(int64_t{1}, st));
                                return (al_is_sym(hdn) &&
                                  al_equal(al_string_downcase(al_str(hdn)), al_string_downcase(al_nth(int64_t{1}, it))));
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
          );
        }())) {
        [[maybe_unused]] const auto _t21 = xa_xao_t21_chk_marker(
          xa_xao_t21_stub_needs_p(al_nth(int64_t{3}, it)),
          in_grp,
          grp_id,
          grp_t21
        );
        return xa_xao_chk_ifitems_grp(
          al_tail(xs),
          in_grp,
          grp_id,
          grp_t21,
          al_if(al_truthy(in_grp), [&]() { return seen_pre; }, [&]() { return true; })
        );
      } else {
        throw std::runtime_error(al_str("Malformed XAO interface sig item"));
      }
    } else if (al_truthy(xa_xif_item_kind_p(it, "xif-ustd"))) {
      if (al_is_pair(al_tail(it)) &&
        al_is_null(al_tail(al_tail(it))) &&
        al_is_str(al_nth(int64_t{1}, it)) &&
        (al_len(al_nth(int64_t{1}, it)) > int64_t{0})) {
        return xa_xao_chk_ifitems_grp(al_tail(xs), in_grp, grp_id, grp_t21, seen_pre);
      } else {
        throw std::runtime_error(al_str("Malformed XAO interface ustd item"));
      }
    } else {
      throw std::runtime_error(al_str("Unknown XAO interface item"));
    }
  }
}

/// Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple.
[[nodiscard]] AlVal xa_xao_chk_ifitems(auto xs) {
  return xa_xao_chk_ifitems_grp(xs, nullptr, nullptr, nullptr, nullptr);
}

/// Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list.
[[nodiscard]] AlVal xa_xao_drop_unit_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_item_kind_p(al_head(xs), "xif-unit"))) {
    return xa_xao_drop_unit_items(al_tail(xs), acc);
  } else {
    return xa_xao_drop_unit_items(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items.
[[nodiscard]] AlVal xa_xao_unpack_extforms(auto extforms) {
  if (al_is_null(extforms)) {
    return al_cons(nullptr, nullptr);
  } else if (!al_is_pair(extforms)) {
    throw std::runtime_error(al_str("Malformed XAO extforms"));
  } else if (al_is_null(al_tail(extforms))) {
    [[maybe_unused]] const auto _ok = xa_xao_chk_extalist(al_head(extforms));
    return al_cons(al_head(extforms), nullptr);
  } else if (al_is_pair(al_tail(extforms)) && al_is_null(al_tail(al_tail(extforms)))) {
    [[maybe_unused]] const auto _ok1 = xa_xao_chk_extalist(al_head(extforms));
    const auto raw_items = al_head(al_tail(extforms));
    [[maybe_unused]] const auto _ok2 = xa_xao_chk_ifitems(raw_items);
    const auto items = xa_xao_abi_entry_stale_rebuild(xa_nte_items(raw_items));
    [[maybe_unused]] const auto _t18 = xa_tref_chk_items_t18(items, nullptr, nullptr);
    return al_cons(al_head(extforms), items);
  } else {
    throw std::runtime_error(al_str("Malformed XAO extforms: unexpected trailing forms"));
  }
}

/// Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines.
[[nodiscard]] AlVal xa_xao_fmt_rels_a64(auto rels, auto acc) {
  if (al_is_null(rels)) {
    return acc;
  } else {
    const auto r = al_head(rels);
    const auto ln = xa_cat5(
      al_nth(int64_t{0}, r),
      " ",
      al_str(al_nth(int64_t{1}, r)),
      " ",
      al_cat(xa_xao_esc(al_nth(int64_t{2}, r)), "\n")
    );
    return xa_xao_fmt_rels_a64(al_tail(rels), al_cons(ln, acc));
  }
}

/// Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format.
[[nodiscard]] AlVal xa_xao_format_a64(auto objid, auto initsym, auto tres, auto gres, auto mres, auto cres, auto expnames, auto mod, auto user_text_end) {
  const auto a0 = al_cons(xa_cat3("XAO1 ", objid, "\n"), nullptr);
  const auto a0a = al_cons("ARCH aarch64\n", a0);
  const auto a1 = al_cons(xa_cat3("INIT ", initsym, "\n"), a0a);
  const auto a2 = al_cons(xa_cat3("TEXT_LEN ", al_str(al_head(tres)), "\n"), a1);
  const auto a3 = al_cons(xa_cat3("TEXT_HEX ", al_nth(int64_t{1}, tres), "\n"), a2);
  const auto a4 = xa_xao_fmt_defs("TEXT_DEF", al_nth(int64_t{2}, tres), a3);
  const auto a5 = xa_xao_fmt_rels_a64(al_nth(int64_t{3}, tres), a4);
  const auto a6 = al_cons(xa_cat3("GDATA_LEN ", al_str(al_head(gres)), "\n"), a5);
  const auto a7 = al_cons(xa_cat3("GDATA_HEX ", al_nth(int64_t{1}, gres), "\n"), a6);
  const auto a8 = xa_xao_fmt_defs("GDATA_DEF", al_nth(int64_t{2}, gres), a7);
  const auto a8b = al_cons(xa_cat3("MDATA_LEN ", al_str(al_head(mres)), "\n"), a8);
  const auto a8c = al_cons(xa_cat3("MDATA_HEX ", al_nth(int64_t{1}, mres), "\n"), a8b);
  const auto a8d = xa_xao_fmt_defs("MDATA_DEF", al_nth(int64_t{2}, mres), a8c);
  const auto a9 = al_cons(xa_cat3("CDATA_LEN ", al_str(al_head(cres)), "\n"), a8d);
  const auto a10 = al_cons(xa_cat3("CDATA_HEX ", al_nth(int64_t{1}, cres), "\n"), a9);
  const auto a11 = xa_xao_fmt_defs("CDATA_DEF", al_nth(int64_t{2}, cres), a10);
  const auto a12 = xa_xao_fmt_rels("CDATA_REL64", al_nth(int64_t{3}, cres), a11);
  const auto a13 = xa_xao_fmt_exports(expnames, mod, a12);
  const auto a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod), mod, a13);
  const auto a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod), mod, a13b);
  const auto a13d = xa_xao_fmt_user_text_end(user_text_end, a13c);
  const auto pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), nullptr);
  [[maybe_unused]] const auto _x_th_1 = a13d;
  [[maybe_unused]] const auto _x_th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_xao_fmt_uniq_checked(mod, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_bor_fmt_xao(pubs, mod, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_trmp_fmt_cap_gid(pubs, mod, objid, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_xao_fmt_cap_checked(mod, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_xao_fmt_glob_flag(mod, " ?xe ", "EFF_ESCAPE 1\n", _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_xao_fmt_glob_flag(mod, " ?xi ", "PURE_IND_CALL 1\n", _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons("END\n", _x_th_8);
  return xa_join_rev(_x_th_9);
}

/// Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
/// `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
[[nodiscard]] AlVal xa_xao_a64_mv_ret_map(auto items, auto alias_metas, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (al_truthy(xa_xif_item_kind_p(it, "xif-sig"))) {
      const auto nm = al_string_downcase(al_nth(int64_t{1}, it));
      const auto stub0 = al_nth(int64_t{3}, it);
      const auto stub = [&]() -> AlVal {
        if (al_is_null(alias_metas)) {
          return stub0;
        } else {
          const auto ex = xa_expand_type_aliases_if(al_list(stub0), alias_metas);
          if (al_is_pair(ex)) {
            return al_head(ex);
          } else {
            return stub0;
          }
        }
      }();
      const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(stub))));
      const auto rawret = al_if(al_truthy(al_head(sig)), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return nullptr; });
      const auto rc = al_if(al_truthy(al_head(sig)), [&]() { return xa_air_l_ret_count_from_type(rawret); }, [&]() { return int64_t{1}; });
      const auto sname = al_if((al_is_pair(al_tail(stub)) && al_is_sym(al_nth(int64_t{1}, stub))), [&]() { return al_string_downcase(al_str(al_nth(int64_t{1}, stub))); }, [&]() { return nm; });
      const auto acc1 = al_if(al_truthy(al_head(sig)), [&]() { return xa_sb_put(nm, rc, acc); }, [&]() { return acc; });
      const auto acc2 = al_if((al_truthy(al_head(sig)) && (!(al_equal(sname, nm)))), [&]() { return xa_sb_put(sname, rc, acc1); }, [&]() { return acc1; });
      return xa_xao_a64_mv_ret_map(al_tail(items), alias_metas, acc2);
    } else {
      return xa_xao_a64_mv_ret_map(al_tail(items), alias_metas, acc);
    }
  }
}

/// Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
/// return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
/// through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
[[nodiscard]] AlVal xa_xao_a64_ext_sigs_loop(auto extlist, auto local_set, auto mv_ret_map, auto acc) {
  if (al_is_null(extlist)) {
    return acc;
  } else {
    const auto ent = al_head(extlist);
    const auto sym = al_head(ent);
    const auto raw = al_tail(ent);
    const auto ar = al_if(al_is_pair(raw), [&]() { return al_head(raw); }, [&]() { return raw; });
    const auto rest = al_if(al_is_pair(raw), [&]() { return al_tail(raw); }, [&]() { return int64_t{0}; });
    const auto crest = al_if(al_is_pair(rest), [&]() { return al_tail(rest); }, [&]() { return int64_t{0}; });
    const auto cmask0 = al_if(al_is_pair(crest), [&]() { return al_head(crest); }, [&]() { return crest; });
    const auto cmask = al_if(al_is_int(cmask0), [&]() { return cmask0; }, [&]() { return int64_t{0}; });
    const auto nm = xa_xao_ext_name(sym);
    if (!(al_is_null(xa_sb_get(nm, local_set)))) {
      return xa_xao_a64_ext_sigs_loop(al_tail(extlist), local_set, mv_ret_map, acc);
    } else {
      const auto mvh = xa_sb_get(nm, mv_ret_map);
      const auto rc = al_if(al_is_null(mvh), [&]() { return int64_t{-1}; }, [&]() { return al_tail(mvh); });
      return xa_xao_a64_ext_sigs_loop(
        al_tail(extlist),
        local_set,
        mv_ret_map,
        xa_sb_put(nm, al_list(ar, rc, cmask), acc)
      );
    }
  }
}

/// Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels.
[[nodiscard]] AlVal xa_xao_a64_ext_lbls_loop(auto extlist, auto local_set, auto acc) {
  if (al_is_null(extlist)) {
    return acc;
  } else {
    const auto ent = al_head(extlist);
    const auto sym = al_head(ent);
    const auto raw = al_tail(ent);
    const auto ar = al_if(al_is_pair(raw), [&]() { return al_head(raw); }, [&]() { return raw; });
    const auto nm = xa_xao_ext_name(sym);
    if (!(al_is_null(xa_sb_get(nm, local_set)))) {
      return xa_xao_a64_ext_lbls_loop(al_tail(extlist), local_set, acc);
    } else {
      return xa_xao_a64_ext_lbls_loop(
        al_tail(extlist),
        local_set,
        xa_sb_put(nm, al_list(al_cat("xfn:", nm), al_cat("xclo:", nm), ar), acc)
      );
    }
  }
}

/// Overlay local module function labels on top of the extern label map so local definitions shadow externs.
template <typename Tk = AlVal, typename Tv = AlVal>
[[nodiscard]] std::unordered_map<Tk, Tv> xa_xao_a64_overlay_map(std::vector<Tk> keys, std::unordered_map<Tk, Tv> src, std::unordered_map<Tk, Tv> dst) {
  if (al_list_empty(keys)) {
    return dst;
  } else {
    const auto k = al_head(keys);
    const auto h = xa_sb_get(k, src);
    return xa_xao_a64_overlay_map(
      al_tail(keys),
      src,
      al_if(al_is_null(h), [&]() { return dst; }, [&]() { return xa_sb_put(k, al_tail(h), dst); })
    );
  }
}

/// Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object.
[[nodiscard]] AlVal xa_xao_opt_hooks_a64(auto local_set, auto force) {
  if (!(al_truthy(force) || (!(al_is_null(xa_sb_get("xa-std-parse-lisp", local_set)))))) {
    return nullptr;
  } else {
    return al_list(
      al_list(al_sym("lbl"), "xfn___xa_parse_lisp"),
      al_list(al_sym("b"), "xfn:xa-std-parse-lisp"),
      al_list(al_sym("lbl"), "xfn___xa_format_sexp"),
      al_list(al_sym("b"), "xfn:xa-std-format-sexp"),
      al_list(al_sym("lbl"), "xfn___xa_format_program"),
      al_list(al_sym("b"), "xfn:xa-std-format-program"),
      al_list(al_sym("lbl"), "xfn___xa_sort_keys"),
      al_list(al_sym("b"), "xfn:xa-std-sort-keys"),
      al_list(al_sym("lbl"), "xfn___xa_f64_parse"),
      al_list(al_sym("b"), "xfn:xa-std-f64-parse")
    );
  }
}

/// Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`.
// local
[[nodiscard]] AlVal xa_air_xao_a64_compile_par(auto funcs, auto mod_data, auto fn_lbl_map, auto data_map, auto cmod, auto check_p) {
  if (al_truthy(check_p) || (xa_list_len(funcs) < int64_t{32})) {
    return xa_be_a64_compile_mod_loop_opts(
      funcs,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      check_p,
      nullptr
    );
  } else {
    const auto cmodp = al_if(al_is_null(mod_data), [&]() { return cmod; }, [&]() { return xa_air_preintern_data_loop(mod_data, cmod); });
    return xa_be_a64_compile_mod_par(funcs, fn_lbl_map, data_map, cmodp, nullptr, check_p);
  }
}

/// Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_a64_core_fmt(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems, auto xao7_p, auto xme_p) {
  const auto ifm = xa_xif_pick_item_metas(ifitems, nullptr);
  const auto unit = xa_nt_unit(forms0, xme_p);
  const auto mforms = xa_expand_program_if(al_head(unit), ifm);
  const auto privmap = xa_mod_unit_privmap(al_head(unit), ifm, al_tail(unit));
  [[maybe_unused]] const auto _pchk = xa_check_pure_syntax(mforms);
  const auto no_tc = xa_cli_no_typecheck_p();
  const auto strict_tc = al_if(al_equal(objid, "std_"), [&]() { return nullptr; }, [&]() { return xa_cli_strict_types_p(); });
  const auto o2 = xa_cli_o2_p();
  const auto mod0a = xa_cmod_new();
  const auto cflags = al_if((al_truthy(no_tc) || al_truthy(strict_tc)), [&]() { return xa_cflags_with_tc(nullptr, no_tc, strict_tc); }, [&]() { return nullptr; });
  const auto mod0b = al_if((al_truthy(o2) || al_truthy(no_tc) || al_truthy(strict_tc)), [&]() { return xa_cmod_upd(mod0a, al_sym(":o2"), al_list(o2, nullptr, nullptr, cflags)); }, [&]() { return mod0a; });
  const auto mod0 = xa_be_a64_cmod_with_dotprod(
    xa_be_a64_cmod_with_lse(
      xa_xao_cmod_fp_contract(xa_cmod_upd(mod0b, al_sym(":objpfx"), objid)),
      xa_be_a64_cli_lse_p()
    ),
    xa_be_a64_cli_dotprod_p()
  );
  const auto mod0e = xa_xao_seed_externs(extalist, mod0);
  const auto mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e);
  [[maybe_unused]] const auto _ffi = xa_ffi_validate_mod(mod1a);
  const auto gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a));
  const auto mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a));
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, nullptr));
  const auto mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), nullptr);
  const auto mod1s = al_if(al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u)), [&]() { return mod1s0; }, [&]() { return xa_check_fn_caps_mod(mod1s0, nullptr); });
  const auto mod1f = xa_infer_fixparams(mod1s);
  const auto mres0 = al_if(al_truthy(o2), [&]() { return xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), nullptr); }, [&]() { return nullptr; });
  const auto mod1ty0 = al_if(al_truthy(o2), [&]() { return xa_air_prep_cmod_canon_tail(mod1f, mres0, true); }, [&]() { return xa_infer_types_mod(mod1f); });
  const auto mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0);
  const auto local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), nullptr);
  const auto extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist);
  const auto alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
  const auto mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, AlMap{});
  const auto ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, AlMap{});
  const auto fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, AlMap{});
  const auto top_fn = xa_air_pick_top_fn_pfx(
    xa_cmod_xcmfuns(mod1ty),
    fn_lbl_map_ext,
    al_cat("xa_top_", objid),
    int64_t{0}
  );
  const auto lr = xa_air_l_lower_mod_cmod_opts(
    mod1ty,
    top_fn,
    al_list(al_cat("xao_", objid), true, ext_sigs)
  );
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn);
  const auto fn_lbl_map0 = xa_xao_a64_overlay_map(al_map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext);
  const auto data_map = xa_be_a64_build_data_map_loop(mod_data, AlMap{});
  const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto verify_ir = xa_cli_verify_ir_p();
  [[maybe_unused]] const auto _verify = al_if(al_truthy(verify_ir), [&]() { return xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, nullptr, ext_sigs)); }, [&]() { return true; });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, int64_t{0});
  const auto lam_dacc = xa_air_emit_lam_clos_loop(
    lfuncs,
    fn_lbl_map,
    top_fn,
    xa_cmod_xcmfuns(mod1ty),
    xa_cmod_xcmdata(mod1ty)
  );
  const auto cmod0b = xa_be_a64_cmod_set_data(mod1ty, lam_dacc);
  const auto f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), nullptr, nullptr);
  const auto u_res = xa_air_xao_a64_compile_par(
    al_head(f_sp),
    mod_data,
    fn_lbl_map,
    data_map,
    cmod0b,
    verify_ir
  );
  const auto u_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(u_res))) {
      throw std::runtime_error(al_str(al_tail(u_res)));
    } else {
      return al_tail(u_res);
    }
  }();
  const auto u_irs = al_nth(int64_t{0}, u_pl);
  const auto cmod0c1 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, u_pl));
  const auto t_res = [&]() -> AlVal {
    if (al_is_null(al_tail(f_sp))) {
      return xa_air_ok(al_list(nullptr, cmod0c1));
    } else {
      return xa_air_xao_a64_compile_par(
        al_tail(f_sp),
        mod_data,
        fn_lbl_map,
        data_map,
        cmod0c1,
        verify_ir
      );
    }
  }();
  const auto t_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(t_res))) {
      throw std::runtime_error(al_str(al_tail(t_res)));
    } else {
      return al_tail(t_res);
    }
  }();
  const auto t_irs = al_nth(int64_t{0}, t_pl);
  const auto cmod0c = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, t_pl));
  const auto hook_ir = xa_xao_opt_hooks_a64(local_set, forcehooks);
  const auto initlbl = al_cat("xa_init_", objid);
  const auto ipr = xa_be_a64_init_program_ir_as(initlbl, true, cmod0c, top_fn, fn_lbl_map);
  const auto mod5 = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto bt_end_lbl = al_cat(objid, "xbt_end");
  const auto code_forms = al_reverse(xa_rev_prepend(
    init_ir,
    xa_rev_prepend(
      hook_ir,
      xa_be_a64_flatten_irs(
        t_irs,
        al_cons(al_list(al_sym("lbl"), bt_end_lbl), xa_be_a64_flatten_irs(u_irs, nullptr))
      )
    )
  ));
  const auto tres0 = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_text_xao_bin(code_forms); }, [&]() { return xa_be_a64_enc_text_xao(code_forms); });
  const auto ute_pr = xa_xao_extract_user_text_end(al_nth(int64_t{2}, tres0), bt_end_lbl, nullptr);
  const auto user_text_end = al_head(ute_pr);
  const auto tres = al_list(
    al_nth(int64_t{0}, tres0),
    al_nth(int64_t{1}, tres0),
    al_tail(ute_pr),
    al_nth(int64_t{3}, tres0)
  );
  const auto g2 = xa_emit_data_bigslots(al_reverse(xa_cmod_xcmbigord(mod5)), mod5, nullptr);
  const auto g3 = xa_emit_data_quoslots(al_reverse(xa_cmod_xcmquos(mod5)), mod5, g2);
  const auto g4 = xa_emit_data_symslots(al_reverse(xa_cmod_xcmsymord(mod5)), mod5, g3);
  const auto ga = xa_be_a64_x86data_to_a64_loop(al_reverse(g4), nullptr);
  const auto gres = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_data_xao_bin(ga); }, [&]() { return xa_be_a64_enc_data_xao(ga); });
  const auto m1 = xa_emit_data_globs(al_reverse(xa_cmod_xcmglobord(mod5)), mod5, nullptr);
  const auto ma = xa_be_a64_x86data_to_a64_loop(al_reverse(m1), nullptr);
  const auto mres = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_data_xao_bin(ma); }, [&]() { return xa_be_a64_enc_data_xao(ma); });
  const auto c1 = xa_emit_data_symstrs(al_reverse(xa_cmod_xcmsymord(mod5)), mod5, nullptr);
  const auto c2 = xa_emit_data_bigstrs(al_reverse(xa_cmod_xcmbigord(mod5)), mod5, c1);
  const auto c3 = xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(mod5)), mod5, c2);
  const auto c4 = xa_rev_prepend(al_reverse(xa_cmod_xcmdata(mod5)), c3);
  const auto c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4);
  const auto ca = xa_be_a64_x86data_to_a64_loop(al_reverse(c5), nullptr);
  const auto cres = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_data_xao_bin(ca); }, [&]() { return xa_be_a64_enc_data_xao(ca); });
  const auto expnames = xa_export_names_for(mod5);
  return xa_xao_abi_desc_emit(
    mod5,
    lmod,
    xao7_p,
    [&]() -> AlVal {
      if (al_truthy(xao7_p)) {
        return xa_xao7_format(
          objid,
          initlbl,
          nullptr,
          tres,
          gres,
          mres,
          cres,
          expnames,
          mod5,
          true,
          user_text_end
        );
      } else {
        return xa_xao_format_a64(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end);
      }
    }()
  );
}

/// Compile one AArch64 module into `XAO1` text format.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_a64_core(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems) {
  return xa_compile_xao_a64_core_fmt(
    forms0,
    objid,
    extalist,
    forcehooks,
    ifitems,
    nullptr,
    nullptr
  );
}

/// Compile one AArch64 module into `XAO7` binary format.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_a64_core(auto forms0, auto objid, auto extalist, auto forcehooks, auto ifitems) {
  return xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, true, nullptr);
}

/// Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`.
// effects: (!io !try)
[[nodiscard]] AlVal xa_compile_rt_xao_a64_fmt(auto xao7_p) {
  const auto rt_pr = xa_air_rt_full_mod_and_lbl_map("aarch64");
  const auto rt_mod = al_head(rt_pr);
  const auto rt_fn_lbl_map = al_tail(rt_pr);
  const auto cmod0 = xa_be_a64_cmod_with_dotprod(
    xa_be_a64_cmod_with_lse(
      xa_cmod_upd(xa_cmod_new(), al_sym(":objpfx"), "_rt_"),
      xa_be_a64_cli_lse_p()
    ),
    xa_be_a64_cli_dotprod_p()
  );
  const auto rt_res = xa_be_a64_compile_mod_par_opts(
    rt_mod,
    rt_fn_lbl_map,
    cmod0,
    nullptr,
    true,
    nullptr,
    nullptr
  );
  const auto rt_pl = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(rt_res))) {
      throw std::runtime_error(al_str(al_tail(rt_res)));
    } else {
      return al_tail(rt_res);
    }
  }();
  const auto rt_irs = al_nth(int64_t{0}, rt_pl);
  const auto cmod1 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, rt_pl));
  const auto rt_code = al_reverse(xa_be_a64_flatten_irs(rt_irs, xa_rev_prepend(xa_be_a64_trampoline_ir(), nullptr)));
  const auto bclo_refs = al_map_keys(xa_air_rt_bclo_table());
  const auto extra_c = xa_be_a64_x86data_to_a64_loop(
    al_reverse(xa_rev_prepend(
      al_reverse(xa_cmod_xcmdata(cmod1)),
      xa_emit_data_strs(al_reverse(xa_cmod_xcmstrord(cmod1)), cmod1, nullptr)
    )),
    nullptr
  );
  const auto rt_data0 = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, nullptr), extra_c);
  const auto def_lbls = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_sb_put("xa_bss_base", true, AlMap{});
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_collect_lbls_into(rt_code, _x_th_1);
    return xa_be_a64_collect_lbls_into(rt_data0, _x_th_2);
  }();
  const auto jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, nullptr);
  const auto rt_data = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms), extra_c);
  const auto tres = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_text_xao_bin(rt_code); }, [&]() { return xa_be_a64_enc_text_xao(rt_code); });
  const auto gres = al_list(int64_t{0}, "", nullptr, nullptr);
  const auto mres = al_list(int64_t{0}, "", nullptr, nullptr);
  const auto cres = al_if(al_truthy(xao7_p), [&]() { return xa_be_a64_enc_data_xao_bin(rt_data); }, [&]() { return xa_be_a64_enc_data_xao(rt_data); });
  if (al_truthy(xao7_p)) {
    return xa_xao7_format(
      "_runtime",
      nullptr,
      true,
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      true,
      int64_t{0}
    );
  } else {
    return xa_xao_format_a64(
      "_runtime",
      "NONE",
      tres,
      gres,
      mres,
      cres,
      nullptr,
      xa_cmod_new(),
      int64_t{0}
    );
  }
}

/// Compile the AArch64 runtime into `XAO1` text format.
// effects: (!io !try)
[[nodiscard]] AlVal xa_compile_rt_xao_a64() {
  return xa_compile_rt_xao_a64_fmt(nullptr);
}

/// Compile the AArch64 runtime into `XAO7` binary format.
// effects: (!io !try)
[[nodiscard]] AlVal xa_compile_rt_xao7_a64() {
  return xa_compile_rt_xao_a64_fmt(true);
}

/// Compile the embedded standard library for AArch64 into a `std_` `XAO1` object.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_stdlib_xao_a64() {
  return xa_compile_xao_a64_core(xa_std_embedded_forms(), "std_", nullptr, true, nullptr);
}

/// Compile the embedded standard library for AArch64 into a `std_` `XAO7` object.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_stdlib_xao7_a64() {
  return xa_compile_xao7_a64_core(xa_std_embedded_forms(), "std_", nullptr, true, nullptr);
}

/// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao_a64(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao_a64_core(forms, objid, al_head(u), nullptr, al_tail(u));
}

/// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_compile_xao7_a64(auto forms, auto objid, auto extforms) {
  const auto u = xa_xao_unpack_extforms(extforms);
  return xa_compile_xao7_a64_core(forms, objid, al_head(u), nullptr, al_tail(u));
}

/// `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
/// Stage-0, where sys-argv is unavailable).
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_fp_contract() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_fp_contract_loop(xa_obj_cli_after_dd(al_tail(al_at_c<1>(r))), nullptr);
  } else {
    return nullptr;
  }
}

/// Last `--fp-contract=` value among the delimited driver flags `av`, or `v`.
[[nodiscard]] AlVal xa_cli_fp_contract_loop(auto av, auto v) {
  if (al_is_null(av)) {
    return v;
  } else if (al_equal(al_head(av), "--fp-contract=fast")) {
    return xa_cli_fp_contract_loop(al_tail(av), "fast");
  } else if (al_equal(al_head(av), "--fp-contract=off")) {
    return xa_cli_fp_contract_loop(al_tail(av), "off");
  } else {
    return xa_cli_fp_contract_loop(al_tail(av), v);
  }
}

/// Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
/// and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
/// build-mode suffix, which keys the XAO cache).
[[nodiscard]] AlVal xa_xao_fp_contract_key(auto mode) {
  if (al_equal(mode, "fast")) {
    return "fp-contract=fast";
  } else {
    return "";
  }
}

/// Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`.
// effects: (!io !try)
[[nodiscard]] AlVal xa_xao_cmod_fp_contract_mode(auto cmod, auto mode) {
  const auto eff = al_if(al_is_str(mode), [&]() { return mode; }, [&]() { return xa_cli_fp_contract(); });
  const auto k = xa_xao_fp_contract_key(eff);
  if (al_equal(k, "")) {
    return cmod;
  } else {
    return xa_cmod_set_cflags(
      cmod,
      xa_xao_cflags_put11(xa_cmod_cflags(cmod), int64_t{0}, k, nullptr)
    );
  }
}

/// XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
/// xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
// effects: (!io !try)
[[nodiscard]] AlVal xa_xao_cmod_fp_contract(auto cmod) {
  return xa_xao_cmod_fp_contract_mode(cmod, nullptr);
}

/// Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped).
[[nodiscard]] AlVal xa_xao_cflags_put11(auto cf, auto i, auto k, auto acc) {
  if (i == int64_t{11}) {
    return al_reverse(al_cons(k, acc));
  } else {
    return xa_xao_cflags_put11(
      al_if(al_is_pair(cf), [&]() { return al_tail(cf); }, [&]() { return nullptr; }),
      al_fx_add(i, int64_t{1}),
      k,
      al_cons(al_if(al_is_pair(cf), [&]() { return al_head(cf); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off).
[[nodiscard]] AlVal xa_cmod_fp_contract_key(auto cmod) {
  const auto k = xa_nth_safe(int64_t{11}, xa_cmod_cflags(cmod));
  if (al_is_str(k)) {
    return k;
  } else {
    return "";
  }
}

/// Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
/// finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
[[nodiscard]] AlVal xa_xao_abi_desc_emit(auto cmod, auto lmod, auto xao7_p, auto obj) {
  return xa_air_dual_abi_desc(cmod, lmod, xao7_p, obj);
}

/// Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
/// XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
[[nodiscard]] AlVal xa_xao_abi_entry_stale_rebuild(auto items) {
  return xa_xif_abi_entry_stale_items(items);
}

/// Verify that `s` is a valid 64-character lowercase hexadecimal digest.
[[nodiscard]] AlVal xa_mc_hex64_loop(auto s, auto i) {
  if (i >= int64_t{64}) {
    return true;
  } else {
    const auto c = al_at(s, i);
    if (((c >= int64_t{48}) && (c <= int64_t{57})) || ((c >= int64_t{97}) && (c <= int64_t{102}))) {
      return xa_mc_hex64_loop(s, al_fx_add(i, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint).
[[nodiscard]] AlVal xa_mc_valid_fp_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) == int64_t{64}),
        [&]() -> AlVal {
          return xa_mc_hex64_loop(s, int64_t{0});
        }
      );
    }
  );
}

/// Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_mc_dir_safe_p(auto mc_dir) {
  const auto r = al_try([=]() -> AlVal {
    const auto st = sys_lstat(mc_dir);
    return al_and(
      al_is_pair(st),
      [&]() -> AlVal {
        return al_and(
          al_nth(int64_t{3}, st),
          [&]() -> AlVal {
            return (((al_nth(int64_t{2}, st) & int64_t{4095}) == int64_t{448}) &&
              al_is_pair(sys_lstat(al_cat(mc_dir, "/."))));
          }
        );
      }
    );
  });
  return (al_eq(al_at_c<0>(r), al_sym("ok")) && (!al_is_null(al_at_c<1>(r))));
}

/// Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_mc_rand_uuid() {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file("/proc/sys/kernel/random/uuid");
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    al_is_str(al_at_c<1>(r)) &&
    (al_len(al_at_c<1>(r)) >= int64_t{36})) {
    return al_sub(al_at_c<1>(r), int64_t{0}, int64_t{36});
  } else {
    return nullptr;
  }
}

/// Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_modcache_read(auto path, auto key) {
  const auto sr = al_try([=]() -> AlVal {
    return sys_lstat(path);
  });
  if (!(al_eq(al_at_c<0>(sr), al_sym("ok")) &&
    al_is_pair(al_at_c<1>(sr)) &&
    (al_nth(int64_t{2}, al_at_c<1>(sr)) == int64_t{33152}) &&
    (al_head(al_at_c<1>(sr)) <= int64_t{33554432}))) {
    return nullptr;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r)))) {
      return nullptr;
    } else {
      const auto raw = al_at_c<1>(r);
      const auto n = al_len(raw);
      if ((n < int64_t{74}) ||
        (!(al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "ALNMC2\n"))) ||
        (!(al_at(raw, int64_t{71}) == int64_t{10}))) {
        return nullptr;
      } else {
        const auto csum = al_sub(raw, int64_t{7}, int64_t{71});
        const auto payload = al_sub(raw, int64_t{72}, n);
        const auto want = xa_xif_sha256_hex(al_cat("ALNMC2-SUM\n", al_cat(key, al_cat("\n", payload))));
        if (!(al_equal(want, csum))) {
          return nullptr;
        } else {
          const auto pr = al_try_parse_lisp(payload);
          if (al_eq(al_at_c<0>(pr), al_sym("ok")) &&
            al_is_pair(al_at_c<1>(pr)) &&
            al_is_null(al_tail(al_at_c<1>(pr)))) {
            return al_cons(al_sym("hit"), al_head(al_at_c<1>(pr)));
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xa_modcache_write(auto mc_dir, auto path, auto key, auto payload) {
  const auto id = xa_mc_rand_uuid();
  if (al_is_null(id)) {
    return nullptr;
  } else {
    const auto csum = xa_xif_sha256_hex(al_cat("ALNMC2-SUM\n", al_cat(key, al_cat("\n", payload))));
    const auto body = al_cat("ALNMC2\n", al_cat(csum, al_cat("\n", payload)));
    const auto tmp = al_cat(mc_dir, al_cat("/.tmp.", al_cat(id, ".mc2")));
    const auto wr = al_try([=]() -> AlVal {
      const auto r = al_sys_exec(al_list(
        "/bin/sh",
        "-c",
        "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"",
        "_",
        tmp,
        path
      ), body);
      return (al_head(r) == int64_t{0});
    });
    if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
      return true;
    } else {
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(tmp);
      }));
      return nullptr;
    }
  }
}

/// Scan a vector's elements onto the explicit non-finite `f64` check worklist.
// local
[[nodiscard]] AlVal xa_mc_push_vec(auto v, auto i, auto n, auto stk) {
  if (i >= n) {
    return stk;
  } else {
    return xa_mc_push_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), stk));
  }
}

/// Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip.
// local
[[nodiscard]] AlVal xa_mc_nonfinite_f64_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_f64(x)) {
      if ((x - x) == al_f64(int64_t{0})) {
        return xa_mc_nonfinite_f64_p(rem);
      } else {
        return true;
      }
    } else if (al_is_pair(x)) {
      return xa_mc_nonfinite_f64_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else if (al_is_vec(x)) {
      return xa_mc_nonfinite_f64_p(xa_mc_push_vec(x, int64_t{0}, al_len(x), rem));
    } else {
      return xa_mc_nonfinite_f64_p(rem);
    }
  }
}

/// Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xa_modcache_read_forms_file(auto mc_dir, auto comp_fp, auto fpath) {
  const auto raw = al_read_file(fpath);
  const auto src_h = xa_xif_sha256_hex(raw);
  const auto key = xa_xif_sha256_hex(al_cat("ALNMC2-FORMS\n", al_cat(comp_fp, al_cat("\n", al_cat(al_str(al_len(raw)), al_cat("\n", src_h))))));
  const auto cpath = al_cat(mc_dir, al_cat("/pf_", al_cat(key, ".mc2")));
  const auto hit = xa_modcache_read(cpath, key);
  if (al_is_pair(hit) && al_eq(al_head(hit), al_sym("hit"))) {
    return al_tail(hit);
  } else {
    const auto forms = xa_std_parse_lisp(raw);
    if (al_is_null(xa_mc_nonfinite_f64_p(al_list(forms)))) {
      (void)(xa_modcache_write(mc_dir, cpath, key, xa_std_format_sexp(forms)));
    }
    return forms;
  }
}

/// Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xa_modcache_read_forms_loop(auto mc_dir, auto comp_fp, auto paths, auto acc) {
  if (al_is_null(paths)) {
    return acc;
  } else {
    const auto fs = xa_modcache_read_forms_file(mc_dir, comp_fp, al_head(paths));
    return xa_modcache_read_forms_loop(mc_dir, comp_fp, al_tail(paths), xa_append_fast(acc, fs));
  }
}

