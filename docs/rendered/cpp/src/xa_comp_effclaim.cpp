// [Alien pure view (cpp) | 39 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_gtyp_eff_cast_bad_at_p(auto m, auto t2, auto subst);
[[nodiscard]] AlVal xa_gtyp_erase_neg_args_p(auto name, auto mode, auto args, auto idx, auto subst);
[[nodiscard]] AlVal xa_gtyp_any_neg_p(auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_adt_held_slots(auto vars, auto idx, auto tmap, auto st0, auto acc);
[[nodiscard]] AlVal xa_gtyp_join_any_keep(auto d, auto subst);
[[nodiscard]] AlVal xa_gtyp_chk_any_args_loop(auto hn, auto args, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_ea_p(auto tp);
[[nodiscard]] AlVal xa_gtyp_ja_p(auto tp);
[[nodiscard]] AlVal xa_gtyp_ja_add_list(auto ms, auto acc);
[[nodiscard]] AlVal xa_gtyp_mk_ja(auto ms);
[[nodiscard]] AlVal xa_gtyp_ja_deep_lim();
[[nodiscard]] AlVal xa_gtyp_sexp_n(auto stk, auto n, auto lim);

/// True when `t0` claims in the NEGATIVE reading: its holder must SUPPLY a value carrying a definite effect contract, so letting it flow into `any` or a bare `fn` hands that obligation to code nothing checks. A bare
/// nominal name claims through the negative table (`xa-gtyp-nom-negclaim-p`).
[[nodiscard]] AlVal xa_gtyp_eff_claim_neg_p(auto t0, auto subst) {
  if (al_is_str(t0)) {
    return xa_gtyp_nom_negclaim_p(t0, subst);
  } else {
    return al_and(
      al_is_pair(t0),
      [&]() -> AlVal {
        return xa_gtyp_eff_claim_pol_p(al_list(al_cons(t0, nullptr)), subst, int64_t{0});
      }
    );
  }
}

/// Worklist step of `xa-gtyp-any-claim-pair-bad-p`: pushes the paired children of two same-shaped terms.
[[nodiscard]] AlVal xa_gtyp_any_claim_push(auto a, auto b, auto rem) {
  if (al_is_null(al_is_pair(a)) || al_is_null(al_is_pair(b))) {
    return rem;
  } else if (al_truthy(xa_gtrec_term_p(a)) && al_truthy(xa_gtrec_term_p(b))) {
    return xa_gtrec_claim_pairs(a, b, rem);
  } else if (al_equal(al_head(a), "fn") &&
    al_equal(al_head(b), "fn") &&
    al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b)))) {
    return al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), xa_gtyp_push_pairs(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b), rem));
  } else if ((al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) &&
    (al_equal(al_head(b), "g") || al_equal(al_head(b), "m")) &&
    al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_equal(al_head(a), "?") && al_equal(al_head(b), "?")) {
    return al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), rem);
  } else if (al_equal(al_head(a), "vn") && al_equal(al_head(b), "vn")) {
    return al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem);
  } else if (al_equal(al_head(a), "u") && al_equal(al_head(b), "u")) {
    return al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem));
  } else {
    return rem;
  }
}

/// True when some `(actual . expected)` pair in `stk` puts a gradual `any` against a claiming type ANYWHERE inside the two terms: `(Sink !e (list any))` versus `(Sink !e (list HO))` hides it one level below the top.
[[nodiscard]] AlVal xa_gtyp_any_claim_pair_bad_p(auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto pr = al_head(stk);
    const auto a = xa_gtyp_deref(al_head(pr), subst);
    const auto b = xa_gtyp_deref(al_tail(pr), subst);
    const auto rem = al_tail(stk);
    const auto effp = ((al_is_pair(a) && al_equal(al_head(a), "eff")) ||
      (al_is_pair(b) && al_equal(al_head(b), "eff")));
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_truthy(effp)) {
      return xa_gtyp_any_claim_pair_bad_p(rem, subst, (n + int64_t{1}));
    } else if (al_is_null(a) && al_truthy(xa_gtyp_eff_cast_bad_at_p(al_sym("strict"), b, subst))) {
      return true;
    } else if (al_is_null(b) && al_truthy(xa_gtyp_eff_cast_bad_at_p(al_sym("strict"), a, subst))) {
      return true;
    } else if (al_is_null(a) || al_is_null(b)) {
      return xa_gtyp_any_claim_pair_bad_p(rem, subst, (n + int64_t{1}));
    } else {
      return xa_gtyp_any_claim_pair_bad_p(xa_gtyp_any_claim_push(a, b, rem), subst, (n + int64_t{1}));
    }
  }
}

