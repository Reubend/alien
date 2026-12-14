// [Alien pure view (cpp) | 53 fns, 0 structs | 48 effectful]
// effects: sys-exec=24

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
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
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }

[[nodiscard]] AlVal xaf_st_t11_types();
[[nodiscard]] AlVal xaf_st_t11_supertraits();
[[nodiscard]] AlVal xaf_st_t11_param_impls();
[[nodiscard]] AlVal xaf_st_t11_headers();
[[nodiscard]] AlVal xaf_st_t11_idempotence();
[[nodiscard]] AlVal xaf_st_t11_impl_members();

/// Extract every `;` comment outside literals, skipping whole whitespace and atom runs.
// local
[[nodiscard]] XafStrlist xaf_collect_cmts_loop(std::string s, int64_t i, int64_t n, XafStrlist acc) {
  const auto p = al_bytes_skip_ws(s, i);
  if (p >= n) {
    return al_reverse(acc);
  } else {
    const auto c = al_at(s, p);
    if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, p, int64_t{10});
      const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
      const auto txt = xaf_trim_right(al_sub(s, p, end));
      const auto nxt = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return al_fx_add(nl, int64_t{1}); });
      return xaf_collect_cmts_loop(s, nxt, n, al_cons(txt, acc));
    } else if ((c == int64_t{34}) || (c == int64_t{124})) {
      const auto [ok, end, ls] = xaf_skip_lit_loop(s, al_fx_add(p, int64_t{1}), n, c, int64_t{0});
      if (al_truthy(ok)) {
        return xaf_collect_cmts_loop(s, end, n, acc);
      } else {
        return al_reverse(acc);
      }
    } else if (al_truthy(xaf_splice_at_p(s, p, n))) {
      return xaf_collect_cmts_loop(s, al_fx_add(p, int64_t{2}), n, acc);
    } else {
      const auto end = al_bytes_scan_atom(s, p);
      return xaf_collect_cmts_loop(
        s,
        al_if((p == end), [&]() { return al_fx_add(p, int64_t{1}); }, [&]() { return end; }),
        n,
        acc
      );
    }
  }
}

/// Verify that formatting neither dropped, altered, nor reordered any shebang line or comment.
[[nodiscard]] bool xaf_check_comments_preserved(std::string before, std::string after) {
  return (al_equal(before, after) ||
    al_truthy([&]() -> AlVal {
      const auto sb_b = xaf_shebang_end(before);
      const auto sb_a = xaf_shebang_end(after);
      return (al_equal(al_sub(before, int64_t{0}, sb_b), al_sub(after, int64_t{0}, sb_a)) &&
        al_equal(xaf_collect_cmts_loop(before, sb_b, al_len(before), nullptr), xaf_collect_cmts_loop(after, sb_a, al_len(after), nullptr)));
    }()));
}

/// Self-test assertion checking exact formatted output, lossless comment preservation, and idempotency.
// effects: !io
[[nodiscard]] bool xaf_st_case(std::string name, std::string src, std::string expected, std::vector<AlVal> flags) {
  const auto [ok, chg, out] = xaf_format_source(src, flags);
  if (al_is_null(ok)) {
    (void)(al_print(al_cat("[FAIL] ", name, ": parse error: ", chg)));
    return false;
  } else if (!(al_equal(out, expected))) {
    (void)(al_print(al_cat("[FAIL] ", name, "\n  expected:\n", expected, "\n  got:\n", out)));
    return false;
  } else if (!(xaf_check_comments_preserved(src, out))) {
    (void)(al_print(al_cat("[FAIL] ", name, ": comment mismatch")));
    return false;
  } else if (!(al_eq((!al_truthy(chg)), al_equal(src, out)))) {
    (void)(al_print(al_cat("[FAIL] ", name, ": change flag disagrees with the output bytes")));
    return false;
  } else {
    const auto [ok2, chg2, out2] = xaf_format_source(out, flags);
    if (al_is_null(ok2) || al_truthy(chg2) || (!(al_equal(out2, out)))) {
      (void)(al_print(al_cat("[FAIL] ", name, ": not idempotent\n", out2)));
      return false;
    } else {
      (void)(al_print(al_cat("  [PASS] ", name)));
      return true;
    }
  }
}

/// Self-test assertion verifying parse success, comment preservation, and idempotency without pinning exact layout.
// effects: !io
[[nodiscard]] bool xaf_st_cmt_ok(std::string name, std::string src, std::vector<AlVal> flags) {
  const auto [ok, chg, out] = xaf_format_source(src, flags);
  if (al_is_null(ok)) {
    (void)(al_print(al_cat("[FAIL] ", name, ": parse error: ", chg)));
    return false;
  } else if (!(xaf_check_comments_preserved(src, out))) {
    (void)(al_print(al_cat("[FAIL] ", name, ": comment mismatch\n  got:\n", out)));
    return false;
  } else {
    const auto [ok2, chg2, out2] = xaf_format_source(out, flags);
    if (al_is_null(ok2) || al_truthy(chg2) || (!(al_equal(out2, out)))) {
      (void)(al_print(al_cat("[FAIL] ", name, ": not idempotent\n  out1:\n", out, "\n  out2:\n", out2)));
      return false;
    } else {
      (void)(al_print(al_cat("  [PASS] ", name)));
      return true;
    }
  }
}

/// Self-test assertion verifying that malformed source is cleanly rejected by the parser.
// effects: !io
[[nodiscard]] bool xaf_st_parse_err(std::string name, std::string src, std::vector<AlVal> flags) {
  const auto [ok, chg, out] = xaf_format_source(src, flags);
  if (al_is_null(ok)) {
    (void)(al_print(al_cat("  [PASS] ", name)));
    return true;
  } else {
    (void)(al_print(al_cat("[FAIL] ", name, ": expected parse error, got ok")));
    return false;
  }
}

/// Self-test suite covering Tier 1 (`when`/`unless`/`when-let`/`if-let`) and Tier 2 template macro folding.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_fold_self_tests() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "fold-t1-when-single",
      "(import macros)\n(def f (x)\n  (if (> x 0)\n    (print x)\n    nil))\n",
      "(import macros)\n(def f (x)\n  (when (> x 0) (print x)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-when-progn",
      "(import macros)\n(def f (x)\n  (if (> x 0)\n    (progn\n      (a x)\n      (b x))\n    nil))\n",
      "(import macros)\n(def f (x)\n  (when (> x 0)\n    (a x)\n    (b x)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-unless-single",
      "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (print x)))\n",
      "(import macros)\n(def f (x)\n  (unless (= x 0) (print x)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-unless-progn",
      "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (progn\n      (a x)\n      (b x))))\n",
      "(import macros)\n(def f (x)\n  (unless (= x 0)\n    (a x)\n    (b x)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-when-let-single",
      "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      nil)))\n",
      "(import macros)\n(def f (m k)\n  (when-let (v (get m k)) (+ v 1)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-when-let-progn",
      "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (progn\n        (print v)\n        (+ v 1))\n      nil)))\n",
      "(import macros)\n(def f (m k)\n  (when-let (v (get m k))\n    (print v)\n    (+ v 1)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-if-let",
      "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      0)))\n",
      "(import macros)\n(def f (m k)\n  (if-let (v (get m k))\n    (+ v 1)\n    0))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-qualified-alias",
      "(import macros :as m)\n(def f (a b tbl k)\n  (list\n    (if a (g1) nil)\n    (if b nil (g2))\n    (let ((v (get tbl k)))\n      (if v (+ v 1) nil))\n    (let ((w (get tbl k)))\n      (if w (+ w 2) 0))))\n",
      "(import macros :as m)\n(def f (a b tbl k)\n  (list (m/when a (g1))\n    (m/unless b (g2))\n    (m/when-let (v (get tbl k)) (+ v 1))\n    (m/if-let (w (get tbl k))\n      (+ w 2)\n      0)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-only-filter",
      "(import macros :only (when))\n(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n",
      "(import macros :only (when))\n(def f (a b m k)\n  (list (when a 1)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-default-flag-off",
      "(import macros)\n(def f (a m k)\n  (list\n    (if a 1 nil)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n",
      all
    ),
    xaf_st_unchanged(
      "fold-t1-no-import-macros",
      "(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) nil))\n    (let ((w (get m k)))\n      (if w (+ w 1) 0))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-if-let-free-in-else-blocked",
      "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (list v))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-shadowed-blocked",
      "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (if x (progn 1 2) nil))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n",
      "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (when x (progn 1 2)))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-skip-quote-contract-defmacro-vec",
      "(import macros)\n(defmacro my-m (c)\n  `(if ,c 1 nil))\n(def f ((x int)) -> int\n  (requires (if (> x 0) t nil))\n  (ensures (if (> result 0) t nil))\n  (list '(if x 1 nil) #((if x 1 nil))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-comment-in-discarded-wrapper",
      "(import macros)\n(def f (c m k)\n  (list\n    (if c\n      (a)\n      ;; keep-else-cmt\n      nil)\n    (if c (a) nil ; keep-eol\n      )\n    (let ((v (get m k))) ; keep-bnds-eol\n      (if v (+ v 1) 0))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-nested-compose-idempotent",
      "(import macros)\n(def f (a b)\n  (let ((v (if a 1 nil)))\n    (if v\n      (progn\n        (if b nil 2)\n        (let ((x 1))\n          (let ((y 2))\n            (+ v x y))))\n      nil)))\n",
      "(import macros)\n(def f (a b)\n  (when-let (v (when a 1))\n    (unless b 2)\n    (let* ((x 1)\n           (y 2))\n      (+ v x y))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-1arg-and-2arg",
      "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (+ n 1) (+ (* n 2) (+ y 1))))\n",
      "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (inc1 n) (add-mul n (inc1 y))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-repeated-param-pure-vs-impure",
      "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (* (+ a 1) (+ a 1)) (* (next-id) (next-id))))\n",
      "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (sq (+ a 1)) (* (next-id) (next-id))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-keeps-typed-binder-arguments",
      "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n) (let (((x i64) n)) (+ (* 100 2) 500)))\n",
      "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n)\n  (bind-some (x i64) n))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t2-keeps-special-form-head-under-shadowing",
      "(defmacro guarded-lambda (value) `(lambda (fn#) (list (fn# t 120 232) (+ ,value 99) 130)))\n(def demo (n)\n  (lambda (if) (list (if t 120 232) (+ n 99) 130)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-auto-gensym",
      "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (let ((v (compute y)))\n    (+ v v)))\n",
      "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (dbl-let (compute y)))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-auto-gensym-capture-blocked",
      "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let ((v 10))\n      (+ v (+ y 1)))))\n",
      "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let-plus 10 (+ y 1))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t2-shadowed-macro-and-head-blocked",
      "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (inc1 n)\n  (+ n 1))\n(def g (+ n)\n  (+ n 1))\n",
      all_fold
    ),
    xaf_st_cmt_ok(
      "fold-t2-wrapper-comment-preserved",
      "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (a b)\n  (list\n    (+ a ; keep-wrapper-cmt\n       1)\n    (+ (* a ; inside-arg\n          b)\n       1)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-fail-closed-except-and-local-macros",
      "(import macros :except (when))\n(def f (x)\n  (if x 1 nil))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t1-module-scoping",
      "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (if x 1 nil)))\n(def top (x)\n  (if x 1 nil))\n",
      "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (mm/when x 1)))\n(def top (x)\n  (when x 1))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t1-invalid-binders-blocked",
      "(import macros)\n(def f (m k)\n  (list\n    (let (((v int) (get m k)))\n      (if v (+ v 1) 0))\n    (let ((__xa_v (get m k)))\n      (if __xa_v (+ __xa_v 1) 0))))\n",
      all_fold
    ),
    xaf_st_case(
      "fold-t2-gs-bijection-and-literal-collision",
      "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list\n    (let ((u 1) (v 2))\n      (+ u v))\n    (let ((y 10))\n      (+ y y))\n    (let ((v 10))\n      (+ v y))))\n",
      "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list (pair-add 1 2)\n    (let ((y 10))\n      (+ y y))\n    (add-y 10)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "fold-t2-invalid-templates-and-cmt-reorder-blocked",
      "(defmacro bad-rest (x &rest ys) `(+ ,x 1))\n(defmacro bad-spl (xs) `(list ,@xs))\n(defmacro bad-unused (x y) `(+ ,x 1))\n(defmacro bad-gs (x) `(+ free# ,x))\n(defmacro dup (x) `(+ ,x 1))\n(defmacro dup (x) `(+ ,x 2))\n(defmacro rev-sub (a b) `(- ,b ,a))\n(def f (x y)\n  (list (+ x 1) (+ x 2)\n    (- (+ x ; c1\n          1)\n       (+ y ; c2\n          2))))\n",
      all_fold
    )
  );
}

/// Count non-overlapping occurrences of a substring to verify folded macro call counts in tests.
[[nodiscard]] AlVal xaf_st_count_substr(auto hay, auto needle, auto pos, auto acc) {
  const auto hit = al_string_find(hay, needle, pos);
  if (hit < int64_t{0}) {
    return acc;
  } else {
    return xaf_st_count_substr(
      hay,
      needle,
      al_fx_add(hit, al_len(needle)),
      al_fx_add(acc, int64_t{1})
    );
  }
}

/// Self-test helper verifying macro discovery, expected match/arity stats, round-trip folding, and idempotency.
// effects: !io
[[nodiscard]] AlVal xaf_st_disc_roundtrip(auto name, auto src, auto dcfg, auto exp_matches, auto exp_arity, auto req_substr) {
  const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("test.aln", src)), dcfg);
  if (al_is_null(ok)) {
    (void)(al_print(al_cat("[FAIL] ", name, ": discover error: ", out)));
    return nullptr;
  } else if (al_is_null(top)) {
    (void)(al_print(al_cat("[FAIL] ", name, ": no candidates discovered\n", out)));
    return nullptr;
  } else {
    const auto c0 = al_head(top);
    const auto gain = al_at_c<0>(c0);
    const auto matches = al_at_c<1>(c0);
    const auto arity = al_at_c<2>(c0);
    const auto pfx = al_at_c<1>(dcfg);
    const auto mcall = al_cat("(", pfx, "1 ");
    const auto combined = al_cat(out, "\n\n", src);
    const auto all_fold = al_if(al_truthy(al_at_c<4>(dcfg)), [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true}; }, [&]() { return std::vector<AlVal>{true, true, true, true, true, nullptr}; });
    if (!(matches == exp_matches)) {
      (void)(al_print(al_cat("[FAIL] ", name, ": expected matches=", al_str(exp_matches), " got ", al_str(matches), "\n", out)));
      return nullptr;
    } else if (!(arity == exp_arity)) {
      (void)(al_print(al_cat("[FAIL] ", name, ": expected arity=", al_str(exp_arity), " got ", al_str(arity), "\n", out)));
      return nullptr;
    } else if (gain <= int64_t{0}) {
      (void)(al_print(al_cat("[FAIL] ", name, ": expected gain>0 got ", al_str(gain))));
      return nullptr;
    } else if ((al_len(req_substr) > int64_t{0}) &&
      (al_string_find(out, req_substr, int64_t{0}) < int64_t{0})) {
      (void)(al_print(al_cat("[FAIL] ", name, ": missing '", req_substr, "' in:\n", out)));
      return nullptr;
    } else {
      const auto [fok, fchg, fout] = xaf_format_source(combined, all_fold);
      if (al_is_null(fok) || al_is_null(fchg)) {
        (void)(al_print(al_cat("[FAIL] ", name, ": fold-macros failed or made no change\n", out)));
        return nullptr;
      } else if (!(xaf_st_count_substr(fout, mcall, int64_t{0}, int64_t{0}) == exp_matches)) {
        (void)(al_print(al_cat("[FAIL] ", name, ": expected ", al_str(exp_matches), " folded calls, got:\n", fout)));
        return nullptr;
      } else if (!(xaf_check_comments_preserved(combined, fout))) {
        (void)(al_print(al_cat("[FAIL] ", name, ": comment drift during fold")));
        return nullptr;
      } else {
        const auto [fok2, fchg2, fout2] = xaf_format_source(fout, all_fold);
        if (al_is_null(fok2) || (!(al_equal(fout2, fout)))) {
          (void)(al_print(al_cat("[FAIL] ", name, ": fold not idempotent")));
          return nullptr;
        } else {
          (void)(al_print(al_cat("  [PASS] ", name)));
          return true;
        }
      }
    }
  }
}

