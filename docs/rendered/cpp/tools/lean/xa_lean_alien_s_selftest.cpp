// [Alien pure view (cpp) | 22 fns, 0 structs | 5 effectful]
// effects: sys-exec=6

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
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] int64_t xal_as_skip_ws_l(std::string s, int64_t i, int64_t n);
[[nodiscard]] int64_t xal_as_skip_ws_r(std::string s, int64_t lo, int64_t hi);

/// Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission.
[[nodiscard]] XalRespair xal_as_translate_str(std::string src, std::unordered_map<std::string, AlVal> cfg) {
  const auto pr = al_try_parse_lisp(src);
  if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
    return al_cons(nullptr, al_cat("parse error: ", al_str(al_at_c<1>(pr))));
  } else {
    return xal_let_ok(
      (amod(xal_as_analyze_module(al_at_c<1>(pr), cfg)))(),
      al_cons(true, xal_as_emit_module(amod, cfg))
    );
  }
}

/// Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed.
// local
[[nodiscard]] XalRespair xal_as_check_neg_cases(std::vector<std::vector<AlVal>> cases, int64_t idx) {
  if (al_list_empty(cases)) {
    return al_cons(true, idx);
  } else {
    const auto c = al_head(cases);
    const auto src = al_nth(int64_t{0}, c);
    const auto cfg = al_nth(int64_t{1}, c);
    const auto want = al_nth(int64_t{2}, c);
    const auto r = xal_as_translate_str(src, cfg);
    if (al_truthy(al_head(r))) {
      return al_cons(nullptr, al_cat("case ", al_str(idx), " unexpectedly succeeded: ", src));
    } else if ((al_len(want) > int64_t{0}) && (!(al_truthy(xal_str_contains_p(al_tail(r), want))))) {
      return al_cons(nullptr, al_cat("case ", al_str(idx), " wrong error '", al_tail(r), "' (expected '", want, "')"));
    } else {
      return xal_as_check_neg_cases(al_tail(cases), al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xal_as_neg_matrix_a() {
  const auto d = AlMap{};
  const auto st = al_put(AlMap{}, "standalone-leaves", true);
  const auto rk = al_put(AlMap{}, "roots", al_list("keep"));
  return std::vector<std::vector<AlVal>>{
    al_list("(def rt_bad ((x i64)) -> i64 (return x))", d, "reserved leaf name"),
    al_list("(def main () -> i64 (return 0))", d, "reserved leaf name"),
    al_list("(def xa_bad () -> i64 (return 0))", d, "reserved leaf name"),
    al_list(
      "(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
      d,
      "emitted Lean definition collision"
    ),
    al_list("(def end () -> i64 (return 0))", d, "Lean keyword"),
    al_list("(def none () -> i64 (return 0))", d, "Lean keyword"),
    al_list("(def match () -> i64 (return 0))", d, "Lean keyword"),
    al_list("(def oracle () -> i64 (return 0))", d, "AlienSModel prelude symbol"),
    al_list("(def io () -> i64 (return 0))", d, "AlienSModel prelude symbol"),
    al_list("(def fuel () -> i64 (return 0))", d, "collides with"),
    al_list(
      "(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
      d,
      "6 flattened ABI"
    ),
    al_list(
      "(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
      d,
      "6 flattened ABI"
    ),
    al_list(
      "(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
      st,
      "not allowed in --standalone-leaves"
    ),
    al_list(
      "(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
      st,
      "not allowed in --standalone-leaves"
    ),
    al_list("(def a () -> i64 (return (call-leaf a)))", d, "recursive call-leaf cycle"),
    al_list(
      "(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
      d,
      "recursive call-leaf cycle"
    ),
    al_list(
      "(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
      d,
      "same slice twice"
    ),
    al_list(
      "(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
      d,
      "same slice twice"
    ),
    al_list(
      "(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
      d,
      "(slice u8 mut)"
    ),
    al_list(
      "(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))",
      d,
      "popcnt is not ISR-safe"
    ),
    al_list(
      "(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
      d,
      "ISR leaf cannot call non-ISR"
    ),
    al_list("(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", d, "missing return"),
    al_list("(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", d, "missing return"),
    al_list(
      "(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
      rk,
      "missing return"
    ),
    al_list("(def f () -> i64 (break) (return 0))", d, "break outside while"),
    al_list(
      "(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))",
      d,
      "at-unchecked fails closed"
    ),
    al_list("(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", d, "(slice u8 mut)"),
    al_list(
      "(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))",
      d,
      "duplicate let binding"
    ),
    al_list(
      "(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))",
      d,
      "unsupported statement let"
    ),
    al_list(
      "(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))",
      d,
      "unsupported statement let*"
    ),
    al_list("(def f ((x i64)) -> i64 (let 123 (return x)))", d, "unsupported statement let"),
    al_list("(def f ((x i64)) -> i64 (return 1.5))", d, "f64"),
  };
}

/// Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xal_as_neg_matrix_b() {
  const auto d = AlMap{};
  const auto u = al_put(AlMap{}, "model-unchecked", true);
  const auto a64 = al_put(AlMap{}, "isa-oracle", "aarch64");
  const auto x64 = al_put(AlMap{}, "isa-oracle", "x86-64");
  const auto ram = al_put(AlMap{}, "mmio-model", "ram");
  return std::vector<std::vector<AlVal>>{
    al_list(
      "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
      d,
      "both RAM and MMIO"
    ),
    al_list(
      "(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
      u,
      "both RAM and MMIO"
    ),
    al_list(
      "(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
      d,
      "both RAM and MMIO"
    ),
    al_list(
      "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
      ram,
      "both RAM and MMIO"
    ),
    al_list("(def f () -> i64 (return (x64-rdtsc)))", d, "requires --isa-oracle"),
    al_list("(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", d, "requires --isa-oracle"),
    al_list("(def f () -> i64 (return (x64-rdtsc)))", a64, "does not match --isa-oracle"),
    al_list("(def f () -> i64 (a64-isb) (return 0))", x64, "does not match --isa-oracle"),
    al_list("(def f () -> i64 (x64-hlt) (return 0))", x64, "excluded in v1"),
    al_list("(def f () -> i64 (a64-wfi) (return 0))", a64, "excluded in v1"),
    al_list("(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", a64, "excluded in v1"),
    al_list(
      "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
      a64,
      "excluded in v1"
    ),
    al_list(
      "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
      a64,
      "excluded in v1"
    ),
    al_list(
      "(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))",
      a64,
      "disallowed or unknown"
    ),
    al_list(
      "(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))",
      a64,
      "cannot read write-only"
    ),
    al_list(
      "(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))",
      a64,
      "cannot write read-only"
    ),
  };
}

/// Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16.
// local
[[nodiscard]] std::string xal_as_mk_depth_chain(int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i == n) {
    return al_bytes_concat(al_reverse(al_cons(al_cat("(def d", al_str(n), " () '((def ok () -> i64 (return 0))))"), acc)));
  } else {
    return xal_as_mk_depth_chain(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cat("(def d", al_str(i), " () (append (d", al_str(al_fx_add(i, int64_t{1})), "))) "), acc)
    );
  }
}

/// Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection.
// local
[[nodiscard]] std::string xal_as_mk_diamond(int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i == n) {
    return al_bytes_concat(al_reverse(al_cons(al_cat("(def b", al_str(n), " () '((def ok () -> i64 (return 0))))"), acc)));
  } else {
    const auto nx = al_str(al_fx_add(i, int64_t{1}));
    return xal_as_mk_diamond(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cat("(def b", al_str(i), " () (append (b", nx, ") (b", nx, "))) "), acc)
    );
  }
}

/// Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup.
// local
[[nodiscard]] XalRespair xal_as_st_quoted_defs() {
  const auto good_src = "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))";
  const auto ext1 = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(good_src)),
    al_list("ab"),
    nullptr
  );
  const auto st_src = "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))";
  const auto pr2 = al_try_parse_lisp(st_src);
  const auto ext_st_bad = xal_as_extract_quoted_defs(al_at_c<1>(pr2), al_list("rt1"), nullptr);
  const auto ext_st_ok = xal_as_extract_quoted_defs(al_at_c<1>(pr2), al_list("rt1"), true);
  const auto cyc_src = "(def c1 () (append (c2))) (def c2 () (append (c1)))";
  const auto ext_cyc = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(cyc_src)),
    al_list("c1"),
    nullptr
  );
  const auto dyn_src = "(def d1 () (list 1 2))";
  const auto ext_dyn = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(dyn_src)),
    al_list("d1"),
    nullptr
  );
  const auto dup_src = "(def x () '()) (def x () '())";
  const auto ext_dup = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(dup_src)),
    al_list("x"),
    nullptr
  );
  const auto arg_src = "(def g (x) '())";
  const auto ext_arg = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(arg_src)),
    al_list("g"),
    nullptr
  );
  const auto ext_d16 = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(xal_as_mk_depth_chain(int64_t{0}, int64_t{16}, {}))),
    al_list("d0"),
    nullptr
  );
  const auto ext_dia = xal_as_extract_quoted_defs(
    al_at_c<1>(al_try_parse_lisp(xal_as_mk_diamond(int64_t{0}, int64_t{13}, {}))),
    al_list("b0"),
    nullptr
  );
  if (al_is_null(al_head(ext1)) || (!(xal_proper_list_len(al_tail(ext1)) == int64_t{2}))) {
    return al_cons(nullptr, "quoted-def append extraction failed");
  } else if (al_truthy(al_head(ext_st_bad))) {
    return al_cons(nullptr, "xa-air-rt-s-expand should fail without --standalone-leaves");
  } else if (al_is_null(al_head(ext_st_ok)) ||
    (!(xal_proper_list_len(al_tail(ext_st_ok)) == int64_t{1}))) {
    return al_cons(nullptr, "xa-air-rt-s-expand should succeed with --standalone-leaves");
  } else if (al_truthy(al_head(ext_cyc)) ||
    (!(al_truthy(xal_str_contains_p(al_tail(ext_cyc), "cycle"))))) {
    return al_cons(nullptr, "quoted-def cycle was not rejected");
  } else if (al_truthy(al_head(ext_dyn))) {
    return al_cons(nullptr, "dynamic quoted-def body was not rejected");
  } else if (al_truthy(al_head(ext_dup))) {
    return al_cons(nullptr, "duplicate quoted-def name was not rejected");
  } else if (al_truthy(al_head(ext_arg))) {
    return al_cons(nullptr, "non-zero-arity quoted-def was not rejected");
  } else if (al_truthy(al_head(ext_d16)) ||
    (!(al_truthy(xal_str_contains_p(al_tail(ext_d16), "depth"))))) {
    return al_cons(nullptr, "quoted-def depth 16 was not rejected");
  } else if (al_truthy(al_head(ext_dia)) ||
    (!(al_truthy(xal_str_contains_p(al_tail(ext_dia), "4096"))))) {
    return al_cons(nullptr, "quoted-def >4096 diamond blowup was not rejected");
  } else {
    return al_cons(true, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)");
  }
}