/// `xa-gtyp-eff-cast-bad-p` for a type-argument position of variance `m`: an invariant or contravariant position reads both polarities, every other keeps the positive one; the bottom-slot half is unchanged.
[[nodiscard]] AlVal xa_gtyp_eff_cast_bad_at_p(auto m, auto t2, auto subst) {
  return al_and(
    (!al_is_null(t2)),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(t2, "__err__"))),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_eff_claim_p(al_list(t2), subst, int64_t{0}),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  (al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra"))),
                  [&]() -> AlVal {
                    return xa_gtyp_eff_claim_neg_p(t2, subst);
                  }
                ),
                [&]() -> AlVal {
                  return xa_gtyp_bot_pos_loop(
                    xa_gtyp_claim_push_pol(al_list(t2), true, nullptr),
                    subst,
                    int64_t{0},
                    nullptr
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

/// True when an invariant or contravariant argument position of two same-head generic applications pairs a gradual `any` with a claiming type, which let `(Sink !e any)` forge a `(Sink !e HO)`; a nominal `("eff" ...)` argument is exempt, as in `xa-gtyp-push-g-args`.
[[nodiscard]] AlVal xa_gtyp_claim_any_args_bad_p(auto name, auto mode, auto as, auto bs, auto subst, auto idx) {
  if (al_is_null(as) || al_is_null(bs)) {
    return nullptr;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    const auto a = xa_gtyp_deref(al_head(as), subst);
    const auto b = xa_gtyp_deref(al_head(bs), subst);
    const auto effp = ((al_is_pair(a) && al_equal(al_head(a), "eff")) ||
      (al_is_pair(b) && al_equal(al_head(b), "eff")));
    if ((al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra")) || al_eq(m, al_sym("inv"))) &&
      al_is_null(effp) &&
      al_truthy(xa_gtyp_any_claim_pair_bad_p(al_list(al_cons(a, b)), subst, int64_t{0}))) {
      return true;
    } else {
      return xa_gtyp_claim_any_args_bad_p(
        name,
        mode,
        al_tail(as),
        al_tail(bs),
        subst,
        (idx + int64_t{1})
      );
    }
  }
}

/// Per-position variance check of two same-head generic applications plus the guard above (the direct unification and its deferred re-check both apply them).
[[nodiscard]] AlVal xa_gtyp_inv_args_claim_ok_p(auto name, auto mode, auto as, auto bs, auto subst) {
  return al_and(
    xa_gtyp_inv_args_ok_p(name, mode, as, bs, subst, int64_t{0}),
    [&]() -> AlVal {
      return al_is_null(xa_gtyp_claim_any_args_bad_p(name, mode, as, bs, subst, int64_t{0}));
    }
  );
}

/// Pushes a `map` field's type arguments onto the variance worklist: the key is invariant for type parameters (`'invt` keeps a nested effect parameter covariant, Wave-T11 Feature 2), the value keeps the enclosing polarity.
[[nodiscard]] AlVal xa_gtyp_tvar_push_map(auto args, auto pol, auto rem) {
  const auto r1 = al_if(al_is_pair(args), [&]() { return al_cons(al_cons(al_head(args), al_sym("invt")), rem); }, [&]() { return rem; });
  if (al_is_pair(args) && al_is_pair(al_tail(args))) {
    return al_cons(al_cons(al_head(al_tail(args)), pol), r1);
  } else {
    return r1;
  }
}

/// True when `a` makes a definite effect claim in either polarity.
[[nodiscard]] AlVal xa_gtyp_eff_claim_either_p(auto a, auto subst) {
  return al_or(
    xa_gtyp_eff_claim_p(al_list(a), subst, int64_t{0}),
    [&]() -> AlVal {
      return xa_gtyp_eff_claim_neg_p(a, subst);
    }
  );
}

/// True when one call argument needs no unification: an expected `any` takes any actual that owes no effect obligation, and an unknown actual meets any expected type that claims nothing.
[[nodiscard]] AlVal xa_gtyp_arg_skip_p(auto ta, auto tk, auto dyn) {
  return al_or(
    al_and(
      al_or(
        al_is_null(tk),
        [&]() -> AlVal {
          return al_or(xa_gtyp_ja_p(tk), [&]() -> AlVal { return xa_gtyp_ea_p(tk); });
        }
      ),
      [&]() -> AlVal {
        return al_is_null(xa_gtyp_eff_claim_neg_p(ta, al_head(dyn)));
      }
    ),
    [&]() -> AlVal {
      return (al_is_null(ta) &&
        al_is_null(xa_gtyp_eff_cast_bad_p(tk, xa_gtyp_absorb_unk_deep(tk, al_head(dyn)))));
    }
  );
}

/// True when collapsing `t1` (`("g"/"m" name args)`) to a bare container or nominal name drops a negative effect
/// obligation that its readers would then see as `any`: one owed through a covariant argument or a literal slot
/// (`(list pure-g)` as `list`), or a user nominal's own fields. Invariant and contravariant arguments are left to the
/// either-polarity erasure rule (`xa-gtyp-eff-erase-args-bad-p`), so a typed pure-protocol pid still meets a bare pid.
[[nodiscard]] AlVal xa_gtyp_erase_neg_p(auto t1, auto subst) {
  return al_and(
    al_is_pair(t1),
    [&]() -> AlVal {
      return al_and(
        (al_equal(al_head(t1), "g") || al_equal(al_head(t1), "m")),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_nom_negclaim_p(t1, subst),
            [&]() -> AlVal {
              return al_or(
                xa_gtyp_erase_neg_args_p(
                  al_nth(int64_t{1}, t1),
                  xa_gtyp_inv_mode(al_nth(int64_t{1}, t1)),
                  al_nth(int64_t{2}, t1),
                  int64_t{0},
                  subst
                ),
                [&]() -> AlVal {
                  return xa_gtyp_any_neg_p(xa_nth_safe(int64_t{3}, t1), subst);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Worker of `xa-gtyp-erase-neg-p` over the type arguments `args` of `name` from position `idx`.
[[nodiscard]] AlVal xa_gtyp_erase_neg_args_p(auto name, auto mode, auto args, auto idx, auto subst) {
  if (al_is_null(al_is_pair(args))) {
    return nullptr;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    if ((!(al_eq(m, al_sym("strict")))) &&
      (!(al_eq(m, al_sym("contra")))) &&
      al_truthy(xa_gtyp_eff_claim_neg_p(al_head(args), subst))) {
      return true;
    } else {
      return xa_gtyp_erase_neg_args_p(name, mode, al_tail(args), (idx + int64_t{1}), subst);
    }
  }
}

/// True when a type of the list `ts` (nil or not a list: none) owes a negative effect obligation.
[[nodiscard]] AlVal xa_gtyp_any_neg_p(auto ts, auto subst) {
  if (al_is_null(al_is_pair(ts))) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(al_head(ts), subst))) {
    return true;
  } else {
    return xa_gtyp_any_neg_p(al_tail(ts), subst);
  }
}

/// Join result `r` of two branch types, kept as their closed union when a side owes a negative effect obligation that
/// `r` no longer owes (the gradual join widened it to `any`, a bare `fn` or a bare container): `(if c 1 pure-g)` is no
/// `any` for `funcall` to feed, and `(if c (vec 1 2) (make-Box pure-g))` no bare `vec` for `at` to read. A result
/// demanding bottom where a side owed the obligation (a function meet taking `(Opt __err__)`) accepts nothing there,
/// so it stands. When two non-`any` sides widen to `nil`, preserves join-synthesized provenance `("ja" (d1 d2))` so
/// no enclosing join can later treat that widened `any` as an explicit `any` and wash it into a claiming member.
[[nodiscard]] AlVal xa_gtyp_join_keep_neg(auto r, auto d1, auto d2, auto subst) {
  if ((al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) ||
      al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))) &&
    al_is_null(xa_gtyp_eff_claim_neg_p(r, subst)) &&
    al_is_null(xa_gtyp_bot_pos_loop(al_list(al_cons(r, nullptr)), subst, int64_t{0}, nullptr))) {
    return xa_gtyp_mk_or_in(al_list(d1, d2), subst);
  } else if (al_is_null(r) && (!al_is_null(d1)) && (!al_is_null(d2))) {
    return xa_gtyp_mk_ja(al_list(d1, d2));
  } else {
    return r;
  }
}

/// `xa-gtyp-join-keep-neg` over a whole branch join of `t1` and `t2`, whose `(type . dyn)` answer is `res`, so every
/// arm of `xa-gtyp-join-eval` (`values`, fixed-length vectors, failed variable joins included) keeps the obligation.
[[nodiscard]] AlVal xa_gtyp_join_top_keep_neg(auto t1, auto t2, auto res) {
  const auto subst = al_head(al_tail(res));
  if (al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst)) ||
    al_truthy(xa_gtyp_eff_claim_neg_p(t2, subst))) {
    return al_cons(xa_gtyp_join_keep_neg(
      al_head(res),
      xa_gtyp_resolve_eval(t1, subst, nullptr),
      xa_gtyp_resolve_eval(t2, subst, nullptr),
      subst
    ), al_tail(res));
  } else {
    return res;
  }
}

/// Element type answer `res` (`(type . dyn)`) of `at`/`vec-ref` on `t0` at index form `idx`, refused when it is `any`
/// while `t0` owes a negative effect obligation: a dynamic index into a `(struct Box (f (fn ((fn (i64) i64 !pure))
/// i64)))`, or an index into a union holding one, would read `f` as `any` for `funcall` to feed an impure callback.
/// Slot 0 of a struct or ADT is its tag, which every generated predicate and accessor reads.
[[nodiscard]] AlVal xa_gtyp_vecref_neg_chk(auto hn, auto t0, auto idx, auto state, auto res) {
  if (al_is_null(xa_gtyp_deref(al_head(res), al_head(al_tail(res)))) &&
    (!(al_equal(idx, int64_t{0}) && al_is_str(t0) && al_truthy(xa_typ_is_struct_p(t0)))) &&
    al_truthy(xa_gtyp_eff_claim_neg_p(t0, al_head(al_tail(res))))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", al_cat(hn, al_cat(" cannot type an element of ", al_cat(xa_gtyp_fmt_eval(t0, al_head(al_tail(res)), nullptr), al_cat(", which holds a value owing an effect obligation (give it a precise type, or read a struct field", " with a literal index or its accessor)")))))))));
  } else {
    return res;
  }
}

/// `(type . dyn1)` of `(at x idx)`, literal `idx >= 1`, on a struct or ADT `t0` the declared-field path does not type
/// (type metadata `tm`): a slot of an ADT owing a negative effect obligation is the closed union of that slot over
/// the variants holding it, so `(at (Live pure-g) 1)` keeps its callback contract; otherwise the slot's base type.
[[nodiscard]] AlVal xa_gtyp_nom_at_type(auto t0, auto idx, auto tm, auto st0, auto dyn1) {
  const auto nt = [&]() -> AlVal {
    if ((!al_is_null(tm)) &&
      al_truthy(al_nth(int64_t{3}, tm)) &&
      al_truthy(xa_gtyp_nom_negclaim_p(t0, al_head(dyn1)))) {
      return xa_gtyp_adt_held_slots(
        al_nth(int64_t{2}, tm),
        idx,
        xa_gtyp_tm_own_tmap(tm),
        st0,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  return al_cons(al_if(al_is_null(nt), [&]() { return xa_gtyp_norm_base(xa_typ_st_field(t0, idx, st0)); }, [&]() { return xa_gtyp_mk_or(nt); }), dyn1);
}

/// Declared types of slot `idx` over the variants `vars` of an ADT that hold it (nil when none does), its own
/// parameters read through `tmap`.
[[nodiscard]] AlVal xa_gtyp_adt_held_slots(auto vars, auto idx, auto tmap, auto st0, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(al_head(vars))) || (xa_list_len(al_tail(al_head(vars))) < idx)) {
    return xa_gtyp_adt_held_slots(al_tail(vars), idx, tmap, st0, acc);
  } else {
    return xa_gtyp_adt_held_slots(
      al_tail(vars),
      idx,
      tmap,
      st0,
      al_cons(xa_gtyp_raw_eval(al_nth((idx - int64_t{1}), al_tail(al_head(vars))), tmap, st0, nullptr), acc)
    );
  }
}

/// At `(apply f a1 ... an xs)` or `(spawn f xs)` with `f` of unknown or bare `fn` type, or a `functionp`-refined type
/// parameter, checks every argument and spread element as one filling an `any` parameter (`xa-gtyp-chk-apply-claims`):
/// nothing checks what such a callee does with a value owing a negative effect obligation, so `(apply f (list
/// pure-g))` is refused as `(id-untyped pure-g)` is.
[[nodiscard]] AlVal xa_gtyp_chk_apply_unk_callee(auto hn, auto arg_vals, auto args_orig, auto env, auto state, auto dyn) {
  if ((al_equal(hn, "apply") ||
      (al_equal(hn, "spawn") && al_equal(xa_list_len(arg_vals), int64_t{2}))) &&
    al_is_pair(arg_vals) &&
    al_is_pair(al_tail(arg_vals)) &&
    al_truthy([&]() -> AlVal {
      const auto ft0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
      return (al_is_null(ft0) || al_equal(ft0, "fn") || al_equal(xa_gtyp_tp_ref_kind(ft0), "fn"));
    }())) {
    const auto lo = al_if(al_is_pair(args_orig), [&]() { return al_head(al_reverse(args_orig)); }, [&]() { return nullptr; });
    const auto n = (xa_list_len(arg_vals) + al_if((al_is_pair(lo) && al_truthy(xa_asm_proper_list_p(lo))), [&]() { return xa_list_len(lo); }, [&]() { return int64_t{1}; }));
    return xa_gtyp_chk_apply_claims(
      hn,
      al_tail(arg_vals),
      al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; }),
      xa_mac_mk_nils(n, nullptr),
      env,
      state,
      dyn
    );
  } else {
    return dyn;
  }
}

/// Join of an explicit user-written `any` (`("ea")`) with the other branch's type: keeps the claiming side when it owes
/// a negative effect obligation (after message 18 and positive-claim checks in `xa-gtyp-join-any-keep`), else stays `("ea")`.
[[nodiscard]] AlVal xa_gtyp_join_ea(auto d1, auto d2, auto subst) {
  if (al_truthy(xa_gtyp_ea_p(d1)) && al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))) {
    return xa_gtyp_join_any_keep(d2, subst);
  } else if (al_truthy(xa_gtyp_ea_p(d2)) && al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst))) {
    return xa_gtyp_join_any_keep(d1, subst);
  } else {
    return al_list("ea");
  }
}