/// Self-test suite covering LGG discovery, purity-safe collapsing, scoped holes, tie-breaking, and guards.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_discover_self_tests() {
  const auto dcfg1 = std::vector<AlVal>{true, "auto-mac-", int64_t{10}, int64_t{1}, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto higher = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{1}, true};
  return xaf_all_pass(
    xaf_st_disc_roundtrip(
      "discover-pure-pattern-and-fold",
      "(def f (a b c d)\n  ;; keep-fn-cmt\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n",
      dcfg1,
      int64_t{4},
      int64_t{1},
      "(defmacro auto-mac-1 (p0)"
    ),
    xaf_st_disc_roundtrip(
      "discover-auto-gensym-let-and-fold",
      "(def g (x y z w)\n  ;; keep-let-cmt\n  (list\n    (let ((a (f1 x))) (if (null a) 0 (+ a 1)))\n    (let ((b (f2 y))) (if (null b) 0 (+ b 1)))\n    (let ((c (f3 z))) (if (null c) 0 (+ c 1)))\n    (let ((d (f4 w))) (if (null d) 0 (+ d 1)))))\n",
      dcfg1,
      int64_t{4},
      int64_t{1},
      "v0#"
    ),
    xaf_st_disc_roundtrip(
      "discover-impure-no-merge",
      "(def h (x y z w)\n  (list\n    (if (eq (tick1 x) 0) (+ (tick1 x) 1) -1)\n    (if (eq (tick2 y) 0) (+ (tick2 y) 1) -1)\n    (if (eq (tick3 z) 0) (+ (tick3 z) 1) -1)\n    (if (eq (tick4 w) 0) (+ (tick4 w) 1) -1)))\n",
      dcfg1,
      int64_t{4},
      int64_t{2},
      "(defmacro auto-mac-1 (p0 p1)"
    ),
    xaf_st_disc_roundtrip(
      "discover-pure-repeated-param-merge",
      "(def p (x y z w)\n  (list\n    (if (eq (+ x 1) 0) (* (+ x 1) 2) -1)\n    (if (eq (- y 2) 0) (* (- y 2) 2) -1)\n    (if (eq (* z 3) 0) (* (* z 3) 2) -1)\n    (if (eq (fx+ w 4) 0) (* (fx+ w 4) 2) -1)))\n",
      dcfg1,
      int64_t{4},
      int64_t{1},
      "(defmacro auto-mac-1 (p0)"
    ),
    xaf_st_disc_roundtrip(
      "discover-scoped-let-hole",
      "(def demo ()\n  (list\n    (let ((a (list 1 2 3)))\n      (if (and (pairp a) (pairp (cdr a)))\n        (list 'ok (car a) (len a) (+ (len a) 1))\n        (list 'empty nil 0 0)))\n    (let ((b (list 4 5 6)))\n      (if (and (pairp b) (pairp (cdr b)))\n        (list 'ok (car b) (len b) (len (reverse b)))\n        (list 'empty nil 0 0)))\n    (let ((c (list 7 8 9)))\n      (if (and (pairp c) (pairp (cdr c)))\n        (list 'ok (car c) (len c) (* (len c) 2))\n        (list 'empty nil 0 0)))\n    (let ((d (list 10 11 12)))\n      (if (and (pairp d) (pairp (cdr d)))\n        (list 'ok (car d) (len d) (car (reverse d)))\n        (list 'empty nil 0 0)))))\n",
      higher,
      int64_t{4},
      int64_t{5},
      "(let ((,b0"
    ),
    xaf_st_disc_roundtrip(
      "discover-scoped-lambda-hole",
      "(def f ()\n  (list\n    (lambda (a) (if (and (pairp a) (pairp (cdr a))) (list 'ok (car a) (len a) (+ (len a) 1)) (list 'empty nil 0 0)))\n    (lambda (b) (if (and (pairp b) (pairp (cdr b))) (list 'ok (car b) (len b) (len (reverse b))) (list 'empty nil 0 0)))\n    (lambda (c) (if (and (pairp c) (pairp (cdr c))) (list 'ok (car c) (len c) (* (len c) 2)) (list 'empty nil 0 0)))\n    (lambda (d) (if (and (pairp d) (pairp (cdr d))) (list 'ok (car d) (len d) (car (reverse d))) (list 'empty nil 0 0)))))\n",
      higher,
      int64_t{4},
      int64_t{2},
      "(lambda (,b0)"
    ),
    xaf_st_disc_roundtrip(
      "discover-refine-outlier-bucket",
      "(def demo (x y z w)\n  (list\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr x))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr y))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr z))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (mod w 8) 10) 20) 30) 41)))\n",
      higher,
      int64_t{3},
      int64_t{1},
      "(mod (* (+ (fx+ (fx* (len (reverse (cdr ,p0)))"
    ),
    xaf_st_disc_roundtrip(
      "discover-fold-before-formatting",
      "(def demo (a b c d)\n  (list (if (pairp a) (if (pairp (cdr a)) (+ (len a) 1) 0) 0)\n        (if (pairp b) (if (pairp (cdr b)) (+ (len b) 1) 0) 0)\n        (if (pairp c) (if (pairp (cdr c)) (+ (len c) 1) 0) 0)\n        (if (pairp d) (if (pairp (cdr d)) (+ (len d) 1) 0) 0)))\n",
      higher,
      int64_t{4},
      int64_t{1},
      "(if (pairp ,p0)"
    ),
    xaf_st_disc_roundtrip(
      "discover-fold-excludes-shadowing",
      "(defvar z 2)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) z) (car (cons z a)))\n        (if (pairp b) (+ (len b) z) (car (cons z b)))\n        (if (pairp c) (+ (len c) z) (car (cons z c)))\n        (let ((z 9))\n          (if (pairp d) (+ (len d) z) (car (cons z d))))))\n",
      higher,
      int64_t{3},
      int64_t{1},
      "(+ (len ,p0) z)"
    ),
    [&]() -> AlVal {
      const auto src = "(import external)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) 2) (car (cons 3 a)))\n        (if (pairp b) (+ (len b) 2) (car (cons 3 b)))\n        (if (pairp c) (+ (len c) 2) (car (cons 3 c)))\n        (if (pairp d) (+ (len d) 2) (car (cons 3 d)))))\n";
      const auto macro = "(defmacro auto-mac-1 (p0) `(if (pairp ,p0) (+ (len ,p0) 2) (car (cons 3 ,p0))))\n";
      const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("test.aln", src)), higher);
      if (al_truthy(ok) && al_is_null(top)) {
        return xaf_st_unchanged(
          "discover-blocks-opaque-import-collision",
          al_cat(macro, src),
          std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true}
        );
      } else {
        (void)(al_print(al_cat("[FAIL] discover-blocks-opaque-import-collision:\n", out)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto src_skip = "(defmacro m (x) `(if (null ,x) 0 ,x))\n(def f ((a int) (b int)) -> int\n  (requires (if (null a) 0 a))\n  (ensures (if (null b) 0 b))\n  (list\n    '(if (null a) 0 a)\n    #((if (null a) 0 a) (if (null b) 0 b))\n    (if (null a) 0 a)\n    (if (null b) 0 b)\n    (if (null a) ; wrapper-cmt-1\n      0 a)\n    (if (null b) ; wrapper-cmt-2\n      0 b)))\n";
      const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("skip.aln", src_skip)), dcfg_low);
      if (al_truthy(ok) && al_is_null(top)) {
        (void)(al_print("  [PASS] discover-skip-nonexpr-and-wrapper-cmt"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] discover-skip-nonexpr-and-wrapper-cmt: expected 0 cands\n", out)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s1 = "(def f1 (a b)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (+ (* a 2) 3)\n    (+ (* b 2) 3)))\n";
      const auto s2 = "(def f2 (c d)\n  (list\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))\n    (+ (* c 2) 3)\n    (+ (* d 2) 3)))\n";
      const auto pairs = al_list(al_cons("a.aln", s1), al_cons("b.aln", s2));
      const auto dcfg_c = std::vector<AlVal>{true, "my-mac-", int64_t{1}, int64_t{1}, nullptr};
      const auto [ok1, out1, top1] = xaf_discover_sources(pairs, dcfg_c);
      const auto [ok2, out2, top2] = xaf_discover_sources(pairs, dcfg_c);
      if (al_truthy(ok1) &&
        al_truthy(ok2) &&
        al_equal(out1, out2) &&
        (xaf_list_len(top1) == int64_t{1}) &&
        (al_string_find(out1, "(defmacro my-mac-1 ", int64_t{0}) >= int64_t{0}) &&
        (al_string_find(out1, "files=2", int64_t{0}) >= int64_t{0})) {
        (void)(al_print("  [PASS] discover-deterministic-multifile-prefix-max"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] discover-deterministic-multifile-prefix-max:\n", out1)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto src_tie = "(def t1 (a b c d)\n  (list\n    (zb (+ a 1) 2) (zb (+ b 1) 2) (zb (+ c 1) 2) (zb (+ d 1) 2)\n    (za (+ a 1) 2) (za (+ b 1) 2) (za (+ c 1) 2) (za (+ d 1) 2)))\n";
      const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("tie.aln", src_tie)), dcfg_low);
      if (al_truthy(ok) &&
        (xaf_list_len(top) == int64_t{2}) &&
        al_equal(al_at_c<4>(al_head(top)), "(za (+ ,p0 1) 2)") &&
        al_equal(al_at_c<4>(al_head(al_tail(top))), "(zb (+ ,p0 1) 2)")) {
        (void)(al_print("  [PASS] discover-tiebreak-lexicographic"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] discover-tiebreak-lexicographic:\n", out)));
        return nullptr;
      }
    }()
  );
}

/// Regression suite locking in adversarial-audit fixes for module scoping, capture, gensym bijection, and `->>` safety.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_audit_regression_tests() {
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "audit-c1-mod-local-t2-blocked",
      "(def helper (x) (+ x 1000))\n(module m (export run)\n  (def helper (x) (+ x 1))\n  (defmacro inc-h (x) `(helper (+ ,x 2)))\n  (def run () (helper (+ 5 2))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-c1-imported-and-aliased-t2-blocked",
      "(module foo (export bar) (def bar (x) (+ x 10)))\n(import foo)\n(import foo :as f)\n(defmacro m1 (x) `(bar (+ ,x 1)))\n(defmacro m2 (x) `(f/bar (+ ,x 1)))\n(def main () (list (bar (+ 5 1)) (f/bar (+ 5 1))))\n",
      all_fold
    ),
    xaf_st_case(
      "audit-c2-binder-shadows-import-blocked",
      "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list\n    (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7)) (if bar (+ bar 1) nil))\n    (let ((bar 5)) (+ bar 1))))\n",
      "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7))\n      (when bar (+ bar 1)))\n    (let ((bar 5)) (+ bar 1))))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_t2 = "(defmacro m (x) `(list ,x :k#))\n(def main () (list 1 :k#))\n";
      const auto s_d = "(def f (a b c d)\n  (list\n    (list (+ a 2) ':tag# 0)\n    (list (+ b 2) ':tag# 0)\n    (list (+ c 2) ':tag# 0)\n    (list (+ d 2) ':tag# 0)))\n";
      const auto ok1 = xaf_st_unchanged("audit-c3-t2-trailing-hash-blocked", s_t2, all_fold);
      const auto [dok, dout, dtop] = xaf_discover_sources(al_list(al_cons("c3.aln", s_d)), dcfg_low);
      if (al_truthy(ok1) &&
        al_truthy(dok) &&
        (al_string_find(dout, ":tag#", int64_t{0}) < int64_t{0})) {
        (void)(al_print("  [PASS] audit-c3-discover-trailing-hash-blocked"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] audit-c3-discover-trailing-hash-blocked:\n", dout)));
        return nullptr;
      }
    }(),
    xaf_st_case(
      "audit-h4-import-source-order",
      "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (if x 1 nil) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (if x nil 42))\n",
      "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (when x 1) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (m/unless x 42))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_t2 = "(defmacro m (x) `(lambda (+) (list ,x ,x 0 0)))\n(def f (a) (lambda (+) (list (+ a) (+ a) 0 0)))\n";
      const auto s_d = "(def f (a b c d)\n  (list\n    (lambda (+) (list (+ a) (+ a) 0 0))\n    (lambda (+) (list (+ b) (+ b) 0 0))\n    (lambda (+) (list (+ c) (+ c) 0 0))\n    (lambda (+) (list (+ d) (+ d) 0 0))))\n";
      const auto ok1 = xaf_st_unchanged("audit-h5-t2-nested-shadowed-purity", s_t2, all_fold);
      const auto [dok, dout, dtop] = xaf_discover_sources(al_list(al_cons("h5.aln", s_d)), dcfg_low);
      if (al_truthy(ok1) &&
        al_truthy(dok) &&
        (al_string_find(dout, "(list ,p0 ,p0 0 0)", int64_t{0}) < int64_t{0})) {
        (void)(al_print("  [PASS] audit-h5-discover-nested-shadowed-purity"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] audit-h5-discover-nested-shadowed-purity:\n", dout)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s_col = "(def auto-mac-1 (x) (+ x 99))\n(def f (a b c d)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n";
      const auto [dok, dout, dtop] = xaf_discover_sources(
        al_list(al_cons("h6.aln", s_col)),
        std::vector<AlVal>{true, "auto-mac-", int64_t{10}, int64_t{1}, nullptr}
      );
      if (al_truthy(dok) &&
        (al_string_find(dout, "(defmacro auto-mac-2 (p0)", int64_t{0}) >= int64_t{0}) &&
        (al_string_find(dout, "(defmacro auto-mac-1 ", int64_t{0}) < int64_t{0})) {
        (void)(al_print("  [PASS] audit-h6-discover-collision-free-name"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] audit-h6-discover-collision-free-name:\n", dout)));
        return nullptr;
      }
    }(),
    xaf_st_unchanged(
      "audit-m7-parallel-dup-binder-blocked",
      "(defmacro m (x y) `(let ((a# ,x) (u ,y)) a#))\n(def f () (let ((u 10) (u 20)) u))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto [okb, vb] = xaf_disc_parse_nonneg_int("999999999999999999999999999");
      if (al_is_null(okb)) {
        (void)(al_print("  [PASS] audit-m8-bigint-cli-rejected"));
        return true;
      } else {
        (void)(al_print("[FAIL] audit-m8-bigint-cli-rejected"));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s_st = "(import macros)\n(struct when x y)\n(def f (v) (if v 1 nil))\n";
      const auto s_an = "(def f (r0)\n  (list\n    (if (and (not (null r0)) (eq (car r0) 'a)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'b)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'c)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'd)) (cdr r0) nil)))\n";
      const auto ok1 = xaf_st_unchanged("audit-m9-untyped-struct-shadows-when", s_st, all_fold);
      const auto [dok, dout, dtop] = xaf_discover_sources(al_list(al_cons("an.aln", s_an)), dcfg_low);
      if (al_truthy(ok1) && al_truthy(dok) && al_is_null(dtop)) {
        (void)(al_print("  [PASS] audit-non-anaphoric-r0-filtered"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] audit-non-anaphoric-r0-filtered:\n", dout)));
        return nullptr;
      }
    }(),
    xaf_st_unchanged(
      "audit-r2-h1-anaphoric-mac-t1-blocked",
      "(import macros)\n(defmacro getv () `v)\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v (+ v 1) (getv))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-r2-h1-anaphoric-mac-t2-blocked",
      "(defmacro getv () `v)\n(defmacro or2 (e d) `(let ((r# ,e)) (if r# r# ,d)))\n(def k3 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-r2-h2-thread-step-not-folded",
      "(defmacro inc1 (a) `(+ ,a 1))\n(def f () (->> 10 (+ 5 1)))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_j = "(defmacro inc1 (a) `(+ ,a 1))\n(def f (x)\n  (let* ((a (g x))\n         (a (+ a 1)))\n    (h a)))\n";
      const auto [ok1, c1, o1] = xaf_format_source(s_j, all_fold);
      const auto [ok2, c2, o2] = xaf_format_source(o1, all_fold);
      if (al_truthy(ok1) &&
        al_truthy(ok2) &&
        al_is_null(c2) &&
        ((al_string_find(o1, "->>", int64_t{0}) < int64_t{0}) ||
          (al_string_find(o1, "(inc1", int64_t{0}) < int64_t{0}))) {
        (void)(al_print("  [PASS] audit-r2-h2-thread-then-fold-idempotent"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] audit-r2-h2-thread-then-fold-idempotent:\n", o1, "\n---\n", o2)));
        return nullptr;
      }
    }(),
    xaf_st_unchanged(
      "audit-r2-m3-internal-sym-arg-blocked",
      "(defmacro pair1 (a) `(cons ,a 1))\n(def f () (cons '__xa_mod_top 1))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-r3-h4-template-user-mac-blocked",
      "(defmacro getv () `v)\n(defmacro or3 (e)\n  `(let ((r# ,e))\n     (if r# r# (list (getv) 0))))\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-r3-m5-shadowed-thread-step-not-folded",
      "(defmacro inc1 (a) `(+ ,a 1))\n(def f (->> x) (->> x (+ 5 1)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "audit-r3-l6-internal-sym-template-blocked",
      "(defmacro pair1 (a) `(cons ,a '__xa_mod_top))\n(def f () (cons 1 '__xa_mod_top))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_up = "(def f1 (a) (+ (+ a 10) (+ __XA_FOO 20)))\n(def f2 (b) (+ (+ b 10) (+ __XA_BAR 20)))\n(def f3 (c) (+ (+ c 10) (+ __XA_BAZ 20)))\n(def f4 (d) (+ (+ d 10) (+ __XA_QUX 20)))\n";
      const auto s_bar = "(def f1 (a) (+ (+ a 10) (+ |\\_\\_xa_foo| 20)))\n(def f2 (b) (+ (+ b 10) (+ |\\_\\_xa_bar| 20)))\n(def f3 (c) (+ (+ c 10) (+ |\\_\\_xa_baz| 20)))\n(def f4 (d) (+ (+ d 10) (+ |\\_\\_xa_qux| 20)))\n";
      const auto [ok1, _o1, t1] = xaf_discover_sources(al_list(al_cons("up.aln", s_up)), dcfg_low);
      const auto [ok2, _o2, t2] = xaf_discover_sources(al_list(al_cons("bar.aln", s_bar)), dcfg_low);
      if (al_truthy(ok1) && al_truthy(ok2) && al_is_null(t1) && al_is_null(t2)) {
        (void)(al_print("  [PASS] audit-r4-h1-upper-bar-internal-sym-discover-blocked"));
        return true;
      } else {
        (void)(al_print("[FAIL] audit-r4-h1-upper-bar-internal-sym-discover-blocked"));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto all_def = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
      return xaf_all_pass(
        xaf_st_unchanged(
          "audit-r4-4-cond-bar-t-let-blocked",
          "(def f (a b)\n  (let ((|t| nil))\n    (if a 1 (if b 2 3))))\n",
          all_def
        ),
        xaf_st_unchanged(
          "audit-r4-4-cond-bar-T-param-blocked",
          "(def f (|T| a b)\n  (if a 1 (if b 2 3)))\n",
          all_def
        ),
        xaf_st_unchanged(
          "audit-r4-4-cond-bar-t-test-blocked",
          "(def f (a b)\n  (if |t| 1 (if b 2 3)))\n",
          all_def
        ),
        xaf_st_unchanged(
          "audit-r4-4-fold-iflet-bar-t-blocked",
          "(import macros)\n(def f (x)\n  (let ((|t| x))\n    (if |t| (+ |t| 1) 99)))\n",
          all_fold
        ),
        xaf_st_unchanged(
          "audit-r4-4-fold-iflet-bar-nil-empty-blocked",
          "(import macros)\n(def f (x)\n  (list\n    (let ((|nil| x)) (if |nil| (+ |nil| 1) 99))\n    (let ((|| x)) (if || (+ || 1) 99))))\n",
          all_fold
        ),
        xaf_st_case(
          "audit-rev-h4-bar-pipe-bijective-let",
          "(def f (x)\n  (let ((|\\|12| x) (|12| 99))\n    (let ((z (+ |\\|12| |12|)))\n      z)))\n",
          "(def f (x)\n  (let* ((|\\|12| x)\n         (|12| 99)\n         (z (+ |\\|12| |12|)))\n    z))\n",
          all_def
        ),
        xaf_st_case(
          "audit-rev-h4-fold-bar-pipe-nil-valid-binder",
          "(import macros)\n(def f (x)\n  (let ((|\\|nil| x))\n    (if |\\|nil| (+ |\\|nil| 1) 99)))\n",
          "(import macros)\n(def f (x)\n  (if-let (|\\|nil| x)\n    (+ |\\|nil| 1)\n    99))\n",
          all_fold
        ),
        xaf_st_unchanged(
          "audit-sol-4-par-let-inner-macro-not-letstar",
          "(defmacro get-x () `x)\n(def main ()\n  (let ((x 10))\n    (let ((x 20) (y (get-x)))\n      (list x y))))\n",
          all_def
        ),
        xaf_st_unchanged(
          "audit-sol-4-par-let-outer-macro-not-letstar",
          "(defmacro get-x () `x)\n(def main (x)\n  (let ((x 20) (y (get-x)))\n    (let ((z 30))\n      (list x y z))))\n",
          all_def
        )
      );
    }()
  );
}

/// Regression: the in-place writer must refuse hard-linked and read-only files and leave them untouched.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_atomic_guards() {
  const auto d0 = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_st.XXXXXX\") && printf %s \"$d\""
  ), "");
  const auto d = al_nth(int64_t{1}, d0);
  const auto setup = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; cd \"$1\" && printf old > plain && printf old > hl && ln hl hl2 && printf old > ro && chmod 444 ro",
    "_",
    d
  ), "");
  const auto r_plain = al_sys_exec(al_list("/bin/sh", "-c", xaf_atomic_script(), "_", al_cat(d, "/plain")), "new");
  const auto r_hl = al_sys_exec(al_list("/bin/sh", "-c", xaf_atomic_script(), "_", al_cat(d, "/hl")), "new");
  const auto r_ro = al_sys_exec(al_list("/bin/sh", "-c", xaf_atomic_script(), "_", al_cat(d, "/ro")), "new");
  const auto chk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; cd \"$1\" && [ \"$(cat plain)\" = new ] && [ \"$(cat hl)\" = old ] && [ \"$(cat hl2)\" = old ] && [ \"$(cat ro)\" = old ]",
    "_",
    d
  ), "");
  [[maybe_unused]] const auto _rm = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; chmod -R -- u+w \"$1\"; rm -rf -- \"$1\"",
    "_",
    d
  ), "");
  const auto ok = ((al_nth(int64_t{0}, setup) == int64_t{0}) &&
    (al_nth(int64_t{0}, r_plain) == int64_t{0}) &&
    (al_nth(int64_t{0}, r_hl) == int64_t{1}) &&
    (al_nth(int64_t{0}, r_ro) == int64_t{1}) &&
    (al_nth(int64_t{0}, chk) == int64_t{0}));
  if (al_truthy(ok)) {
    (void)(al_print("  [PASS] in-place writer refuses hard-linked and read-only files"));
    return true;
  } else {
    (void)(al_print("[FAIL] in-place writer guards (hard link / read-only)"));
    return nullptr;
  }
}

/// Regression (Sol #1 + Rev-H1): CLI stdout preserves EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair, and separates multi-file stdout.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xaf_st_shebang_eof_stdout() {
  const auto d0 = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_sb.XXXXXX\") && printf %s \"$d\""
  ), "");
  const auto d = al_nth(int64_t{1}, d0);
  const auto self_r = al_try([=]() -> AlVal {
    return sys_readlink("/proc/self/exe");
  });
  const auto self_exe = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(self_r), al_sym("ok")) &&
      al_is_str(al_at_c<1>(self_r)) &&
      (al_len(al_at_c<1>(self_r)) > int64_t{0})) {
      return al_at_c<1>(self_r);
    } else {
      return al_head(al_sys_argv());
    }
  }();
  const auto f_sb = al_cat(d, "/shebang.aln");
  const auto f_ok = al_cat(d, "/ok.aln");
  const auto f_out = al_cat(d, "/out.bin");
  const auto f_cmp = al_cat(d, "/cmp.bin");
  const auto u_dir = al_cat(d, "/u");
  [[maybe_unused]] const auto _w1 = al_write_file(f_sb, "#!");
  [[maybe_unused]] const auto _w2 = al_write_file(f_ok, "(def f () 1)\n");
  [[maybe_unused]] const auto _mu = al_sys_mkdir(u_dir);
  const auto r_pipe = al_sys_exec(al_list(self_exe, f_sb), "");
  const auto r_file = al_sys_exec(al_list("/bin/sh", "-c", "\"$1\" \"$2\" > \"$3\"", "_", self_exe, f_sb, f_out), "");
  const auto file_bytes = al_if((al_nth(int64_t{0}, r_file) == int64_t{0}), [&]() { return al_read_file(f_out); }, [&]() { return ""; });
  const auto r_cmp = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "(\"$1\" \"$2\"; printf 'AFTER\\n') > \"$3\"",
    "_",
    self_exe,
    f_sb,
    f_cmp
  ), "");
  const auto cmp_bytes = al_if((al_nth(int64_t{0}, r_cmp) == int64_t{0}), [&]() { return al_read_file(f_cmp); }, [&]() { return ""; });
  const auto r_unlk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
    "_",
    self_exe,
    f_sb,
    u_dir
  ), "");
  const auto u_entries = sys_readdir(u_dir);
  const auto r_sock = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
    "_",
    self_exe,
    f_sb
  ), "");
  const auto r_multi = al_sys_exec(al_list(self_exe, f_sb, f_ok), "");
  [[maybe_unused]] const auto _rm = al_sys_exec(al_list("/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d), "");
  const auto ok = ((al_nth(int64_t{0}, d0) == int64_t{0}) &&
    (al_nth(int64_t{0}, r_pipe) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, r_pipe), "#!") &&
    (al_nth(int64_t{0}, r_file) == int64_t{0}) &&
    al_equal(file_bytes, "#!") &&
    (al_nth(int64_t{0}, r_cmp) == int64_t{0}) &&
    al_equal(cmp_bytes, "#!AFTER\n") &&
    (al_nth(int64_t{0}, r_unlk) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, r_unlk), "#!") &&
    al_is_null(u_entries) &&
    (al_nth(int64_t{0}, r_sock) == int64_t{0}) &&
    (al_nth(int64_t{0}, r_multi) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, r_multi), "#!\n(def f () 1)\n"));
  if (al_truthy(ok)) {
    (void)(al_print("  [PASS] cli-stdout-preserves-eof-only-shebang"));
    return true;
  } else {
    (void)(al_print(al_cat("[FAIL] cli-stdout-preserves-eof-only-shebang (pipe=", al_format_sexp(al_nth(int64_t{1}, r_pipe)), " file=", al_format_sexp(file_bytes), " cmp=", al_format_sexp(cmp_bytes), " unlk=", al_format_sexp(al_nth(int64_t{1}, r_unlk)), " u-ent=", al_format_sexp(u_entries), " sock-rc=", al_str(al_nth(int64_t{0}, r_sock)), " multi=", al_format_sexp(al_nth(int64_t{1}, r_multi)), ")")));
    return nullptr;
  }
}

