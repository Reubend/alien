// [Alien pure view (cpp) | 24 fns, 0 structs | 4 effectful]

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
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

/// True when `hn` names a structural record type head (`record` or `!record`).
[[nodiscard]] bool xaf_t15_record_head_p(auto hn) {
  return (al_equal(hn, "record") || al_equal(hn, "!record"));
}

/// True when `s` is a keyword symbol name (`:foo`, length >= 2).
[[nodiscard]] bool xaf_t15_kw_sym_p(auto s) {
  return (al_is_str(s) && (al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{58}));
}

/// True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`.
[[nodiscard]] bool xaf_t15_assoc_entry_p(auto nd) {
  return (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(nd)))), ":type"));
}

/// Lowercase associated type member name declared by `(:type Name ...)`, or nil.
[[nodiscard]] AlVal xaf_t15_assoc_member_name(auto nd) {
  if (xaf_t15_assoc_entry_p(nd) && al_is_pair(al_tail(al_at_c<1>(nd)))) {
    return xaf_sym_low(xaf_item_node(al_head(al_tail(al_at_c<1>(nd)))));
  } else {
    return nullptr;
  }
}

/// Collect bare lowercase type variable names from a list of symbol items into a map.
// local
[[nodiscard]] AlVal xaf_t15_bare_tyvar_set(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else if (al_truthy(xaf_impl_tyvar_sym_p(xaf_item_node(al_head(items))))) {
    return xaf_t15_bare_tyvar_set(
      al_tail(items),
      al_put(acc, xaf_sym_low(xaf_item_node(al_head(items))), true)
    );
  } else {
    return nullptr;
  }
}

/// True when any CST node under `nd` mentions a symbol present in `vset`.
// local
[[nodiscard]] bool xaf_t15_node_uses_var_p(auto nd, auto vset) {
  if (al_truthy(xaf_is_sym_node(nd))) {
    return al_has(vset, al_at_c<2>(nd));
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    return al_truthy(xaf_any_p(
      al_at_c<1>(nd),
      [=](auto it) -> AlVal {
        return xaf_t15_node_uses_var_p(xaf_item_node(it), vset);
      }
    ));
  } else {
    return false;
  }
}

/// Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
/// defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
/// tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
[[nodiscard]] bool xaf_t15_pimpl_hdr_p(std::vector<AlVal> a0, std::vector<AlVal> a1) {
  return (al_eq(al_at_c<0>(a1), al_sym("list")) &&
    al_is_pair(al_at_c<1>(a1)) &&
    al_is_pair(al_tail(al_at_c<1>(a1))) &&
    al_truthy([&]() -> AlVal {
      const auto h1 = xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(a1))));
      return al_and(
        (!al_is_null(h1)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xaf_defun_head_p(h1))),
            [&]() -> AlVal {
              return al_and(
                (!xaf_t15_kw_sym_p(h1)),
                [&]() -> AlVal {
                  return al_or(
                    xaf_t18b_impl_prefix_p(a0),
                    [&]() -> AlVal {
                      return al_or(
                        xaf_impl_cons_shape_p(a0),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(al_at_c<0>(a0), al_sym("list")),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_pair(al_at_c<1>(a0)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(al_tail(al_at_c<1>(a0))),
                                    [&]() -> AlVal {
                                      return [&]() -> AlVal {
                                        const auto vset = xaf_t15_bare_tyvar_set(al_at_c<1>(a0), AlMap{});
                                        return al_and(
                                          (!al_is_null(vset)),
                                          [&]() -> AlVal {
                                            return xaf_any_p(
                                              al_tail(al_at_c<1>(a1)),
                                              [=](auto it) -> AlVal {
                                                return xaf_t15_node_uses_var_p(xaf_item_node(it), vset);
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
    }()));
}

/// True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
/// preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
[[nodiscard]] bool xaf_t15_no_fold_trait_impl_p(std::string hn, std::vector<std::vector<AlVal>> hdr, std::vector<std::vector<AlVal>> members) {
  return (al_truthy(xaf_any_p(
      members,
      [=](auto it) -> AlVal {
        return xaf_t15_assoc_entry_p(xaf_item_node(it));
      }
    )) ||
    al_truthy([&]() -> AlVal {
      const auto app_it = al_if((al_equal(hn, "impl") && al_is_pair(al_tail(hdr))), [&]() { return al_head(al_tail(hdr)); }, [&]() { return al_head(hdr); });
      const auto app_nd = xaf_item_node(app_it);
      return (al_eq(al_at_c<0>(app_nd), al_sym("list")) &&
        (xaf_list_len(al_at_c<1>(app_nd)) >= int64_t{3}));
    }()));
}

/// Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies.
[[nodiscard]] std::vector<AlVal> xaf_t15_flags_no_fold(std::vector<AlVal> flags) {
  return std::vector<AlVal>{
    al_at_c<0>(flags),
    al_at_c<1>(flags),
    al_at_c<2>(flags),
    al_at_c<3>(flags),
    nullptr,
    nullptr,
  };
}

/// Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout.
// local
[[nodiscard]] AlVal xaf_t15_mk_rec_node(auto items, auto trail) {
  return std::vector<AlVal>{
    al_sym("list"),
    items,
    trail,
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    al_sym("type-rec"),
  };
}

/// Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses.
// local
[[nodiscard]] AlVal xaf_t15_mk_where_hdr_node(auto items, auto trail) {
  return std::vector<AlVal>{
    al_sym("list"),
    items,
    trail,
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    al_sym("t15-where-hdr"),
  };
}

/// Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t15_xform_rec_field(auto it, auto bound, auto flags) {
  const auto nd = xaf_item_node(it);
  if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
    return std::make_tuple(nullptr, it);
  } else {
    const auto xs = al_at_c<1>(nd);
    if ((xaf_list_len(xs) == int64_t{2}) &&
      xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(al_head(xs))))) {
      const auto [chg, ty2] = xaf_xform_type_node(xaf_item_node(al_head(al_tail(xs))), bound, flags);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_item_with_node(
          it,
          xaf_mk_list_node(
            al_list(al_head(xs), xaf_item_with_node(al_head(al_tail(xs)), ty2)),
            al_at_c<2>(nd)
          )
        ));
      } else {
        return std::make_tuple(nullptr, it);
      }
    } else if ((xaf_list_len(xs) == int64_t{3}) &&
      xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(al_head(xs)))) &&
      al_equal(xaf_sym_low(xaf_item_node(al_head(al_tail(xs)))), ":opt")) {
      const auto [chg, ty2] = xaf_xform_type_node(xaf_item_node(al_nth(int64_t{2}, xs)), bound, flags);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_item_with_node(
          it,
          xaf_mk_list_node(
            al_list(
              al_head(xs),
              al_head(al_tail(xs)),
              xaf_item_with_node(al_nth(int64_t{2}, xs), ty2)
            ),
            al_at_c<2>(nd)
          )
        ));
      } else {
        return std::make_tuple(nullptr, it);
      }
    } else {
      return std::make_tuple(nullptr, it);
    }
  }
}

/// Transform every field entry of a `(record ...)` or `(!record ...)` argument list.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t15_xform_rec_args(auto args, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(args)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto [chg, it2] = xaf_t15_xform_rec_field(al_head(args), bound, flags);
    return xaf_t15_xform_rec_args(
      al_tail(args),
      bound,
      flags,
      al_cons(it2, acc),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t15_xform_record_type(auto nd, auto items, auto bound, auto flags, auto src) {
  const auto hd_it = al_head(items);
  const auto args = al_tail(items);
  const auto [chg, args2] = xaf_t15_xform_rec_args(args, bound, flags, nullptr, nullptr);
  const auto new_args = al_if(al_truthy(chg), [&]() { return args2; }, [&]() { return args; });
  const auto wrap_p = al_and(
    (!al_truthy(chg)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(args),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(args)),
            [&]() -> AlVal {
              return xaf_node_over_col_p(nd, src, int64_t{88});
            }
          );
        }
      );
    }
  );
  if (al_truthy(chg) || al_truthy(wrap_p)) {
    return std::make_tuple(true, xaf_t15_mk_rec_node(al_cons(hd_it, new_args), al_at_c<2>(nd)));
  } else {
    return std::make_tuple(nullptr, nd);
  }
}

/// Split a generic header item list at `:where`, returning `(values before where-it constraints)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t15_split_where(auto items, auto acc) {
  if (al_is_null(items)) {
    return std::make_tuple(al_reverse(acc), nullptr, nullptr);
  } else if (al_equal(xaf_sym_low(xaf_item_node(al_head(items))), ":where")) {
    return std::make_tuple(al_reverse(acc), al_head(items), al_tail(items));
  } else {
    return xaf_t15_split_where(al_tail(items), al_cons(al_head(items), acc));
  }
}

/// Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t15_xform_where_hdr(auto hdr_nd, auto bound) {
  if (!(al_eq(al_at_c<0>(hdr_nd), al_sym("list")) && al_is_pair(al_at_c<1>(hdr_nd)))) {
    return std::make_tuple(nullptr, hdr_nd);
  } else {
    const auto [pre, w_it, ctrs] = xaf_t15_split_where(al_at_c<1>(hdr_nd), nullptr);
    if (al_is_pair(pre) &&
      (!al_is_null(w_it)) &&
      al_is_pair(ctrs) &&
      (al_truthy(xaf_node_over_col_p(hdr_nd, al_get(bound, "__xaf_src__"), int64_t{80})) ||
        al_truthy(xaf_t18b_trait_hdr_change_p(ctrs, bound)))) {
      return std::make_tuple(true, xaf_t15_mk_where_hdr_node(al_at_c<1>(hdr_nd), al_at_c<2>(hdr_nd)));
    } else {
      return std::make_tuple(nullptr, hdr_nd);
    }
  }
}

/// Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line.
// local
[[nodiscard]] AlVal xaf_t15_emit_rec_lines(auto src, auto args, auto fcol, auto acc) {
  if (al_is_null(args)) {
    return al_string_join(al_reverse(acc), "\n");
  } else {
    const auto it = al_head(args);
    const auto rem = al_tail(args);
    const auto hn = xaf_sym_low(xaf_item_node(it));
    if (al_equal(hn, "&open") &&
      al_is_pair(rem) &&
      al_is_null(al_tail(rem)) &&
      (al_len(xaf_item_eol(it)) == int64_t{0}) &&
      al_is_null(xaf_item_triv(al_head(rem)))) {
      const auto tr = xaf_emit_triv(xaf_item_triv(it), fcol, nullptr);
      const auto a_s = xaf_emit_item_body(src, it, fcol);
      const auto r_s = xaf_emit_item_body(
        src,
        al_head(rem),
        al_fx_add(fcol, al_fx_add(al_len(a_s), int64_t{1}))
      );
      return xaf_t15_emit_rec_lines(
        src,
        nullptr,
        fcol,
        al_cons(al_cat(tr, xaf_spaces(fcol), a_s, " ", r_s), acc)
      );
    } else {
      const auto tr = xaf_emit_triv(xaf_item_triv(it), fcol, nullptr);
      const auto bs = xaf_emit_item_body(src, it, fcol);
      return xaf_t15_emit_rec_lines(src, rem, fcol, al_cons(al_cat(tr, xaf_spaces(fcol), bs), acc));
    }
  }
}

/// Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line.
[[nodiscard]] AlVal xaf_t15_emit_record(auto src, [[maybe_unused]] auto nd, auto hd_s, auto args, auto trail, auto col) {
  const auto inl = [&]() -> AlVal {
    if (al_is_null(trail) && (!al_truthy(xaf_has_nl(hd_s)))) {
      return xaf_try_emit_inline_args(
        src,
        args,
        (col + int64_t{1} + al_len(hd_s)),
        int64_t{87},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(inl)) && ((col + int64_t{2} + al_len(hd_s) + al_len(inl)) <= int64_t{88})) {
    return al_cat("(", hd_s, inl, ")");
  } else if (al_is_null(args)) {
    return xaf_emit_close(al_cat("(", hd_s), trail, al_fx_add(col, int64_t{2}));
  } else {
    return xaf_emit_close(
      al_cat("(", hd_s, "\n", xaf_t15_emit_rec_lines(src, args, al_fx_add(col, int64_t{2}), nullptr)),
      trail,
      al_fx_add(col, int64_t{2})
    );
  }
}

/// Emit `:where` constraints one per line aligned at `ccol`.
// local
[[nodiscard]] AlVal xaf_t15_emit_where_ctrs(auto src, auto ctrs, auto ccol, auto acc) {
  if (al_is_null(ctrs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto it = al_head(ctrs);
    const auto tr = xaf_emit_triv(xaf_item_triv(it), ccol, nullptr);
    const auto bs = xaf_t18b_emit_trait_hdr_item(src, it, ccol);
    return xaf_t15_emit_where_ctrs(
      src,
      al_tail(ctrs),
      ccol,
      al_cons(al_cat("\n", tr, xaf_spaces(ccol), bs), acc)
    );
  }
}

/// Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
/// constraint per line aligned under the first constraint.
[[nodiscard]] AlVal xaf_t15_emit_where_hdr(auto src, auto nd, auto col) {
  const auto items = al_at_c<1>(nd);
  const auto trail = al_at_c<2>(nd);
  const auto flat = xaf_t18b_flat_effect_header(src, nd, col);
  const auto inl = al_if(al_is_null(trail), [&]() { return xaf_try_emit_inline_args(src, items, al_fx_add(col, int64_t{1}), int64_t{80}, nullptr); }, [&]() { return nullptr; });
  if ((!al_is_null(flat)) && (al_fx_add(col, al_len(flat)) <= int64_t{80})) {
    return flat;
  } else if ((!al_is_null(inl)) && ((col + int64_t{1} + al_len(inl)) <= int64_t{80})) {
    return al_cat("(", al_sub(inl, int64_t{1}, al_len(inl)), ")");
  } else {
    const auto [pre, w_it, ctrs] = xaf_t15_split_where(items, nullptr);
    const auto pre_inl = al_if(al_is_null(pre), [&]() { return nullptr; }, [&]() { return xaf_try_emit_inline_args(src, pre, al_fx_add(col, int64_t{1}), int64_t{-1}, nullptr); });
    const auto pre_s = [&]() -> AlVal {
      if (al_is_null(pre)) {
        return "";
      } else if ((!al_is_null(pre_inl)) && (al_len(pre_inl) > int64_t{0})) {
        return al_sub(pre_inl, int64_t{1}, al_len(pre_inl));
      } else {
        return xaf_emit_lines_loop(src, pre, al_fx_add(col, int64_t{2}), nullptr);
      }
    }();
    const auto w_s = xaf_emit_item_body(src, w_it, al_fx_add(col, int64_t{2}));
    const auto c0 = al_head(ctrs);
    const auto on_same_col = (col + int64_t{3} + al_len(pre_s) + al_len(w_s));
    const auto c0_same = [&]() -> AlVal {
      if ((!al_is_null(pre_inl)) &&
        al_is_null(xaf_item_triv(w_it)) &&
        al_is_null(xaf_item_triv(c0)) &&
        (al_len(xaf_item_eol(w_it)) == int64_t{0})) {
        return xaf_t18b_emit_trait_hdr_item(src, c0, on_same_col);
      } else {
        return nullptr;
      }
    }();
    const auto same_ok = ((!al_is_null(c0_same)) &&
      (!al_truthy(xaf_has_nl(c0_same))) &&
      (al_fx_add(on_same_col, al_len(c0_same)) <= int64_t{80}));
    if (al_truthy(same_ok)) {
      const auto rest_s = xaf_t15_emit_where_ctrs(src, al_tail(ctrs), on_same_col, nullptr);
      return xaf_emit_close(al_cat("(", pre_s, " ", w_s, " ", c0_same, rest_s), trail, on_same_col);
    } else {
      const auto wcol = al_fx_add(col, int64_t{2});
      const auto open_p = ((al_is_null(pre_inl) && (!al_is_null(pre))) ? "(\n" : "(");
      const auto wtr = xaf_emit_triv(xaf_item_triv(w_it), wcol, nullptr);
      if ((al_len(xaf_item_eol(w_it)) > int64_t{0}) || (!al_is_null(xaf_item_triv(c0)))) {
        const auto ccol = al_fx_add(wcol, int64_t{2});
        const auto all_s = xaf_t15_emit_where_ctrs(src, ctrs, ccol, nullptr);
        return xaf_emit_close(
          al_cat(open_p, pre_s, "\n", wtr, xaf_spaces(wcol), w_s, all_s),
          trail,
          ccol
        );
      } else {
        const auto ccol = al_fx_add(wcol, al_fx_add(al_len(w_s), int64_t{1}));
        const auto c0_s = xaf_t18b_emit_trait_hdr_item(src, c0, ccol);
        const auto rest_s = xaf_t15_emit_where_ctrs(src, al_tail(ctrs), ccol, nullptr);
        return xaf_emit_close(
          al_cat(open_p, pre_s, "\n", wtr, xaf_spaces(wcol), w_s, " ", c0_s, rest_s),
          trail,
          ccol
        );
      }
    }
  }
}

/// Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
/// and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t15_traits() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t15-mp-trait-impl-where-inline",
      al_cat("(trait (Convert a b)\n", "  (convert ((x a)) -> b))\n", "(impl (Convert i64 str)\n", "  (def convert ((x i64)) -> str (number-to-string x)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n", "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n", "(impl (a b) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 0))\n", "(impl (a b) (Show (pair a b))\n", "  (def show ((x (pair a b))) -> str \"p\"))\n", "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n", "  (def consistent-p ((x a) (y b)) -> bool\n", "    (and (equal (convert x) y) (equal (convert y) x))))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n", "  (cons x (convert x)))\n"),
      all
    ),
    xaf_st_case(
      "t15-impl-defminus-is-concrete",
      al_cat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
      al_cat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str\n", "    (let* ((s (number-to-string x))\n", "           (t2 (cat s \"!\")))\n", "      t2))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
      all
    ),
    xaf_st_case(
      "t15-where-long-wraps-under-first",
      al_cat("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n", "  (convert (convert x)))\n"),
      al_cat("(def (transform-seq-values a b c :where (Convert a b)\n", "                                        (Convert b c)\n", "                                        (Show a)\n", "                                        (Show c))\n", "  ((x a)) -> c\n", "  (convert (convert x)))\n"),
      all
    ),
    xaf_st_unchanged(
      "t15-where-empty-prefix-malformed-no-corrupt",
      "(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
      all
    ),
    xaf_st_unchanged(
      "t15-nary-impl-no-fold",
      al_cat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(impl (Convert i64 i64)\n", "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
      all_fold
    )
  );
}

/// Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
/// equality constraints, member shadowing, and no false discovery.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t15_assoc() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t15-assoc-types-and-eq-constraints",
      al_cat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem))\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (a) (Seq (list a))\n", "  (:type Elem a)\n", "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n", "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n", "  (def seq-len ((xs str)) -> i64 (len xs)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n", "  (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n", "  (seq-len xs))\n"),
      all
    ),
    xaf_st_unchanged(
      "t15-assoc-no-fold-and-member-shadow",
      al_cat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(defmacro elem (x) `(+ ,x 10))\n", "(trait (Seq c)\n", "  (:type Elem)\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n", "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
      all_fold
    ),
    xaf_st_no_type_candidates(
      "t15-assoc-no-false-discover",
      "t15-assoc.aln",
      al_cat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
      dcfg_low,
      dcfg_ho
    )
  );
}

/// Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
/// wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t15_records() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto s_rec_inline = al_cat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n", "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n", "  -> (record (:host str) &open r)\n", "  (put cfg ':host h))\n", "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n", "  (put c ':port 443))\n");
  const auto s_rec_long = "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n";
  const auto s_rec_long_out = al_cat("(type BigCfg\n", "  (record\n", "    (:host str)\n", "    (:port i64)\n", "    (:tls (? bool))\n", "    (:timeout :opt i64)\n", "    (:retries :opt i64)\n", "    &open r))\n");
  return xaf_all_pass(
    xaf_st_unchanged("t15-records-inline-and-open-row", s_rec_inline, all),
    xaf_st_case("t15-records-long-wraps-with-open-last", s_rec_long, s_rec_long_out, all),
    xaf_st_thread_typing(
      "t15-record-uniq-threading-safety",
      all,
      "(import ext)\n",
      ("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", nullptr),
      ("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", true)
    ),
    xaf_st_cmt_ok(
      "t15-records-and-where-comments-preserved",
      al_cat(";; Config record\n", "(type Cfg (record (:host str) ; hostname\n", "                  (:timeout :opt i64) ; ms\n", "                  &open r))\n", "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n", "  (let ((y (convert x))) (let ((z y)) z)))\n"),
      all
    ),
    xaf_st_cmt_ok(
      "t15-where-eol-and-c0-leading-comments-preserved",
      al_cat("(def (load-a s :where ; where eol\n", "  (Store s\n", "    (!io !fs))\n", "  (Show s)) ((x s)) -> str\n", "  (store-get x))\n", "(def (load-b s :where\n", "  ; c0 leading\n", "  (Show s)\n", "  (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
      all
    ),
    xaf_st_case(
      "t15-where-pre-comment-breaks-after-open-paren",
      al_cat("(def (load-a s ; cmt\n", "  :where (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
      al_cat("(def (\n", "       load-a\n", "       s ; cmt\n", "       :where (Store s (!io !fs)))\n", "  ((x s)) -> str\n", "  (store-get x))\n"),
      all
    ),
    [&]() -> AlVal {
      const auto pad = xaf_st_repeat(
        int64_t{60},
        ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
        nullptr
      );
      const auto big_src = al_cat(pad, s_rec_long);
      const auto [ok1, chg1, out1] = xaf_format_source(big_src, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, al_cat(pad, s_rec_long_out)) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t15-stream-mode-parity-and-idempotence"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t15-stream-mode-parity-and-idempotence:\n", out1)));
        return nullptr;
      }
    }()
  );
}

/// Run all Wave-T15 formatting self-test groups.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t15_self_tests() {
  return xaf_all_pass(xaf_st_t15_traits(), xaf_st_t15_assoc(), xaf_st_t15_records());
}