/// Join of an inferred/eliminated gradual `any` (`nil`, not user-written `("ea")`) with the other branch's type: when
/// the other side owes a negative effect obligation, runs `xa-gtyp-join-any-keep`'s guards and materializes the closed
/// union with opaque `"__unk__"` instead of collapsing to the claiming member; otherwise stays `nil`.
[[nodiscard]] AlVal xa_gtyp_join_any_claim(auto d1, auto d2, auto subst) {
  if (al_is_null(d1) && al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))) {
    [[maybe_unused]] const auto _k = xa_gtyp_join_any_keep(d2, subst);
    return xa_gtyp_mk_or_in(al_list("__unk__", d2), subst);
  } else if (al_is_null(d2) && al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst))) {
    [[maybe_unused]] const auto _k = xa_gtyp_join_any_keep(d1, subst);
    return xa_gtyp_mk_or_in(al_list(d1, "__unk__"), subst);
  } else {
    return nullptr;
  }
}

/// The claiming side `d` a join with `any` keeps, once message 18 admits the unknown side flowing into it
/// (`xa-nt-gchk-refined-in`): the joined value may be the unknown one, so `(if c x use2)`, with `use2` taking and
/// returning a `Port`, must not read `x`'s result as a `Port`. A `d` that also makes a positive effect claim or holds
/// bottom (`xa-gtyp-eff-cast-bad-p`, a `(Router !pure)` field beside a `Port`-taking one) is refused: keeping it would
/// cast the unknown side into that claim, and widening it to `any` would drop the obligation.
[[nodiscard]] AlVal xa_gtyp_join_any_keep(auto d, auto subst) {
  [[maybe_unused]] const auto _r = xa_nt_gchk_refined_in(nullptr, d, xa_sb_get_val(" ?st0", subst), subst);
  if (al_truthy(xa_gtyp_eff_cast_bad_p(d, subst))) {
    throw std::runtime_error(al_str(al_cat("Type error: a value of type any cannot be joined with ", al_cat(xa_gtyp_fmt_eval(d, subst, nullptr), ", which owes an effect obligation and makes an effect claim (give the unknown side a precise type)"))));
  } else {
    return d;
  }
}