/// Self-test suite verifying Wave 2 Haskell-style typing parity: type aliases, explicit fn type params, and checked `(fn ...)` types.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave2_typing_self_tests() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "wave2-type-aliases-top-level",
      ";; Map variable names to integers.\n(type Env (map str i64))\n\n;; Parameterized table alias.\n(type (Table v) (map str v))\n",
      all
    ),
    xaf_st_unchanged(
      "wave2-type-aliases-skip-fold",
      "(defmacro mk-map (k v) `(map ,k ,v))\n(type Env (map str i64))\n(type (Table v) (map str v))\n(type Pred (fn (i64 str) bool))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_disc = "(type T1 (map str (list i64)))\n(type T2 (map str (list i64)))\n(type T3 (map str (list i64)))\n(type T4 (map str (list i64)))\n";
      const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("w2.aln", s_disc)), dcfg_low);
      if (al_truthy(ok) && al_is_null(top)) {
        (void)(al_print("  [PASS] wave2-type-aliases-skip-discover"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] wave2-type-aliases-skip-discover:\n", out)));
        return nullptr;
      }
    }(),
    xaf_st_unchanged(
      "wave2-def-tparams-swap-unchanged",
      ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n",
      all
    ),
    xaf_st_case(
      "wave2-def-tparams-swap-letstar",
      ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n",
      ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n",
      all
    ),
    xaf_st_unchanged(
      "wave2-def-local-tparams-id-unchanged",
      "(def- (id a) ((x a)) -> a x)\n",
      all
    ),
    xaf_st_case(
      "wave2-def-local-tparams-thread",
      "(def- (pipe-id a) ((x a)) -> a\n  (let* ((y (f1 x))\n         (z (f2 y)))\n    (f3 z)))\n",
      "(def- (pipe-id a) ((x a)) -> a\n  (->> x\n    f1\n    f2\n    f3))\n",
      all
    ),
    xaf_st_case(
      "wave2-defun-and-defun-local-tparams",
      "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let ((r x))\n    (let ((out r))\n      out)))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (if (null x)\n    (funcall f x)\n    (if (pairp x)\n      (funcall f x)\n      (funcall f x))))\n",
      "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let* ((r x)\n         (out r))\n    out))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (cond\n    ((null x) (funcall f x))\n    ((pairp x) (funcall f x))\n    (t (funcall f x))))\n",
      all
    ),
    xaf_st_case(
      "wave2-checked-fn-types-all-positions",
      "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let ((v (funcall f)))\n    (let ((w (+ v 1)))\n      w)))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0))))\n      (let ((ys (map-impl xs f)))\n        ys))))\n",
      "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let* ((v (funcall f))\n         (w (+ v 1)))\n    w))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let* (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0)))\n           (ys (map-impl xs f)))\n      ys)))\n",
      all
    ),
    xaf_st_case(
      "wave2-module-types-and-generic-defs",
      "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x))))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n",
      "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x)))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n",
      all
    ),
    xaf_st_unchanged(
      "wave2-generic-def-shadows-tier1-macro",
      "(import macros)\n(def (when a) ((x a)) -> a x)\n(def f (c)\n  (if c 1 nil))\n",
      all_fold
    ),
    xaf_st_case(
      "wave2-generic-def-registers-local-def",
      "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (let* ((b (step acc))\n         (c (step b)))\n    (step c)))\n",
      "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (->> acc\n    step\n    step\n    step))\n",
      all
    ),
    xaf_st_unchanged(
      "wave2-ext-import-type-blocks-letstar",
      "(import ext)\n(def f (a)\n  (let ((x 1) (y (type a)))\n    (let ((z 3))\n      (list x y z))))\n",
      all
    ),
    xaf_st_unchanged(
      "wave2-ext-import-type-blocks-if-let",
      "(import macros)\n(import ext)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (type))))\n",
      all_fold
    ),
    xaf_st_case(
      "wave2-expr-type-call-formatted-and-folded",
      "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type (let ((a x)) (let ((b (+ a 1))) b)))\n    (type (+ x 1))))\n",
      "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type\n      (let* ((a x)\n             (b (+ a 1)))\n        b))\n    (inc-type x)))\n",
      all_fold
    ),
    xaf_st_disc_roundtrip(
      "wave2-expr-type-call-discovered",
      "(def type (x) (+ x 1))\n(def f (a b c d)\n  (list\n    (type (+ a 1))\n    (type (+ b 1))\n    (type (+ c 1))\n    (type (+ d 1))))\n",
      std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr},
      int64_t{4},
      int64_t{1},
      "(defmacro auto-mac-1 (p0)"
    ),
    xaf_st_case(
      "wave2-multiline-generic-hdr-and-params",
      "(def (swap a\n           b) ((p (pair a b))\n               (q (pair b a))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x)))))\n",
      "(def (swap a\n           b)\n  ((p (pair a b))\n   (q (pair b a))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x))))\n",
      all
    )
  );
}

/// Self-test suite covering N-08 (->> init peeling borrow/uniqueness order and type alias resolution) and N-09 (bar-quoted symbol vs literal distinction).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_n08_n09_self_tests() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "n08-no-peel-alias-borrow-order",
      "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n",
      "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n",
      all
    ),
    xaf_st_case(
      "n08-no-peel-untyped-mid-mentions-sym",
      "(def f (v)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n",
      "(def f (v)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n",
      all
    ),
    xaf_st_case(
      "n08-no-peel-imported-alias-borrow-and-consume",
      "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n(def- f2 ((v U)) -> (vec i64)\n  (let* ((a (consume v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n",
      "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n(def- f2 ((v U)) -> (vec i64)\n  (->> (consume v)\n    (step2 10)\n    (step3 20)))\n",
      all
    ),
    xaf_st_case(
      "n08-no-peel-transitive-and-param-uniq-aliases",
      "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (let* ((a (consume1 v))\n         (b (g a)))\n    (h b)))\n(def- use-u ((v (U i64)))\n  (let* ((a (consume2 v))\n         (b (g a)))\n    (h b)))\n(def- use-let ()\n  (let* (((w B) (vec 1 2 3))\n         (a (consume1 w))\n         (b (g a)))\n    (h b)))\n",
      "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (->> (consume1 v)\n    g\n    h))\n(def- use-u ((v (U i64)))\n  (->> (consume2 v)\n    g\n    h))\n(def- use-let ()\n  (let (((w B) (vec 1 2 3)))\n    (->> (consume1 w)\n      g\n      h)))\n",
      all
    ),
    xaf_st_case(
      "n08-no-peel-module-scoped-uniq-aliases",
      "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (let* ((a (consume v))\n           (b (g a)))\n      (h b)))\n  (def- f2 ((p Priv))\n    (let* ((a (consume p))\n           (b (g a)))\n      (h b))))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (let* ((a (consume-top v))\n         (b (g a)))\n    (h b)))\n",
      "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (->> (consume v)\n      g\n      h))\n  (def- f2 ((p Priv))\n    (->> (consume p)\n      g\n      h)))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (->> (consume-top v)\n    g\n    h))\n",
      all
    ),
    xaf_st_case(
      "n08-cyclic-alias-safe-and-tparam-shadows-alias",
      "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n(def (f-gen a) ((x a)) -> a\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n",
      "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (->> x\n    g1\n    g2\n    g3))\n(def (f-gen a) ((x a)) -> a\n  (->> x\n    g1\n    g2\n    g3))\n",
      all
    ),
    xaf_st_unchanged(
      "n09-no-fold-bar-quoted-str-sym-vs-str",
      "(def f ((c1 bool) (c2 bool))\n  (let ((|\"foo\"| 999))\n    (if c1\n      (if c2\n        42\n        |\"foo\"|)\n      \"foo\")))\n",
      all
    ),
    xaf_st_unchanged(
      "n09-no-fold-bar-num-sym-vs-num",
      "(def f ((c1 bool) (c2 bool))\n  (let ((|123| 999))\n    (if c1\n      (if c2\n        42\n        |123|)\n      123)))\n",
      all
    ),
    xaf_st_unchanged(
      "n09-no-fold-quoted-bar-str-and-bar-nil",
      "(def f (c1 c2)\n  (list\n    (if c1 (if c2 42 '|\"foo\"|) '\"foo\")\n    (if c1 (if c2 42 '|123|) '123)\n    (if c1 (if c2 42 |nil|) nil)))\n",
      all
    ),
    xaf_st_unchanged(
      "n09-no-fold-t2-macro-bar-str-vs-str",
      "(defmacro dup (x) `(list ,x ,x))\n(def f ()\n  (let ((|\"foo\"| 999))\n    (list \"foo\" |\"foo\"|)))\n",
      all_fold
    ),
    xaf_st_case(
      "n09-fold-same-str-and-same-bar-sym-literals",
      "(def f (c1 c2)\n  (list\n    (if c1\n      (if c2\n        42\n        \"foo\")\n      \"foo\")\n    (if c1\n      (if c2\n        42\n        '|x|)\n      'x)\n    (if c1\n      (if c2\n        42\n        |t|)\n      t)))\n",
      "(def f (c1 c2)\n  (list\n    (if (and c1 c2)\n      42\n      \"foo\")\n    (if (and c1 c2)\n      42\n      'x)\n    (if (and c1 c2)\n      42\n      t)))\n",
      all
    ),
    al_and(
      xaf_st_unchanged(
        "n09-nonliteral-bar-x-if-unchanged",
        "(def f (c1 c2 x)\n  (if c1\n    (if c2\n      42\n      |x|)\n    x))\n",
        all
      ),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [ok, its, _tr] = xaf_parse_cst("\"foo\" |\"foo\"| |\"FOO\"| 123 |123| nil |nil| x |x|");
          const auto a0 = xaf_item_node(al_nth(int64_t{0}, its));
          const auto a1 = xaf_item_node(al_nth(int64_t{1}, its));
          const auto a2 = xaf_item_node(al_nth(int64_t{2}, its));
          const auto a3 = xaf_item_node(al_nth(int64_t{3}, its));
          const auto a4 = xaf_item_node(al_nth(int64_t{4}, its));
          const auto a5 = xaf_item_node(al_nth(int64_t{5}, its));
          const auto a6 = xaf_item_node(al_nth(int64_t{6}, its));
          const auto a7 = xaf_item_node(al_nth(int64_t{7}, its));
          const auto a8 = xaf_item_node(al_nth(int64_t{8}, its));
          const auto chk = al_and(
            ok,
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xaf_node_struct_eq(a0, a1)))),
                [&]() -> AlVal {
                  return al_and(
                    xaf_node_struct_eq(a1, a2),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xaf_node_struct_eq(a3, a4)))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xaf_node_struct_eq(a5, a6)))),
                            [&]() -> AlVal {
                              return xaf_node_struct_eq(a7, a8);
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
          (void)(al_print(al_cat((al_truthy(chk) ? "  [PASS] " : "[FAIL] "), "n09-struct-eq-atom-kinds")));
          return chk;
        }();
      }
    )
  );
}

/// Self-test suite covering Wave-T7 typing & effect enhancements: typed `lambda` with `-> RetType`,
/// typed `bind`/`mv-let`, effect-polymorphic `(def (f a !e) ... !e)`, `(? T)`, `(tuple ...)`, `(future T)`,
/// `(values ...)`, and 3-arg `(fn ... eff)` across flattening, folding, and macro discovery.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t7_self_tests() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t7-typed-lambda-unchanged",
      "(def make-fn () -> (fn (i64 any) (? i64))\n  (lambda ((x i64) y) -> (? i64)\n    (if (null y) nil (+ x y))))\n",
      all
    ),
    xaf_st_case(
      "t7-typed-lambda-letstar-and-header",
      "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let ((a (+ x 1)))\n      (let ((b (* a 2)))\n        #(b \"ok\")))))\n",
      "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let* ((a (+ x 1))\n           (b (* a 2)))\n      #(b \"ok\"))))\n",
      all
    ),
    xaf_st_case(
      "t7-typed-lambda-shadowing-safe",
      "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (if a 1 (if b 2 3)))))\n",
      "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n",
      all
    ),
    xaf_st_case(
      "t7-typed-bind-and-mvlet-flatten",
      "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let ((x (+ c 1)))\n        (let ((y (+ x d)))\n          y)))))\n",
      "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let* ((x (+ c 1))\n             (y (+ x d)))\n        y))))\n",
      all
    ),
    xaf_st_case(
      "t7-typed-bind-shadowing-safe",
      "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (if a 1 (if b 2 3)))))\n",
      "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n",
      all
    ),
    xaf_st_case(
      "t7-effect-poly-def-and-3arg-fn",
      "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let ((x o))\n    (let ((y x))\n      (match y\n        (None None)\n        ((Some v) (Some (funcall f v)))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n",
      "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let* ((x o)\n         (y x))\n    (match y\n      (None None)\n      ((Some v) (Some (funcall f v))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n",
      all
    ),
    xaf_st_unchanged(
      "t7-new-types-no-false-fold",
      "(defmacro mk-tup (a b) `(tuple ,a ,b))\n(type MaybeInt (? i64))\n(type Triple (tuple i64 str bool))\n(type IntFut (future i64))\n(type AnyFut future)\n(type Cb (fn (i64) str !io))\n(type PureCb (fn () i64 ()))\n(type Ret (values i64 str))\n(def f ((x (? i64))) -> (tuple i64 str)\n  (funcall (lambda ((a (? i64))) -> (tuple i64 str) #(1 \"ok\")) x))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_disc = al_cat("(def f ()\n", "  (list\n", "    (lambda ((a i64)) -> (tuple i64 str) #(a \"a\"))\n", "    (lambda ((b str)) -> (tuple i64 str) #(1 b))\n", "    (lambda ((c i64) (d str)) -> (tuple i64 str) #(c d))\n", "    (lambda () -> (tuple i64 str) #(0 \"\"))))\n");
      const auto [ok, out, top] = xaf_discover_sources(al_list(al_cons("t7.aln", s_disc)), dcfg_low);
      if (al_truthy(ok) && al_is_null(top)) {
        (void)(al_print("  [PASS] t7-typed-lambda-skip-discover"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t7-typed-lambda-skip-discover:\n", out)));
        return nullptr;
      }
    }(),
    xaf_st_case(
      "t7-ext-import-new-types-thread",
      "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (let* ((a (step1 x))\n         (b (step2 a)))\n    (step3 b)))\n",
      "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (->> x\n    step1\n    step2\n    step3))\n",
      all
    ),
    xaf_st_case(
      "t7-typed-lambda-and-bind-thread",
      "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (let* ((p (g1 x))\n               (q (g2 p)))\n          (g3 q)))\n      a\n      b)))\n",
      "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (->> x\n          g1\n          g2\n          g3))\n      a\n      b)))\n",
      all
    ),
    xaf_st_unchanged(
      "t7-t2-reject-unquote-in-lambda-ret-type",
      "(defmacro m-splice (k) `(lambda (x) -> (tuple ,@k) (+ x ,k)))\n(def f () (lambda (x) -> (tuple ,@k) (+ x 10)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "w8-fmt1-lambda-ret-mod-local-struct-no-fold",
      "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> Box (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p Box) (q Box)) -> Box\n    (funcall (lambda (x) -> Box (if (> x 0) p q)) 1)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "w8-fmt1-lambda-ret-compound-mod-local-no-fold",
      "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> (? (list Box)) (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p (? (list Box))) (q (? (list Box)))) -> (? (list Box))\n    (funcall (lambda (x) -> (? (list Box)) (if (> x 0) p q)) 1)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "w8-fmt2-type-alias-mod-local-no-fold",
      "(module m\n  (export run)\n  (type MyTy str)\n  (defmacro mk (b)\n    `(lambda ((x MyTy)) (if (null x) ,b x)))\n  (def (run MyTy) ((p MyTy) (q MyTy)) -> MyTy\n    (funcall (lambda ((x MyTy)) (if (null x) q x)) p)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "w8-fmt2-generic-type-alias-mod-local-no-fold",
      "(module m\n  (export run)\n  (type (MyBox a) (list a))\n  (defmacro mk (b)\n    `(lambda ((x (MyBox i64))) (if (null x) ,b x)))\n  (def (run MyBox) ((p (MyBox i64)) (q (MyBox i64))) -> (MyBox i64)\n    (funcall (lambda ((x (MyBox i64))) (if (null x) q x)) p)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "ffi-extern-c-export-c-cap-preserve",
      "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n(def my-norm ((x f64) (y f64)) -> f64 !ffi\n  (c-hypot x y))\n(def pure-add ((a i64) (b i64)) -> i64\n  (+ a b))\n(export-c \"exact_add\" pure-add ((a i64) (b i64)) -> i64)\n",
      all_fold
    ),
    xaf_st_unchanged(
      "ffi-v2-c-fn-ffi-callback-preserve",
      "(extern-c c-apply \"c_apply\" ((f (c-fn ((a i64) (b i64)) -> i64)) (x i64)) -> i64)\n(def add2 ((a i64) (b i64)) -> i64\n  (+ a b))\n(def run ((x i64)) -> i64 !ffi\n  (let* ((cb (ffi-callback add2 ((a i64) (b i64)) -> i64))\n         (r (c-apply cb x)))\n    (c-apply (ffi-callback add2 ((a i64) (b i64)) -> i64) r)))\n",
      all_fold
    )
  );
}

/// Pad a fixture by joining identical lines without hand-unrolling the concatenation.
// local
[[nodiscard]] std::string xaf_st_repeat(int64_t n, std::string line, XafStrlist acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else {
    return xaf_st_repeat(al_fx_sub(n, int64_t{1}), line, al_cons(line, acc));
  }
}

/// Keep byte-exact fixture prefixes shared without using the formatter to build expected output.
// local
// effects: !io
[[nodiscard]] bool xaf_st_case_with_prefix(std::string name, std::string prefix, std::string src, std::string expected, std::vector<AlVal> flags) {
  return xaf_st_case(name, al_cat(prefix, src), al_cat(prefix, expected), flags);
}

/// Both discovery modes must leave repeated type syntax out of their candidate sets.
// local
// effects: !io
[[nodiscard]] bool xaf_st_no_type_candidates(std::string name, std::string path, std::string src, std::vector<AlVal> low, std::vector<AlVal> ho) {
  const auto inputs = al_list(al_cons(path, src));
  const auto [ok1, out1, top1] = xaf_discover_sources(inputs, low);
  const auto [ok2, out2, top2] = xaf_discover_sources(inputs, ho);
  if (al_truthy(ok1) && al_is_null(top1) && al_truthy(ok2) && al_is_null(top2)) {
    (void)(al_print(al_cat("  [PASS] ", name)));
    return true;
  } else {
    (void)(al_print(al_cat("[FAIL] ", name, ":\n", out1, "\n", out2)));
    return false;
  }
}

/// Render a controlled three-step pipeline fixture independent of the formatter under test.
/// Rows are (header input first-binding second-binding keep-first); `keep-first` is true for unpeeled inputs.
// macro
[[nodiscard]] AlVal xaf_st_thread_typing(auto name, auto flags, auto prelude, const std::vector<AlVal>& defs) {
  const auto steps = "(def step1 (x) x)\n(def step2 (x) x)\n(def step3 (x) x)\n";
  const auto build = [=](auto self, auto rows, auto src, auto expected) -> AlVal {
    if (al_is_null(rows)) {
      return al_list(src, expected);
    } else {
      const auto row = al_head(rows);
      const auto header = al_head(row);
      const auto input = al_head(al_tail(row));
      const auto binders = al_tail(al_tail(row));
      const auto b1 = al_head(binders);
      const auto b2 = al_head(al_tail(binders));
      const auto keep_first = al_head(al_tail(al_tail(binders)));
      const auto before = al_cat(header, "\n  (let* ((", b1, " (step1 ", input, ")) (", b2, " (step2 ", b1, "))) (step3 ", b2, ")))\n");
      const auto after = al_cat(header, "\n  (->> ", al_if(al_truthy(keep_first), [&]() { return al_cat("(step1 ", input, ")"); }, [&]() { return al_cat(input, "\n    step1"); }), "\n    step2\n    step3))\n");
      return self(self, al_tail(rows), al_cat(src, before), al_cat(expected, after));
    }
  };
  const auto parts = build(build, defs, "", "");
  return al_quasiquote(sexp(
    al_sym("xaf-st-case-with-prefix"),
    al_unquote(name),
    sexp(al_sym("cat"), al_unquote(prelude), al_unquote(steps)),
    al_unquote(al_head(parts)),
    al_unquote(al_head(al_tail(parts))),
    al_unquote(flags)
  ));
}

/// Wave-T9A part 1: unions, typed pids and typed `&rest` stay idempotent, value `or` still flattens,
/// and repeated type syntax is never folded into a user or discovered macro.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9a_format_fold() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto fold_disc = std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true};
  return xaf_all_pass(
    xaf_st_cmt_ok(
      "t9a-idempotent-unions-pids-rest",
      al_cat(";; Leading doc for union type\n", "(type IntOrStr (or i64 str))\n", "(type NestedUnion (or i64 ; int arm\n", "                      (or str bool) ; nested arm\n", "                      (pid (or i64 str))))\n", "(type ComplexU (list (map str (? (fn ((pid (or i64 str))) (or bool str))))))\n", "(def tell ((p (pid i64)) (n i64)) -> bool !actors\n", "  (pidp p))\n", "(def sum-all\n", "  ((a i64) ; first param\n", "   ;; rest marker\n", "   &rest ; eol on rest\n", "   (xs (list (or i64 (or str bool))))) ; eol on rest param\n", "  ;; lead before arrow\n", "  -> (or i64\n", "         (or str (pid (or i64 bool))))\n", "  (let ((x a))\n", "    (let ((y (len xs)))\n", "      (or x (or y 0)))))\n", "(def- priv-rest ((x (or i64 str)) &rest (xs (list (pid (or i64 str))))) -> (pid (or i64 str))\n", "  (car xs))\n", "(defun old-rest ((a i64) &rest (xs (list i64))) -> i64\n", "  (let ((s a)) (let ((n (len xs))) (+ s n))))\n", "(defun-local old-local ((p (pid (or i64 str))) &rest (rs (list (or i64 str)))) -> (or i64 str)\n", "  (funcall (lambda ((k (or i64 (or str bool))) &rest (ys (list i64))) -> (or i64 str)\n", "             (or k (or (car ys) 0)))\n", "    (car rs)))\n", "(defmacro with-rest (a &rest body)\n", "  `(let ((x# ,a)) ,@body))\n"),
      all
    ),
    xaf_st_case(
      "t9a-or-type-preserved-vs-value-flattened",
      al_cat("(type NestedU (or i64 (or str bool)))\n", "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "(data Msg (Ping (v (or i64 (or str bool)))))\n", "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) (or x (or 1 2))))\n", "    (par-let (((z (or i64 (or str bool))) (or y (or 3 4))))\n", "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool))))) (values z (self))\n", "        (funcall\n", "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "            (or k (or w (car rs))))\n", "          w)))))\n"),
      al_cat("(type NestedU (or i64 (or str bool)))\n", "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "(data Msg (Ping (v (or i64 (or str bool)))))\n", "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) (or x 1 2)))\n", "    (par-let (((z (or i64 (or str bool))) (or y 3 4)))\n", "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "        (values z (self))\n", "        (funcall\n", "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "            (or k w (car rs)))\n", "          w)))))\n"),
      all
    ),
    xaf_st_case_with_prefix(
      "t9a-no-false-fold-macros",
      al_cat("(defmacro wrap-or (x) `(or ,x str bool))\n", "(defmacro wrap-pid (m) `(pid (or ,m str)))\n", "(defmacro wrap-list (ty) `(list (or ,ty str)))\n", "(type U1 (or i64 str bool))\n", "(type P1 (pid (or i64 str)))\n", "(type L1 (list (or i64 str)))\n", "(def f ((x (or i64 str bool)) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 str bool)\n", "  (let (((y (or i64 str bool)) x))\n", "    (bind ((z (or i64 str bool)) (q (pid (or i64 str)))) (values y p)\n", "      (funcall\n", "        (lambda ((k (or i64 str bool)) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n"),
      "          (or k str bool))\n        z))))\n",
      "          (wrap-or k))\n        z))))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "t9a-no-false-fold-discovered",
      al_cat("(defmacro wrap-or (x) `(or ,x (or str bool)))\n", "(defmacro wrap-pid (m) `(pid (or ,m str)))\n", "(defmacro wrap-list (ty) `(list (or ,ty str)))\n", "(type U1 (or i64 (or str bool)))\n", "(type P1 (pid (or i64 str)))\n", "(def f ((x (or i64 (or str bool))) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) x))\n", "    (bind ((z (or i64 (or str bool))) (q (pid (or i64 str)))) (values y p)\n", "      (funcall\n", "        (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n", "          q)\n", "        z))))\n"),
      fold_disc
    )
  );
}

