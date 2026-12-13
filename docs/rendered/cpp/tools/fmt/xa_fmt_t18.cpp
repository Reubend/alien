// [Alien pure view (cpp) | 36 fns, 0 structs | 4 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xaf_t18_copy_specials(XafStrlist names, auto pv, auto bound);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_pat(auto pat_nd, auto bound, auto flags);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_xform_some_bnds_loop(auto xs, auto bound, auto flags, auto acc, auto any_chg);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_rec_fpats(auto args, auto rmap, auto used_orig, auto gcnt, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_pat_list(auto xs, auto rmap, auto used_orig, auto gcnt, auto acc);
[[nodiscard]] AlVal xaf_t18_rec_dflt_items(auto args, auto acc);
[[nodiscard]] AlVal xaf_t18_pat_list_dflt_items(auto xs, auto acc);

/// True when CST node `nd` is a `(record ...)` pattern list.
[[nodiscard]] bool xaf_t18_rec_pat_p(auto nd) {
  return (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(nd)))), "record"));
}

/// True when CST node `nd` is a `(: ...)` type pattern list.
[[nodiscard]] bool xaf_t18_ty_pat_p(auto nd) {
  return (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(nd)))), ":"));
}

/// True when CST node `nd` is the keyword symbol `:opt`.
// local
[[nodiscard]] bool xaf_t18_opt_kw_p(auto nd) {
  return al_equal(xaf_sym_low(nd), ":opt");
}

/// Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`.
[[nodiscard]] AlVal xaf_t18_pun_low(auto nd) {
  const auto k = xaf_sym_low(nd);
  if (!al_truthy(xaf_t15_kw_sym_p(k))) {
    return nullptr;
  } else {
    const auto b = al_sub(k, int64_t{1}, al_len(k));
    if (al_equal(b, "_") || al_equal(b, "t") || al_equal(b, "nil")) {
      return nullptr;
    } else {
      return b;
    }
  }
}

/// True when `s` is a valid non-nil, non-t, non-keyword binder name.
// local
[[nodiscard]] bool xaf_t18_valid_binder_p(auto s) {
  return (al_is_str(s) &&
    (al_len(s) > int64_t{0}) &&
    (!(al_equal(s, "_"))) &&
    (!(al_equal(s, "nil"))) &&
    (!(al_equal(s, "t"))) &&
    (!al_truthy(xaf_t15_kw_sym_p(s))));
}

/// Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders).
[[nodiscard]] AlVal xaf_t18_bind_rec_pat_vars(auto args, auto bound) {
  if (al_is_null(args)) {
    return bound;
  } else {
    const auto nd = xaf_item_node(al_head(args));
    return xaf_t18_bind_rec_pat_vars(
      al_tail(args),
      [&]() -> AlVal {
        if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
          return bound;
        } else {
          const auto xs = al_at_c<1>(nd);
          const auto n = xaf_list_len(xs);
          if (n == int64_t{1}) {
            const auto p = xaf_t18_pun_low(xaf_item_node(al_head(xs)));
            if (al_is_null(p)) {
              return bound;
            } else {
              return al_put(bound, p, true);
            }
          } else if ((n == int64_t{2}) && (!xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs)))))) {
            return xaf_bind_pat_vars(xaf_item_node(al_head(al_tail(xs))), bound);
          } else if ((n == int64_t{3}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            return xaf_bind_pat_vars(xaf_item_node(al_nth(int64_t{2}, xs)), bound);
          } else if ((n == int64_t{4}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            const auto b = xaf_sym_low(xaf_item_node(al_nth(int64_t{2}, xs)));
            if (xaf_t18_valid_binder_p(b)) {
              return al_put(bound, b, true);
            } else {
              return bound;
            }
          } else {
            return bound;
          }
        }
      }()
    );
  }
}

/// Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`.
[[nodiscard]] AlVal xaf_t18_del_rec_pat_vars(auto args, auto rmap) {
  if (al_is_null(args)) {
    return rmap;
  } else {
    const auto nd = xaf_item_node(al_head(args));
    return xaf_t18_del_rec_pat_vars(
      al_tail(args),
      [&]() -> AlVal {
        if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
          return rmap;
        } else {
          const auto xs = al_at_c<1>(nd);
          const auto n = xaf_list_len(xs);
          if (n == int64_t{1}) {
            const auto p = xaf_t18_pun_low(xaf_item_node(al_head(xs)));
            if (al_is_null(p)) {
              return rmap;
            } else {
              return xaf_disc_del_if_has(rmap, p);
            }
          } else if ((n == int64_t{2}) && (!xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs)))))) {
            return xaf_disc_del_pat_vars(xaf_item_node(al_head(al_tail(xs))), rmap);
          } else if ((n == int64_t{3}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            return xaf_disc_del_pat_vars(xaf_item_node(al_nth(int64_t{2}, xs)), rmap);
          } else if ((n == int64_t{4}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            const auto b = xaf_sym_low(xaf_item_node(al_nth(int64_t{2}, xs)));
            if (xaf_t18_valid_binder_p(b)) {
              return xaf_disc_del_if_has(rmap, b);
            } else {
              return rmap;
            }
          } else {
            return rmap;
          }
        }
      }()
    );
  }
}

/// Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`.
[[nodiscard]] AlVal xaf_t18_bind_pat_pun_specials(auto pat_nd, auto bound) {
  const auto pv = xaf_bind_pat_vars(pat_nd, AlMap{});
  return xaf_t18_copy_specials(sexp("t", "cond", "and", "or", "->>", "let*"), pv, bound);
}

/// Helper copying shadowed rewrite-target names from `pv` into `bound`.
// local
[[nodiscard]] AlVal xaf_t18_copy_specials(XafStrlist names, auto pv, auto bound) {
  if (al_is_null(names)) {
    return bound;
  } else {
    return xaf_t18_copy_specials(
      al_tail(names),
      pv,
      al_if(al_has(pv, al_head(names)), [&]() { return al_put(bound, al_head(names), true); }, [&]() { return bound; })
    );
  }
}

/// Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter).
// local
[[nodiscard]] AlVal xaf_t18_mk_rec_pat_node(auto items, auto trail) {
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

/// Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line.
// local
[[nodiscard]] AlVal xaf_t18_mk_ty_pat_node(auto items, auto trail) {
  return std::vector<AlVal>{
    al_sym("list"),
    items,
    trail,
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    al_sym("t18-ty-pat"),
  };
}

/// Construct a rebuilt binding-form CST node tagged `'t18-bind-form`.
// local
[[nodiscard]] AlVal xaf_t18_mk_bind_form_node(auto items, auto trail) {
  return std::vector<AlVal>{
    al_sym("list"),
    items,
    trail,
    int64_t{-1},
    int64_t{-1},
    int64_t{-1},
    al_sym("t18-bind-form"),
  };
}

/// True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia.
// local
[[nodiscard]] bool xaf_t18_multiline_no_cmt_p(auto nd, auto src) {
  const auto st = xaf_node_start(nd);
  return ((st >= int64_t{0}) &&
    (!al_is_null(src)) &&
    al_truthy([&]() -> AlVal {
      const auto nl = al_bytes_find_byte(src, st, int64_t{10});
      return ((nl >= int64_t{0}) &&
        (nl < xaf_node_end(nd)) &&
        al_is_null(al_at_c<2>(nd)) &&
        (!(al_truthy(xaf_any_p(
          al_at_c<1>(nd),
          [=](auto it) -> AlVal {
            return xaf_item_has_cmts_p(it);
          }
        )))));
    }()));
}

/// Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
/// and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_rec_fpat(auto it, auto bound, auto flags) {
  const auto nd = xaf_item_node(it);
  if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
    return std::make_tuple(nullptr, it);
  } else {
    const auto xs = al_at_c<1>(nd);
    const auto n = xaf_list_len(xs);
    if ((n == int64_t{2}) && (!xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs)))))) {
      const auto [chg, p2] = xaf_t18_xform_pat(xaf_item_node(al_head(al_tail(xs))), bound, flags);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_item_with_node(
          it,
          xaf_mk_list_node(
            al_list(al_head(xs), xaf_item_with_node(al_head(al_tail(xs)), p2)),
            al_at_c<2>(nd)
          )
        ));
      } else {
        return std::make_tuple(nullptr, it);
      }
    } else if ((n == int64_t{3}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
      const auto [chg, p2] = xaf_t18_xform_pat(xaf_item_node(al_nth(int64_t{2}, xs)), bound, flags);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_item_with_node(
          it,
          xaf_mk_list_node(
            al_list(
              al_head(xs),
              al_head(al_tail(xs)),
              xaf_item_with_node(al_nth(int64_t{2}, xs), p2)
            ),
            al_at_c<2>(nd)
          )
        ));
      } else {
        return std::make_tuple(nullptr, it);
      }
    } else if ((n == int64_t{4}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
      const auto [chg, d2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{3}, xs)), bound, flags);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_item_with_node(
          it,
          xaf_mk_list_node(
            al_list(
              al_head(xs),
              al_head(al_tail(xs)),
              al_nth(int64_t{2}, xs),
              xaf_item_with_node(al_nth(int64_t{3}, xs), d2)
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

/// Transform every field pattern of a `(record ...)` pattern argument list.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_rec_fpats(auto args, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(args)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto [chg, it2] = xaf_t18_xform_rec_fpat(al_head(args), bound, flags);
    return xaf_t18_xform_rec_fpats(
      al_tail(args),
      bound,
      flags,
      al_cons(it2, acc),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_pat_items(auto xs, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(xs)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(xs);
    const auto [chg, nd2] = xaf_t18_xform_pat(xaf_item_node(it), bound, flags);
    return xaf_t18_xform_pat_items(
      al_tail(xs),
      bound,
      flags,
      al_cons(al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; }), acc),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
/// format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_pat(auto pat_nd, auto bound, auto flags) {
  if (!(al_eq(al_at_c<0>(pat_nd), al_sym("list")))) {
    return std::make_tuple(nullptr, pat_nd);
  } else {
    const auto items = al_at_c<1>(pat_nd);
    if (al_is_null(items)) {
      return std::make_tuple(nullptr, pat_nd);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      const auto src = al_get(bound, "__xaf_src__");
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return std::make_tuple(nullptr, pat_nd);
      } else if (al_equal(hn, "record")) {
        const auto args = al_tail(items);
        const auto [chg, args2] = xaf_t18_xform_rec_fpats(args, bound, flags, nullptr, nullptr);
        const auto wrap_p = al_and(
          (!al_truthy(chg)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(args),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_tail(args)),
                  [&]() -> AlVal {
                    return xaf_node_over_col_p(pat_nd, src, int64_t{88});
                  }
                );
              }
            );
          }
        );
        if (al_truthy(chg) || al_truthy(wrap_p)) {
          return std::make_tuple(true, xaf_t18_mk_rec_pat_node(
            al_cons(al_head(items), al_if(al_truthy(chg), [&]() { return args2; }, [&]() { return args; })),
            al_at_c<2>(pat_nd)
          ));
        } else {
          return std::make_tuple(nullptr, pat_nd);
        }
      } else if (al_equal(hn, ":") && (xaf_list_len(items) == int64_t{3})) {
        const auto [chg1, p2] = xaf_t18_xform_pat(xaf_item_node(al_head(al_tail(items))), bound, flags);
        const auto [chg2, t2] = xaf_xform_type_node(xaf_item_node(al_nth(int64_t{2}, items)), bound, flags);
        const auto join_p = xaf_t18_multiline_no_cmt_p(pat_nd, src);
        if (al_truthy(chg1) || al_truthy(chg2) || al_truthy(join_p)) {
          return std::make_tuple(true, xaf_t18_mk_ty_pat_node(
            al_list(
              al_head(items),
              al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(al_head(al_tail(items)), p2); }, [&]() { return al_head(al_tail(items)); }),
              al_if(al_truthy(chg2), [&]() { return xaf_item_with_node(al_nth(int64_t{2}, items), t2); }, [&]() { return al_nth(int64_t{2}, items); })
            ),
            al_at_c<2>(pat_nd)
          ));
        } else {
          return std::make_tuple(nullptr, pat_nd);
        }
      } else {
        const auto [chg, subs2] = xaf_t18_xform_pat_items(al_tail(items), bound, flags, nullptr, nullptr);
        if (al_truthy(chg)) {
          return std::make_tuple(true, xaf_mk_list_node(al_cons(al_head(items), subs2), al_at_c<2>(pat_nd)));
        } else {
          return std::make_tuple(nullptr, pat_nd);
        }
      }
    }
  }
}

/// Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_xform_some_bnds(auto bnds_nd, auto bound, auto flags) {
  if (!(al_eq(al_at_c<0>(bnds_nd), al_sym("list")) && al_is_pair(al_at_c<1>(bnds_nd)))) {
    return std::make_tuple(nullptr, bnds_nd, bound);
  } else {
    const auto xs = al_at_c<1>(bnds_nd);
    const auto first_nd = xaf_item_node(al_head(xs));
    if (al_truthy(xaf_is_sym_node(first_nd))) {
      if (xaf_list_len(xs) == int64_t{2}) {
        const auto [chg, e2] = xaf_xform_node(xaf_item_node(al_head(al_tail(xs))), bound, flags);
        const auto b2 = al_put(bound, al_at_c<2>(first_nd), true);
        if (al_truthy(chg)) {
          return std::make_tuple(true, xaf_mk_list_node(
            al_list(al_head(xs), xaf_item_with_node(al_head(al_tail(xs)), e2)),
            al_at_c<2>(bnds_nd)
          ), b2);
        } else {
          return std::make_tuple(nullptr, bnds_nd, b2);
        }
      } else {
        return std::make_tuple(nullptr, bnds_nd, bound);
      }
    } else {
      const auto [chg, xs2, b2] = xaf_t18_xform_some_bnds_loop(xs, bound, flags, nullptr, nullptr);
      if (al_truthy(chg)) {
        return std::make_tuple(true, xaf_mk_list_node(xs2, al_at_c<2>(bnds_nd)), b2);
      } else {
        return std::make_tuple(nullptr, bnds_nd, b2);
      }
    }
  }
}

/// Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_xform_some_bnds_loop(auto xs, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(xs)) {
    return std::make_tuple(any_chg, al_reverse(acc), bound);
  } else {
    const auto bi = al_head(xs);
    const auto bnd = xaf_item_node(bi);
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) && (xaf_list_len(al_at_c<1>(bnd)) == int64_t{2})) {
      const auto lhs_it = al_head(al_at_c<1>(bnd));
      const auto rhs_it = al_head(al_tail(al_at_c<1>(bnd)));
      const auto lhs_nd = xaf_item_node(lhs_it);
      const auto vname = [&]() -> AlVal {
        if (al_truthy(xaf_is_sym_node(lhs_nd))) {
          return al_at_c<2>(lhs_nd);
        } else if (al_eq(al_at_c<0>(lhs_nd), al_sym("list")) &&
          (xaf_list_len(al_at_c<1>(lhs_nd)) == int64_t{2})) {
          return xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(lhs_nd))));
        } else {
          return nullptr;
        }
      }();
      const auto [tchg, lhs2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_eq(al_at_c<0>(lhs_nd), al_sym("list")) &&
          (xaf_list_len(al_at_c<1>(lhs_nd)) == int64_t{2})) {
          const auto [tc, ty2] = xaf_xform_type_node(xaf_item_node(al_head(al_tail(al_at_c<1>(lhs_nd)))), bound, flags);
          if (al_truthy(tc)) {
            return std::make_tuple(true, xaf_mk_list_node(
              al_list(
                al_head(al_at_c<1>(lhs_nd)),
                xaf_item_with_node(al_head(al_tail(al_at_c<1>(lhs_nd))), ty2)
              ),
              al_at_c<2>(lhs_nd)
            ));
          } else {
            return std::make_tuple(nullptr, lhs_nd);
          }
        } else {
          return std::make_tuple(nullptr, lhs_nd);
        }
      }();
      const auto [echg, rhs2] = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
      const auto chg = al_or(tchg, [&]() -> AlVal { return echg; });
      const auto bi2 = [&]() -> AlVal {
        if (al_truthy(chg)) {
          return xaf_item_with_node(
            bi,
            xaf_mk_list_node(
              al_list(
                al_if(al_truthy(tchg), [&]() { return xaf_item_with_node(lhs_it, lhs2); }, [&]() { return lhs_it; }),
                al_if(al_truthy(echg), [&]() { return xaf_item_with_node(rhs_it, rhs2); }, [&]() { return rhs_it; })
              ),
              al_at_c<2>(bnd)
            )
          );
        } else {
          return bi;
        }
      }();
      const auto b2 = al_if(xaf_t18_valid_binder_p(vname), [&]() { return al_put(bound, vname, true); }, [&]() { return bound; });
      return xaf_t18_xform_some_bnds_loop(
        al_tail(xs),
        b2,
        flags,
        al_cons(bi2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xaf_t18_xform_some_bnds_loop(al_tail(xs), bound, flags, al_cons(bi, acc), any_chg);
    }
  }
}

/// Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_xform_form(auto nd, std::string hn, auto items, auto bound, auto flags) {
  const auto n = xaf_list_len(items);
  const auto src = al_get(bound, "__xaf_src__");
  if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && (n >= int64_t{3})) {
    const auto is_if = al_equal(hn, "if-some");
    const auto [chg1, bnds2, b2] = xaf_t18_xform_some_bnds(xaf_item_node(al_head(al_tail(items))), bound, flags);
    if (al_truthy(is_if) && (n == int64_t{4})) {
      const auto [chg2, t2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{2}, items)), b2, flags);
      const auto [chg3, e2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{3}, items)), bound, flags);
      const auto any = al_or(
        chg1,
        [&]() -> AlVal {
          return al_or(
            chg2,
            [&]() -> AlVal {
              return al_or(chg3, [&]() -> AlVal { return xaf_node_over_col_p(nd, src, int64_t{80}); });
            }
          );
        }
      );
      if (al_truthy(any)) {
        return std::make_tuple(true, xaf_t18_mk_bind_form_node(
          al_list(
            al_head(items),
            al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(al_head(al_tail(items)), bnds2); }, [&]() { return al_head(al_tail(items)); }),
            al_if(al_truthy(chg2), [&]() { return xaf_item_with_node(al_nth(int64_t{2}, items), t2); }, [&]() { return al_nth(int64_t{2}, items); }),
            al_if(al_truthy(chg3), [&]() { return xaf_item_with_node(al_nth(int64_t{3}, items), e2); }, [&]() { return al_nth(int64_t{3}, items); })
          ),
          al_at_c<2>(nd)
        ));
      } else {
        return std::make_tuple(nullptr, nd);
      }
    } else {
      const auto [chg2, bd2] = xaf_xform_items(al_tail(al_tail(items)), b2, flags);
      const auto any = al_or(
        chg1,
        [&]() -> AlVal {
          return al_or(chg2, [&]() -> AlVal { return xaf_node_over_col_p(nd, src, int64_t{80}); });
        }
      );
      if (al_truthy(any)) {
        return std::make_tuple(true, xaf_t18_mk_bind_form_node(
          al_cons(al_head(items), al_cons(al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(al_head(al_tail(items)), bnds2); }, [&]() { return al_head(al_tail(items)); }), bd2)),
          al_at_c<2>(nd)
        ));
      } else {
        return std::make_tuple(nullptr, nd);
      }
    }
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= int64_t{4})) {
    const auto is_if = al_equal(hn, "if-match");
    const auto pat_it = al_head(al_tail(items));
    const auto pat_nd = xaf_item_node(pat_it);
    const auto b1 = xaf_bind_pat_specials(pat_nd, bound);
    const auto b2 = xaf_bind_pat_vars(pat_nd, b1);
    const auto [chg1, p2] = xaf_t18_xform_pat(pat_nd, bound, flags);
    const auto [chg2, e2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{2}, items)), bound, flags);
    if (al_truthy(is_if) && (n == int64_t{5})) {
      const auto [chg3, t2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{3}, items)), b2, flags);
      const auto [chg4, el2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{4}, items)), bound, flags);
      const auto any = al_or(
        chg1,
        [&]() -> AlVal {
          return al_or(
            chg2,
            [&]() -> AlVal {
              return al_or(
                chg3,
                [&]() -> AlVal {
                  return al_or(chg4, [&]() -> AlVal { return xaf_node_over_col_p(nd, src, int64_t{80}); });
                }
              );
            }
          );
        }
      );
      if (al_truthy(any)) {
        return std::make_tuple(true, xaf_t18_mk_bind_form_node(
          al_list(
            al_head(items),
            al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(pat_it, p2); }, [&]() { return pat_it; }),
            al_if(al_truthy(chg2), [&]() { return xaf_item_with_node(al_nth(int64_t{2}, items), e2); }, [&]() { return al_nth(int64_t{2}, items); }),
            al_if(al_truthy(chg3), [&]() { return xaf_item_with_node(al_nth(int64_t{3}, items), t2); }, [&]() { return al_nth(int64_t{3}, items); }),
            al_if(al_truthy(chg4), [&]() { return xaf_item_with_node(al_nth(int64_t{4}, items), el2); }, [&]() { return al_nth(int64_t{4}, items); })
          ),
          al_at_c<2>(nd)
        ));
      } else {
        return std::make_tuple(nullptr, nd);
      }
    } else {
      const auto [chg3, bd2] = xaf_xform_items(al_tail(al_tail(al_tail(items))), b2, flags);
      const auto any = al_or(
        chg1,
        [&]() -> AlVal {
          return al_or(
            chg2,
            [&]() -> AlVal {
              return al_or(chg3, [&]() -> AlVal { return xaf_node_over_col_p(nd, src, int64_t{80}); });
            }
          );
        }
      );
      if (al_truthy(any)) {
        return std::make_tuple(true, xaf_t18_mk_bind_form_node(
          al_cons(al_head(items), al_cons(al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(pat_it, p2); }, [&]() { return pat_it; }), al_cons(al_if(al_truthy(chg2), [&]() { return xaf_item_with_node(al_nth(int64_t{2}, items), e2); }, [&]() { return al_nth(int64_t{2}, items); }), bd2))),
          al_at_c<2>(nd)
        ));
      } else {
        return std::make_tuple(nullptr, nd);
      }
    }
  } else {
    return xaf_xform_call_default(nd, items, bound, flags);
  }
}