/// Result of a fold (`map-fold`, `pfold`) whose unknown side `u` (`("ea")`, `("ja" ...)`, or `nil`) meets concrete `d`:
/// an explicit `("ea")` keeps a negative-obligation `d` (`xa-gtyp-join-any-keep`), while `"ja"` or inferred `nil` closes
/// to an honest union instead of collapsing to `d`; a positive claim or bottom widens to `u`'s kind, else `d`.
[[nodiscard]] AlVal xa_gtyp_fold_unk_join(auto u, auto d, auto subst) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(d, subst))) {
    if (al_truthy(xa_gtyp_ea_p(u))) {
      return xa_gtyp_join_any_keep(d, subst);
    } else if (al_truthy(xa_gtyp_ja_p(u))) {
      return xa_gtyp_mk_or_in(al_list(u, d), subst);
    } else {
      return xa_gtyp_join_any_claim(nullptr, d, subst);
    }
  } else if (al_truthy(xa_gtyp_claim_bot_p(al_list(d), subst))) {
    if (al_truthy(xa_gtyp_ea_p(u))) {
      return al_list("ea");
    } else {
      return nullptr;
    }
  } else {
    return d;
  }
}

/// Refuses calling (`funcall`, `apply`, `spawn` or a direct call, named `hn`) the `functionp`-refined type parameter
/// `ft` once a generic re-check marks it as owing a negative effect obligation: its instance takes a refined newtype or
/// trusts a pure callback, while neither the arguments nor the result are typed here. Returns t otherwise.
[[nodiscard]] AlVal xa_gtyp_tp_fn_neg_chk(auto hn, auto ft, auto state, auto subst) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(ft, subst))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", al_cat(hn, al_cat(" cannot call functionp-refined type parameter of type ", al_cat(xa_gtyp_fmt_eval(ft, subst, nullptr), ", whose instance owes an effect obligation (give the parameter a precise function type)"))))))));
  } else {
    return true;
  }
}