/// Wave-T9A part 2: discovery skips type syntax, Tier-2 rejects unquoted or module-local types and bad
/// `&rest` positions, valid static types still fold, and typed params never thread unsafely.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9a_discover_t2() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  return xaf_all_pass(
    [&]() -> AlVal {
      const auto s_disc = al_cat("(type U1 (or i64 (or str (pid (or bool i64)))))\n", "(type U2 (or i64 (or str (pid (or bool i64)))))\n", "(type U3 (or i64 (or str (pid (or bool i64)))))\n", "(type U4 (or i64 (or str (pid (or bool i64)))))\n", "(def f1 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f2 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f3 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f4 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def g (p)\n", "  (list\n", "    (lambda ((a (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) a)\n", "    (lambda ((b (or i64 (or str (pid bool)))) &rest (ys (list (or i64 str)))) -> (or i64 (pid str)) b)\n", "    (lambda ((c (or i64 (or str (pid bool)))) &rest (zs (list (or i64 str)))) -> (or i64 (pid str)) c)\n", "    (lambda ((d (or i64 (or str (pid bool)))) &rest (ws (list (or i64 str)))) -> (or i64 (pid str)) d)\n", "    (let (((a (or i64 (or str (pid bool)))) 1)) a)\n", "    (let (((b (or i64 (or str (pid bool)))) 2)) b)\n", "    (let (((c (or i64 (or str (pid bool)))) 3)) c)\n", "    (let (((d (or i64 (or str (pid bool)))) 4)) d)\n", "    (par-let (((x (or i64 str)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 bool)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 f64)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 sym)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (bind ((a (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 1 p) a)\n", "    (bind ((b (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 2 p) b)\n", "    (bind ((c (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 3 p) c)\n", "    (bind ((d (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 4 p) d)))\n");
      return xaf_st_no_type_candidates(
        "t9a-no-false-discover-macros-and-ho",
        "t9a.aln",
        s_disc,
        dcfg_low,
        dcfg_ho
      );
    }(),
    xaf_st_unchanged(
      "t9a-t2-reject-unquoted-and-modlocal-types",
      al_cat("(module m\n", "  (export run)\n", "  (type MyTy str)\n", "  (defmacro m-unq-param (ty v) `(lambda ((x (or i64 ,ty))) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-unq-let (ty v) `(let (((x (or i64 ,ty)) ,v)) (+ (+ x 1) 2)))\n", "  (defmacro m-unq-rest (ty v) `(lambda ((a i64) &rest (xs (list ,ty))) (+ (+ a (len xs)) (+ ,v 2))))\n", "  (defmacro m-unq-ret-or (ty v) `(lambda (x) -> (or i64 ,ty) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-unq-ret-pid (ty v) `(lambda (x) -> (pid ,ty) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-mod-or (v) `(lambda ((x (or MyTy i64))) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-mod-pid (v) `(lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ ,v 2))))\n", "  (defmacro m-mod-rest (v) `(lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ ,v 2))))\n", "  (def (run MyTy) ((p MyTy)) -> i64\n", "    (list\n", "      (lambda ((x (or i64 MyTy))) (+ (+ x 1) (+ 9 2)))\n", "      (let (((x (or i64 MyTy)) 10)) (+ (+ x 1) 2))\n", "      (lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ 9 2)))\n", "      (lambda (x) -> (or i64 MyTy) (+ (+ x 1) (+ 9 2)))\n", "      (lambda (x) -> (pid MyTy) (+ (+ x 1) (+ 9 2)))\n", "      (lambda ((x (or MyTy i64))) (+ (+ x 1) (+ 9 2)))\n", "      (lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ 9 2))))))\n"),
      all_fold
    ),
    xaf_st_unchanged(
      "t9a-t2-reject-invalid-rest-positions",
      al_cat("(defmacro m-bind-rest (v) `(bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro m-bad-rest-pos (v) `(lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro m-dangling-rest (v) `(lambda ((a i64) &rest) (+ (+ a 1) (+ ,v 2))))\n", "(defmacro m-unq-match-rest (r v) `(lambda ((a i64) ,r) (+ (+ a 1) (+ ,v 2))))\n", "(def f ()\n", "  (list\n", "    (bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 9 2)))\n", "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 8 2)))))\n"),
      all_fold
    ),
    xaf_st_case(
      "t9a-t2-allow-valid-static-union-pid-rest",
      al_cat("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n", "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(def f (or pid q)\n", "  (list\n", "    (lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ 9 2)))\n", "    (lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p q))\n", "    (lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ 9 2)))))\n"),
      al_cat("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n", "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(def f (or pid q)\n", "  (list (mk-or 9) (mk-pid q) (mk-rest 9)))\n"),
      all_fold
    ),
    xaf_st_thread_typing(
      "t9a-ext-import-union-pid-rest-thread",
      all,
      "(import ext)\n(type (OrStr a) (or a str))\n",
      ("(def f-or ((x (or i64 str))) -> (or i64 str)")("x", "a", "b", nullptr),
      ("(def f-or-ext ((x (or ExtU str))) -> (or ExtU str)")("x", "a", "b", true),
      ("(def f-or-alias-ext ((x (OrStr ExtU))) -> (OrStr ExtU)")("x", "a", "b", true),
      ("(def f-or-uniq ((x (or (!vec i64) str))) -> (or (!vec i64) str)")("x", "a", "b", true),
      ("(def f-pid ((p (pid i64))) -> (pid i64)")("p", "a", "b", nullptr),
      ("(def f-rest ((a i64) &rest (xs (list i64))) -> (list i64)")("xs", "p", "q", nullptr)
    ),
    xaf_st_unchanged(
      "t9a-typed-rest-shadowing-safe",
      al_cat("(def f-t ((a i64) &rest (t (list i64))) -> i64\n", "  (if (= a 1) 10 (if (= a 2) 20 (len t))))\n", "(def f-or ((a i64) &rest (or (list i64))) -> i64\n", "  (or a (or 1 2)))\n", "(def f-lam (a b)\n", "  (lambda ((x i64) &rest (t (list i64))) -> i64\n", "    (if a 1 (if b 2 (len t)))))\n"),
      all
    )
  );
}

/// Self-test suite covering Wave-T9A typing features: closed unions `(or ...)`, typed actors `(pid M)`,
/// and typed `&rest` parameters across idempotent formatting, folding, discovery, and Tier-2 safety.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t9a_self_tests() {
  return xaf_all_pass(xaf_st_t9a_format_fold(), xaf_st_t9a_discover_t2());
}

/// Wave-T9B part 1: effect-parameterized headers and sized vectors stay idempotent, value forms
/// still flatten, and sized vector types are never folded into user or discovered macros.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9b_format_fold() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto fold_disc = std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true};
  return xaf_all_pass(
    xaf_st_cmt_ok(
      "t9b-idempotent-effect-params-sized-vecs",
      al_cat(";; Effect-parameterized router and its length-indexed buffers.\n", "(struct (Router !e) (id i64)) ; eol on struct\n", "(struct (Route v w !e) ; eol on generic header\n", "  (k v)\n", "  (val w))\n", "(data (Res a !e) (Ok (v a)) (Err (m str)))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(type RouterIo (Router !io))\n", "(type Cells (f64-vec 4)) ; four doubles\n", ";; grid of pairs\n", "(type Grid (vec (vec i64 2) 3))\n", "(type Mask (u8-vec 8))\n", "(type Counts (i64-vec 5))\n", "(type Mixf (f32-vec 6))\n", "(type Idx (i32-vec 7))\n", "(struct Board\n", "  ;; lead on field\n", "  (cells (f64-vec 4))\n", "  (tags (vec str 3))) ; eol on last field\n", "(def t9b-sum\n", "  ((b Board) ; the board\n", "   (r (Router !io))\n", "   &rest ; eol on rest\n", "   (cs (list (f64-vec 4)))) ; eol on rest param\n", "  ;; lead before arrow\n", "  -> (vec str 3)\n", "  (let (((xs (vec str 3)) (Board-tags b)))\n", "    xs))\n", "(defmacro with-cells (b &rest body)\n", "  `(let (((cs (f64-vec 4)) (Board-cells ,b))) ,@body))\n"),
      all
    ),
    xaf_st_case(
      "t9b-sized-vec-types-preserved-vs-values-flattened",
      al_cat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n", "  (let (((cs (f64-vec 4)) (Board-cells b)))\n", "    (let (((n (i64-vec 5)) (make-counts cs)))\n", "      (or (len n) (or (len g) 0)))))\n"),
      al_cat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n", "  (let* (((cs (f64-vec 4)) (Board-cells b))\n", "         ((n (i64-vec 5)) (make-counts cs)))\n", "    (or (len n) (len g) 0)))\n"),
      all
    ),
    xaf_st_case(
      "t9b-no-false-fold-macros",
      al_cat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n", "      (funcall\n", "        (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n", "        b))))\n"),
      al_cat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n", "      (funcall (mk-sized 9) b))))\n"),
      all_fold
    ),
    xaf_st_unchanged(
      "t9b-no-false-fold-discovered",
      al_cat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro wrap-f64 (n) `(f64-vec ,n))\n", "(defmacro wrap-eff (e) `(Router ,e))\n", "(struct (Router !e) (id i64))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (+ (len a) (len ts))))\n"),
      fold_disc
    )
  );
}

/// Wave-T9B part 2: discovery skips sized and effect types, Tier-2 folds valid static forms but rejects
/// unquoted lengths and module-local types, and effect-variable params never count as unique.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9b_discover_t2() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  return xaf_all_pass(
    [&]() -> AlVal {
      const auto s_disc = al_cat("(struct (Router !e) (id i64))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(type U1 (vec (f64-vec 4) 3))\n", "(type U2 (vec (f64-vec 4) 3))\n", "(type U3 (vec (f64-vec 4) 3))\n", "(type U4 (vec (f64-vec 4) 3))\n", "(def f1 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f2 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f3 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f4 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def g (p)\n", "  (list\n", "    (lambda ((a (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at a 0))\n", "    (lambda ((b (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at b 0))\n", "    (lambda ((c (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at c 0))\n", "    (lambda ((d (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at d 0))))\n");
      return xaf_st_no_type_candidates(
        "t9b-no-false-discover-macros-and-ho",
        "t9b.aln",
        s_disc,
        dcfg_low,
        dcfg_ho
      );
    }(),
    xaf_st_case_with_prefix(
      "t9b-t2-allow-valid-static-sized-vec-effect-arg",
      al_cat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)))\n", "(defmacro mk-cells (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(defmacro mk-tags (v) `(lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts ,v)))\n", "(defmacro mk-grid (v) `(lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ ,v 2))))\n", "(defmacro mk-let (v) `(let (((cs (f64-vec 4)) (Board-cells ,v))) (len cs)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro mk-eff (v) `(lambda ((r (Router !io))) -> (Router !io) (if ,v r r)))\n", "(defmacro mk-evar (v) `(lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ ,v 2))))\n", "(def f (b q)\n"),
      al_cat("  (list\n", "    (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n", "    (lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts q))\n", "    (lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ 9 2)))\n", "    (let (((cs (f64-vec 4)) (Board-cells b))) (len cs))\n", "    (lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda ((r (Router !io))) -> (Router !io) (if q r r))\n", "    (lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ 9 2)))))\n"),
      al_cat("  (list (mk-cells 9)\n", "    (mk-tags q)\n", "    (mk-grid 9)\n", "    (mk-let b)\n", "    (mk-rest 9)\n", "    (mk-eff q)\n", "    (mk-evar 9)))\n"),
      all_fold
    ),
    xaf_st_unchanged(
      "t9b-t2-reject-unquoted-length-and-modlocal",
      al_cat("(module m\n", "  (export run)\n", "  (type MyTy str)\n", "  (defmacro m-unq-len (n v) `(lambda ((xs (vec i64 ,n))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-unq-elem (ty v) `(lambda ((xs (vec ,ty 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-mod-vec (v) `(lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-mod-cells (v) `(let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ ,v 2))))\n", "  (def (run MyTy) ((p MyTy)) -> i64\n", "    (list\n", "      (lambda ((xs (vec i64 3))) (+ (+ (len xs) 1) (+ 9 2)))\n", "      (lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ 9 2)))\n", "      (let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ 9 2))))))\n"),
      all_fold
    ),
    xaf_st_thread_typing(
      "t9b-effect-var-arg-not-unique-thread",
      all,
      al_cat("(struct (Router !e) (id i64))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(struct (Route v w !e) (k v) (val w))\n"),
      ("(def f-cells ((c (f64-vec 4))) -> (f64-vec 4)")("c", "a", "b", nullptr),
      ("(def f-grid ((g (vec (vec i64 2) 3))) -> (vec (vec i64 2) 3)")("g", "a", "b", nullptr),
      ("(def f-router ((r (Router !io))) -> (Router !io)")("r", "a", "b", nullptr),
      ("(def f-alias ((r (RouteOf str !io))) -> (RouteOf str !io)")("r", "a", "b", nullptr),
      ("(def f-uniq ((v (!vec i64))) -> (!vec i64)")("v", "a", "b", true)
    )
  );
}

/// Self-test suite covering Wave-T9B typing features: effect-parameterized `struct`/`data`/`type`
/// headers and their `!io` applications, plus length-indexed vectors `(vec T N)` and
/// `(f64-vec N)`..`(u8-vec N)`, across idempotent formatting, folding, discovery, and Tier-2 safety.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t9b_self_tests() {
  return xaf_all_pass(xaf_st_t9b_format_fold(), xaf_st_t9b_discover_t2());
}

/// Wave-T9C part 1: canonical trait/impl and constrained headers stay byte-exact, rebuilt members
/// lay out one per line, long headers stay on the head line, and formatting twice equals once.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9c_layout() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto s_canon = al_cat(";; Total ordering over one type.\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", ";; Machine integers order by value.\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0)))\n", "  (def- eqv ((x i64) (y i64)) -> bool (fx= x y)))\n", "\n", ";; Pick the larger of two ordered values, tagging the comparison.\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (if (fx> (cmp x y) 0) x y))\n", "\n", ";; Equality over one constrained type variable.\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (eqv x y))\n");
  const auto s_messy_impl = al_cat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", "(impl (Ord i64)\n", "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0)))\n", "    (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
  const auto s_messy_impl_out = al_cat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0)))\n", "  (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
  return xaf_all_pass(
    xaf_st_unchanged("t9c-trait-impl-constrained-headers-stable", s_canon, all),
    xaf_st_unchanged("t9c-trait-impl-constrained-headers-stable-fold", s_canon, all_fold),
    xaf_st_case(
      "t9c-impl-members-reindent-one-per-line",
      s_messy_impl,
      s_messy_impl_out,
      all
    ),
    xaf_st_case(
      "t9c-trait-member-never-collapsed-inline",
      "(trait (Sh a) (def shw ((x a)) -> str (let ((p (pre x))) (let ((q (post p))) (str q)))))\n",
      al_cat("(trait (Sh a)\n", "  (def shw ((x a)) -> str\n", "    (->> x\n", "      pre\n", "      post\n", "      str)))\n"),
      all
    ),
    xaf_st_case(
      "t9c-long-trait-impl-header-stays-on-head-line",
      al_cat("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n", "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0))))\n", "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n", "    (def cmp ((x a) (y b)) -> i64 (let ((p (pre x))) (let ((q (post p))) (fin q)))))\n"),
      al_cat("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0))))\n", "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n", "  (def cmp ((x a) (y b)) -> i64\n", "    (->> x\n", "      pre\n", "      post\n", "      fin)))\n"),
      all
    ),
    xaf_st_case(
      "t9c-constrained-header-kept-on-def-line",
      al_cat("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (let ((c (cmp x y)))\n", "    (let ((d (sign c)))\n", "      (if (fx> d 0) x y))))\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (let ((u (norm x)))\n", "    (let ((v (norm y)))\n", "      (eqv u v))))\n"),
      al_cat("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (let* ((c (cmp x y))\n", "         (d (sign c)))\n", "    (if (fx> d 0) x y)))\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (let* ((u (norm x))\n", "         (v (norm y)))\n", "    (eqv u v)))\n"),
      all
    ),
    [&]() -> AlVal {
      const auto [okf1, chgf1, outf1] = xaf_format_source(s_messy_impl, all);
      const auto [okf2, chgf2, outf2] = xaf_format_source(outf1, all);
      const auto [okf3, chgf3, outf3] = xaf_format_source(outf2, all);
      if (al_truthy(okf1) &&
        al_truthy(okf2) &&
        al_truthy(okf3) &&
        (!(al_equal(outf1, s_messy_impl))) &&
        al_equal(outf2, outf1) &&
        al_equal(outf3, outf1)) {
        (void)(al_print("  [PASS] t9c-format-twice-equals-once"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t9c-format-twice-equals-once:\n", outf1, "\n--\n", outf2)));
        return nullptr;
      }
    }()
  );
}

/// Wave-T9C part 2: trait/impl syntax is never folded or discovered as a macro call site, while impl
/// member bodies still fold and constrained type params never count as unique.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9c_fold_discover() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto fold_disc = std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  const auto s_trait_impl_macros = al_cat("(defmacro cmp-sig (r)\n", "  `(cmp ((x a) (y a)) -> ,r))\n", "(defmacro ord-of (k)\n", "  `(Ord (map ,k i64)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord (map str i64))\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def mirror (f)\n", "  (list (f (cmp ((x a) (y a)) -> i64)) (f (Ord (map str i64)))))\n");
  const auto s_trait_impl_macros_out = al_cat("(defmacro cmp-sig (r)\n", "  `(cmp ((x a) (y a)) -> ,r))\n", "(defmacro ord-of (k)\n", "  `(Ord (map ,k i64)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord (map str i64))\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def mirror (f)\n", "  (list (f (cmp-sig i64)) (f (ord-of str))))\n");
  const auto s_disc_trait = al_cat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(trait (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord i64)\n", "  (def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n", "  (def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
  const auto s_disc_def = al_cat("(def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n", "(def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n");
  return xaf_all_pass(
    xaf_st_case(
      "t9c-no-false-fold-macros-trait-impl",
      s_trait_impl_macros,
      s_trait_impl_macros_out,
      all_fold
    ),
    xaf_st_case(
      "t9c-no-false-fold-discovered-trait-impl",
      s_trait_impl_macros,
      s_trait_impl_macros_out,
      fold_disc
    ),
    xaf_st_unchanged(
      "t9c-no-fold-whole-trait-impl-form",
      al_cat("(defmacro mk-impl (b)\n", "  `(impl (Ord i64)\n", "     (def cmp ((x i64) (y i64)) -> i64 ,b)))\n", "(defmacro mk-trait (nm)\n", "  `(trait (,nm a)\n", "     (cmp ((x a) (y a)) -> i64)\n", "     (eqv ((x a) (y a)) -> bool)))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n"),
      all_fold
    ),
    xaf_st_case(
      "t9c-tier2-still-folds-impl-member-body",
      al_cat("(defmacro inc1 (x)\n", "  `(+ (* ,x 2) 1))\n", "(def top-use ((n i64)) -> i64\n", "  (+ (* n 2) 1))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (+ (* x 2) 1)))\n"),
      al_cat("(defmacro inc1 (x)\n", "  `(+ (* ,x 2) 1))\n", "(def top-use ((n i64)) -> i64\n", "  (inc1 n))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (inc1 x)))\n"),
      all_fold
    ),
    [&]() -> AlVal {
      const auto [okd1, outd1, topd1] = xaf_discover_sources(al_list(al_cons("t9c-trait.aln", s_disc_trait)), dcfg_low);
      const auto [okd2, outd2, topd2] = xaf_discover_sources(al_list(al_cons("t9c-trait.aln", s_disc_trait)), dcfg_ho);
      const auto [okd3, outd3, topd3] = xaf_discover_sources(al_list(al_cons("t9c-def.aln", s_disc_def)), dcfg_low);
      if (al_truthy(okd1) &&
        al_is_null(topd1) &&
        al_truthy(okd2) &&
        al_is_null(topd2) &&
        al_truthy(okd3) &&
        (xaf_list_len(topd3) == int64_t{1})) {
        (void)(al_print("  [PASS] t9c-no-false-discover-macros-and-ho"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t9c-no-false-discover-macros-and-ho:\n", outd1, "\n", outd2, "\n", outd3)));
        return nullptr;
      }
    }(),
    xaf_st_thread_typing(
      "t9c-constrained-tparam-is-not-unique",
      all,
      "(import other/mod)\n",
      ("(def (f-plain a) ((c a)) -> a")("c", "p", "q", nullptr),
      ("(def (f-constrained (a Ord Eq) !e) ((c a)) -> a !e")("c", "p", "q", nullptr)
    )
  );
}