/// Pretty-print a `(: p T)` type pattern on one line whenever comments permit.
[[nodiscard]] AlVal xaf_t18_emit_ty_pat(auto src, auto nd, auto hd_s, auto args, auto trail, auto col) {
  const auto inl = [&]() -> AlVal {
    if (al_is_null(trail) && (!al_truthy(xaf_has_nl(hd_s)))) {
      return xaf_try_emit_inline_args(
        src,
        args,
        (col + int64_t{1} + al_len(hd_s)),
        int64_t{-1},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(inl)) {
    return al_cat("(", hd_s, inl, ")");
  } else {
    return xaf_emit_list_default(src, nd, hd_s, args, trail, col);
  }
}

/// Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body.
[[nodiscard]] AlVal xaf_t18_emit_bind_form(auto src, [[maybe_unused]] auto nd, auto hd_s, std::string hn, auto args, auto trail, auto col) {
  const auto inl = [&]() -> AlVal {
    if (al_is_null(trail) && (!al_truthy(xaf_has_nl(hd_s)))) {
      return xaf_try_emit_inline_args(
        src,
        args,
        (col + int64_t{1} + al_len(hd_s)),
        int64_t{79},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(inl)) && ((col + int64_t{2} + al_len(hd_s) + al_len(inl)) <= int64_t{80})) {
    return al_cat("(", hd_s, inl, ")");
  } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
    const auto a0_it = al_head(args);
    const auto a0_s = [&]() -> AlVal {
      if (al_is_null(xaf_item_triv(a0_it))) {
        return xaf_try_emit_item_single(
          src,
          a0_it,
          (col + int64_t{2} + al_len(hd_s)),
          int64_t{75},
          true
        );
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(a0_s)) && ((col + int64_t{3} + al_len(hd_s) + al_len(a0_s)) <= int64_t{76})) {
      const auto rest_s = xaf_emit_lines_loop(src, al_tail(args), al_fx_add(col, int64_t{2}), nullptr);
      return xaf_emit_close(
        al_cat("(", hd_s, " ", a0_s, "\n", rest_s),
        trail,
        al_fx_add(col, int64_t{2})
      );
    } else {
      return xaf_emit_close(
        al_cat("(", hd_s, "\n", xaf_emit_lines_loop(src, args, al_fx_add(col, int64_t{2}), nullptr)),
        trail,
        al_fx_add(col, int64_t{2})
      );
    }
  } else {
    const auto p_it = al_head(args);
    const auto e_it = al_head(al_tail(args));
    const auto p_col = (col + int64_t{2} + al_len(hd_s));
    const auto p_s = al_if(al_is_null(xaf_item_triv(p_it)), [&]() { return xaf_try_emit_item_single(src, p_it, p_col, int64_t{80}, true); }, [&]() { return nullptr; });
    const auto e_col = al_if(al_is_null(p_s), [&]() { return int64_t{0}; }, [&]() { return (col + int64_t{3} + al_len(hd_s) + al_len(p_s)); });
    const auto e_s = [&]() -> AlVal {
      if ((!al_is_null(p_s)) &&
        al_is_null(xaf_item_triv(e_it)) &&
        (al_len(xaf_item_eol(p_it)) == int64_t{0}) &&
        (!al_truthy(xaf_has_trailing_line_cmt(p_s)))) {
        return xaf_try_emit_item_single(src, e_it, e_col, int64_t{80}, true);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(e_s)) && (al_fx_add(e_col, al_len(e_s)) <= int64_t{80})) {
      const auto rest_s = xaf_emit_lines_loop(src, al_tail(al_tail(args)), al_fx_add(col, int64_t{2}), nullptr);
      return xaf_emit_close(
        al_cat("(", hd_s, " ", p_s, " ", e_s, "\n", rest_s),
        trail,
        al_fx_add(col, int64_t{2})
      );
    } else if ((!al_is_null(p_s)) && ((col + int64_t{3} + al_len(hd_s) + al_len(p_s)) <= int64_t{76})) {
      return xaf_emit_close(
        al_cat("(", hd_s, " ", p_s, "\n", xaf_emit_lines_loop(src, al_tail(args), al_fx_add(col, int64_t{2}), nullptr)),
        trail,
        al_fx_add(col, int64_t{2})
      );
    } else {
      return xaf_emit_close(
        al_cat("(", hd_s, "\n", xaf_emit_lines_loop(src, args, al_fx_add(col, int64_t{2}), nullptr)),
        trail,
        al_fx_add(col, int64_t{2})
      );
    }
  }
}

/// Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_pat(auto pat, auto rmap, auto used_orig, auto gcnt) {
  if (!(al_eq(al_at_c<0>(pat), al_sym("list")))) {
    return std::make_tuple(xaf_disc_strip_spans(pat), used_orig, gcnt);
  } else {
    const auto items = al_at_c<1>(pat);
    if (al_is_null(items)) {
      return std::make_tuple(xaf_disc_strip_spans(pat), used_orig, gcnt);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return std::make_tuple(xaf_disc_strip_spans(pat), used_orig, gcnt);
      } else if (al_equal(hn, ":") && (xaf_list_len(items) == int64_t{3})) {
        const auto [p2, u1, g1] = xaf_t18_disc_alpha_pat(xaf_item_node(al_head(al_tail(items))), rmap, used_orig, gcnt);
        return std::make_tuple(xaf_mk_list_node(
          al_list(
            xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""),
            xaf_mk_item(nullptr, p2, ""),
            xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_nth(int64_t{2}, items))), "")
          ),
          nullptr
        ), u1, g1);
      } else if (al_equal(hn, "record")) {
        const auto [fs2, u1, g1] = xaf_t18_disc_alpha_rec_fpats(al_tail(items), rmap, used_orig, gcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), fs2),
          nullptr
        ), u1, g1);
      } else {
        const auto [ss2, u1, g1] = xaf_t18_disc_alpha_pat_list(al_tail(items), rmap, used_orig, gcnt, nullptr);
        return std::make_tuple(xaf_mk_list_node(
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), ""), ss2),
          nullptr
        ), u1, g1);
      }
    }
  }
}

/// Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_rec_fpats(auto args, auto rmap, auto used_orig, auto gcnt, auto acc) {
  if (al_is_null(args)) {
    return std::make_tuple(al_reverse(acc), used_orig, gcnt);
  } else {
    const auto nd = xaf_item_node(al_head(args));
    if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
      return xaf_t18_disc_alpha_rec_fpats(
        al_tail(args),
        rmap,
        used_orig,
        gcnt,
        al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(nd), ""), acc)
      );
    } else {
      const auto xs = al_at_c<1>(nd);
      const auto n = xaf_list_len(xs);
      if ((n == int64_t{2}) && (!xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs)))))) {
        const auto [p2, u1, g1] = xaf_t18_disc_alpha_pat(xaf_item_node(al_head(al_tail(xs))), rmap, used_orig, gcnt);
        return xaf_t18_disc_alpha_rec_fpats(
          al_tail(args),
          rmap,
          u1,
          g1,
          al_cons(xaf_mk_item(
            nullptr,
            xaf_mk_list_node(
              al_list(
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(xs))), ""),
                xaf_mk_item(nullptr, p2, "")
              ),
              nullptr
            ),
            ""
          ), acc)
        );
      } else if ((n == int64_t{3}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
        const auto [p2, u1, g1] = xaf_t18_disc_alpha_pat(xaf_item_node(al_nth(int64_t{2}, xs)), rmap, used_orig, gcnt);
        return xaf_t18_disc_alpha_rec_fpats(
          al_tail(args),
          rmap,
          u1,
          g1,
          al_cons(xaf_mk_item(
            nullptr,
            xaf_mk_list_node(
              al_list(
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(xs))), ""),
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(al_tail(xs)))), ""),
                xaf_mk_item(nullptr, p2, "")
              ),
              nullptr
            ),
            ""
          ), acc)
        );
      } else if ((n == int64_t{4}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
        const auto [d2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{3}, xs)), rmap, used_orig, gcnt);
        return xaf_t18_disc_alpha_rec_fpats(
          al_tail(args),
          rmap,
          u1,
          g1,
          al_cons(xaf_mk_item(
            nullptr,
            xaf_mk_list_node(
              al_list(
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(xs))), ""),
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(al_tail(xs)))), ""),
                xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_nth(int64_t{2}, xs))), ""),
                xaf_mk_item(nullptr, d2, "")
              ),
              nullptr
            ),
            ""
          ), acc)
        );
      } else {
        return xaf_t18_disc_alpha_rec_fpats(
          al_tail(args),
          rmap,
          used_orig,
          gcnt,
          al_cons(xaf_mk_item(nullptr, xaf_disc_strip_spans(nd), ""), acc)
        );
      }
    }
  }
}

/// Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_pat_list(auto xs, auto rmap, auto used_orig, auto gcnt, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), used_orig, gcnt);
  } else {
    const auto [p2, u1, g1] = xaf_t18_disc_alpha_pat(xaf_item_node(al_head(xs)), rmap, used_orig, gcnt);
    return xaf_t18_disc_alpha_pat_list(
      al_tail(xs),
      rmap,
      u1,
      g1,
      al_cons(xaf_mk_item(nullptr, p2, ""), acc)
    );
  }
}

/// Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`.
[[nodiscard]] AlVal xaf_t18_pat_dflt_items(auto pat_nd, auto acc) {
  if (!(al_eq(al_at_c<0>(pat_nd), al_sym("list")))) {
    return acc;
  } else {
    const auto items = al_at_c<1>(pat_nd);
    if (al_is_null(items)) {
      return acc;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return acc;
      } else if (al_equal(hn, ":") && (xaf_list_len(items) == int64_t{3})) {
        return xaf_t18_pat_dflt_items(xaf_item_node(al_head(al_tail(items))), acc);
      } else if (al_equal(hn, "record")) {
        return xaf_t18_rec_dflt_items(al_tail(items), acc);
      } else {
        return xaf_t18_pat_list_dflt_items(al_tail(items), acc);
      }
    }
  }
}

/// Helper collecting default-expression items from `(record ...)` fields.
// local
[[nodiscard]] AlVal xaf_t18_rec_dflt_items(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(args));
    return xaf_t18_rec_dflt_items(
      al_tail(args),
      [&]() -> AlVal {
        if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
          return acc;
        } else {
          const auto xs = al_at_c<1>(nd);
          const auto n = xaf_list_len(xs);
          if ((n == int64_t{2}) && (!xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs)))))) {
            return xaf_t18_pat_dflt_items(xaf_item_node(al_head(al_tail(xs))), acc);
          } else if ((n == int64_t{3}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            return xaf_t18_pat_dflt_items(xaf_item_node(al_nth(int64_t{2}, xs)), acc);
          } else if ((n == int64_t{4}) && xaf_t18_opt_kw_p(xaf_item_node(al_head(al_tail(xs))))) {
            return al_cons(al_nth(int64_t{3}, xs), acc);
          } else {
            return acc;
          }
        }
      }()
    );
  }
}

/// Helper collecting default-expression items across sub-patterns.
// local
[[nodiscard]] AlVal xaf_t18_pat_list_dflt_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xaf_t18_pat_list_dflt_items(
      al_tail(xs),
      xaf_t18_pat_dflt_items(xaf_item_node(al_head(xs)), acc)
    );
  }
}

/// Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_disc_extract_pat(auto tpat, auto npat, auto gs_map, auto cur_b, auto hmap) {
  const auto tds = al_reverse(xaf_t18_pat_dflt_items(tpat, nullptr));
  const auto nds = al_reverse(xaf_t18_pat_dflt_items(npat, nullptr));
  if (!(xaf_list_len(tds) == xaf_list_len(nds))) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    return xaf_disc_extract_items(tds, nds, gs_map, cur_b, hmap);
  }
}

/// Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t18_disc_alpha_form(std::string hn, auto items, auto rmap, auto used_orig, auto gcnt) {
  const auto n = xaf_list_len(items);
  const auto hd_it = xaf_mk_item(nullptr, xaf_disc_strip_spans(xaf_item_node(al_head(items))), "");
  if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) &&
    (n >= int64_t{3}) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
    const auto is_if = al_equal(hn, "if-some");
    const auto bxs = al_at_c<1>(xaf_item_node(al_head(al_tail(items))));
    const auto is_single = al_and(
      al_is_pair(bxs),
      [&]() -> AlVal {
        return al_and(
          xaf_is_sym_node(xaf_item_node(al_head(bxs))),
          [&]() -> AlVal {
            return (xaf_list_len(bxs) == int64_t{2});
          }
        );
      }
    );
    const auto norm_bxs = al_if(al_truthy(is_single), [&]() { return al_list(al_head(al_tail(items))); }, [&]() { return bxs; });
    const auto [b2, r2, u1, g1] = xaf_disc_alpha_let_bnds(norm_bxs, rmap, rmap, used_orig, gcnt, true, nullptr);
    const auto b_item = al_if(al_truthy(is_single), [&]() { return al_head(b2); }, [&]() { return xaf_mk_item(nullptr, xaf_mk_list_node(b2, nullptr), ""); });
    if (al_truthy(is_if) && (n == int64_t{4})) {
      const auto [t2, u2, g2] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{2}, items)), r2, u1, g1);
      const auto [e2, u3, g3] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{3}, items)), rmap, u2, g2);
      return std::make_tuple(xaf_mk_list_node(
        al_list(hd_it, b_item, xaf_mk_item(nullptr, t2, ""), xaf_mk_item(nullptr, e2, "")),
        nullptr
      ), u3, g3);
    } else {
      const auto [bd2, u2, g2] = xaf_disc_alpha_items(al_tail(al_tail(items)), r2, u1, g1, nullptr);
      return std::make_tuple(xaf_mk_list_node(al_cons(hd_it, al_cons(b_item, bd2)), nullptr), u2, g2);
    }
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= int64_t{4})) {
    const auto is_if = al_equal(hn, "if-match");
    const auto pat = xaf_item_node(al_head(al_tail(items)));
    const auto rmap2 = xaf_disc_del_pat_vars(pat, rmap);
    const auto [p2, u0, g0] = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt);
    const auto [s2, u1, g1] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{2}, items)), rmap, u0, g0);
    if (al_truthy(is_if) && (n == int64_t{5})) {
      const auto [t2, u2, g2] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{3}, items)), rmap2, u1, g1);
      const auto [el2, u3, g3] = xaf_disc_alpha_node(xaf_item_node(al_nth(int64_t{4}, items)), rmap, u2, g2);
      return std::make_tuple(xaf_mk_list_node(
        al_list(
          hd_it,
          xaf_mk_item(nullptr, p2, ""),
          xaf_mk_item(nullptr, s2, ""),
          xaf_mk_item(nullptr, t2, ""),
          xaf_mk_item(nullptr, el2, "")
        ),
        nullptr
      ), u3, g3);
    } else {
      const auto [bd2, u2, g2] = xaf_disc_alpha_items(al_tail(al_tail(al_tail(items))), rmap2, u1, g1, nullptr);
      return std::make_tuple(xaf_mk_list_node(
        al_cons(hd_it, al_cons(xaf_mk_item(nullptr, p2, ""), al_cons(xaf_mk_item(nullptr, s2, ""), bd2))),
        nullptr
      ), u2, g2);
    }
  } else {
    const auto [xs2, u1, g1] = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, nullptr);
    return std::make_tuple(xaf_mk_list_node(xs2, nullptr), u1, g1);
  }
}

/// Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping.
[[nodiscard]] AlVal xaf_t18_disc_push_form(std::string hn, auto items, auto bound, auto fctx, auto rem1) {
  const auto n = xaf_list_len(items);
  if ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) &&
    (n >= int64_t{3}) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
    const auto is_if = al_equal(hn, "if-some");
    const auto bxs = al_at_c<1>(xaf_item_node(al_head(al_tail(items))));
    const auto is_single = al_and(
      al_is_pair(bxs),
      [&]() -> AlVal {
        return al_and(
          xaf_is_sym_node(xaf_item_node(al_head(bxs))),
          [&]() -> AlVal {
            return (xaf_list_len(bxs) == int64_t{2});
          }
        );
      }
    );
    const auto norm_bxs = al_if(al_truthy(is_single), [&]() { return al_list(al_head(al_tail(items))); }, [&]() { return bxs; });
    const auto [rhs_pairs, nb] = xaf_disc_prep_let_bnds(norm_bxs, bound, bound, true, nullptr);
    const auto s0 = [&]() -> AlVal {
      if (al_truthy(is_if) && (n == int64_t{4})) {
        return al_cons(std::vector<AlVal>{
          al_sym("enter"),
          xaf_item_node(al_nth(int64_t{3}, items)),
          bound,
          fctx,
        }, rem1);
      } else {
        return rem1;
      }
    }();
    const auto s1 = al_if((al_truthy(is_if) && (n == int64_t{4})), [&]() { return al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_nth(int64_t{2}, items)), nb, fctx}, s0); }, [&]() { return xaf_disc_push_items(al_tail(al_tail(items)), nb, fctx, s0); });
    return xaf_disc_push_pairs_rev(al_reverse(rhs_pairs), fctx, s1);
  } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= int64_t{4})) {
    const auto is_if = al_equal(hn, "if-match");
    const auto pat_nd = xaf_item_node(al_head(al_tail(items)));
    const auto b1 = xaf_bind_pat_specials(pat_nd, bound);
    const auto b2 = xaf_bind_pat_vars(pat_nd, b1);
    const auto dflts = al_reverse(xaf_t18_pat_dflt_items(pat_nd, nullptr));
    const auto s0 = [&]() -> AlVal {
      if (al_truthy(is_if) && (n == int64_t{5})) {
        return al_cons(std::vector<AlVal>{
          al_sym("enter"),
          xaf_item_node(al_nth(int64_t{4}, items)),
          bound,
          fctx,
        }, rem1);
      } else {
        return rem1;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = al_if((al_truthy(is_if) && (n == int64_t{5})), [&]() { return al_cons(std::vector<AlVal>{al_sym("enter"), xaf_item_node(al_nth(int64_t{3}, items)), b2, fctx}, s0); }, [&]() { return xaf_disc_push_items(al_tail(al_tail(al_tail(items))), b2, fctx, s0); });
    [[maybe_unused]] const auto _x_th_2 = xaf_disc_push_items(dflts, bound, fctx, _x_th_1);
    return al_cons(std::vector<AlVal>{
      al_sym("enter"),
      xaf_item_node(al_nth(int64_t{2}, items)),
      bound,
      fctx,
    }, _x_th_2);
  } else {
    return xaf_disc_push_items(al_tail(items), bound, fctx, rem1);
  }
}

/// Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t18_disc_extract_form(std::string thn, auto tits, auto nits, auto gs_map, auto cur_b, auto hmap) {
  const auto n = xaf_list_len(tits);
  if ((al_equal(thn, "if-some") || al_equal(thn, "when-some")) &&
    (n >= int64_t{3}) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
    al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list"))) {
    const auto is_if = al_equal(thn, "if-some");
    const auto tbxs = al_at_c<1>(xaf_item_node(al_head(al_tail(tits))));
    const auto nbxs = al_at_c<1>(xaf_item_node(al_head(al_tail(nits))));
    const auto is_single = al_and(
      al_is_pair(nbxs),
      [&]() -> AlVal {
        return al_and(
          xaf_is_sym_node(xaf_item_node(al_head(nbxs))),
          [&]() -> AlVal {
            return (xaf_list_len(nbxs) == int64_t{2});
          }
        );
      }
    );
    const auto tn = al_if(al_truthy(is_single), [&]() { return al_list(al_head(al_tail(tits))); }, [&]() { return tbxs; });
    const auto nn = al_if(al_truthy(is_single), [&]() { return al_list(al_head(al_tail(nits))); }, [&]() { return nbxs; });
    const auto [okb, hm1, gs2, b2] = xaf_disc_extract_let_bnds(tn, nn, gs_map, cur_b, cur_b, true, gs_map, hmap);
    if (al_is_null(okb)) {
      return std::make_tuple(nullptr, nullptr);
    } else if (al_truthy(is_if) && (n == int64_t{4})) {
      const auto [okt, hm2] = xaf_disc_extract_holes(
        xaf_item_node(al_nth(int64_t{2}, tits)),
        xaf_item_node(al_nth(int64_t{2}, nits)),
        gs2,
        b2,
        hm1
      );
      if (al_is_null(okt)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        return xaf_disc_extract_holes(
          xaf_item_node(al_nth(int64_t{3}, tits)),
          xaf_item_node(al_nth(int64_t{3}, nits)),
          gs_map,
          cur_b,
          hm2
        );
      }
    } else {
      return xaf_disc_extract_items(al_tail(al_tail(tits)), al_tail(al_tail(nits)), gs2, b2, hm1);
    }
  } else if ((al_equal(thn, "if-match") || al_equal(thn, "when-match")) && (n >= int64_t{4})) {
    const auto is_if = al_equal(thn, "if-match");
    const auto tpat = xaf_item_node(al_head(al_tail(tits)));
    const auto npat = xaf_item_node(al_head(al_tail(nits)));
    const auto b2 = xaf_bind_pat_vars(npat, cur_b);
    const auto [okp, hm0] = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap);
    if (al_is_null(okp)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto [oks, hm1] = xaf_disc_extract_holes(
        xaf_item_node(al_nth(int64_t{2}, tits)),
        xaf_item_node(al_nth(int64_t{2}, nits)),
        gs_map,
        cur_b,
        hm0
      );
      if (al_is_null(oks)) {
        return std::make_tuple(nullptr, nullptr);
      } else if (al_truthy(is_if) && (n == int64_t{5})) {
        const auto [okt, hm2] = xaf_disc_extract_holes(
          xaf_item_node(al_nth(int64_t{3}, tits)),
          xaf_item_node(al_nth(int64_t{3}, nits)),
          gs_map,
          b2,
          hm1
        );
        if (al_is_null(okt)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xaf_disc_extract_holes(
            xaf_item_node(al_nth(int64_t{4}, tits)),
            xaf_item_node(al_nth(int64_t{4}, nits)),
            gs_map,
            cur_b,
            hm2
          );
        }
      } else {
        return xaf_disc_extract_items(
          al_tail(al_tail(al_tail(tits))),
          al_tail(al_tail(al_tail(nits))),
          gs_map,
          b2,
          hm1
        );
      }
    }
  } else {
    return xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap);
  }
}

/// Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
/// `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t18_patterns() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t18-contract-examples-idempotent",
      al_cat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n"),
      all
    ),
    xaf_st_case(
      "t18-long-record-pattern-wraps-one-per-line",
      al_cat("(def handle (req)\n", "  (match req\n", "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n", "     (list p host tmo r))))\n"),
      al_cat("(def handle (req)\n", "  (match req\n", "    ((record\n", "       (:method \"POST\")\n", "       (:path p)\n", "       (:host)\n", "       (:timeout :opt tmo 5000)\n", "       (:retries :opt r 3)\n", "       &open)\n", "      (list p host tmo r))))\n"),
      all
    ),
    xaf_st_case(
      "t18-type-pattern-joins-one-line",
      al_cat("(def classify (v)\n", "  (match v\n", "    ((:\n", "       n\n", "       i64)\n", "     n)))\n"),
      al_cat("(def classify (v)\n", "  (match v\n", "    ((: n i64) n)))\n"),
      all
    ),
    xaf_st_case(
      "t18-record-default-formatted-as-expr",
      al_cat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
      al_cat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
      all
    ),
    xaf_st_case(
      "t18-long-if-some-and-if-match-wrap",
      al_cat("(def long-forms (v a b)\n", "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
      al_cat("(def long-forms (v a b)\n", "  (if-some\n", "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n", "    (combine first-val second-val)\n", "    (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n", "    (+ (len p) tmo)\n", "    -1))\n"),
      all
    )
  );
}

/// Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`.
// local
// effects: !io
[[nodiscard]] bool xaf_st_t18_bool(std::string name, bool ok, std::string msg) {
  if (ok) {
    (void)(al_print(al_cat("  [PASS] ", name)));
    return true;
  } else {
    (void)(al_print(al_cat("  [FAIL] ", name, ": ", msg)));
    return false;
  }
}

/// Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t18_forms_and_discovery() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t18-binding-forms-inline-and-multiline",
      al_cat("(def g (v)\n", "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b)\n", "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w1 (a)\n", "  (when-some (x a)\n", "    (print x)\n", "    (+ x 1)))\n", "(def w2 (v)\n", "  (when-match (record (:host) &open) v\n", "    (print host)\n", "    (len host)))\n"),
      all
    ),
    xaf_st_t18_bool(
      "t18-thread-bad-heads-include-four-forms",
      (al_truthy(xaf_thread_bad_head_p("if-some")) &&
        al_truthy(xaf_thread_bad_head_p("when-some")) &&
        al_truthy(xaf_thread_bad_head_p("if-match")) &&
        al_truthy(xaf_thread_bad_head_p("when-match"))),
      "if-some/when-some/if-match/when-match rejected as ->> heads"
    ),
    xaf_st_t18_bool(
      "t18-binder-discovery-puns-types-defaults",
      [&]() -> AlVal {
        const auto [_ok1, its1, _tr1] = xaf_parse_cst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)");
        const auto [_ok2, its2, _tr2] = xaf_parse_cst("(: x (or i64 str))");
        const auto pnd = xaf_item_node(al_head(its1));
        const auto b = xaf_bind_pat_vars(pnd, AlMap{});
        const auto pnd2 = xaf_item_node(al_head(its2));
        const auto b2 = xaf_bind_pat_vars(pnd2, AlMap{});
        const auto dflts = xaf_t18_pat_dflt_items(pnd, nullptr);
        return (al_has(b, "host") &&
          al_has(b, "p") &&
          al_has(b, "tmo") &&
          (!(al_has(b, ":host"))) &&
          (!(al_has(b, "z"))) &&
          (!(al_has(b, "&open"))) &&
          al_has(b2, "x") &&
          (!(al_has(b2, "i64"))) &&
          (!(al_has(b2, "str"))) &&
          (!(al_has(b2, "or"))) &&
          (xaf_list_len(dflts) == int64_t{1}));
      }(),
      "record puns/binders discovered, types/keys/defaults excluded, default item found"
    ),
    xaf_st_unchanged(
      "t18-pun-shadows-and-or-no-bogus-flatten",
      al_cat("(def f (v)\n", "  (match v\n", "    ((record (:and)) (and (and 1 2) 3))))\n"),
      all
    ),
    xaf_st_unchanged(
      "t18-fold-record-pun-shadows-import-blocked",
      al_cat("(module foo (export bar) (def bar () -> i64 999))\n", "(import foo)\n", "(defmacro match-bar (x b)\n", "  `(match ,x\n", "     ((record (:bar)) ,b)))\n", "(def main (r)\n", "  (match r\n", "    ((record (:bar)) (+ bar 1))))\n"),
      std::vector<AlVal>{true, true, true, true, true, nullptr}
    ),
    xaf_st_cmt_ok(
      "t18-if-when-match-pattern-eol-comment-preserved",
      al_cat("(def f1 ((v any)) -> i64\n", "  (if-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    0))\n", "(def f2 ((v any)) -> i64\n", "  (when-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    99))\n"),
      all
    ),
    xaf_st_t18_bool(
      "t18-disc-alpha-default-uses-outer-binder",
      [&]() -> AlVal {
        const auto [_ok, its, _tr] = xaf_parse_cst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))");
        const auto nd = xaf_item_node(al_head(its));
        const auto an = xaf_disc_alpha_norm(nd, nullptr);
        const auto out = xaf_emit_node("", an, int64_t{0});
        return ((!(al_equal(out, ""))) &&
          (al_string_find(out, "(:b :opt b (+ v0# 1))", int64_t{0}) >= int64_t{0}) &&
          (al_string_find(out, "(+ a b)", int64_t{0}) >= int64_t{0}));
      }(),
      "default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a"
    )
  );
}

/// Master Wave-T18 self-test entry point called from `xaf-run-self-test`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t18_self_tests() {
  return xaf_all_pass(xaf_st_t18_patterns(), xaf_st_t18_forms_and_discovery());
}