/// Refines a surviving closed-union member under a predicate outcome, matching scalar narrowing: a held `fixnump` makes
/// `int`, `num`, or `"__unk__"` into `i64`; a held `integerp` / `numberp` makes `num` or `"__unk__"` into `int`; a held
/// `f64p` / `stringp` / `symbolp` refines `"__unk__"` (and `f64p` refines `num`) to its scalar type; and a failed `f64p`
/// or `integerp` / `numberp` narrows `num` to the remaining half.
[[nodiscard]] AlVal xa_gtyp_or_refine_mem(auto bn, auto m, auto truth) {
  if (al_truthy(truth) && al_equal(m, "__unk__")) {
    if (al_equal(bn, "fixnump")) {
      return "i64";
    } else if (al_equal(bn, "integerp") || al_equal(bn, "numberp")) {
      return "int";
    } else if (al_equal(bn, "f64p")) {
      return "f64";
    } else if (al_equal(bn, "stringp")) {
      return "str";
    } else if (al_equal(bn, "symbolp")) {
      return "sym";
    } else {
      return m;
    }
  } else if (al_truthy(truth) && al_equal(bn, "fixnump") && (al_equal(m, "int") || al_equal(m, "num"))) {
    return "i64";
  } else if (!(al_equal(m, "num"))) {
    return m;
  } else if (al_equal(bn, "f64p")) {
    if (al_truthy(truth)) {
      return "f64";
    } else {
      return "int";
    }
  } else if (al_equal(bn, "integerp") || al_equal(bn, "numberp")) {
    if (al_truthy(truth)) {
      return "int";
    } else {
      return "f64";
    }
  } else {
    return m;
  }
}