/// Wave-T9C part 3: trait and impl methods shadow same-named Tier-1 and Tier-2 macros, while
/// lexically bound `trait`/`impl` names are still formatted as ordinary calls.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9c_shadowing() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "t9c-no-fold-t1-shadowed-by-trait-method",
      al_cat("(import macros)\n", "(trait (Guard a) (when ((x a)) -> a))\n", "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (when x) nil))\n", "(def (other (a Guard)) ((x a)) -> a\n", "  (let ((v (lookup x)))\n", "    (if v (+ v 1) 0)))\n"),
      al_cat("(import macros)\n", "(trait (Guard a) (when ((x a)) -> a))\n", "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (when x) nil))\n", "(def (other (a Guard)) ((x a)) -> a\n", "  (if-let (v (lookup x))\n", "    (+ v 1)\n", "    0))\n"),
      all_fold
    ),
    xaf_st_case(
      "t9c-fold-t1-when-no-trait-shadow",
      al_cat("(import macros)\n", "(trait (Guard a) (grd ((x a)) -> a))\n", "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (grd x) nil))\n"),
      al_cat("(import macros)\n", "(trait (Guard a) (grd ((x a)) -> a))\n", "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (when (fx> 1 0) (grd x)))\n"),
      all_fold
    ),
    xaf_st_case_with_prefix(
      "t9c-no-fold-t2-macro-shadowed-by-impl-method",
      al_cat("(defmacro cmp (x y)\n", "  `(+ (* ,x 2) ,y))\n", "(defmacro inc1 (x)\n", "  `(+ (* ,x 3) 1))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def (use-it (a Ord)) ((x i64) (y i64)) -> i64\n"),
      "  (list (+ (* x 2) y) (+ (* y 3) 1)))\n",
      "  (list (+ (* x 2) y) (inc1 y)))\n",
      all_fold
    ),
    xaf_st_unchanged(
      "t9c-no-fold-t2-shadowed-by-module-trait-method",
      al_cat("(defmacro cmp (x y)\n", "  `(+ (* ,x 2) ,y))\n", "(module m\n", "  (trait (Ord a)\n", "    (cmp ((x a) (y a)) -> i64))\n", "  (def use-m ((x i64) (y i64)) -> i64\n", "    (+ (* x 2) y)))\n", "(def use-top ((x i64) (y i64)) -> i64\n", "  (+ (* x 2) y))\n"),
      all_fold
    ),
    xaf_st_case(
      "t9c-lexically-bound-trait-impl-names-still-formatted",
      al_cat("(def uses-trait-var () -> i64\n", "  (let ((trait (lambda (x y) (fx+ x y)))\n", "        (impl (lambda (x y) (fx* x y))))\n", "    (let ((a (trait 1 (if (fx> 2 1) 3 (if (fx> 1 0) 4 5)))))\n", "      (impl a 2))))\n"),
      al_cat("(def uses-trait-var () -> i64\n", "  (let* ((trait (lambda (x y) (fx+ x y)))\n", "         (impl (lambda (x y) (fx* x y)))\n", "         (a\n", "           (trait 1\n", "             (cond\n", "               ((fx> 2 1) 3)\n", "               ((fx> 1 0) 4)\n", "               (t 5)))))\n", "    (impl a 2)))\n"),
      all
    )
  );
}

/// Wave-T9C part 4: every impl member spelling and effect-variable member formats, plus W10 regressions
/// for nil params, synthetic dotted nodes, and stream-mode prescan parity.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t9c_members_w10() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "t9c-impl-member-spellings-and-rest-params",
      al_cat("(impl (Ex i64)\n", "  (def m1 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (def- m2 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (defun m3 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (defun-local m4 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (def m5 args (let ((p (f1 args))) (let ((q (f2 p))) (f3 q)))))\n"),
      al_cat("(impl (Ex i64)\n", "  (def m1 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (def- m2 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (defun m3 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (defun-local m4 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (def m5 args\n", "    (->> args\n", "      f1\n", "      f2\n", "      f3)))\n"),
      all
    ),
    xaf_st_case(
      "t9c-impl-member-effect-var-not-unique",
      al_cat("(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(impl (Ord i64)\n", "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n", "    (let* ((p (step1 r)) (q (step2 p))) (step3 q))))\n"),
      al_cat("(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(impl (Ord i64)\n", "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n", "    (->> r\n", "      step1\n", "      step2\n", "      step3)))\n"),
      all
    ),
    xaf_st_unchanged(
      "w10-def-nil-params-preserves-return-type-and-contracts",
      al_cat("(defmacro my-vec (a) `(or ,a (vec ,a 4)))\n", "(def f nil -> (or i64 (vec i64 4))\n", "  (ensures (if (> result 0) t (if (= result 0) t nil)))\n", "  (vec 1 2 3 4))\n", "(def g () -> (fn () (or i64 (vec i64 4)))\n", "  (lambda nil -> (or i64 (vec i64 4))\n", "    (vec 1 2 3 4)))\n"),
      all_fold
    ),
    xaf_st_case_with_prefix(
      "w10-def-nil-params-still-formats-body",
      "(def f nil -> (or i64 (or str bool))\n  (requires (and (> 1 0) (and (> 2 0) t)))\n",
      "  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n",
      "  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n",
      all
    ),
    [&]() -> AlVal {
      const auto [_ok, items, _tr] = xaf_parse_cst("(a b . c)");
      const auto dot_nd = xaf_disc_strip_spans(xaf_item_node(al_head(items)));
      const auto emitted = xaf_emit_node("", dot_nd, int64_t{0});
      const auto ok = al_equal(emitted, "(a b . c)");
      if (al_truthy(ok)) {
        (void)(al_print("  [PASS] w10-emit-synthetic-dot-node"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] w10-emit-synthetic-dot-node: got=", emitted)));
        return nullptr;
      }
    }(),
    xaf_st_thread_typing(
      "w10-stream-prescan-def-evar-parity",
      all,
      xaf_st_repeat(
        int64_t{60},
        ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
        nullptr
      ),
      ("(def (run-e !e) ((r (fn () i64 !e))) -> i64 !e")("r", "p", "q", nullptr)
    )
  );
}

/// Wave T9C self-tests: `trait`/`impl` declarations and constrained generic headers stay byte-exact,
/// lay out one member per line when rebuilt, and are never folded or discovered as macro call sites.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t9c_self_tests() {
  return xaf_all_pass(
    xaf_st_t9c_layout(),
    xaf_st_t9c_fold_discover(),
    xaf_st_t9c_shadowing(),
    xaf_st_t9c_members_w10()
  );
}

/// Wave T11 self-tests: `int`/`num` types, `:super` supertraits, default `def` trait methods,
/// and parameterized `impl` headers stay clean, idempotent, and free of false folding or discovery.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t11_self_tests() {
  return xaf_all_pass(
    xaf_st_t11_types(),
    xaf_st_t11_supertraits(),
    xaf_st_t11_param_impls(),
    xaf_st_t11_headers(),
    xaf_st_t11_idempotence(),
    xaf_st_t11_impl_members()
  );
}

/// Wave T11 part 1: `int` and `num` in every type position stay byte-identical, call positions still format
/// and thread, and neither macro folding nor type discovery fires on repeated type syntax.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_types() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  const auto s_int_num_types = al_cat("(type BigInt int)\n", "(type Qty num)\n", "(type OptInt (? int))\n", "(type IntOrStr (or int str))\n", "(type NumFn (fn (int) num))\n", "(type IntNumTup (tuple int num))\n", "(type IntNumVals (values int num))\n", "(type Containers (pair (list int) (pair (vec num) (pair (map str int) (pvec int)))))\n", "(struct Ledger (id int) (bal num) (tags (map str int)))\n", "(struct Counter (val num))\n", "(data Measure\n", "  (Exact (n int))\n", "  (Approx (v num))\n", "  (Batch (xs (vec num)) (ys (pvec int))))\n", "(def f1 ((a int) (b num) (c (? int)) (d (or int str))) -> (values int num)\n", "  (let* (((x int) a)\n", "         ((y num) b))\n", "    (values x y)))\n", "(def- f2 ((xs (list int)) (vs (vec num)) (m (map str int)) (p (pvec int)) (g (fn (int) num))) -> (tuple int num)\n", "  (bind ((k int) (v num)) (f1 (car xs) (at vs 0) nil (car xs))\n", "    (mv-let ((u int) (w num)) (values k (funcall g k))\n", "      (list u w (len m) (len p)))))\n", "(defun f3 ((x int) &rest (rs (list int))) -> (or int str)\n", "  (let (((n int) (len rs)))\n", "    (+ x n)))\n", "(defun-local f4 ((f (fn (int) num))) -> (fn (int) num)\n", "  (lambda ((z int)) -> num\n", "    (funcall f z)))\n", "(def f5 () -> (fn () int)\n", "  (lambda nil -> int 0))\n");
  return xaf_all_pass(
    xaf_st_unchanged("t11-int-num-all-type-positions-unchanged", s_int_num_types, all),
    xaf_st_case(
      "t11-int-call-position-still-formatted-and-threaded",
      al_cat("(import other/mod)\n", "(def to-int-chain ((x num)) -> int\n", "  (let ((a (str x)))\n", "    (let ((b (int a)))\n", "      (str b))))\n", "(def parse-pair ((s str) (n int)) -> (values int num)\n", "  (let (((v int) (int s)))\n", "    (let (((w num) (+ v n)))\n", "      (values v w))))\n"),
      al_cat("(import other/mod)\n", "(def to-int-chain ((x num)) -> int\n", "  (->> x\n", "    str\n", "    int\n", "    str))\n", "(def parse-pair ((s str) (n int)) -> (values int num)\n", "  (let* (((v int) (int s))\n", "         ((w num) (+ v n)))\n", "    (values v w)))\n"),
      all
    ),
    xaf_st_case_with_prefix(
      "t11-int-num-no-false-fold-macros",
      al_cat("(defmacro wrap-list (x) `(list (list ,x)))\n", "(defmacro wrap-vec (x) `(vec (vec ,x)))\n", "(defmacro wrap-or (x) `(or ,x str bool))\n", "(defmacro to-int-inc (x) `(+ (int ,x) 1))\n", "(type IntList (list (list int)))\n", "(type NumVec (vec (vec num)))\n", "(type IntOrStr (or int str bool))\n", "(struct Box (xs (list (list int))) (vs (vec (vec num))) (u (or int str bool)))\n", "(data Val (IV (n int)) (NV (v num)) (LV (xs (list (list int)))))\n", "(def f ((a (list (list int))) (b (vec (vec num))) (c (or int str bool)) &rest (rs (list (list int)))) -> (fn (int) num)\n", "  (let (((y (or int str bool)) c))\n", "    (bind ((p (list (list int))) (q (vec (vec num)))) (values a b)\n", "      (lambda ((z int)) -> num\n"),
      "        (list (+ (int z) 1) (or y str bool))))))\n",
      "        (list (to-int-inc z) (wrap-or y))))))\n",
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_disc = al_cat("(type T1 (list int))\n", "(type T2 (list int))\n", "(type T3 (vec num))\n", "(type T4 (vec num))\n", "(type T5 (or int str))\n", "(type T6 (or int str))\n", "(type T7 (fn (int) num))\n", "(type T8 (fn (int) num))\n", "(def f1 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 1 2))\n", "(def f2 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 3 4))\n", "(def f3 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 5 6))\n", "(def f4 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 7 8))\n", "(def g ()\n", "  (list\n", "    (lambda nil -> (list int) nil)\n", "    (lambda nil -> (list int) nil)\n", "    (lambda nil -> (vec num) (vec))\n", "    (lambda nil -> (vec num) (vec))))\n");
      return xaf_st_no_type_candidates(
        "t11-int-num-no-false-discover-macros-and-ho",
        "t11-types.aln",
        s_disc,
        dcfg_low,
        dcfg_ho
      );
    }()
  );
}

/// Wave T11 part 2: single and multiple `:super` supertrait headers stay unchanged, default trait-method
/// bodies still flatten, header comments survive, and a default method never shadows a macro of the same name.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_supertraits() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto s_super_canon = al_cat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool\n", "    (fx< (cmp x y) 0)))\n", "\n", "(trait (PrettyOrd a) :super ((Eq a) (Show a))\n", "  (pord ((x a) (y a)) -> i64)\n", "  (def show-cmp ((x a) (y a)) -> str\n", "    (str (pord x y))))\n");
  return xaf_all_pass(
    xaf_st_unchanged("t11-supertrait-single-and-multi-unchanged", s_super_canon, all),
    xaf_st_case(
      "t11-supertrait-default-method-flattened-bodyless-kept",
      al_cat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r)))\n", "  (def sign ((x a) (y a)) -> i64 (if (fx< (cmp x y) 0) -1 (if (fx> (cmp x y) 0) 1 0))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64)\n", "  (def pipe ((x a)) -> str (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"),
      al_cat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r))\n", "  (def sign ((x a) (y a)) -> i64\n", "    (cond\n", "      ((fx< (cmp x y) 0) -1)\n", "      ((fx> (cmp x y) 0) 1)\n", "      (t 0))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64)\n", "  (def pipe ((x a)) -> str\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3)))\n"),
      all
    ),
    xaf_st_case(
      "t11-supertrait-header-comments-preserved",
      al_cat("(trait (Ord a) :super (Eq a) ; extends Eq\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n", "(trait (ShowOrd a)\n", "  ;; requires both Eq and Show\n", "  :super ((Eq a) (Show a))\n", "  (def tag ((x a)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"),
      al_cat("(trait (Ord a) :super (Eq a) ; extends Eq\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r)))\n", "(trait (ShowOrd a)\n", "  ;; requires both Eq and Show\n", "  :super ((Eq a) (Show a))\n", "  (def tag ((x a)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3)))\n"),
      all
    ),
    xaf_st_case(
      "t11-default-trait-method-shadows-t1-and-t2-not-super",
      al_cat("(import macros)\n", "(defmacro lt (a b) `(< (* ,a 2) ,b))\n", "(defmacro clone (x) `(+ (* ,x 3) 1))\n", "(trait (Guard a) :super (Clone a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def when ((x a)) -> a x)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(def use-sites ((x i64) (y i64)) -> (list any)\n", "  (list\n", "    (if (fx> x 0) (when x) nil)\n", "    (let ((v (lookup x)))\n", "      (if v (+ v 1) 0))\n", "    (< (* x 2) y)\n", "    (+ (* x 3) 1)))\n"),
      al_cat("(import macros)\n", "(defmacro lt (a b) `(< (* ,a 2) ,b))\n", "(defmacro clone (x) `(+ (* ,x 3) 1))\n", "(trait (Guard a) :super (Clone a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def when ((x a)) -> a x)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(def use-sites ((x i64) (y i64)) -> (list any)\n", "  (list (if (fx> x 0) (when x) nil)\n", "    (if-let (v (lookup x))\n", "      (+ v 1)\n", "      0)\n", "    (< (* x 2) y)\n", "    (clone x)))\n"),
      all_fold
    )
  );
}