/// Trims leading and trailing ASCII spaces/CR/tabs from a string slice.
// local
[[nodiscard]] std::string xal_as_trim_spaces(std::string s) {
  const auto n = al_len(s);
  const auto lo = xal_as_skip_ws_l(s, int64_t{0}, n);
  const auto hi = xal_as_skip_ws_r(s, lo, n);
  return al_sub(s, lo, hi);
}

/// Finds the first non-whitespace index in `s` starting at `i`.
// local
[[nodiscard]] int64_t xal_as_skip_ws_l(std::string s, int64_t i, int64_t n) {
  if ((i >= n) ||
    (!((al_at(s, i) == int64_t{32}) ||
      (al_at(s, i) == int64_t{9}) ||
      (al_at(s, i) == int64_t{13})))) {
    return i;
  } else {
    return xal_as_skip_ws_l(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Finds one past the last non-whitespace index in `s[lo..hi)`.
// local
[[nodiscard]] int64_t xal_as_skip_ws_r(std::string s, int64_t lo, int64_t hi) {
  if ((hi <= lo) ||
    (!((al_at(s, al_fx_sub(hi, int64_t{1})) == int64_t{32}) ||
      (al_at(s, al_fx_sub(hi, int64_t{1})) == int64_t{9}) ||
      (al_at(s, al_fx_sub(hi, int64_t{1})) == int64_t{13})))) {
    return hi;
  } else {
    return xal_as_skip_ws_r(s, lo, al_fx_sub(hi, int64_t{1}));
  }
}

/// Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`.
// local
[[nodiscard]] bool xal_as_check_ax_list(std::vector<std::string> toks) {
  if (al_list_empty(toks)) {
    return true;
  } else {
    const auto ax = xal_as_trim_spaces(al_head(toks));
    if (al_equal(ax, "propext") || al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound")) {
      return xal_as_check_ax_list(al_tail(toks));
    } else {
      return false;
    }
  }
}

/// Splits string `s` at byte `sep` into a list of substrings.
// local
[[nodiscard]] std::vector<std::string> xal_as_split_byte(std::string s, int64_t sep, int64_t i, int64_t start, std::vector<std::string> acc) {
  if (i >= al_len(s)) {
    return al_reverse(al_cons(al_sub(s, start, al_len(s)), acc));
  } else if (al_at(s, i) == sep) {
    return xal_as_split_byte(
      s,
      sep,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xal_as_split_byte(s, sep, al_fx_add(i, int64_t{1}), start, acc);
  }
}

/// Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output.
// local
[[nodiscard]] int64_t xal_as_audit_ax_lines(std::vector<std::string> lines, int64_t cnt) {
  if (al_list_empty(lines)) {
    return cnt;
  } else {
    const auto ln = xal_as_trim_spaces(al_head(lines));
    if (al_len(ln) == int64_t{0}) {
      return xal_as_audit_ax_lines(al_tail(lines), cnt);
    } else if (al_truthy(xal_str_contains_p(ln, " does not depend on any axioms"))) {
      return xal_as_audit_ax_lines(al_tail(lines), al_fx_add(cnt, int64_t{1}));
    } else if (al_truthy(xal_str_contains_p(ln, " depends on axioms: ["))) {
      const auto lb = al_bytes_find_byte(ln, int64_t{0}, int64_t{91});
      const auto rb = al_bytes_find_byte(ln, int64_t{0}, int64_t{93});
      if ((lb < int64_t{0}) || (rb <= lb) || (!(al_fx_add(rb, int64_t{1}) == al_len(ln)))) {
        return int64_t{-1};
      } else {
        const auto inner = al_sub(ln, al_fx_add(lb, int64_t{1}), rb);
        const auto toks = xal_as_split_byte(inner, int64_t{44}, int64_t{0}, int64_t{0}, {});
        if (xal_as_check_ax_list(toks)) {
          return xal_as_audit_ax_lines(al_tail(lines), al_fx_add(cnt, int64_t{1}));
        } else {
          return int64_t{-1};
        }
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms.
[[nodiscard]] bool xal_as_axioms_strict_p(std::string out, std::string err, int64_t min_reports) {
  if ((al_len(err) > int64_t{0}) || al_truthy(xal_str_contains_p(out, "sorry"))) {
    return false;
  } else {
    const auto cnt = xal_as_audit_ax_lines(
      xal_as_split_byte(out, int64_t{10}, int64_t{0}, int64_t{0}, {}),
      int64_t{0}
    );
    return (cnt >= min_reports);
  }
}

/// Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit.
// local
[[nodiscard]] XalRespair xal_as_st_modes_and_neutral() {
  const auto fsrc = "(def fence_only () -> i64 (fence-seq) (return 0))";
  const auto r_tr = xal_as_translate_str(fsrc, al_put(AlMap{}, "mmio-model", "trace"));
  const auto r_rm = xal_as_translate_str(fsrc, al_put(AlMap{}, "mmio-model", "ram"));
  const auto r_ri = xal_as_translate_str(
    fsrc,
    al_put(al_put(AlMap{}, "mmio-model", "ram"), "isa-oracle", "aarch64")
  );
  const auto nsrc = al_cat("(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n", "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n", "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n", "    (return (+ a b))))");
  const auto r_neu = xal_as_translate_str(nsrc, al_put(AlMap{}, "mmio-model", "trace"));
  const auto usrc = "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))";
  const auto r_u = xal_as_translate_str(usrc, al_put(AlMap{}, "model-unchecked", true));
  const auto rsrc = al_cat("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n", "(def dead () -> i64 (return (sizeof Unused)))\n", "(def keep () -> i64 (return (sizeof Used)))");
  const auto r_sh = xal_as_translate_str(rsrc, al_put(AlMap{}, "roots", al_list("keep")));
  const auto mod_ok = al_and(
    xal_as_valid_lean_mod_p("Foo.Bar"),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xal_as_valid_lean_mod_p("Foo.end"))),
        [&]() -> AlVal {
          return al_and(
            xal_as_valid_lean_seg_p("AlienSModel"),
            [&]() -> AlVal {
              return ((!al_truthy(xal_as_valid_lean_seg_p("Foo.Bar"))) &&
                (!al_truthy(xal_as_valid_lean_seg_p("end"))));
            }
          );
        }
      );
    }
  );
  const auto ax_ok = (xal_as_axioms_strict_p(
      "'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n",
      "",
      int64_t{2}
    ) &&
    (!(xal_as_axioms_strict_p(
      "'t1' depends on axioms: [propext, Lean.ofReduceBool]\n",
      "",
      int64_t{1}
    ))) &&
    (!(xal_as_axioms_strict_p("'t1' depends on axioms: [myCustomAx]\n", "", int64_t{1}))));
  if (al_is_null(al_head(r_tr)) ||
    (!(al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_tr)), "def fence_only {σ : Type}"))))) {
    return al_cons(nullptr, "fence_only trace mode should thread IoEnv");
  } else if (al_is_null(al_head(r_rm)) ||
    al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_rm)), "def fence_only {σ : Type}")) ||
    (!(al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_rm)), "def fence_only : SRes Word (Unit)"))))) {
    return al_cons(nullptr, "fence_only ram mode should be pure Unit without IoEnv");
  } else if (al_is_null(al_head(r_ri)) ||
    (!(al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_ri)), "def fence_only {σ : Type}"))))) {
    return al_cons(nullptr, "fence_only ram+isa mode should thread IoEnv");
  } else if (al_is_null(al_head(r_neu))) {
    return al_cons(nullptr, al_cat("region-neutral len helper failed: ", al_tail(r_neu)));
  } else if (al_is_null(al_head(r_u)) ||
    (!(al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_u)), "PROVENANCE: --model-unchecked-as-checked"))))) {
    return al_cons(nullptr, "at-unchecked provenance comment missing");
  } else if (al_is_null(al_head(r_sh)) ||
    al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_sh)), "def dead")) ||
    al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_sh)), "unused_sizeof")) ||
    (!(al_truthy(xal_str_contains_p(al_at_c<0>(al_tail(r_sh)), "used_sizeof"))))) {
    return al_cons(nullptr, "--roots dependency shaking failed");
  } else if (!al_truthy(mod_ok)) {
    return al_cons(nullptr, "L7 Lean module/prelude-module keyword or dotted validation failed");
  } else if (!al_truthy(ax_ok)) {
    return al_cons(nullptr, "strict #print axioms allowlist parser failed");
  } else {
    return al_cons(true, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok");
  }
}

/// Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity.
// local
[[nodiscard]] std::string xal_as_live_kernel_src() {
  return al_cat("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n", "(struct-layout :packed MyPRec (a u8) (b u16))\n", "(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n", "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n", "(def mut_to_ro ((w (slice u8 mut))) -> i64\n", "  (let ((v1 i64 (call-leaf bump w)))\n", "    (return (+ v1 (call-leaf read0 w)))))\n", "(def trap_after_write ((a (slice u8 mut))) -> i64\n", "  (put! a 0 99)\n", "  (return (at a 999)))\n", "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n", "  (put! b 0 77)\n", "  (return (call-leaf trap_after_write a)))\n", "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n", "  (let ((spins i64 0))\n", "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n", "      (set! spins (+ spins 1)))\n", "    (return (+ spins (popcnt-swar 255)))))\n", "(def sc_and ((a (slice u8 mut))) -> i64\n", "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n", "    (return 1)\n", "    (return 0)))\n", "(def shadow_let ((x i64)) -> i64\n", "  (let ((x i64 10) (y i64 x))\n", "    (let ((x i64 20))\n", "      (set! x 30))\n", "    (return (+ x y))))\n", "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n", "  (let ((y i64 x_1))\n", "    (set! x (+ x 1))\n", "    (return (+ x_1 y))))\n", "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n", "  (return (+ (* a-b 10) a_b)))\n", "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n", "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n", "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n", "  (while (> fuel 0)\n", "    (set! fuel (- fuel 1))\n", "    (set! io (+ io 1)))\n", "  (return (+ (+ |BitVec| |Nat|) io)))\n", "(def le_struct ((buf (slice u8 mut))) -> i64\n", "  (field-put! MyRec b buf 0 513)\n", "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n", "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n", "  (let* ((n1 i64 (call-leaf slen regs))\n", "         (n2 i64 (call-leaf slen ram))\n", "         (m0 i64 (mmio-load-u32 regs 0))\n", "         (sr i64 (a64-mrs mpidr_el1)))\n", "    (a64-isb)\n", "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n", "    (return (+ n1 n2))))\n");
}

/// Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite.
// local
[[nodiscard]] std::string xal_as_live_kernel_checks() {
  return al_cat("\nopen AlienSModel\n", "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n", "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n", "theorem st_mut_to_ro :\n", "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n", "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n", "    | _ => false) = true := rfl\n", "theorem st_callee_trap_wb :\n", "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n", "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n", "    | _ => false) = true := rfl\n", "theorem st_spin_lock_cas :\n", "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n", "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n", "    | _ => false) = true := rfl\n", "theorem st_align_trap_1_7 :\n", "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n", "    | none => true\n", "    | some _ => false) = true := rfl\n", "theorem st_sc_and_lhs_mut :\n", "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n", "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n", "    | _ => false) = true := rfl\n", "theorem st_shadow_let :\n", "    (match AlienSSelfTest.shadow_let 7#64 with\n", "    | SRes.ok v () => v == 17#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_x1 :\n", "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n", "    | SRes.ok v () => v == 14#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_dash :\n", "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n", "    | SRes.ok v () => v == 34#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_resv :\n", "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n", "    | SRes.ok v () => v == 21#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_bitvec :\n", "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n", "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n", "    | _ => false) = true := rfl\n", "theorem st_le_struct :\n", "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n", "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n", "    | _ => false) = true := rfl\n", "private def testOracle : Unit → IoOp → IoReply × Unit\n", "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n", "  | (), .a64Mrs _ => (.word 0x42#64, ())\n", "  | (), _ => (.unit, ())\n", "theorem st_mixed_mmio_isa_order :\n", "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n", "    | SRes.ok v io' =>\n", "      v == 24#64 &&\n", "      io'.events == [\n", "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n", "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n", "        IoEvent.a64Isb,\n", "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n", "      ]\n", "    | _ => false) = true := rfl\n", "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n", "#print axioms st_mut_to_ro\n", "#print axioms st_callee_trap_wb\n", "#print axioms st_spin_lock_cas\n", "#print axioms st_sc_and_lhs_mut\n", "#print axioms st_cap_x1\n", "#print axioms st_cap_dash\n", "#print axioms st_cap_resv\n", "#print axioms st_cap_bitvec\n", "#print axioms st_mixed_mmio_isa_order\n");
}

/// Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`.
// effects: !exec
[[nodiscard]] std::vector<AlVal> xal_as_run_lean_strict(std::string lean_bin, std::string tmp_dir, std::string path, bool use_lp, std::optional<std::string> out_olean) {
  const auto args = al_list(lean_bin, "-DwarningAsError=true", al_cat("--root=", tmp_dir));
  const auto cmd = al_append(args, al_if(al_is_null(out_olean), [&]() { return al_list(path); }, [&]() { return al_list("-o", out_olean, path); }));
  const auto lp = al_if(use_lp, [&]() { return tmp_dir; }, [&]() { return ""; });
  return al_sys_exec(al_append(al_list(
    "/bin/sh",
    "-c",
    "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
    "_",
    lp
  ), cmd), "");
}

/// Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage.
// local
// effects: (!io !exec)
[[nodiscard]] std::vector<AlVal> xal_as_exec_self(std::vector<std::string> args) {
  return al_sys_exec(al_append(al_list("/bin/sh", "-c", "exec -- \"$@\"", "_", al_head(al_sys_argv())), args), "");
}

/// Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] bool xal_as_st_cli_check(std::string as_dir, std::string src) {
  const auto src_path = al_cat(as_dir, "/cli_check.aln");
  const auto out_path = al_cat(as_dir, "/cli_check.lean");
  [[maybe_unused]] const auto _ws = al_write_file(src_path, src);
  const auto base = al_list(
    "--alien-s",
    "--file",
    src_path,
    "--out",
    out_path,
    "--module",
    "AlienSSelfTest",
    "--import-prelude",
    "--mmio-model",
    "trace",
    "--isa-oracle",
    "aarch64"
  );
  const auto ex_gen = xal_as_exec_self(base);
  const auto gen_ok = al_and(
    (al_nth(int64_t{0}, ex_gen) == int64_t{0}),
    [&]() -> AlVal {
      return xal_regular_file_p(out_path);
    }
  );
  const auto ex_ok = al_if(al_truthy(gen_ok), [&]() { return xal_as_exec_self(al_append(base, al_list("--check"))); }, [&]() { return al_list(int64_t{1}, "", "gen failed"); });
  [[maybe_unused]] const auto _wt = al_if(al_truthy(gen_ok), [&]() { return al_write_file(out_path, al_cat(al_read_file(out_path), " ")); }, [&]() { return nullptr; });
  const auto ex_bad = al_if(al_truthy(gen_ok), [&]() { return xal_as_exec_self(al_append(base, al_list("--check"))); }, [&]() { return al_list(int64_t{0}, "", ""); });
  const auto ex_m = xal_as_exec_self(std::vector<std::string>{"--alien-s", "--file", src_path, "--module", "Foo.end"});
  const auto ex_p = xal_as_exec_self(
    std::vector<std::string>{
      "--alien-s",
      "--file",
      src_path,
      "--import-prelude",
      "--prelude-module",
      "Foo.Bar",
    }
  );
  const auto pure_p = al_cat(as_dir, "/pure_mod.aln");
  [[maybe_unused]] const auto _wp = al_write_file(pure_p, "(def f ((x i64)) -> i64 (+ x 1))\n");
  const auto ex_pm = xal_as_exec_self(std::vector<std::string>{"--file", pure_p, "--module", "Bad\naxiom evil : False"});
  const auto badlet_p = al_cat(as_dir, "/bad_let.aln");
  [[maybe_unused]] const auto _wb = al_write_file(badlet_p, "(def f () (let (x) x))\n");
  const auto ex_bl = xal_as_exec_self(std::vector<std::string>{"--file", badlet_p});
  const auto bl_ok = ((!(al_nth(int64_t{0}, ex_bl) == int64_t{0})) &&
    (!(al_truthy(xal_str_contains_p(al_nth(int64_t{2}, ex_bl), "Backtrace")))));
  const auto sym_tgt = al_cat(as_dir, "/sym_tgt.txt");
  const auto sym_out = al_cat(as_dir, "/sym.out");
  [[maybe_unused]] const auto _wtgt = al_write_file(sym_tgt, "KEEP");
  [[maybe_unused]] const auto _wln = al_sys_exec(al_list("/bin/ln", "-s", sym_tgt, sym_out), "");
  const auto ex_sym = xal_as_exec_self(std::vector<std::string>{"--file", pure_p, "--out", sym_out});
  const auto sym_ok = ((!(al_nth(int64_t{0}, ex_sym) == int64_t{0})) && al_equal(al_read_file(sym_tgt), "KEEP"));
  const auto ex_ali = xal_as_exec_self(std::vector<std::string>{"--file", pure_p, "--out", pure_p});
  const auto ali_ok = al_and(
    (!(al_nth(int64_t{0}, ex_ali) == int64_t{0})),
    [&]() -> AlVal {
      return xal_str_contains_p(al_read_file(pure_p), "(def f");
    }
  );
  const auto col_dir = al_cat(as_dir, "/c:dir");
  const auto col_src = al_cat(col_dir, "/col_src.aln");
  [[maybe_unused]] const auto _mkc = al_sys_mkdir(col_dir);
  [[maybe_unused]] const auto _wc = al_write_file(col_src, src);
  const auto ex_cali = xal_as_exec_self(
    std::vector<std::string>{
      "--alien-s",
      "--source",
      al_cat(col_src, ":add_one"),
      "--out",
      col_src,
    }
  );
  const auto cali_ok = ((!(al_nth(int64_t{0}, ex_cali) == int64_t{0})) && al_equal(al_read_file(col_src), src));
  const auto ex_cplain = xal_as_exec_self(
    std::vector<std::string>{
      "--alien-s",
      "--source",
      col_src,
      "--module",
      "AlienSSelfTest",
      "--import-prelude",
      "--mmio-model",
      "trace",
      "--isa-oracle",
      "aarch64",
    }
  );
  const auto cplain_ok = (al_nth(int64_t{0}, ex_cplain) == int64_t{0});
  const auto nr_path = al_cat(col_dir, "/no_read.aln");
  [[maybe_unused]] const auto _wnr = al_write_file(nr_path, src);
  [[maybe_unused]] const auto _ch0 = al_sys_exec(al_list("/bin/chmod", "000", nr_path), "");
  const auto ex_nr = xal_as_exec_self(std::vector<std::string>{"--alien-s", "--file", nr_path});
  [[maybe_unused]] const auto _ch6 = al_sys_exec(al_list("/bin/chmod", "644", nr_path), "");
  const auto nr_ok = ((!(al_nth(int64_t{0}, ex_nr) == int64_t{0})) &&
    (!(al_truthy(xal_str_contains_p(al_nth(int64_t{2}, ex_nr), "Backtrace")))));
  const auto ex_jb = xal_as_exec_self(std::vector<std::string>{"--jobs", "999999999999999999999999999999"});
  const auto jb_ok = (al_nth(int64_t{0}, ex_jb) == int64_t{2});
  const auto ex_dir = xal_as_exec_self(std::vector<std::string>{"--file", pure_p, "--out", as_dir});
  const auto dir_ok = ((!(al_nth(int64_t{0}, ex_dir) == int64_t{0})) &&
    (!(al_truthy(xal_str_contains_p(al_nth(int64_t{2}, ex_dir), "Backtrace")))));
  const auto ex_dd = xal_as_exec_self(std::vector<std::string>{"--file", pure_p, "--", "--bogus"});
  const auto dd_ok = (!(al_nth(int64_t{0}, ex_dd) == int64_t{0}));
  const auto fifo_p = al_cat(as_dir, "/in.fifo");
  const auto loop_a = al_cat(as_dir, "/eloop_a");
  const auto loop_b = al_cat(as_dir, "/eloop_b");
  [[maybe_unused]] const auto _mkfe = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
    "_",
    fifo_p,
    loop_a,
    loop_b
  ), "");
  const auto ex_fifo = xal_as_exec_self(std::vector<std::string>{"--file", fifo_p});
  const auto ex_loop = xal_as_exec_self(std::vector<std::string>{"--file", loop_a});
  const auto fe_ok = ((!(al_nth(int64_t{0}, ex_fifo) == int64_t{0})) &&
    (!(al_truthy(xal_str_contains_p(al_nth(int64_t{2}, ex_fifo), "Backtrace")))) &&
    (!(al_nth(int64_t{0}, ex_loop) == int64_t{0})) &&
    (!(al_truthy(xal_str_contains_p(al_nth(int64_t{2}, ex_loop), "Backtrace")))) &&
    (!al_truthy(xal_regular_file_p(fifo_p))) &&
    (!al_truthy(xal_regular_file_p(loop_a))) &&
    (!al_truthy(xal_executable_p(fifo_p))) &&
    (!al_truthy(xal_executable_p(loop_a))));
  const auto ok = al_and(
    gen_ok,
    [&]() -> AlVal {
      return al_and(
        (al_nth(int64_t{0}, ex_ok) == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (!(al_nth(int64_t{0}, ex_bad) == int64_t{0})),
            [&]() -> AlVal {
              return al_and(
                (!(al_nth(int64_t{0}, ex_m) == int64_t{0})),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_nth(int64_t{0}, ex_p) == int64_t{0})),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_nth(int64_t{0}, ex_pm) == int64_t{0})),
                        [&]() -> AlVal {
                          return al_and(
                            bl_ok,
                            [&]() -> AlVal {
                              return al_and(
                                sym_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    ali_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        cali_ok,
                                        [&]() -> AlVal {
                                          return al_and(
                                            cplain_ok,
                                            [&]() -> AlVal {
                                              return al_and(
                                                nr_ok,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    jb_ok,
                                                    [&]() -> AlVal {
                                                      return al_and(dir_ok, [&]() -> AlVal { return al_and(dd_ok, [&]() -> AlVal { return fe_ok; }); });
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
  return al_truthy(xal_st_report(
    "alien-s-cli-check-and-flags",
    ok,
    al_if(al_truthy(ok), [&]() { return "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected"; }, [&]() { return al_cat("gen=", al_str(al_nth(int64_t{0}, ex_gen)), " ok=", al_str(al_nth(int64_t{0}, ex_ok)), " bad=", al_str(al_nth(int64_t{0}, ex_bad)), " mod=", al_str(al_nth(int64_t{0}, ex_m)), " pre=", al_str(al_nth(int64_t{0}, ex_p)), " err=", al_nth(int64_t{2}, ex_gen)); })
  ));
}

/// Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] std::pair<bool, int64_t> xal_as_st_live_lean(std::optional<std::string> lean_bin, std::string tmp_dir) {
  const auto as_dir = al_cat(tmp_dir, "/alien_s_st");
  [[maybe_unused]] const auto _mk = al_sys_mkdir(as_dir);
  const auto src = xal_as_live_kernel_src();
  const auto dk = xal_as_st_cli_check(as_dir, src);
  const auto cfg = al_put(al_put(al_put(al_put(AlMap{}, "module", "AlienSSelfTest"), "import-prelude", true), "mmio-model", "trace"), "isa-oracle", "aarch64");
  const auto tr = xal_as_translate_str(src, cfg);
  if (al_is_null(al_head(tr))) {
    return std::pair<bool, int64_t>{al_and(
      dk,
      [&]() -> AlVal {
        return xal_st_report("alien-s-live-lean4", nullptr, al_tail(tr));
      }
    ), int64_t{0}};
  } else if (al_is_null(lean_bin)) {
    return std::pair<bool, int64_t>{al_and(dk, [&]() -> AlVal { return xal_st_skip("alien-s-live-lean4"); }), int64_t{1}};
  } else {
    const auto emitted = al_at_c<0>(al_tail(tr));
    const auto vopts = al_put(AlMap{}, "lean", lean_bin);
    const auto vcli = xal_as_verify_lean(vopts, "AlienSSelfTest", emitted, true, "AlienSModel");
    const auto pre_lean = al_cat(as_dir, "/AlienSModel.lean");
    const auto pre_olean = al_cat(as_dir, "/AlienSModel.olean");
    [[maybe_unused]] const auto _wp = al_write_file(pre_lean, xal_as_emit_prelude_standalone("AlienSModel"));
    const auto ex_pre = xal_as_run_lean_strict((*lean_bin), as_dir, pre_lean, false, pre_olean);
    const auto test_lean = al_cat(as_dir, "/AlienSSelfTest.lean");
    const auto full_src = al_cat(emitted, xal_as_live_kernel_checks());
    [[maybe_unused]] const auto _wt = al_write_file(test_lean, full_src);
    const auto ex_t = al_if((al_nth(int64_t{0}, ex_pre) == int64_t{0}), [&]() { return xal_as_run_lean_strict((*lean_bin), as_dir, test_lean, true, std::nullopt); }, [&]() { return ex_pre; });
    const auto rc = al_nth(int64_t{0}, ex_t);
    const auto out = al_nth(int64_t{1}, ex_t);
    const auto err = al_nth(int64_t{2}, ex_t);
    const auto ax_ok = xal_as_axioms_strict_p(out, err, int64_t{10});
    const auto ok = al_and(
      al_head(vcli),
      [&]() -> AlVal {
        return al_and(
          (al_nth(int64_t{0}, ex_pre) == int64_t{0}),
          [&]() -> AlVal {
            return al_and((rc == int64_t{0}), [&]() -> AlVal { return ax_ok; });
          }
        );
      }
    );
    return std::pair<bool, int64_t>{al_and(
      dk,
      [&]() -> AlVal {
        return xal_st_report(
          "alien-s-live-lean4",
          ok,
          al_if(al_truthy(ok), [&]() { return al_cat("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=", al_str(al_at_c<4>(al_at_c<1>(al_tail(tr))))); }, [&]() { return al_cat("vcli=", al_if(al_truthy(al_head(vcli)), [&]() { return "ok"; }, [&]() { return al_tail(vcli); }), " rc=", al_str(rc), " ax=", (al_truthy(ax_ok) ? "ok" : "bad"), " out=", out, " err=", err); })
        );
      }
    ), int64_t{0}};
  }
}

/// Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4).
// effects: (!io !fs !exec !try)
[[nodiscard]] std::pair<bool, int64_t> xal_st_run_alien_s(std::optional<std::string> lean_bin, std::string tmp_dir) {
  const auto na = xal_as_check_neg_cases(xal_as_neg_matrix_a(), int64_t{0});
  const auto nb = xal_as_check_neg_cases(xal_as_neg_matrix_b(), int64_t{0});
  const auto k_neg = xal_st_report(
    "alien-s-negative-validation",
    al_and(al_head(na), [&]() -> AlVal { return al_head(nb); }),
    [&]() -> AlVal {
      if (al_truthy(al_head(na)) && al_truthy(al_head(nb))) {
        return al_cat("rejected=", al_str(al_fx_add(al_tail(na), al_tail(nb))), " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)");
      } else if (al_is_null(al_head(na))) {
        return al_tail(na);
      } else {
        return al_tail(nb);
      }
    }()
  );
  const auto qd = xal_as_st_quoted_defs();
  const auto k_qd = xal_st_report("alien-s-quoted-defs", al_head(qd), al_tail(qd));
  const auto md = xal_as_st_modes_and_neutral();
  const auto k_md = xal_st_report("alien-s-modes-and-neutral", al_head(md), al_tail(md));
  const auto lv = xal_as_st_live_lean(lean_bin, tmp_dir);
  return std::pair<bool, int64_t>{al_and(
    k_neg,
    [&]() -> AlVal {
      return al_and(
        k_qd,
        [&]() -> AlVal {
          return al_and(k_md, [&]() -> AlVal { return al_head(lv); });
        }
      );
    }
  ), al_tail(lv)};
}