/// True when `hn` called with one argument is an unmodified compiler-generated struct or ADT predicate
/// (`xa-gtyp-gen-pred-p`): it only tests its argument's tag, so a value owing a negative effect obligation may
/// reach its `any` parameter without escaping, as `(Box-p u)` does when it narrows a `(or str Box)` union.
[[nodiscard]] AlVal xa_gtyp_gen_pred_call_p(auto hn, auto argc, auto state) {
  const auto n = (al_is_str(hn) ? al_len(hn) : int64_t{0});
  return al_and(
    (argc == int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        (n > int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            (al_at(hn, al_fx_sub(n, int64_t{2})) == int64_t{45}),
            [&]() -> AlVal {
              return al_and(
                ((al_at(hn, al_fx_sub(n, int64_t{1})) == int64_t{112}) ||
                  (al_at(hn, al_fx_sub(n, int64_t{1})) == int64_t{80})),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto st0 = al_at_c<3>(state);
                    const auto base = al_sub(al_string_downcase(hn), int64_t{0}, al_fx_sub(n, int64_t{2}));
                    return al_and(
                      al_or(
                        xa_sb_has_p(al_cat("struct:", base), st0),
                        [&]() -> AlVal {
                          return xa_sb_has_p(al_cat("data:", base), st0);
                        }
                      ),
                      [&]() -> AlVal {
                        return xa_gtyp_gen_pred_p(hn, base, al_at_c<1>(state), st0);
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

/// Checks call arguments passed to an all-`any` signature: every actual must owe no negative effect obligation (`xa-gtyp-eff-claim-neg-p`), matching `xa-gtyp-chk-arg-pairs` on expected `nil` slots, and no function taking a refined newtype may meet the `any` parameter (message 18, `xa-nt-gchk-refined-unk`); a generated struct or ADT predicate is exempt (`xa-gtyp-gen-pred-call-p`).
[[nodiscard]] AlVal xa_gtyp_chk_any_args(auto hn, auto args, auto state, auto dyn) {
  if (al_truthy(xa_gtyp_gen_pred_call_p(hn, xa_list_len(args), state))) {
    return dyn;
  } else {
    [[maybe_unused]] const auto _nt = xa_nt_gchk_refined_unk(args, state, dyn);
    return xa_gtyp_chk_any_args_loop(hn, args, state, dyn);
  }
}

/// Worker of `xa-gtyp-chk-any-args` raising the direct call's type error on the first obligated actual.
[[nodiscard]] AlVal xa_gtyp_chk_any_args_loop(auto hn, auto args, auto state, auto dyn) {
  if (al_is_null(args)) {
    return dyn;
  } else {
    const auto ta = al_head(args);
    if (al_truthy(xa_gtyp_eff_claim_neg_p(ta, al_head(dyn)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected any, got ", xa_gtyp_fmt_eval(ta, al_head(dyn), nullptr))))))));
    } else {
      return xa_gtyp_chk_any_args_loop(hn, al_tail(args), state, dyn);
    }
  }
}

/// True when `tp` is an explicit user-written gradual `any` term `("ea")`.
[[nodiscard]] AlVal xa_gtyp_ea_p(auto tp) {
  return (al_is_pair(tp) && al_equal(al_head(tp), "ea"));
}

/// True when `tp` is a join-synthesized gradual `any` term `("ja" ms)` carrying concrete source members (or `'over`).
[[nodiscard]] AlVal xa_gtyp_ja_p(auto tp) {
  return (al_is_pair(tp) && al_equal(al_head(tp), "ja"));
}

/// Records `"nil"` in a join-synthesized `any` accumulator without charging the non-nil member budget.
// local
[[nodiscard]] AlVal xa_gtyp_ja_add_nil(auto acc) {
  if (al_eq(acc, al_sym("ea")) || al_eq(acc, al_sym("any")) || al_eq(acc, al_sym("over"))) {
    return acc;
  } else if (al_truthy(xa_air_h2l_bce_mem_p("nil", al_head(acc)))) {
    return acc;
  } else {
    return al_cons(al_cons("nil", al_head(acc)), al_tail(acc));
  }
}

/// Adds one member to a join-synthesized `any` accumulator `(rev-members . non-nil-count)` capped at `xa-gtyp-or-lim`;
/// explicit `("ea")` promotes to `'ea`, inferred `nil` poisons to `'any`, and exceeding the budget marks `'over`.
[[nodiscard]] AlVal xa_gtyp_ja_add(auto m, auto acc) {
  if (al_eq(acc, al_sym("ea"))) {
    return al_sym("ea");
  } else if (al_truthy(xa_gtyp_ea_p(m))) {
    return al_sym("ea");
  } else if (al_eq(acc, al_sym("any"))) {
    return al_sym("any");
  } else if (al_is_null(m)) {
    return al_sym("any");
  } else if (al_eq(acc, al_sym("over"))) {
    return al_sym("over");
  } else if (al_equal(m, "__err__")) {
    return acc;
  } else if (al_truthy(xa_gtyp_ja_p(m))) {
    if (al_eq(al_nth(int64_t{1}, m), al_sym("over"))) {
      return al_sym("over");
    } else {
      return xa_gtyp_ja_add_list(al_nth(int64_t{1}, m), acc);
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "?")) {
    return xa_gtyp_ja_add(al_nth(int64_t{1}, m), xa_gtyp_ja_add_nil(acc));
  } else if (al_is_pair(m) && al_equal(al_head(m), "or")) {
    return xa_gtyp_ja_add_list(al_nth(int64_t{1}, m), acc);
  } else if (al_truthy(xa_air_h2l_bce_mem_p(m, al_head(acc)))) {
    return acc;
  } else if (al_equal(m, "nil")) {
    return al_cons(al_cons("nil", al_head(acc)), al_tail(acc));
  } else if (al_tail(acc) >= xa_gtyp_or_lim()) {
    return al_sym("over");
  } else {
    return al_cons(al_cons(m, al_head(acc)), (al_tail(acc) + int64_t{1}));
  }
}

/// Folds a member list into a join-synthesized `any` accumulator.
[[nodiscard]] AlVal xa_gtyp_ja_add_list(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_gtyp_ja_add_list(al_tail(ms), xa_gtyp_ja_add(al_head(ms), acc));
  }
}

/// Builds a join-synthesized gradual `any` term `("ja" ms)` (or `("ja" 'over)` past the union or deep-size budget,
/// `("ea")` when poisoned by explicit `any`, or `nil` when poisoned by inferred `nil` or empty).
[[nodiscard]] AlVal xa_gtyp_mk_ja(auto ms) {
  const auto acc = xa_gtyp_ja_add_list(ms, al_cons(nullptr, int64_t{0}));
  if (al_eq(acc, al_sym("ea"))) {
    return al_list("ea");
  } else if (al_eq(acc, al_sym("any"))) {
    return nullptr;
  } else if (al_eq(acc, al_sym("over"))) {
    return al_list("ja", al_sym("over"));
  } else if (al_is_null(al_head(acc))) {
    return nullptr;
  } else {
    const auto rs = al_reverse(al_head(acc));
    if (xa_gtyp_sexp_n(al_list(rs), int64_t{0}, xa_gtyp_ja_deep_lim()) > xa_gtyp_ja_deep_lim()) {
      return al_list("ja", al_sym("over"));
    } else {
      return al_list("ja", rs);
    }
  }
}

/// Deep-size cap (cons cells, nested join provenance included) of the member list one `("ja" ms)` may carry; a larger
/// list collapses to the fail-closed `("ja" 'over)`, so `"ja"` (one node in the size budget) never hides growth.
[[nodiscard]] AlVal xa_gtyp_ja_deep_lim() {
  return int64_t{256};
}

/// Counts the cons cells of the trees on worklist `stk`, stopping once the count passes `lim`.
[[nodiscard]] AlVal xa_gtyp_sexp_n(auto stk, auto n, auto lim) {
  if (al_is_null(stk)) {
    return n;
  } else if (n > lim) {
    return n;
  } else if (al_is_pair(al_head(stk))) {
    return xa_gtyp_sexp_n(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      (n + int64_t{1}),
      lim
    );
  } else {
    return xa_gtyp_sexp_n(al_tail(stk), n, lim);
  }
}

/// Drops `"nil"` entries from a member list tail-recursively.
[[nodiscard]] AlVal xa_gtyp_drop_nil_loop(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ms), "nil")) {
    return xa_gtyp_drop_nil_loop(al_tail(ms), acc);
  } else {
    return xa_gtyp_drop_nil_loop(al_tail(ms), al_cons(al_head(ms), acc));
  }
}

/// Removes `"nil"` from a join-synthesized `("ja" ms)` term for truthy short-circuit positions (`or` non-last operands
/// and non-default test-only `cond` clauses), collapsing a lone survivor to itself and an all-`nil` set to `"__err__"`.
[[nodiscard]] AlVal xa_gtyp_ja_strip_nil(auto tp) {
  if (!al_truthy(xa_gtyp_ja_p(tp))) {
    return tp;
  } else {
    const auto ms = al_nth(int64_t{1}, tp);
    if (al_eq(ms, al_sym("over"))) {
      return tp;
    } else {
      const auto rs = xa_gtyp_drop_nil_loop(ms, nullptr);
      if (al_is_null(rs)) {
        return "__err__";
      } else if (al_is_null(al_tail(rs))) {
        return al_head(rs);
      } else {
        return al_list("ja", rs);
      }
    }
  }
}

/// Joins two dereferenced branch/slot types when at least one is join-synthesized `("ja" ...)` and neither is explicit
/// `any` (`("ea")`) or inferred `nil`: materializes the honest closed union when the other side owes a negative effect
/// obligation, otherwise extends the join-synthesized provenance.
[[nodiscard]] AlVal xa_gtyp_join_ja(auto d1, auto d2, auto subst) {
  if (al_truthy(xa_gtyp_ja_p(d1)) && al_truthy(xa_gtyp_ja_p(d2))) {
    return xa_gtyp_mk_ja(al_list(d1, d2));
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) ||
    al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst))) {
    return xa_gtyp_mk_or_in(al_list(d1, d2), subst);
  } else {
    return xa_gtyp_mk_ja(al_list(d1, d2));
  }
}

/// Narrows a join-synthesized `("ja" ms)` local through 1-arg builtin predicate `bn`: container/callable/`pidp` tests
/// filter `ms` member by member (keeping `"ja"` provenance instead of widening to bare `"pair"`/`"vec"`/`"fn"`, and
/// leaving `'over` un-widened), while scalar tests narrow like `nil`.
[[nodiscard]] AlVal xa_gtyp_narrow_ja_pred(auto bn, auto inner, auto isopt, auto truth, auto st0) {
  if (al_truthy(xa_str_in(
    bn,
    "pairp",
    "vecp",
    "__xa_plain_vec_p",
    "mapp",
    "pvecp",
    "functionp",
    "futurep",
    "pidp"
  ))) {
    const auto ms = al_nth(int64_t{1}, inner);
    if (al_is_null(al_is_pair(ms))) {
      return nullptr;
    } else if (al_truthy(truth)) {
      const auto sel = xa_gtyp_or_filter_may(bn, ms, st0, nullptr);
      if (al_is_null(sel)) {
        return nullptr;
      } else {
        return al_cons(true, al_list("ja", sel));
      }
    } else {
      const auto sel = xa_gtyp_or_filter_keep(bn, ms, st0, nullptr);
      if (al_equal(sel, ms)) {
        return nullptr;
      } else if (al_is_null(sel) && al_is_null(isopt)) {
        return nullptr;
      } else {
        return al_cons(true, al_list(
          "ja",
          al_if(al_truthy(isopt), [&]() { return al_cons("nil", sel); }, [&]() { return sel; })
        ));
      }
    }
  } else {
    return xa_gtyp_narrow_pred_type(bn, nullptr, truth, st0);
  }
}