/// Wave T11 part 3: parameterized `impl` headers stay unchanged while their member bodies transform, an empty
/// parameterized impl is kept, and no trait or impl name is mistaken for a macro or a type parameter.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_param_impls() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "t11-param-impl-headers-unchanged-bodies-transformed",
      al_cat("(struct (Box a) (val a))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (if (null xs) -1 (if (null ys) 1 0))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64 (let ((vx (Box-val x))) (let ((vy (Box-val y))) (cmp vx vy)))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n"),
      al_cat("(struct (Box a) (val a))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (cond\n", "      ((null xs) -1)\n", "      ((null ys) 1)\n", "      (t 0))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (->> p1\n", "      f1\n", "      f2\n", "      f3)))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n", "    (let* ((vx (Box-val x))\n", "           (vy (Box-val y)))\n", "      (cmp vx vy))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str\n", "    (let* ((s (to-str t))\n", "           (r (wrap s)))\n", "      r)))\n"),
      all
    ),
    xaf_st_case(
      "t11-param-impl-empty-and-no-false-trait-shadow",
      al_cat("(struct Counter (val num))\n", "(defmacro ord (x) `(+ (* ,x 2) 1))\n", "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n", "(defmacro Counter-num (x) `(+ ,x 99))\n", "(impl ((a Ord)) (Ord (list a)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def f ((x i64) (y i64)) -> (list i64)\n", "  (list (+ (* x 2) 1) (- (* x 3) y) (+ x 99)))\n"),
      al_cat("(struct Counter (val num))\n", "(defmacro ord (x) `(+ (* ,x 2) 1))\n", "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n", "(defmacro Counter-num (x) `(+ ,x 99))\n", "(impl ((a Ord)) (Ord (list a)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def f ((x i64) (y i64)) -> (list i64)\n", "  (list (ord x) (- (* x 3) y) (Counter-num x)))\n"),
      all_fold
    ),
    xaf_st_case(
      "t11-tparam-in-trait-default-and-param-impl-not-unique",
      al_cat("(import other/mod)\n", "(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def norm ((x a)) -> a\n", "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x a) (y a)) -> i64\n", "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n"),
      al_cat("(import other/mod)\n", "(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def norm ((x a)) -> a\n", "    (->> x\n", "      step1\n", "      step2\n", "      step3)))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x a) (y a)) -> i64\n", "    (->> x\n", "      step1\n", "      step2\n", "      step3)))\n"),
      all
    )
  );
}

/// Wave T11 part 4: macro folding inside trait and parameterized impl headers folds only real call sites, and
/// neither discovery mode proposes a candidate from a repeated supertrait header or default-method body.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_headers() {
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto fold_disc = std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr, true, true};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  return xaf_all_pass(
    [&]() -> AlVal {
      const auto s_hdr_fold = al_cat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (Eq (list a))) (f (Ord (list a))) (f (Ord (pair a b)))))\n");
      const auto s_hdr_fold_out = al_cat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64\n", "    (inc1 x)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (inc1 (len xs))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
      const auto s_hdr_disc_out = al_cat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
      const auto [ok1, _c1, out1] = xaf_format_source(s_hdr_fold, all_fold);
      const auto [ok2, _c2, out2] = xaf_format_source(s_hdr_fold, fold_disc);
      if (al_truthy(ok1) &&
        al_equal(out1, s_hdr_fold_out) &&
        al_truthy(ok2) &&
        al_equal(out2, s_hdr_disc_out)) {
        (void)(al_print("  [PASS] t11-no-false-fold-macros-and-discovered-new-headers"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-no-false-fold-macros-and-discovered-new-headers:\n", out1, "\n--\n", out2)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s_disc_hdrs = al_cat("(trait (Ord1 a) :super (Eq a)\n", "  (c1 ((x a) (y a)) -> i64)\n", "  (def d1 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(trait (Ord2 a) :super ((Eq a) (Show a))\n", "  (c2 ((x a) (y a)) -> i64)\n", "  (def d2 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def m1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def m2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
      return xaf_st_no_type_candidates(
        "t11-no-false-discover-new-headers-and-defaults",
        "t11-hdrs.aln",
        s_disc_hdrs,
        dcfg_low,
        dcfg_ho
      );
    }()
  );
}

/// Wave T11 part 5: formatting every construct of the wave twice equals formatting it once, with and without
/// folding, and stream mode over a padded source agrees byte for byte with the whole-file run.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_idempotence() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto s_idemp_all = al_cat("(type Qty num)\n", "(type IntPair (tuple int num))\n", "(struct (Box a) (val a) (cnt int) (wt num))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let ((c (cmp x y)))\n", "      (let ((r (fx< c 0)))\n", "        r))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> int)\n", "  (def rtag ((x a) (y a)) -> int\n", "    (if (fx< (rcmp x y) 0) -1 (if (fx> (rcmp x y) 0) 1 0))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (let ((n (len xs)))\n", "      (let ((m (len ys)))\n", "        (fx- n m)))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (let ((a1 (step1 p1)))\n", "      (let ((a2 (step2 a1)))\n", "        (step3 a2)))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n", "    (let ((vx (Box-val x)))\n", "      (let ((vy (Box-val y)))\n", "        (cmp vx vy)))))\n", "(def parse-num ((s str) (k num)) -> int\n", "  (let ((n (int s)))\n", "    (let ((m (+ n k)))\n", "      (int m))))\n");
  return xaf_all_pass(
    [&]() -> AlVal {
      const auto [ok1, _c1, out1] = xaf_format_source(s_idemp_all, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      const auto [ok3, chg3, out3] = xaf_format_source(out2, all);
      const auto [okf1, _cf1, outf1] = xaf_format_source(s_idemp_all, all_fold);
      const auto [okf2, chgf2, outf2] = xaf_format_source(outf1, all_fold);
      if (al_truthy(ok1) &&
        al_truthy(ok2) &&
        al_truthy(ok3) &&
        al_truthy(okf1) &&
        al_truthy(okf2) &&
        (!(al_equal(out1, s_idemp_all))) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1) &&
        (!al_truthy(chg3)) &&
        al_equal(out3, out1) &&
        (!al_truthy(chgf2)) &&
        al_equal(outf2, outf1)) {
        (void)(al_print("  [PASS] t11-idempotent-twice-equals-once-all-constructs"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-idempotent-twice-equals-once-all-constructs:\n", out1, "\n--\n", out2)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto pad = xaf_st_repeat(
        int64_t{60},
        ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
        nullptr
      );
      const auto big_src = al_cat(pad, s_idemp_all);
      const auto [ok1, chg1, out1] = xaf_format_source(big_src, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      const auto [ok_sm, _cs, out_sm] = xaf_format_source(s_idemp_all, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_truthy(ok_sm) &&
        al_equal(out1, al_cat(pad, out_sm)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t11-stream-mode-parity-all-constructs"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-stream-mode-parity-all-constructs:\n", out1)));
        return nullptr;
      }
    }()
  );
}

/// Wave T11 part 6: a macro call or a non-`def` form as an impl's first member stays a member rather than
/// becoming a header item, and every parameterized impl cons shape is classified the same way on a reformat.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t11_impl_members() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    [&]() -> AlVal {
      const auto s_in = al_cat("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n", "(impl (Ord i64)\n", "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n", "  (def lt ((x i64) (y i64)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n");
      const auto s_out = al_cat("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n", "(impl (Ord i64)\n", "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n", "  (def lt ((x i64) (y i64)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r)))\n");
      const auto [ok1, chg1, out1] = xaf_format_source(s_in, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, s_out) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t11-concrete-impl-macro-first-member-stays-member"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-concrete-impl-macro-first-member-stays-member:\n", out1)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s_in = al_cat("(impl (Ord Pt)\n", "  (with-defaults (cmp eqv))\n", "  (def lt ((x Pt) (y Pt)) -> bool (if (fx< (cmp x y) 0) t (if (fx> (cmp x y) 0) nil nil))))\n", "(impl (Ord (Box i64))\n", "  (note-impl \"box\")\n", "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64 (let ((a (Box-val x))) (let ((b (Box-val y))) (fx- a b)))))\n");
      const auto s_out = al_cat("(impl (Ord Pt)\n", "  (with-defaults (cmp eqv))\n", "  (def lt ((x Pt) (y Pt)) -> bool\n", "    (cond\n", "      ((fx< (cmp x y) 0) t)\n", "      ((fx> (cmp x y) 0) nil)\n", "      (t nil))))\n", "(impl (Ord (Box i64))\n", "  (note-impl \"box\")\n", "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64\n", "    (let* ((a (Box-val x))\n", "           (b (Box-val y)))\n", "      (fx- a b))))\n");
      const auto [ok1, chg1, out1] = xaf_format_source(s_in, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, s_out) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t11-concrete-impl-nondef-first-member-stays-member"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-concrete-impl-nondef-first-member-stays-member:\n", out1)));
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto s_in = al_cat("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (gen-eq t)\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (let ((n (len xs))) (let ((m (len ys))) (fx- n m)))))\n", "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n", "(impl ((a)) (Show (Box a))\n", "  (def show ((x (Box a))) -> str (let ((s (to-str x))) (let ((r (wrap s))) r))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n");
      const auto s_out = al_cat("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (gen-eq t)\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (let* ((n (len xs))\n", "           (m (len ys)))\n", "      (fx- n m))))\n", "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (->> p1\n", "      f1\n", "      f2\n", "      f3)))\n", "(impl ((a)) (Show (Box a))\n", "  (def show ((x (Box a))) -> str\n", "    (let* ((s (to-str x))\n", "           (r (wrap s)))\n", "      r)))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str\n", "    (let* ((s (to-str t))\n", "           (r (wrap s)))\n", "      r)))\n");
      const auto [ok1, chg1, out1] = xaf_format_source(s_in, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, s_out) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t11-param-impl-cons-shape-classified-and-idempotent"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t11-param-impl-cons-shape-classified-and-idempotent:\n", out1)));
        return nullptr;
      }
    }()
  );
}

/// Core self-test part 1: let/thread/cond/and rewrites, shadowing and quote guards, and comment
/// preservation across every rewritten form.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_core_rewrites() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "nested-let-to-letstar",
      "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n",
      "(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n",
      all
    ),
    xaf_st_case(
      "buf-chain-to-thread",
      "(def emit (acc)\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      (xa-rt-epi-onto buf))))\n",
      "(def emit (acc)\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    (xa-op2 \"and-ri\" 1 31)\n    xa-rt-epi-onto))\n",
      all
    ),
    xaf_st_case(
      "linear-renamed-chain-to-thread",
      "(def emit2 (mod)\n  (let ((m1 (xa-cmod-emit (list 1 11 0) mod)))\n    (let ((m2 (xa-cmod-emit (list 2 10 4 0) m1)))\n      (xa-cmod-emit (list 3 4 0 2) m2))))\n",
      "(def emit2 (mod)\n  (->> mod\n    (xa-cmod-emit (list 1 11 0))\n    (xa-cmod-emit (list 2 10 4 0))\n    (xa-cmod-emit (list 3 4 0 2))))\n",
      all
    ),
    xaf_st_case(
      "preserve-comments-in-thread",
      "(def emitc (acc)\n  ;; start\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    ;; middle\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      ;; end\n      (xa-op1 \"jmp\" \"done\" buf))))\n",
      "(def emitc (acc)\n  ;; start\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    ;; middle\n    (xa-op2 \"and-ri\" 1 31)\n    ;; end\n    (xa-op1 \"jmp\" \"done\")))\n",
      all
    ),
    xaf_st_case(
      "elseif-to-cond",
      "(def g (x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      30)))\n",
      "(def g (x)\n  (cond\n    ((= x 1) 10)\n    ((= x 2) 20)\n    (t 30)))\n",
      all
    ),
    xaf_st_case(
      "then-guard-to-and",
      "(def h (a b)\n  (if a\n    (if b\n      42\n      nil)\n    nil))\n",
      "(def h (a b)\n  (if (and a b)\n    42\n    nil))\n",
      all
    ),
    xaf_st_unchanged(
      "no-corrupt-par-let-shadow",
      "(def s (a)\n  (let ((a 1) (b a))\n    (let ((c (+ a b)))\n      c)))\n",
      all
    ),
    xaf_st_unchanged(
      "no-cond-when-t-shadowed",
      "(def st (t x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      t)))\n",
      all
    ),
    xaf_st_case(
      "no-thread-when-double-use",
      "(def dbl (acc)\n  (let ((b (f acc)))\n    (let ((b (g b b)))\n      (h b))))\n",
      "(def dbl (acc)\n  (let* ((b (f acc))\n         (b (g b b)))\n    (h b)))\n",
      all
    ),
    xaf_st_unchanged(
      "skip-quoted-code",
      "(def q ()\n  '(let ((a 1)) (let ((b 2)) (if a (if b 1 2) 3))))\n",
      all
    ),
    xaf_st_case(
      "no-peel-impure-init-order",
      "(def ord (a)\n  (let ((b (f (err1 a) (err2 a))))\n    (let ((b (g b)))\n      (h b))))\n",
      "(def ord (a)\n  (->> (f (err1 a) (err2 a))\n    g\n    h))\n",
      all
    ),
    xaf_st_case(
      "nested-call-unwrap-in-thread",
      "(def nest (acc)\n  (let ((buf (xa-rt-data-q \"a\" 0 acc)))\n    (let ((buf (xa-rt-data-q \"c\" 0 (xa-rt-data-q \"b\" 0 buf))))\n      (xa-rt-data-q \"d\" 0 buf))))\n",
      "(def nest (acc)\n  (->> acc\n    (xa-rt-data-q \"a\" 0)\n    (xa-rt-data-q \"b\" 0)\n    (xa-rt-data-q \"c\" 0)\n    (xa-rt-data-q \"d\" 0)))\n",
      all
    ),
    xaf_st_case(
      "flatten-nested-and-or",
      "(def ao (a b c d)\n  (and a (and b (or c (or d nil)))))\n",
      "(def ao (a b c d)\n  (and a b (or c d nil)))\n",
      all
    ),
    xaf_st_unchanged("no-splice-empty-and", "(def ea (a)\n  (and a (and)))\n", all),
    xaf_st_unchanged(
      "quote-delim-after-atom",
      "(def q2 (a)\n  (list a'(if c1 (if c2 1 2) 3)))\n",
      all
    ),
    xaf_st_cmt_ok(
      "head-item-comment-preserved",
      "(def ; head-cmt\n  f (x)\n  (let ((a x))\n    (let ((b a))\n      b)))\n",
      all
    ),
    xaf_st_cmt_ok(
      "elseif-els-eol-and-trail-order",
      "(def f (x)\n  (if (= x 1)\n    10 ; thn1\n    (if (= x 2)\n      20\n      30 ; inner-els\n      ; inner-trail\n      ) ; els-eol\n    ; outer-trail\n    ))\n",
      all
    ),
    xaf_st_cmt_ok(
      "let-bnds-eol-and-trail-order",
      "(def f (x)\n  (let ((a x)) ; outer-bnds-eol\n    (let ((b a)) ; inner-bnds-eol\n      (+ a b)\n      ; inner-trail\n      )\n    ; outer-trail\n    ))\n",
      all
    ),
    xaf_st_cmt_ok(
      "thread-bnds-eol-and-trail-preserved",
      "(def f (acc)\n  (let ((buf (g1 acc))) ; b1-eol\n    (let ((buf (g2 buf))) ; b2-eol\n      (g3 buf)\n      ; t-inner\n      )\n    ; t-outer\n    ))\n",
      all
    ),
    xaf_st_cmt_ok(
      "if-and-andor-comments-preserved",
      "(def f (a b c)\n  (list\n    (if a ; tst1-eol\n      (if b ; tst2-eol\n        42\n        nil)\n      nil)\n    (and a (and ; spliced-hd\n      b c ; inner-trail\n      ) ; outer-trail\n      )))\n",
      all
    ),
    xaf_all_pass(
      xaf_st_cmt_ok("nested-quote-comment", "(def nq ()\n  ' ; q1\n  'a)\n", all),
      xaf_st_parse_err("reject-dotted-vec", "(def dv () #(1 . 2))\n", all)
    ),
    xaf_st_cmt_ok(
      "cond-test-leading-comment",
      "(def f (x)\n  (if\n    ;; tst-lead\n    (= x 1)\n    10\n    (if (= x 2) 20 30)))\n",
      all
    ),
    xaf_st_unchanged(
      "skip-const-vec-literal",
      "(def main ()\n  #((let ((a 1)) (let ((b 2)) (+ a b))) (if a 1 (if b 2 3))))\n",
      all
    )
  );
}

/// Core self-test part 2: contracts, unique-ownership peeling, binder and macro shadowing, and
/// bar-quoted symbols that must survive rewriting verbatim.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_core_scoping() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "preserve-contracts-no-cond",
      "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let ((a x))\n    (let ((b a))\n      b)))\n",
      "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let* ((a x)\n         (b a))\n    b))\n",
      all
    ),
    xaf_st_case(
      "no-peel-unique-producer",
      "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (let* ((a (consume (vec 1 2 3)))\n         (b (g a)))\n    (h b)))\n",
      "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (->> (consume (vec 1 2 3))\n    g\n    h))\n",
      all
    ),
    xaf_st_case(
      "no-peel-unique-param",
      "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (let* ((a (consume v))\n         (b (g a)))\n    (h b)))\n",
      "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (->> (consume v)\n    g\n    h))\n",
      all
    ),
    xaf_st_case(
      "no-thread-when-shadowed",
      "(def f ((->> i64) (x i64)) -> i64\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (- b 3))))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n",
      "(def f ((->> i64) (x i64)) -> i64\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (- b 3)))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n",
      all
    ),
    xaf_st_unchanged(
      "no-letstar-when-shadowed",
      "(def f (let* x)\n  (let ((a x))\n    (let ((b a))\n      (+ a b))))\n",
      all
    ),
    xaf_st_unchanged(
      "no-cond-and-thread-in-match-shadow",
      "(def g (x a b y)\n  (list\n    (match x\n      ((Mk cond) (if a 1 (if b 2 3))))\n    (match x\n      ((Mk and) (if a (if b 1 nil) nil)))\n    (match x\n      ((Mk ->>) (let* ((p (g1 y)) (q (g2 p))) (g3 q))))))\n",
      all
    ),
    xaf_st_case(
      "preserve-quasiquote-unquote-splice",
      "(def qq (x xs)\n  (let ((a x))\n    (let ((b `(1 ,a ,@xs)))\n      b)))\n",
      "(def qq (x xs)\n  (let* ((a x)\n         (b `(1 ,a ,@xs)))\n    b))\n",
      all
    ),
    xaf_st_unchanged(
      "preserve-defmacro-and-calls",
      "(defmacro my-let-ok (bnds &rest body)\n  `(let ((r# ,(car bnds))) (if r# (progn ,@body) nil)))\n(def f (x)\n  (my-let-ok (x) (let ((a 1)) (let ((b 2)) (+ a b)))))\n",
      all
    ),
    xaf_st_unchanged(
      "no-thread-user-macro-call",
      "(defmacro mstep (x) `(+ ,x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mstep b)))\n    (g2 b)))\n",
      all
    ),
    xaf_st_unchanged(
      "no-thread-mod-qualified-and-aliased-macro",
      "(module mm (export mstep) (defmacro mstep (x) `(+ ,x 1)))\n(import mm :as a)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mm/mstep b)))\n    (g2 b)))\n(def g (acc)\n  (let* ((b (g1 acc))\n         (b (a/mstep b)))\n    (g2 b)))\n",
      all
    ),
    xaf_st_unchanged(
      "no-thread-external-import-call",
      "(import extmod)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (extmod/mstep b)))\n    (g2 b)))\n",
      all
    ),
    xaf_st_case(
      "mod-private-macro-does-not-leak",
      "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (step b)))\n    (g2 b)))\n",
      "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (->> acc\n    g1\n    step\n    g2))\n",
      all
    ),
    xaf_st_case(
      "bar-symbols-with-delimiters-kept-verbatim",
      "(def f (x)\n  (let ((a |x ; y|))\n    (let ((b (g |)| |\"| a)))\n      (+ a b))))\n",
      "(def f (x)\n  (let* ((a |x ; y|)\n         (b (g |)| |\"| a)))\n    (+ a b)))\n",
      all
    ),
    xaf_st_case(
      "bar-symbol-mentions-its-plain-name",
      "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n",
      "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n",
      all
    ),
    xaf_st_case(
      "multiline-bar-symbol-never-reindented",
      "(def f (x)\n  (let ((a |p;\n  q|))\n    (let ((b a))\n      (+ a b))))\n",
      "(def f (x)\n  (let* ((a |p;\n  q|)\n         (b a))\n    (+ a b)))\n",
      all
    ),
    al_and(
      xaf_st_cmt_ok(
        "comment-after-bar-with-quote",
        "(def f (x)\n  (list |a\"b| x)) ; real\n",
        all
      ),
      [&]() -> AlVal {
        return al_and(
          [&]() -> AlVal {
            const auto s = " \t\r\npre|mid ; first  \r\n|escaped\\|;inside| ; second\n\"escaped\\\";inside\nnext\" ; third\n";
            const auto ok = al_equal(xaf_collect_cmts_loop(s, int64_t{0}, al_len(s), nullptr), al_list("; first", "; second", "; third"));
            if (al_truthy(ok)) {
              return true;
            } else {
              (void)(al_print("[FAIL] comment scanner token boundaries"));
              return nullptr;
            }
          }(),
          [&]() -> AlVal {
            return (xaf_st_parse_err("reject-unterminated-bar", "(def f () |abc)\n", all) &&
              xaf_st_parse_err("reject-dotted-vec-after-bar", "(def f () #(|a| . 2))\n", all));
          }
        );
      }
    )
  );
}

/// Core self-test part 3: dotted-pair and number/bar-symbol reader parity, quasiquote capture guards,
/// stdlib helper exports, and shebang preservation.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_core_reader() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    (xaf_st_case(
        "dot-is-ordinary-unless-penultimate-in-list",
        "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n",
        "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n",
        all
      ) &&
      xaf_st_cmt_ok("comment-between-dot-and-tail", "(def f () '(a . ; c\n b))\n", all)),
    [&]() -> AlVal {
      const auto ok = al_and(
        xaf_atom_is_num_p("1.5"),
        [&]() -> AlVal {
          return al_and(
            xaf_atom_is_num_p("+1.5"),
            [&]() -> AlVal {
              return al_and(
                xaf_atom_is_num_p("-0.0"),
                [&]() -> AlVal {
                  return al_and(
                    xaf_atom_is_num_p("1e5"),
                    [&]() -> AlVal {
                      return al_and(
                        xaf_atom_is_num_p("2E-3"),
                        [&]() -> AlVal {
                          return al_and(
                            xaf_atom_is_num_p("-5"),
                            [&]() -> AlVal {
                              return al_and(
                                xaf_atom_is_num_p("5"),
                                [&]() -> AlVal {
                                  return ((!al_truthy(xaf_atom_is_num_p("+5"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("1."))) &&
                                    (!al_truthy(xaf_atom_is_num_p(".5"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("1abc"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("-"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("1e"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("1.2.3"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("0x1f"))) &&
                                    (!al_truthy(xaf_atom_is_num_p("1e+"))));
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
      (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "number-grammar-matches-reader")));
      return ok;
    }(),
    [&]() -> AlVal {
      const auto ok = (al_equal(xaf_bar_low("|X|"), "x") &&
        al_equal(xaf_bar_low("|nil|"), "|nil") &&
        al_equal(xaf_bar_low("|T|"), "t") &&
        al_equal(xaf_bar_low("|12|"), "|12") &&
        al_equal(xaf_bar_low("||"), "|") &&
        al_equal(xaf_bar_low("|.|"), "|.") &&
        al_equal(xaf_bar_low("|\\|12|"), "||12") &&
        al_equal(xaf_bar_low("|\\|nil|"), "||nil") &&
        al_equal(xaf_bar_low("|\\|.|"), "||.") &&
        al_equal(xaf_bar_low("|\\||"), "||") &&
        al_equal(xaf_bar_low("|\"foo\"|"), "|\"foo\"") &&
        al_equal(xaf_bar_low("|\\|\"foo\"|"), "||\"foo\"") &&
        al_equal(xaf_bar_low("|\"|"), "|\"") &&
        al_equal(xaf_bar_low("|a\\|b|"), "a|b") &&
        al_equal(xaf_bar_low("|a\\nb|"), "a\nb"));
      (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "bar-symbol-keys")));
      return ok;
    }(),
    xaf_st_case(
      "no-thread-kw-macro-and-compiler-macros",
      "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n",
      "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n",
      all
    ),
    (xaf_st_case(
        "no-capture-quasiquote-quote-unquote-let",
        "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n",
        "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n",
        all
      ) &&
      xaf_st_case(
        "no-capture-nested-quasiquote-quote-unquote",
        "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n",
        "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n",
        all
      ) &&
      xaf_st_case(
        "no-capture-explicit-quasiquote-quote-unquote",
        "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n",
        "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n",
        all
      )),
    (xaf_st_case(
        "no-thread-quasiquote-quote-unquote",
        "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n",
        "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n",
        all
      ) &&
      xaf_st_case(
        "no-thread-nested-quasiquote-quote-unquote",
        "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n",
        "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n",
        all
      )),
    xaf_st_case(
      "param-uniq-containers-no-thread",
      "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n",
      "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n",
      all
    ),
    xaf_st_case(
      "stdlib-helpers-and-macros-exports",
      "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n",
      "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n",
      all
    ),
    (xaf_st_case(
        "preserve-shebang-line-on-rewrite",
        "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n",
        "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n",
        all
      ) &&
      xaf_st_case(
        "preserve-shebang-blank-and-weird-chars",
        "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n",
        "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n",
        all
      ) &&
      xaf_st_case(
        "preserve-shebang-only-no-newline",
        "#!/usr/bin/env alien-run",
        "#!/usr/bin/env alien-run",
        all
      ) &&
      xaf_st_case(
        "no-promote-leading-space-hashbang-atom",
        " #!/bin/sh\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n",
        "|#!/bin/sh|\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n",
        all
      ) &&
      xaf_st_case(
        "no-promote-leading-nl-hashbang-atom-with-bar-bs",
        "\n#!a|b\\c ; note\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n",
        "|#!a\\|b\\\\c| ; note\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n",
        all
      ) &&
      xaf_st_parse_err(
        "reject-shebang-after-space-with-unclosed",
        " #!/bin/sh (\n(def f () 1)\n",
        all
      ))
  );
}

/// Wave-T12 part 1: singleton symbol literal types keep `'ok` shorthand across all type positions,
/// wrap long `(or ...)` unions past 88 columns, and preserve inline and trailing comments.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t12_singletons() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "t12-singleton-all-type-positions",
      al_cat("(type OkTag 'ok)\n", "(type Method (or 'get 'post 'put 'delete))\n", "(type Mixed (or 'ok str))\n", "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n", "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n", "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n", "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n", "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n", "  (let (((k 'ok) t0))\n", "    (let ((code (case m\n", "                  ((get) 200)\n", "                  ((post put) 201)\n", "                  ((delete) 204))))\n", "      (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n", "        (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m)))))\n", "(def- priv-ok ((x 'ok)) -> 'ok x)\n", "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n", "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"),
      al_cat("(type OkTag 'ok)\n", "(type Method (or 'get 'post 'put 'delete))\n", "(type Mixed (or 'ok str))\n", "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n", "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n", "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n", "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n", "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n", "  (let* (((k 'ok) t0)\n", "         (code (case m\n", "                 ((get) 200)\n", "                 ((post put) 201)\n", "                 ((delete) 204))))\n", "    (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n", "      (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m))))\n", "(def- priv-ok ((x 'ok)) -> 'ok x)\n", "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n", "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"),
      all
    ),
    xaf_st_case(
      "t12-singleton-long-union-wraps",
      al_cat("(type ShortMethod (or 'get 'post 'put 'delete))\n", "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n", "(def long-ret ((x i64)) -> (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)\n", "  'get)\n", "(struct LongReq (method (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)))\n"),
      al_cat("(type ShortMethod (or 'get 'post 'put 'delete))\n", "(type LongMethod\n", "  (or 'get\n", "    'post\n", "    'put\n", "    'delete\n", "    'patch\n", "    'head\n", "    'options\n", "    'connect\n", "    'trace\n", "    'purge\n", "    'lock\n", "    'unlock\n", "    'mkcol))\n", "(def long-ret ((x i64))\n", "  -> (or 'get\n", "       'post\n", "       'put\n", "       'delete\n", "       'patch\n", "       'head\n", "       'options\n", "       'connect\n", "       'trace\n", "       'purge\n", "       'lock\n", "       'unlock\n", "       'mkcol)\n", "  'get)\n", "(struct LongReq\n", "  (method\n", "    (or 'get\n", "      'post\n", "      'put\n", "      'delete\n", "      'patch\n", "      'head\n", "      'options\n", "      'connect\n", "      'trace\n", "      'purge\n", "      'lock\n", "      'unlock\n", "      'mkcol)))\n"),
      all
    ),
    xaf_st_cmt_ok(
      "t12-singleton-comments-preserved",
      al_cat(";; HTTP verbs\n", "(type Verbs ; closed singleton union\n", "  (or 'get ; read\n", "    'post ; write\n", "    'put 'delete)) ; eol\n", "(def ping ((m (or 'get 'post))) ; method param\n", "  -> 'ok ; fixed reply\n", "  (let ((x m))\n", "    (let ((y x))\n", "      'ok)))\n"),
      all
    )
  );
}

/// Wave-T12 part 2: polymorphic length-indexed vectors format like literal-length vectors and
/// ordinary generics, preserve uniqueness threading rules, and keep comments intact.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t12_poly_vecs() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "t12-poly-vec-dot-and-families",
      al_cat("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let ((s 0.0))\n", "    (let ((n (len a)))\n", "      (+ s n))))\n", "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n", "  (let ((n (len xs)))\n", "    (let ((k (+ n 1)))\n", "      k)))\n", "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n", "  xs)\n", "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n", "  v)\n"),
      al_cat("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let* ((s 0.0)\n", "         (n (len a)))\n", "    (+ s n)))\n", "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n", "  (let* ((n (len xs))\n", "         (k (+ n 1)))\n", "    k))\n", "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n", "  xs)\n", "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n", "  v)\n"),
      all
    ),
    xaf_st_thread_typing(
      "t12-poly-vec-uniq-threading-safety",
      all,
      "(import ext)\n",
      ("(def (f-f64 N) ((v (f64-vec N))) -> (f64-vec N)")("v", "a", "b", nullptr),
      ("(def (f-gen a N) ((v (vec a N))) -> (vec a N)")("v", "a", "b", nullptr),
      ("(def (f-uniq-f64 N) ((v (!f64-vec N))) -> (!f64-vec N)")("v", "a", "b", true),
      ("(def (f-uniq-vec a N) ((v (!vec a N))) -> (!vec a N)")("v", "a", "b", true)
    ),
    xaf_st_cmt_ok(
      "t12-poly-vec-comments-preserved",
      al_cat(";; Dot product over length-N vectors\n", "(def (dot N) ; length parameter\n", "  ((a (f64-vec N)) ; lhs\n", "   (b (f64-vec N))) ; rhs\n", "  ;; result\n", "  -> f64\n", "  (let ((s 0.0)) ; acc\n", "    (let ((n (len a))) ; length\n", "      (+ s n))))\n"),
      all
    )
  );
}

/// Wave-T12 part 3: refinement aliases, struct/ADT field invariants, predicate expression formatting,
/// disambiguation against parameterized types, uniqueness safety, and comment preservation.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t12_refinements() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "t12-refinement-aliases-and-fields-inline",
      al_cat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type PrivPort (Port p (<= p 1023)))\n", "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n", "(struct Endpoint (host NonEmptyStr) (port Port))\n", "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n", "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n", "(def clamp ((x (i64 n (>= n 0)))) -> (i64 r (>= r 0))\n", "  x)\n"),
      all
    ),
    xaf_st_case(
      "t12-refinement-predicate-expr-formatting",
      al_cat("(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n", "(type PortLet (i64 p (let ((lo 1)) (let ((hi 65535)) (and (>= p lo) (<= p hi))))))\n", "(type LongRef (i64 code (and (>= code 100) (<= code 599)) (not (= code 418)) (not (= code 451))))\n", "(struct Interval (lo i64) (hi (i64 h (if (>= h 0) (if (<= h 100) t nil) nil))))\n", "(data Range (Closed (lo i64) (hi (i64 h (and (>= h 0) (and (<= h 100) (not (= h 50))))))))\n", "(def f ((p (i64 x (and (>= x 1) (and (<= x 100) t))))) -> (i64 r (let ((z 0)) (let ((ok (>= r z))) ok)))\n", "  p)\n"),
      al_cat("(type Port (i64 p (and (>= p 1) (<= p 65535) (not (= p 0)))))\n", "(type PortLet\n", "  (i64 p\n", "    (let* ((lo 1)\n", "           (hi 65535))\n", "      (and (>= p lo) (<= p hi)))))\n", "(type LongRef\n", "  (i64 code\n", "    (and (>= code 100) (<= code 599))\n", "    (not (= code 418))\n", "    (not (= code 451))))\n", "(struct Interval\n", "  (lo i64)\n", "  (hi\n", "    (i64 h\n", "      (if (and (>= h 0) (<= h 100))\n", "        t\n", "        nil))))\n", "(data Range\n", "  (Closed (lo i64) (hi (i64 h (and (>= h 0) (<= h 100) (not (= h 50)))))))\n", "(def f ((p (i64 x (and (>= x 1) (<= x 100) t))))\n", "  -> (i64 r\n", "       (let* ((z 0)\n", "              (ok (>= r z)))\n", "         ok))\n", "  p)\n"),
      all
    ),
    xaf_st_thread_typing(
      "t12-refinement-disambig-and-uniq-safety",
      all,
      al_cat("(import ext)\n", "(struct (MyPair a b) (fst a) (snd b))\n", "(type Port (i64 p (!= p 0)))\n", "(type U (!vec i64))\n", "(type NonEmptyU (U v (> (len v) 0)))\n"),
      ("(def f-port ((p Port)) -> Port")("p", "a", "b", nullptr),
      ("(def f-inline ((p (i64 x (!= x 0)))) -> i64")("p", "a", "b", nullptr),
      ("(def f-pair ((p (MyPair i64 (list str)))) -> i64")("p", "a", "b", nullptr),
      ("(def f-uniq-ref ((v NonEmptyU)) -> NonEmptyU")("v", "a", "b", true)
    ),
    xaf_st_unchanged(
      "t12-refinement-binder-shadows-specials",
      al_cat("(type KeepAnd (i64 and (and (>= and 0) (and (<= and 10) t))))\n", "(type KeepT (i64 t (if (>= t 0) t (if (= t -1) t nil))))\n"),
      all
    ),
    xaf_st_cmt_ok(
      "t12-refinement-comments-preserved",
      al_cat("(type PortCmt\n", "  (i64 p ; port num\n", "    ;; bounds check\n", "    (and (>= p 1) ; lower\n", "      (and (<= p 65535) ; upper\n", "        (not (= p 0))))))\n", "(struct IntervalCmt\n", "  (lo i64) ; min\n", "  (hi (i64 h ; max\n", "        (let ((z 0)) (let ((ok (>= h z))) ok)))))\n", "(data RangeCmt\n", "  (Closed (lo i64) ; start\n", "    (hi (i64 h (>= h 0))))) ; end\n"),
      all
    )
  );
}

/// Wave-T12 part 4: Tier-2 folding accepts static singleton/poly-vec/refinement annotations,
/// discovery emits zero false candidates from Wave-T12 types, and stream mode matches full mode.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t12_fold_discover_stream() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto all_fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto dcfg_low = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, nullptr};
  const auto dcfg_ho = std::vector<AlVal>{true, "auto-mac-", int64_t{1}, int64_t{15}, true};
  const auto s_combined = al_cat("(type Method (or 'get 'post 'put 'delete))\n", "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n", "(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n", "(type PrivPort (Port p (<= p 1023)))\n", "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n", "(struct Endpoint (host NonEmptyStr) (port Port))\n", "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n", "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n", "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let ((s 0.0)) (let ((n (len a))) (+ s n))))\n", "(def route ((m Method) (p Port)) -> (or 'ok 'err)\n", "  (case m ((get) 'ok) ((post put) 'ok) ((delete) 'err)))\n");
  return xaf_all_pass(
    xaf_st_case(
      "t12-t2-fold-static-types",
      al_cat("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n", "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n", "(def f (q)\n", "  (list\n", "    (lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok q))\n", "    (lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ 9 2)))))\n"),
      al_cat("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n", "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n", "(def f (q)\n", "  (list (mk-ok q) (mk-ref 9)))\n"),
      all_fold
    ),
    [&]() -> AlVal {
      const auto s_disc = al_cat("(type M1 (or 'get 'post 'put 'delete))\n", "(type M2 (or 'get 'post 'put 'delete))\n", "(type M3 (or 'get 'post 'put 'delete))\n", "(type P1 (i64 p (and (>= p 1) (<= p 65535))))\n", "(type P2 (i64 p (and (>= p 1) (<= p 65535))))\n", "(type P3 (i64 p (and (>= p 1) (<= p 65535))))\n", "(def (f1 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n", "(def (f2 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n", "(def (f3 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n");
      return xaf_st_no_type_candidates(
        "t12-no-false-discover-macros-and-ho",
        "t12.aln",
        s_disc,
        dcfg_low,
        dcfg_ho
      );
    }(),
    [&]() -> AlVal {
      const auto pad = xaf_st_repeat(
        int64_t{60},
        ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
        nullptr
      );
      const auto big_src = al_cat(pad, s_combined);
      const auto [ok1, chg1, out1] = xaf_format_source(big_src, all);
      const auto [ok2, chg2, out2] = xaf_format_source(out1, all);
      const auto [ok_sm, _cs, out_sm] = xaf_format_source(s_combined, all);
      if (al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_truthy(ok_sm) &&
        al_equal(out1, al_cat(pad, out_sm)) &&
        al_equal(out2, out1)) {
        (void)(al_print("  [PASS] t12-stream-mode-parity-and-idempotence"));
        return true;
      } else {
        (void)(al_print(al_cat("[FAIL] t12-stream-mode-parity-and-idempotence:\n", out1)));
        return nullptr;
      }
    }()
  );
}

/// Wave-T12 part 5: regression coverage for shift-across-88 idempotence (`let` -> `let*`),
/// unknown parameterized type non-misclassification, and keeping the 88-col union budget out of expressions.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_t12_review_regress() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_cmt_ok(
      "t12-letstar-shift-across-88-idempotent",
      al_cat("(def h3 ((q i64)) -> i64\n", "  (let (((v3 (f64 pxxxxxxxxx (let ((z0 6)) (!= pxxxxxxxxx 28135)) (>= pxxxxxxxxx 21986))) q))\n", "    (let ((w 1))\n", "      1)))\n", "(def h4 ((m (or 'get 'post))) -> i64\n", "  (let (((u (or 'aaaaaaaaaaaaaaaaaa 'bbbbbbbbbbbbbbbbbb 'cccccccccccccccccc 'ddddddddddd)) m))\n", "    (let ((w 1))\n", "      1)))\n"),
      all
    ),
    xaf_st_unchanged(
      "t12-unknown-param-type-not-refinement",
      al_cat("(struct (MyPair a b) (fst a) (snd b))\n", "(def retp ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (MyPair someverylongtypename (list anotherlongtypename))\n", "  1)\n", "(def retp2 ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (Unknown someverylongtypename (list anotherlongtypename))\n", "  1)\n"),
      all
    ),
    xaf_st_case(
      "t12-expr-or-keeps-80-col-budget",
      al_cat("(def f ((x i64)) -> i64\n", "  (if (or 'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa (or 'r 's))\n", "    1\n", "    2))\n"),
      al_cat("(def f ((x i64)) -> i64\n", "  (if (or\n", "        'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n", "        'r\n", "        's)\n", "    1\n", "    2))\n"),
      all
    )
  );
}

/// Self-test suite covering Wave-T12 surface syntax: singleton symbol types, polymorphic
/// length-indexed vectors, and refinement type aliases and field invariants.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_run_wave_t12_self_tests() {
  return xaf_all_pass(
    xaf_st_t12_singletons(),
    xaf_st_t12_poly_vecs(),
    xaf_st_t12_refinements(),
    xaf_st_t12_fold_discover_stream(),
    xaf_st_t12_review_regress()
  );
}

/// Regression: on a mis-indented file `--check` exits 1, `-i` writes exactly the stdout output, and `--check` then passes.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_indent_cli() {
  const auto d0 = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_in.XXXXXX\") && printf %s \"$d\""
  ), "");
  const auto d = al_nth(int64_t{1}, d0);
  const auto self = sys_readlink("/proc/self/exe");
  const auto f = al_cat(d, "/mis.aln");
  [[maybe_unused]] const auto _w = al_write_file(f, "(module m\n(def g ()\n        1))\n");
  const auto r_check = al_sys_exec(al_list(self, "--check", f), "");
  const auto r_out = al_sys_exec(al_list(self, f), "");
  const auto r_fix = al_sys_exec(al_list(self, "-i", f), "");
  const auto fixed = al_read_file(f);
  const auto r_again = al_sys_exec(al_list(self, "--check", f), "");
  [[maybe_unused]] const auto _rm = al_sys_exec(al_list("/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d), "");
  const auto ok = ((al_nth(int64_t{0}, d0) == int64_t{0}) &&
    (al_nth(int64_t{0}, r_check) == int64_t{1}) &&
    (al_string_find(al_nth(int64_t{1}, r_check), "[DIFF]", int64_t{0}) >= int64_t{0}) &&
    (al_nth(int64_t{0}, r_out) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, r_out), "(module m\n  (def g ()\n    1))\n") &&
    (al_nth(int64_t{0}, r_fix) == int64_t{0}) &&
    al_equal(fixed, al_nth(int64_t{1}, r_out)) &&
    (al_nth(int64_t{0}, r_again) == int64_t{0}));
  (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "indent-cli-check-exit-1-and-in-place-matches-stdout")));
  return ok;
}

/// Regression (`--check` passed mis-indented files): every mode canonicalizes structural indentation, moving top-level
/// forms, module bodies and definition bodies to the emitter's columns while header continuations, deeper layout and
/// the bytes of multi-line literals stay as written, in small files and in large streamed ones.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_indent_canon() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto big = xaf_st_repeat(int64_t{300}, "(def pad (x)\n  (list x x))\n", nullptr);
  return xaf_all_pass(
    xaf_st_case(
      "indent-def-body-over-indented",
      "(def f ()\n        1)\n",
      "(def f ()\n  1)\n",
      all
    ),
    xaf_st_case(
      "indent-module-items-and-docblock-at-column-0",
      "(module m\n;; Doc.\n(def- g ((x i64)) -> bool\n  (fx> x 0)))\n",
      "(module m\n  ;; Doc.\n  (def- g ((x i64)) -> bool\n    (fx> x 0)))\n",
      all
    ),
    xaf_st_case(
      "indent-module-def-body-over-indented",
      "(module m\n  (def- k ((s str)) -> bool\n            (and (p s) (q s))))\n",
      "(module m\n  (def- k ((s str)) -> bool\n    (and (p s) (q s))))\n",
      all
    ),
    xaf_st_case(
      "indent-top-level-form-and-comment",
      "  ;; Note.\n  (def f () 1)\n\n   (def g ()\n     2)\n",
      ";; Note.\n(def f () 1)\n\n(def g ()\n  2)\n",
      all
    ),
    xaf_st_case(
      "indent-shifted-module-carries-its-definitions",
      "  (module m\n    (def f ()\n      1))\n",
      "(module m\n  (def f ()\n    1))\n",
      all
    ),
    xaf_st_case(
      "indent-shift-keeps-inner-layout-and-literal-bytes",
      "(def f ()\n      (list \"a\n  b\"\n            2))\n",
      "(def f ()\n  (list \"a\n  b\"\n        2))\n",
      all
    ),
    xaf_st_case(
      "indent-def-comments-and-defmacro-body",
      "(defmacro m (x)\n      x)\n(def f ()\n      ;; Lead.\n  1\n    ;; Trail.\n  )\n",
      "(defmacro m (x)\n  x)\n(def f ()\n  ;; Lead.\n  1\n  ;; Trail.\n  )\n",
      all
    ),
    xaf_st_unchanged(
      "indent-header-continuations-and-deeper-layout-kept",
      "(def f ((a i64)\n       (b i64))\n    -> i64 !io\n  (if (fx> a b)\n        a\n     b))\n",
      all
    ),
    xaf_st_case(
      "indent-then-flatten",
      "(def f ()\n      (let ((a 1))\n        (let ((b 2))\n          (+ a b))))\n",
      "(def f ()\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n",
      all
    ),
    xaf_st_case_with_prefix(
      "indent-streamed-large-file",
      big,
      "(def h ()\n   (list 1 2))\n",
      "(def h ()\n  (list 1 2))\n",
      all
    ),
    xaf_st_indent_cli()
  );
}

/// Regression (review of the Section 5c pass): `,@` is one reader token, so a following bar opens a |symbol| literal. The
/// raw scanners read `@|` as a plain atom, so re-indenting rewrote multi-line literal bytes after `,@|...|` (also when a
/// flatten moved such a span), and a `;` inside `,@|a;b|` read as a comment (paren breaks, false comment drift).
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_splice_literals() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_case(
      "splice-bar-literal-reindent-keeps-literal-bytes",
      "(def f ()\n      `(list ,@|foo\n    bar|))\n",
      "(def f ()\n  `(list ,@|foo\n    bar|))\n",
      all
    ),
    xaf_st_case(
      "splice-bar-quote-does-not-desync-later-string",
      "(def f ()\n      `(list ,@|a \"|)\n      \"real\n    string\")\n",
      "(def f ()\n  `(list ,@|a \"|)\n  \"real\n    string\")\n",
      all
    ),
    xaf_st_case(
      "splice-bar-semicolon-is-not-a-comment-cond",
      "(def f (x) (if x `(,@|a;b|) (if (not x) 1 2)))\n",
      "(def f (x)\n  (cond\n    (x `(,@|a;b|))\n    ((not x) 1)\n    (t 2)))\n",
      all
    ),
    xaf_st_case(
      "splice-bar-semicolon-is-not-a-comment-letstar",
      "(def f () (let ((x `(list ,@|a;b|))) (let ((y 1)) x)))\n",
      "(def f ()\n  (let* ((x `(list ,@|a;b|))\n         (y 1))\n    x))\n",
      all
    ),
    xaf_st_case(
      "splice-bar-literal-survives-flatten-move",
      "(def f ()\n  (let ((a 1))\n    (let ((b `(,@|x\n  y|)))\n      (list a b))))\n",
      "(def f ()\n  (let* ((a 1)\n         (b `(,@|x\n  y|)))\n    (list a b)))\n",
      all
    ),
    [&]() -> AlVal {
      const auto ok = al_and(
        al_equal(xaf_scan_mode(",@|foo", int64_t{0}, int64_t{6}, nullptr, nullptr), int64_t{124}),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xaf_scan_mode("a,@|f|", int64_t{0}, int64_t{6}, nullptr, nullptr)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xaf_scan_mode(", @|foo", int64_t{0}, int64_t{7}, nullptr, nullptr)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xaf_scan_mode("a@|foo", int64_t{0}, int64_t{6}, nullptr, nullptr)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xaf_line_has_cmt_loop("`(,@|a;b|)", int64_t{0}, int64_t{10}, nullptr, nullptr)),
                        [&]() -> AlVal {
                          return al_and(
                            xaf_line_has_cmt_loop("`(,@a ;b", int64_t{0}, int64_t{8}, nullptr, nullptr),
                            [&]() -> AlVal {
                              return al_equal(xaf_collect_cmts_loop("`(,@|a;b|) ; real", int64_t{0}, int64_t{17}, nullptr), al_list("; real"));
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
      (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "splice-token-raw-scanners-match-reader")));
      return ok;
    }(),
    [&]() -> AlVal {
      const auto ok = al_and(
        xaf_ind_same_forms_p("(a\n      b)", "(a\n  b)"),
        [&]() -> AlVal {
          return ((!(al_truthy(xaf_ind_same_forms_p("(f |a\n  b|)", "(f |a\nb|)")))) &&
            (!(al_truthy(xaf_ind_same_forms_p("(f \"a\n  b\")", "(f \"a\nb\")")))));
        }
      );
      (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "indent-normalize-one-reader-backstop")));
      return ok;
    }()
  );
}

/// Regression: directory/missing/FIFO/ELOOP/EACCES file reads fail cleanly without hanging or throwing a backtrace,
/// and reindenting a continuation line with 120000 leading spaces stays O(1) stack.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xaf_st_io_errors() {
  const auto [ok_dir, msg_dir] = xaf_read_source_safe("/tmp");
  const auto [ok_miss, msg_miss] = xaf_read_source_safe("/tmp/xaf_nonexistent_r440_probe.aln");
  const auto td_ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; umask 077; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_io_st.XXXXXX\") && printf %s \"$d\""
  ), "");
  const auto td = al_if((al_nth(int64_t{0}, td_ex) == int64_t{0}), [&]() { return al_nth(int64_t{1}, td_ex); }, [&]() { return ""; });
  const auto fifo_p = al_cat(td, "/p.fifo");
  const auto loop_a = al_cat(td, "/loop_a");
  const auto loop_b = al_cat(td, "/loop_b");
  const auto nr_p = al_cat(td, "/no_read.aln");
  [[maybe_unused]] const auto _s1 = [&]() -> AlVal {
    if (al_len(td) > int64_t{0}) {
      return al_sys_exec(al_list(
        "/bin/sh",
        "-c",
        "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\" && printf '(def f () 1)\\n' > \"$4\" && chmod 000 \"$4\"",
        "_",
        fifo_p,
        loop_a,
        loop_b,
        nr_p
      ), "");
    } else {
      return al_list(int64_t{1}, "", "");
    }
  }();
  const auto io_hard_ok = [&]() -> AlVal {
    if (al_len(td) == int64_t{0}) {
      return nullptr;
    } else {
      const auto [ok_fifo, msg_fifo] = xaf_read_source_safe(fifo_p);
      const auto [ok_loop, msg_loop] = xaf_read_source_safe(loop_a);
      const auto [ok_nr, _msg_nr] = xaf_read_source_safe(nr_p);
      return (al_is_null(ok_fifo) &&
        (al_string_find(msg_fifo, "not a regular file", int64_t{0}) >= int64_t{0}) &&
        al_is_null(ok_loop) &&
        (al_string_find(msg_loop, "cannot stat", int64_t{0}) >= int64_t{0}) &&
        al_is_null(ok_nr));
    }
  }();
  [[maybe_unused]] const auto _cl = [&]() -> AlVal {
    if (al_len(td) > int64_t{0}) {
      return al_sys_exec(al_list(
        "/bin/sh",
        "-c",
        "chmod 644 \"$1\" 2>/dev/null; rm -rf -- \"$2\"",
        "_",
        nr_p,
        td
      ), "");
    } else {
      return nullptr;
    }
  }();
  const auto sp120k = xaf_st_repeat(int64_t{12000}, "          ", nullptr);
  const auto src_sp = al_cat("(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a\n", sp120k, "b))))\n");
  const auto src_crlf = "(def f (a b)\r\n(if a\r\n1\r\n(if b\r\n(list\r\n\r\n1 2)\r\n3)))\r\n";
  const auto [ok_f, _chg, fmt_sp] = xaf_format_source(src_sp, std::vector<AlVal>{true, true, true, true, nullptr, nullptr});
  const auto [ok_cr, _ccr, fmt_cr] = xaf_format_source(
    src_crlf,
    std::vector<AlVal>{true, true, true, true, nullptr, nullptr}
  );
  const auto ok = al_and(
    al_is_null(ok_dir),
    [&]() -> AlVal {
      return al_and(
        (al_string_find(msg_dir, "directory", int64_t{0}) >= int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            al_is_null(ok_miss),
            [&]() -> AlVal {
              return al_and(
                (al_string_find(msg_miss, "not found", int64_t{0}) >= int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    io_hard_ok,
                    [&]() -> AlVal {
                      return al_and(
                        ok_f,
                        [&]() -> AlVal {
                          return al_and(
                            (al_string_find(fmt_sp, "(let* ((a 1)", int64_t{0}) >= int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                ok_cr,
                                [&]() -> AlVal {
                                  return ((al_string_find(fmt_cr, "(list\r\n\r\n", int64_t{0}) >= int64_t{0}) &&
                                    (al_string_find(fmt_cr, " \r\n", int64_t{0}) < int64_t{0}));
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
  (void)(al_print(al_cat((al_truthy(ok) ? "  [PASS] " : "[FAIL] "), "io-errors-clean-no-backtrace")));
  return ok;
}

/// Regression: `->>` threading never drops bindings that user macros could capture, and `let`->`let*` never shadows LHS refinement binders.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xaf_st_macro_thread_and_refinement() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  return xaf_all_pass(
    xaf_st_unchanged(
      "thread-mac-mid-no-drop",
      "(defmacro use-c () 'c)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-c) c)))\n",
      all
    ),
    xaf_st_unchanged(
      "thread-mac-steps-post-no-drop",
      "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-a) c)))\n",
      all
    ),
    xaf_st_unchanged(
      "thread-mac-existing-thread-no-drop",
      "(defmacro use-b () 'b)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a)))\n    (->> b\n      (+ (use-b)))))\n",
      all
    ),
    xaf_st_case(
      "thread-mac-unwrap-inner-no-drop",
      "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 (+ (use-a) a)))\n         (c (+ 2 b)))\n    (+ 3 c)))\n",
      "(defmacro use-a () 'a)\n(def f () -> i64\n  (let ((a 10))\n    (->> (+ 1 (+ (use-a) a))\n      (+ 2)\n      (+ 3))))\n",
      all
    ),
    xaf_st_unchanged(
      "par-let-lhs-refinement-shadow-no-letstar",
      "(def f () -> i64\n  (let ((x 1))\n    (let ((x 100)\n          ((a (i64 p (= p x))) 1))\n      (+ a x))))\n",
      all
    ),
    xaf_st_case(
      "par-let-lhs-refinement-unshadowed-flattens",
      "(def f () -> i64\n  (let ((x 1))\n    (let ((y 2)\n          ((a (i64 p (= p x))) 1))\n      (+ a x y))))\n",
      "(def f () -> i64\n  (let* ((x 1)\n         (y 2)\n         ((a (i64 p (= p x))) 1))\n    (+ a x y)))\n",
      all
    )
  );
}

/// Verify `xaf-format-source` succeeds, rewrites when `want-chg`, contains `needle`, and is fixed-point idempotent.
// local
[[nodiscard]] bool xaf_st_check_idem(std::string src, std::vector<AlVal> flags, bool want_chg, std::string needle) {
  const auto [ok1, chg1, out1] = xaf_format_source(src, flags);
  if (al_is_null(ok1) ||
    (!(al_eq((!al_is_null(chg1)), want_chg))) ||
    ((al_len(needle) > int64_t{0}) && (al_string_find(out1, needle, int64_t{0}) < int64_t{0}))) {
    return false;
  } else {
    const auto [ok2, chg2, out2] = xaf_format_source(out1, flags);
    return ((!al_is_null(ok2)) && al_is_null(chg2) && al_equal(out2, out1));
  }
}

/// Regression: bounded single-line emit prevents O(3^d)/O(2^d) hangs, O(N) let flattening, and O(1)-stack deep-nesting guard.
// local
// effects: (!io)
[[nodiscard]] AlVal xaf_st_hostile_nesting_and_linear_emit() {
  const auto all = std::vector<AlVal>{true, true, true, true, nullptr, nullptr};
  const auto fold = std::vector<AlVal>{true, true, true, true, true, nullptr};
  const auto inner = "(let ((a 1)) (let ((b 2)) (+ a b)))";
  const auto s_call = al_cat("(def f () ", xaf_st_repeat(int64_t{40}, "(id ", nullptr), inner, xaf_st_repeat(int64_t{40}, ")", nullptr), ")\n");
  const auto s_cond = al_cat("(def f (x) ", xaf_st_repeat(int64_t{30}, "(cond (x ", nullptr), inner, xaf_st_repeat(int64_t{30}, ") (t 0))", nullptr), ")\n");
  const auto s_thr = al_cat("(def f () ", xaf_st_repeat(int64_t{30}, "(->> ", nullptr), inner, xaf_st_repeat(int64_t{30}, " g)", nullptr), ")\n");
  const auto s_mv = al_cat("(def f () ", xaf_st_repeat(int64_t{30}, "(bind (v) ", nullptr), inner, xaf_st_repeat(int64_t{30}, " v)", nullptr), ")\n");
  const auto s_wh = al_cat("(def f () ", xaf_st_repeat(int64_t{30}, "(when ", nullptr), inner, xaf_st_repeat(int64_t{30}, " 1 2)", nullptr), ")\n");
  const auto s_ifc = al_cat("(def f () ", xaf_st_repeat(int64_t{30}, "(if\n ; c\n ", nullptr), inner, xaf_st_repeat(int64_t{30}, " 1 2)", nullptr), ")\n");
  const auto s_im = al_cat("(def f (x) ", xaf_st_repeat(int64_t{30}, "(if-match (Some v) ", nullptr), inner, xaf_st_repeat(int64_t{30}, " v 0)", nullptr), ")\n");
  const auto s_prog = al_cat("(if x 1 (if y 2 ", xaf_st_repeat(int64_t{1000}, "(progn\n", nullptr), inner, xaf_st_repeat(int64_t{1002}, ")", nullptr), "\n");
  const auto s_hd = al_cat(xaf_st_repeat(int64_t{1000}, "(", nullptr), inner, xaf_st_repeat(int64_t{1000}, ")", nullptr), "\n");
  const auto ok_lin = (xaf_st_check_idem(s_call, all, true, "(let*") &&
    xaf_st_check_idem(s_cond, all, true, "(let*") &&
    xaf_st_check_idem(s_thr, all, true, "(let*") &&
    xaf_st_check_idem(s_mv, all, true, "(let*") &&
    xaf_st_check_idem(s_wh, all, true, "(let*") &&
    xaf_st_check_idem(s_ifc, all, true, "(let*") &&
    xaf_st_check_idem(s_im, all, true, "(let*") &&
    xaf_st_check_idem(s_prog, all, true, "(let*") &&
    xaf_st_check_idem(s_hd, all, true, "(let*"));
  const auto s_let = al_cat("(def f () ", xaf_st_repeat(int64_t{1500}, "(let ((a 1)) ", nullptr), "a", xaf_st_repeat(int64_t{1500}, ")", nullptr), ")\n");
  const auto ok_let = xaf_st_check_idem(s_let, all, true, "(let* ((a 1)");
  const auto s_dcall = al_cat("(def f () ", xaf_st_repeat(int64_t{45000}, "(id ", nullptr), "1", xaf_st_repeat(int64_t{45000}, ")", nullptr), ")\n");
  const auto s_dif = al_cat("(def f (x) ", xaf_st_repeat(int64_t{45000}, "(if x 1 ", nullptr), "0", xaf_st_repeat(int64_t{45000}, ")", nullptr), ")\n");
  const auto s_dmod = al_cat(xaf_st_repeat(int64_t{45000}, "(module m ", nullptr), "(def f () 1)", xaf_st_repeat(int64_t{45000}, ")", nullptr), "\n");
  const auto ok_deep = (xaf_st_check_idem(s_dcall, all, false, "") &&
    xaf_st_check_idem(s_dcall, fold, false, "") &&
    xaf_st_check_idem(s_dif, all, false, "") &&
    xaf_st_check_idem(s_dmod, fold, false, ""));
  const auto s_esc_str = al_cat("(def f () \"", xaf_st_repeat(int64_t{60000}, "\\n", nullptr), "\")\n");
  const auto s_esc_bar = al_cat("(def f () |", xaf_st_repeat(int64_t{60000}, "\\n", nullptr), "|)\n");
  const auto ok_esc = (xaf_st_check_idem(s_esc_str, all, false, "") &&
    xaf_st_check_idem(s_esc_bar, all, false, ""));
  (void)(al_print(al_cat((al_truthy(ok_lin) ? "  [PASS] " : "  [FAIL] "), "emit-linear-no-exponential-blowup")));
  (void)(al_print(al_cat((al_truthy(ok_let) ? "  [PASS] " : "  [FAIL] "), "flatten-let-linear-1500-deep")));
  (void)(al_print(al_cat((al_truthy(ok_deep) ? "  [PASS] " : "  [FAIL] "), "deep-nesting-45k-no-stack-overflow")));
  (void)(al_print(al_cat((al_truthy(ok_esc) ? "  [PASS] " : "  [FAIL] "), "escape-heavy-literals-linear-60k")));
  return al_and(
    ok_lin,
    [&]() -> AlVal {
      return al_and(
        ok_let,
        [&]() -> AlVal {
          return al_and(ok_deep, [&]() -> AlVal { return ok_esc; });
        }
      );
    }
  );
}

/// Master `--self-test` suite exercising flattening, comment preservation, reader parity, atomic writes, folding, and discovery.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xaf_run_self_test() {
  const auto ok = xaf_all_pass(
    xaf_st_core_rewrites(),
    xaf_st_core_scoping(),
    xaf_st_core_reader(),
    xaf_st_indent_canon(),
    xaf_st_splice_literals(),
    xaf_st_io_errors(),
    xaf_st_macro_thread_and_refinement(),
    xaf_st_hostile_nesting_and_linear_emit(),
    xaf_st_atomic_guards(),
    xaf_st_shebang_eof_stdout(),
    xaf_st_cli_discovery_modes(),
    xaf_run_fold_self_tests(),
    xaf_run_discover_self_tests(),
    xaf_run_audit_regression_tests(),
    xaf_run_wave2_typing_self_tests(),
    xaf_run_n08_n09_self_tests(),
    xaf_run_wave_t7_self_tests(),
    xaf_run_wave_t9a_self_tests(),
    xaf_run_wave_t9b_self_tests(),
    xaf_run_wave_t9c_self_tests(),
    xaf_run_wave_t11_self_tests(),
    xaf_run_wave_t12_self_tests(),
    xaf_run_wave_t15_self_tests(),
    xaf_run_wave_t18_self_tests(),
    xaf_run_wave_t18b_self_tests(),
    xaf_run_wave_t21_self_tests(),
    xaf_run_wave_t21a_self_tests()
  );
  if (al_truthy(ok)) {
    (void)(al_print("[PASS] alien-fmt self-test: 312/312 cases passed"));
    return int64_t{0};
  } else {
    (void)(al_print("[FAIL] alien-fmt self-test failed"));
    throw std::runtime_error(al_str("alien-fmt self-test failed"));
  }
}

