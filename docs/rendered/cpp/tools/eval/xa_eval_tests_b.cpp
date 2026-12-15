// [Alien pure view (cpp) | 39 fns, 0 structs | 37 effectful]
// effects: sys-exec=3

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
template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

[[nodiscard]] AlVal xae_test_parity();
[[nodiscard]] AlVal xae_parity_wave2_typing();
[[nodiscard]] AlVal xae_parity_t7_types();

/// Dispatches a single built-in self-test suite by short name across all 18 verification suites.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_run_suite_by_name(auto nm) {
  if (al_equal(nm, "vec")) {
    return xae_test_vec();
  } else if (al_equal(nm, "mv")) {
    return xae_test_mv();
  } else if (al_equal(nm, "fx")) {
    return xae_test_fx();
  } else if (al_equal(nm, "case")) {
    return xae_test_case();
  } else if (al_equal(nm, "pmap")) {
    return xae_test_pmap();
  } else if (al_equal(nm, "bytes")) {
    return xae_test_bytes();
  } else if (al_equal(nm, "str")) {
    return xae_test_str();
  } else if (al_equal(nm, "vis")) {
    return xae_test_vis();
  } else if (al_equal(nm, "jit")) {
    return xae_test_jit();
  } else if (al_equal(nm, "actor")) {
    return xae_test_actor();
  } else if (al_equal(nm, "dist")) {
    return xae_test_dist();
  } else if (al_equal(nm, "sys")) {
    return xae_test_sys();
  } else if (al_equal(nm, "v2")) {
    return xae_test_v2();
  } else if (al_equal(nm, "sprint234")) {
    return xae_test_sprint234();
  } else if (al_equal(nm, "t9c")) {
    return xae_test_t9c();
  } else if (al_equal(nm, "t11")) {
    return xae_test_t11();
  } else if (al_equal(nm, "t12")) {
    return xae_test_t12();
  } else if (al_equal(nm, "t15")) {
    return xae_test_t15();
  } else if (al_equal(nm, "t18")) {
    return xae_test_t18();
  } else if (al_equal(nm, "t18c")) {
    return xae_test_t18c();
  } else if (al_equal(nm, "t18b")) {
    return xae_test_t18b();
  } else if (al_equal(nm, "t21c")) {
    return xae_test_t21c();
  } else if (al_equal(nm, "t21a")) {
    return xae_test_t21a();
  } else if (al_equal(nm, "parity")) {
    return xae_test_parity();
  } else {
    return nullptr;
  }
}

/// An error (or return-val unwinding) must not leave stale recursion-depth /
/// pending-return-check state behind in a reused environment.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_state_reuse() {
  const auto [ok, _v, env] = xae_try_run_ex(
    "(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (def tt ((n i64)) -> i64 (if (= n 0) 0 (+ 1 (tt (- n 1)))))",
    xae_make_env()
  );
  return al_and(
    ok,
    [&]() -> AlVal {
      return al_and(
        xae_assert_err("par-state-1", "(deep 1000000)", env),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err("par-state-2", "(tt 1000000)", env),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err("par-state-3", "(tt \"x\")", env),
                [&]() -> AlVal {
                  return xae_assert_run(
                    "par-state-4",
                    "(list (deep 3000) (tt 3000) (catch-return (+ 1 (return-val 5))))",
                    al_list(int64_t{3000}, int64_t{3000}, int64_t{5}),
                    env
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

/// Suite 15: compiled-runtime parity regressions (reference evaluator must agree with AOT)
/// Error-message wording parity with the compiled runtime (DF-7 / DF-11 / apply limit / arity / string-append).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_error_wording() {
  return xae_check_eval(
    "par-err-wording",
    "(def id (x) x)\n     (def two (a b) (+ a b))\n     (def ti ((x i64)) (+ x 1))\n     (def il (n acc) (if (<= n 0) acc (il (- n 1) (cons n acc))))\n     (def rt-msg (e) (if (and (vecp e) (eq (at e 0) 'err)) (at e 1) e))\n     (list\n       (rt-msg (xa-try (lambda () (parse-lisp (id nil)))))\n       (rt-msg (xa-try (lambda () (apply two (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply (lambda (x) x) 1 (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply (id car) (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply string-append (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (apply cat (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (apply append (il 1 nil) (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (string-append (id 5) \"a\"))))\n       (rt-msg (xa-try (lambda () (cat (id 5)))))\n       (rt-msg (xa-try (lambda () (funcall (id two) 1))))\n       (rt-msg (xa-try (lambda () (funcall (id two) 1 2 3))))\n       (rt-msg (xa-try (lambda () (funcall (lambda (a) a)))))\n       (rt-msg (xa-try (lambda () ((id (lambda (a) a)) 1 2))))\n       (rt-msg (xa-try (lambda () (apply (id two) (cons 1 2)))))\n       (rt-msg (xa-try (lambda () ((id 5) 1))))\n       (rt-msg (xa-try (lambda () (ti (id \"s\")))))\n       (rt-msg (xa-try (lambda () (vec-ref (vec 1 2) (id 5)))))\n       (rt-msg (xa-try (lambda () (+ 1 (id \"a\")))))\n       (rt-msg (xa-try (lambda () (map-get (id 5) 1))))\n       (rt-msg (xa-try (lambda () (i64-vec-make (id -1) 0))))\n       (rt-msg (xa-try (lambda () (u8-vec-make (id 999999999) 0))))\n       (rt-msg (xa-try (lambda () (i64-vec-ref (id (vec 1)) 0))))\n       (rt-msg (xa-try (lambda () (f64-vec-sum (id 5)))))\n       (rt-msg (xa-try (lambda () (u8-vec-ref (id \"s\") 0))))\n       (rt-msg (xa-try (lambda () (f64-vec-scale (f64-vec-from-list (list 1.5)) (id 2)))))\n       (rt-msg (xa-try (lambda () (f64-vec-axpy (id \"s\") (f64-vec-from-list (list 1.5)) (f64-vec-from-list (list 1.5))))))\n       (rt-msg (xa-try (lambda () (len (id 5)))))\n       (rt-msg (xa-try (lambda () (error \"user boom\")))))",
    al_list(
      "Expected string\n",
      "Arity mismatch: apply of two with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
      "Arity mismatch: apply of function with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
      "Arity mismatch: apply of function with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
      "string-append expects strings, got integer\n",
      "string-append expects strings, got integer\n",
      "append expects lists, got integer\n",
      "Expected string\n",
      "Expected string\n",
      "Arity mismatch: two expects 2 arguments, got 1\n",
      "Arity mismatch: two expects 2 arguments, got 3\n",
      "Arity mismatch: function expects 1 argument, got 0\n",
      "Arity mismatch: function expects 1 argument, got 2\n",
      "apply expects a proper list as its last argument, got integer\n",
      "Not callable\n",
      "Type error: expected i64, got string\n",
      "Index out of bounds\n",
      "Expected integer\n",
      "Expected map\n",
      "Vector size out of range (valid sizes are 0 to 33554432 elements)\n",
      "Vector size out of range (valid sizes are 0 to 268435456 elements)\n",
      "i64-vec operation expects an i64-vec, got vec\n",
      "f64-vec operation expects an f64-vec, got integer\n",
      "u8-vec operation expects a u8-vec, got string\n",
      "expected an f64 value, got integer\n",
      "expected an f64 value, got string\n",
      "len expects str, vec, map, slice, or list, got integer\n",
      "user boom"
    )
  );
}

/// Protect the runtime twins across def/struct/data/defmacro spellings, including mixed-case generic headers.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_reserved_twins() {
  const auto env = xae_make_env();
  return al_and(
    xae_assert_err_msg(
      "reserved-pvec-p",
      "(def xa-pvec-ok-p (x) nil)",
      "Reserved internal name: xa-pvec-ok-p",
      env
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_err_msg(
          "reserved-pvec-len",
          "(defun xa-pvec-len (x) nil)",
          "Reserved internal name: xa-pvec-len",
          env
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_err_msg(
              "reserved-pvec-ref",
              "(def- xa-pvec-ref (x i) nil)",
              "Reserved internal name: xa-pvec-ref",
              env
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err_msg(
                  "reserved-parse",
                  "(defun-local (|XA-Std-Parse-Lisp-Try| a) ((x a)) x)",
                  "Reserved internal name:",
                  env
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_assert_err_msg(
                      "reserved-data-parse",
                      "(data Fake (xa-std-parse-lisp-try (x any)))",
                      "Reserved internal name: xa-std-parse-lisp-try",
                      env
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_assert_err_msg(
                          "reserved-data-pvec-len",
                          "(data Fake (xa-pvec-len (x any)))",
                          "Reserved internal name: xa-pvec-len",
                          env
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_assert_err_msg(
                              "reserved-data-pvec-pred",
                              "(data xa-pvec-ok (V))",
                              "Reserved internal name: xa-pvec-ok-p",
                              env
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_assert_err_msg(
                                  "reserved-data-var-pred",
                                  "(data Fake (xa-pvec-ok (x any)))",
                                  "Reserved internal name: xa-pvec-ok-p",
                                  env
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_err_msg(
                                      "reserved-data-field-acc",
                                      "(data Fake (xa-pvec (ref any)))",
                                      "Reserved internal name: xa-pvec-ref",
                                      env
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_assert_err_msg(
                                          "reserved-struct-pred",
                                          "(struct xa-pvec-ok (v i64))",
                                          "Reserved internal name: xa-pvec-ok-p",
                                          env
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_assert_err_msg(
                                              "reserved-struct-pvec-acc",
                                              "(struct xa-pvec (len i64) (ref i64))",
                                              "Reserved internal name: xa-pvec-len",
                                              env
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_assert_err_msg(
                                                  "reserved-struct-parse-acc",
                                                  "(struct xa-std-parse-lisp (try i64))",
                                                  "Reserved internal name: xa-std-parse-lisp-try",
                                                  env
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_assert_err_msg(
                                                      "reserved-defmacro-pvec",
                                                      "(defmacro xa-pvec-len (x) 999) (xa-pvec-len (pvec-empty))",
                                                      "reserved name",
                                                      env
                                                    ),
                                                    [&]() -> AlVal {
                                                      return xae_assert_run(
                                                        "public-pvec-override",
                                                        "(def pvec-len (pv) 987) (list (pvec-len (pvec-empty)) (xa-pvec-len (pvec-empty)))",
                                                        sexp(int64_t{987}, int64_t{0}),
                                                        env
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
    }
  );
}

/// Check reserved names, lenient conversions, integer index guards, and packed arithmetic.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity_builtins() {
  return al_and(
    xae_test_reserved_twins(),
    [&]() -> AlVal {
      return al_and(
        xae_check_eval(
          "par-seq-nonlist",
          "(list (at \"abc\" 0) (at \"abc\" -1) (at (list 1 2 3) -1) (at (list 1 2 3) 1) (length (cons 1 2)) (length 5) (length \"abc\") (length nil) (append 1 (list 2)) (append (cons 1 2) (list 3)) (reverse (cons 1 2)) (reverse 5) (char-code \"\") (char-code \"A\") (len (cons 1 2)))",
          al_list(
            int64_t{97},
            int64_t{99},
            nullptr,
            int64_t{2},
            int64_t{1},
            int64_t{0},
            int64_t{3},
            int64_t{0},
            sexp(int64_t{2}),
            sexp(int64_t{1}, int64_t{3}),
            sexp(int64_t{1}),
            nullptr,
            int64_t{0},
            int64_t{65},
            int64_t{1}
          )
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_eval(
              "par-int-lenient",
              "(list (int \"12\") (int \"abc\") (int \"\") (int \"12abc\") (int \" 12\") (int \"-\") (int \"1.5\") (int \"+5\") (int \"-0\") (int \"00012\") (int \"--5\") (int \"99999999999999999999999\") (int \"-123456789012345678901234567890x\") (string-to-number \"12\") (string-to-number \"abc\") (string-to-number \"-5\") (string-to-number \"+5\") (string-to-number \"1e3\") (string-to-number \"\"))",
              al_list(
                int64_t{12},
                int64_t{0},
                int64_t{0},
                int64_t{12},
                int64_t{12},
                int64_t{0},
                int64_t{1},
                int64_t{5},
                int64_t{0},
                int64_t{12},
                int64_t{0},
                al_big_int("99999999999999999999999"),
                al_big_int("-123456789012345678901234567890"),
                int64_t{12},
                int64_t{0},
                int64_t{-5},
                int64_t{5},
                int64_t{1},
                int64_t{0}
              )
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "par-lenient-lists",
                  "(list (f64->str 1) (f64->int 7) (f64-vec-ref (f64-vec-from-list (list 1 2 3)) -1) (mapp (map-from-pairs 5)) (eq \"ab\" \"ab\") (eq 100000000000000000000 100000000000000000000) (eq (cat \"a\" \"b\") \"ab\"))",
                  al_list("1.0", int64_t{7}, al_f64("3.0"), true, true, true, nullptr)
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error("par-df10-bytes-concat-nonlist", "(bytes-concat 5)"),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error("par-df10-bytes-concat-improper", "(bytes-concat (cons \"a\" 5))"),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w3-f64-vec-make-size",
                              "(f64-vec-make -1 0.0)",
                              "Vector size out of range"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "w3-f64-vec-make-fill",
                                  "(f64-vec-make 3 \"x\")",
                                  "expected an f64 value, got string"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg("w3-xxh32-not-str", "(bytes-xxh32 7 0 0 0)", "Expected string"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "w3-xxh64-not-int",
                                          "(bytes-xxh64 \"abc\" 0 1.5 0)",
                                          "Expected integer"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "w3-xxh64-low-oob",
                                              "(bytes-xxh64-low \"abc\" 2 1 0)",
                                              "Index out of bounds"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_eval(
                                                  "r2-crc32-ieee-str",
                                                  "(crc32-ieee-str 0 \"123456789\" 0 9)",
                                                  int64_t{3421780262LL}
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_eval(
                                                      "r2-crc32-ieee-u8",
                                                      "(crc32-ieee-u8-vec 0 (u8-vec-from-list '(49 50 51 52 53 54 55 56 57)) 0 9)",
                                                      int64_t{3421780262LL}
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_eval(
                                                          "r3-adler32-update",
                                                          "(list (adler32-update 1 \"Wikipedia\" 0 9) (adler32-update 1 (u8-vec-from-list '(87 105 107 105 112 101 100 105 97)) 0 9))",
                                                          al_list(int64_t{300286872}, int64_t{300286872})
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_eval(
                                                              "r3-adler32-combine",
                                                              "(adler32-combine (adler32-update 1 \"Wiki\" 0 4) (adler32-update 1 \"pedia\" 0 5) 5)",
                                                              int64_t{300286872}
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "r2-crc32-ieee-oob",
                                                                  "(crc32-ieee-str 0 \"abc\" 2 2)",
                                                                  "Index out of bounds"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error_msg(
                                                                      "r3-adler32-bad-seed",
                                                                      "(adler32-update 65521 \"\" 0 0)",
                                                                      "non-canonical"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_error_msg("r3-adler32-neg-len2", "(adler32-combine 1 1 -1)", "non-negative"),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_check_eval(
                                                                              "r1-u8-word-roundtrip",
                                                                              "(let* ((v0 (u8-vec-make 16 0)) (v1 (u8-vec-set-u16 v0 0 -1)) (v2 (u8-vec-set-u32 v1 2 305419896)) (v3 (u8-vec-set-u56 v2 9 -1)) (v4 (u8-vec-fill v3 6 3 -86)) (v5 (u8-vec-copy v4 1 v4 0 5))) (list (u8-vec-u16-at v3 0) (u8-vec-u32-at v3 2) (u8-vec-u56-at v3 9) (u8-vec-ref v4 6) (u8-vec-ref v5 2) (u8-vec-ref v0 0)))",
                                                                              al_list(
                                                                                int64_t{65535},
                                                                                int64_t{305419896},
                                                                                int64_t{72057594037927935LL},
                                                                                int64_t{170},
                                                                                int64_t{255},
                                                                                int64_t{0}
                                                                              )
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xae_check_error_msg(
                                                                                  "r1-u8-u56-oob",
                                                                                  "(u8-vec-u56-at (u8-vec-make 7 0) 1)",
                                                                                  "Index out of bounds"
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xae_check_error_msg(
                                                                                      "r1-u8-set-bad-val",
                                                                                      "(u8-vec-set-u32 (u8-vec-make 8 0) 0 \"bad\")",
                                                                                      "Expected integer"
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xae_check_error_msg(
                                                                                          "r1-u8-copy-neg",
                                                                                          "(u8-vec-copy (u8-vec-make 4 0) 0 (u8-vec-make 4 0) 0 -1)",
                                                                                          "Index out of bounds"
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xae_check_error_msg(
                                                                                              "r1-u8-fill-bad-byte",
                                                                                              "(u8-vec-fill (u8-vec-make 4 0) 0 0 \"x\")",
                                                                                              "Expected integer"
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xae_check_error("par-df10-string-join-nonlist", "(string-join 5 \",\")"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    xae_check_error("par-df10-string-join-improper", "(string-join (cons \"a\" 5) \",\")"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        xae_check_error("par-df10-slice-eq-nonstring-a", "(slice-eq 1 \"a\")"),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xae_check_error("par-df10-slice-eq-nonstring-b", "(slice-eq \"a\" 1)"),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                xae_check_error("par-bigidx-nth", "(nth 100000000000000000000 (list 1 2))"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    xae_check_error("par-bigidx-sub", "(sub \"hello\" 0 100000000000000000000)"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        xae_check_error("par-bigidx-substring", "(substring \"hello\" 100000000000000000000 2)"),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_and(
                                                                                                                            xae_check_error(
                                                                                                                              "par-bigidx-string-find",
                                                                                                                              "(string-find \"hello\" \"l\" 100000000000000000000)"
                                                                                                                            ),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_and(
                                                                                                                                xae_check_error("par-bigidx-elt", "(elt (list 1) 100000000000000000000)"),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_and(
                                                                                                                                    xae_check_error("par-bigidx-at", "(at (list 1) 100000000000000000000)"),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_and(
                                                                                                                                        xae_check_error("par-bigidx-fx+", "(fx+ 1 100000000000000000000)"),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_and(
                                                                                                                                            xae_check_error(
                                                                                                                                              "par-bigidx-fxshl-dynamic",
                                                                                                                                              "(let ((n 100000000000000000000)) (fxshl 1 n))"
                                                                                                                                            ),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_and(
                                                                                                                                                xae_check_eval(
                                                                                                                                                  "par-bigidx-fxshl-literal-masked",
                                                                                                                                                  "(fxshl 1 100000000000000000003)",
                                                                                                                                                  int64_t{8}
                                                                                                                                                ),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return al_and(
                                                                                                                                                    xae_check_eval(
                                                                                                                                                      "par-bigidx-fxshr-literal-neg-masked",
                                                                                                                                                      "(fxshr -1024 -100000000000000000001)",
                                                                                                                                                      int64_t{-1}
                                                                                                                                                    ),
                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                      return al_and(
                                                                                                                                                        xae_check_error("par-bigidx-fx<", "(fx< 0 100000000000000000000)"),
                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                          return al_and(
                                                                                                                                                            xae_check_error(
                                                                                                                                                              "par-bigidx-bytes-find-byte",
                                                                                                                                                              "(bytes-find-byte \"hello\" 100000000000000000000 1)"
                                                                                                                                                            ),
                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                              return al_and(
                                                                                                                                                                xae_check_error(
                                                                                                                                                                  "par-bigidx-bytes-skip-ws",
                                                                                                                                                                  "(bytes-skip-ws \"hello\" 100000000000000000000)"
                                                                                                                                                                ),
                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                  return al_and(
                                                                                                                                                                    xae_check_error(
                                                                                                                                                                      "par-f64-vec-scale-int",
                                                                                                                                                                      "(f64-vec-scale (f64-vec-from-list (list (f64 1))) 5)"
                                                                                                                                                                    ),
                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                      return al_and(
                                                                                                                                                                        xae_check_error(
                                                                                                                                                                          "par-f64-vec-axpy-int",
                                                                                                                                                                          "(f64-vec-axpy 1 (f64-vec-from-list (list (f64 1))) (f64-vec-from-list (list (f64 1))))"
                                                                                                                                                                        ),
                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                          return xae_check_eval(
                                                                                                                                                                            "par-i32-dot-exact",
                                                                                                                                                                            "(list (i32-vec-dot (i32-vec-from-list (list 2147483647 2147483647 2147483647)) (i32-vec-from-list (list 2147483647 2147483647 2147483647))) (i32-vec-dot (i32-vec-from-list (list -2147483648 -2147483648)) (i32-vec-from-list (list -2147483648 -2147483648))))",
                                                                                                                                                                            al_list(al_big_int("13835058042397261827"), al_big_int("9223372036854775808"))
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Check runtime type guards, tail calls, and evaluator depth and error handling.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity_guards_and_depth() {
  return al_and(
    xae_check_eval(
      "par-typed-ok",
      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (list (lit-n (Lit 5)) (lit-n (add-l (Add (Lit 1) (Lit 2)))) (nm-s (Nm \"a\")) (fl-f (Fl (f64 2))) (ls-x (Ls nil)) (ls-x (Ls (list 1))) (pt-x (make-pt 3 \"a\")) (pt-s (pt-with-s (make-pt 3 \"a\") \"b\")) (iq-a (make-iq 1152921504606846976)) (fv-v (make-fv (f64-vec-from-list nil))) (zero-p (Zero)))",
      al_list(
        int64_t{5},
        int64_t{1},
        "a",
        al_f64("2.0"),
        nullptr,
        sexp(int64_t{1}),
        int64_t{3},
        "b",
        int64_t{1152921504606846976LL},
        al_f64_vec_from_list(nullptr),
        true
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error(
          "par-typed-data-ctor-str",
          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id \"s\"))"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error(
              "par-typed-data-ctor-nil",
              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id nil))"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error(
                  "par-typed-data-ctor-big",
                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id 1152921504606846976))"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error(
                      "par-typed-data-ctor-nested",
                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Add (Lit 1) (id 2))"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error(
                          "par-typed-data-ctor-str-field",
                          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Nm (id 5))"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error(
                              "par-typed-data-ctor-f64",
                              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Fl (id 5))"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error(
                                  "par-typed-data-ctor-list",
                                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Ls (id 1))"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error(
                                      "par-typed-struct-ctor",
                                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-pt (id \"x\") \"a\")"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error(
                                          "par-typed-struct-ctor2",
                                          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-pt 1 (id 2))"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error(
                                              "par-typed-struct-with",
                                              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-with-x (make-pt 1 \"a\") (id \"z\"))"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error(
                                                  "par-typed-raw-i64-big",
                                                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-iq (id 100000000000000000000))"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error(
                                                      "par-typed-f64vec-field",
                                                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-fv (id \"hello\"))"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error(
                                                          "par-typed-forged-accessor",
                                                          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (lit-n (id (vec-set (Lit 5) 1 \"evil\")))"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error(
                                                              "par-typed-forged-add",
                                                              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (add-l (id (vec-set (Add (Lit 1) (Lit 2)) 1 5)))"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error(
                                                                  "par-typed-forged-struct",
                                                                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-x (id (vec-set (make-pt 1 \"a\") 1 \"evil\")))"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error(
                                                                      "par-typed-wrong-struct",
                                                                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-x (id (Lit 1)))"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_error(
                                                                          "par-typed-wrong-data",
                                                                          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (lit-n (id 5))"
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_check_error(
                                                                              "par-typed-param",
                                                                              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f1 ((x i64)) x) (f1 (id \"a\"))"
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xae_check_error(
                                                                                  "par-typed-param-struct",
                                                                                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f2 ((p Pt)) 1) (f2 (id (Lit 1)))"
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xae_check_error(
                                                                                      "par-typed-param-data",
                                                                                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f3 ((e Expr)) 1) (f3 (id nil))"
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xae_check_error(
                                                                                          "par-typed-return",
                                                                                          "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f4 (x) -> i64 x) (f4 (id \"a\"))"
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xae_check_error(
                                                                                              "par-typed-return-tail",
                                                                                              "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f5 (x) -> i64 (f6 x)) (def f6 (x) -> str x) (f5 (id 5))"
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xae_check_eval(
                                                                                                  "par-typed-match-unchecked",
                                                                                                  "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (list (match (id (vec-set (Lit 5) 1 \"evil\")) ((Lit n) n) (_ 0)) (let ((p (id 7))) p))",
                                                                                                  al_list("evil", int64_t{7})
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    xae_check_eval(
                                                                                                      "par-typed-tco",
                                                                                                      "(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def lp ((n i64) (acc i64)) -> i64 (if (= n 0) acc (lp (- n 1) (+ acc 1)))) (def ev1 ((n i64)) -> i64 (if (= n 0) 0 (od1 (- n 1)))) (def od1 ((n i64)) -> i64 (if (= n 0) 1 (ev1 (- n 1)))) (list (lp 300000 0) (ev1 300001))",
                                                                                                      al_list(int64_t{300000}, int64_t{1})
                                                                                                    ),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        xae_check_eval(
                                                                                                          "par-deep-ok",
                                                                                                          "(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 3000)",
                                                                                                          int64_t{3000}
                                                                                                        ),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xae_check_error(
                                                                                                              "par-deep-overflow",
                                                                                                              "(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 1000000)"
                                                                                                            ),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                xae_check_error("par-unary-sub-f64", "(- (f64 \"1.5\"))"),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    xae_check_error("par-if-extra-args", "(if t 1 2 3)"),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        xae_check_error(
                                                                                                                          "par-deep-overflow-let",
                                                                                                                          "(def deep (n) (if (= n 0) 0 (let ((r (deep (- n 1)))) (+ r 1)))) (deep 1000000)"
                                                                                                                        ),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_and(
                                                                                                                            xae_check_error(
                                                                                                                              "par-deep-overflow-typed",
                                                                                                                              "(def deep ((n i64)) -> i64 (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 1000000)"
                                                                                                                            ),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_and(
                                                                                                                                xae_check_error(
                                                                                                                                  "par-deep-overflow-pmap",
                                                                                                                                  "(def deep (n) (if (= n 0) 0 (+ 1 (car (pmap deep (list (- n 1))))))) (deep 1000000)"
                                                                                                                                ),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_and(
                                                                                                                                    xae_check_eval(
                                                                                                                                      "par-deep-recovers",
                                                                                                                                      "(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (list (vec-ref (xa-try (lambda () (deep 1000000))) 0) (deep 100))",
                                                                                                                                      al_list(al_sym("err"), int64_t{100})
                                                                                                                                    ),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return xae_check_eval(
                                                                                                                                        "par-xa-try",
                                                                                                                                        "(list (vec-ref (xa-try (lambda () (car 5))) 0) (xa-try (lambda () 7)) (vec-ref (xa-try (lambda () (vec-ref (vec 1) 5))) 0) (vec-ref (xa-try (lambda () (nth 100000000000000000000 (list 1)))) 0))",
                                                                                                                                        al_list(
                                                                                                                                          al_sym("err"),
                                                                                                                                          std::vector<AlVal>{al_sym("ok"), int64_t{7}},
                                                                                                                                          al_sym("err"),
                                                                                                                                          al_sym("err")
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
        }
      );
    }
  );
}

/// Check macros, module rewrites, quasiquotes, and validation of unused code.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity_macro_expansion() {
  return al_and(
    xae_check_error("par-mod-9seg", "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))"),
    [&]() -> AlVal {
      return al_and(
        xae_check_error(
          "par-mac-vec-out-mtop",
          "(defmacro bad () (vec (sym \"__xa_mod_top\"))) (bad)"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error(
              "par-mac-vec-out-vlit",
              "(defmacro bad2 () (vec (sym \"__xa_vec_lit\"))) (bad2)"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "par-mac-vec-rw-gs",
                  "(defmacro m (v) `(let ((a# 10)) (list #(a# ,v) a#))) (let ((r (m 20))) (list (vecp (car r)) (symbolp (vec-ref (car r) 0)) (not (equal (vec-ref (car r) 0) 'a#)) (vec-ref (car r) 1) (cadr r)))",
                  al_list(true, true, true, int64_t{20}, int64_t{10})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_eval(
                      "par-mac-max-mg-bigint",
                      "(defmacro m () `(let ((a# 99)) (list 'a# a#))) (let ((__mg_1000000000000000_a 42) (v #(__mg_1000000000000000_a)) (r (m))) (list __mg_1000000000000000_a (not (eq (car r) (vec-ref v 0))) (cadr r)))",
                      al_list(int64_t{42}, true, int64_t{99})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_eval(
                          "par-mac-uses-code-qq-vec",
                          "(defmacro m1 (x) `(+ ,x 1)) (defmacro m2 (y) `#(,(m1 y))) (m2 41)",
                          std::vector<AlVal>{int64_t{42}}
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_eval(
                              "par-mac-uses-any-vec",
                              "(defmacro inc (x) `(+ ,x 1)) `#(1 ,(inc 41) ,@(list (inc 2)))",
                              std::vector<AlVal>{int64_t{1}, int64_t{42}, int64_t{3}}
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_eval(
                                  "par-mod-rw-qq-vec",
                                  "(module m (export f) (def- h () 42) (def f () `#(,(h)))) (import m) (m/f)",
                                  std::vector<AlVal>{int64_t{42}}
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error("par-preval-unused-mac", "(defmacro unused () __xa_raw_i64_ref) 42"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error("par-preval-drop-mac", "(defmacro drop (x) 42) (drop __xa_raw_i64_ref)"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error("par-preval-qq-vec", "(defmacro id (x) x) `#(,__xa_raw_i64_ref)"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error("par-preval-def-xam", "(def __xam_bad () 1) 42"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error("par-preval-defminus-xam", "(def- __xam_bad () 1) 42"),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error("par-preval-vec-xam", "(defmacro id (x) x) #(__xam_bad)"),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error("par-mac-param-quote", "(defmacro m (quote) 1) 42"),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error("par-mac-param-rest-quote", "(defmacro m (&rest quote) 1) 42"),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error("par-mac-param-dot-quote", "(defmacro m (a . quote) 1) 42"),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_eval(
                                                                          "par-mac-f64-ast",
                                                                          "(defmacro m (x) (f64p x)) (list (m 2.0) (m '2.0))",
                                                                          al_list(nullptr, nullptr)
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return xae_check_eval(
                                                                            "par-qq-f64",
                                                                            "(list (f64p (car `(2.0))) (f64p (car `(,2.0))) (f64p (vec-ref `#(2.0) 0)) (f64p `2.0) (f64p (vec-ref (cdr `(a . #(1.5))) 0)) `#(a unquote 1) `#(1 `#(2 ,,(+ 1 2))))",
                                                                            al_list(
                                                                              true,
                                                                              true,
                                                                              true,
                                                                              true,
                                                                              true,
                                                                              std::vector<AlVal>{al_sym("a"), al_sym("unquote"), int64_t{1}},
                                                                              std::vector<AlVal>{
                                                                                int64_t{1},
                                                                                al_list(
                                                                                  al_sym("quasiquote"),
                                                                                  std::vector<AlVal>{int64_t{2}, al_list(al_sym("unquote"), int64_t{3})}
                                                                                ),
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
}

/// Check safe standard-library lookups and nested error traps.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity_safe_lookups_and_traps() {
  return al_and(
    xae_assert_run(
      "par-stdlib-get-or",
      "(let ((m (map 'a 1 'b nil)) (v #(10 20 30)) (pv (pvec-push (pvec-push (pvec-empty) 7) 8)))\n         (list\n           (map-get-or m 'a 99)\n           (map-get-or m 'b 99)\n           (map-get-or m 'c 99)\n           (get-or m 'a 99)\n           (get-or m 'b 99)\n           (get-or m 'c 99)\n           (vec-get-or v 0 -1)\n           (vec-get-or v -1 -1)\n           (vec-get-or v 3 -1)\n           (vec-get-or v -4 -1)\n           (vec-get-or v 100000000000000000000 -1)\n           (vec-get-or #() 0 -1)\n           (pvec-get-or pv 0 -1)\n           (pvec-get-or pv -1 -1)\n           (pvec-get-or pv 2 -1)\n           (pvec-get-or pv -3 -1)\n           (pvec-get-or (pvec-empty) 0 -1)\n           (list-head-or '(5 6) -1)\n           (list-head-or nil -1)\n           (list-head-or (cons 9 10) -1)\n           (try-parse-lisp \"(+ 1 2) 3\")\n           (vec-ref (try-parse-lisp \"(1 2\") 0)))",
      al_list(
        int64_t{1},
        nullptr,
        int64_t{99},
        int64_t{1},
        nullptr,
        int64_t{99},
        int64_t{10},
        int64_t{30},
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        int64_t{7},
        int64_t{8},
        int64_t{-1},
        int64_t{-1},
        int64_t{-1},
        int64_t{5},
        int64_t{-1},
        int64_t{9},
        std::vector<AlVal>{
          al_sym("ok"),
          al_list(al_list(al_sym("+"), int64_t{1}, int64_t{2}), int64_t{3}),
        },
        al_sym("err")
      ),
      xae_make_pure_env()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_eval(
          "par-stdlib-get-or-errs",
          "(list\n         (xa-try (lambda () (map-get-or 5 'a 0)))\n         (xa-try (lambda () (get-or 5 'a 0)))\n         (xa-try (lambda () (vec-get-or '(1) 0 0)))\n         (xa-try (lambda () (vec-get-or #(1) \"x\" 0)))\n         (xa-try (lambda () (pvec-get-or #(1) 0 0)))\n         (xa-try (lambda () (pvec-get-or (pvec-empty) \"x\" 0)))\n         (xa-try (lambda () (list-head-or 42 0)))\n         (xa-try (lambda () (try-parse-lisp 123)))\n         (equal (vec-ref (try-parse-lisp \"(a b\") 1)\n                (vec-ref (xa-try (lambda () (parse-lisp \"(a b\"))) 1)))",
          al_list(
            std::vector<AlVal>{al_sym("err"), "map-get-or: expected map"},
            std::vector<AlVal>{al_sym("err"), "map-get-or: expected map"},
            std::vector<AlVal>{al_sym("err"), "vec-get-or: expected vec"},
            std::vector<AlVal>{al_sym("err"), "vec-get-or: expected integer index"},
            std::vector<AlVal>{al_sym("err"), "pvec-get-or: expected pvec"},
            std::vector<AlVal>{al_sym("err"), "pvec-get-or: expected integer index"},
            std::vector<AlVal>{al_sym("err"), "list-head-or: expected list"},
            std::vector<AlVal>{al_sym("err"), "Expected string\n"},
            true
          )
        ),
        [&]() -> AlVal {
          return xae_check_eval(
            "par-xa-try-nested",
            "(list\n         (xa-try (lambda () (xa-try (lambda () (error \"inner\")))))\n         (xa-try (lambda () (xa-try (lambda () (xa-try (lambda () 42))))))\n         (xa-try (lambda ()\n                   (let ((r1 (xa-try (lambda () (error \"e1\"))))\n                         (r2 (xa-try (lambda () 7))))\n                     (list r1 r2))))\n         (xa-try (lambda ()\n                   (let ((_ (xa-try (lambda () 1))))\n                     (error \"outer\"))))\n         (catch-return\n           (xa-try (lambda ()\n                     (xa-try (lambda () (return-val 99)))))))",
            al_list(
              std::vector<AlVal>{al_sym("ok"), std::vector<AlVal>{al_sym("err"), "inner"}},
              std::vector<AlVal>{
                al_sym("ok"),
                std::vector<AlVal>{al_sym("ok"), std::vector<AlVal>{al_sym("ok"), int64_t{42}}},
              },
              std::vector<AlVal>{
                al_sym("ok"),
                al_list(
                  std::vector<AlVal>{al_sym("err"), "e1"},
                  std::vector<AlVal>{al_sym("ok"), int64_t{7}}
                ),
              },
              std::vector<AlVal>{al_sym("err"), "outer"},
              std::vector<AlVal>{
                al_sym("ok"),
                std::vector<AlVal>{al_sym("err"), "return-val outside catch-return\n"},
              }
            )
          );
        }
      );
    }
  );
}

/// Check parameterized containers and module and JIT integration.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity_containers_and_integration() {
  return al_and(
    xae_check_eval(
      "par-param-containers",
      "(struct Box (vs (vec i64)) (pv (pvec i64)) (mp (map str i64)) (pr (pair str i64)) (ls (list i64)))\n       (data Cont (CV (v (!vec i64))) (CM (m (!map str i64))) (CP (pv (pvec i64))))\n       (def f-uv ((v (!vec i64))) -> (!vec i64) (vec-set v 0 99))\n       (def f-um ((m (!map str i64))) -> (!map str i64) (map-put m \"k\" 7))\n       (def f-pv ((p (pvec i64))) -> (pvec i64) (pvec-push p 5))\n       (def f-ls ((xs (list i64)) (pr (pair str i64))) -> (pair str i64) (cons (car pr) (list-head-or xs 0)))\n       (let* (((v (!vec i64)) #(1 2))\n              ((m (!map str i64)) (map \"a\" 1))\n              ((p (pvec i64)) (pvec-push (pvec-empty) 3))\n              (b (make-box v p m (cons \"x\" 4) '(10 20))))\n         (list (vec-ref (f-uv v) 0)\n               (map-get (f-um m) \"k\")\n               (pvec-len (f-pv p))\n               (f-ls (box-ls b) (box-pr b))\n               (cv-p (CV v))\n               (cm-p (CM m))\n               (cp-p (CP p))))",
      al_list(
        int64_t{99},
        int64_t{7},
        int64_t{2},
        al_cons("x", int64_t{10}),
        true,
        true,
        true
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error(
          "par-param-container-bad-uv",
          "(def f ((v (!vec i64))) -> (!vec i64) v) (f '(1 2))"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error(
              "par-param-container-bad-um",
              "(def f ((m (!map str i64))) -> (!map str i64) m) (f #(1))"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error(
                  "par-param-container-bad-pv",
                  "(def f ((p (pvec i64))) -> (pvec i64) p) (f #(1 2))"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error(
                      "par-param-container-bad-bang-list",
                      "(def f ((xs (!list i64))) xs) (f '(1))"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error(
                          "par-param-container-bad-arity-uvec",
                          "(def f ((v (!vec i64 str))) v) (f #(1 2))"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error(
                              "par-param-container-bad-arity-umap",
                              "(def f ((m (!map i64))) m) (f (map 'a 1))"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error(
                                  "par-param-container-bad-bang-i64vec",
                                  "(def f ((v (!i64-vec i64))) v) (f \"bad\")"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error(
                                      "par-param-container-bad-arity-vec",
                                      "(def f ((v (vec i64 str))) v) (f #(1 2))"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error("par-param-container-bad-arity-map", "(struct S (m (map i64))) 1"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error(
                                              "par-param-function-type-check",
                                              "(def f ((g (function (i64) i64))) g) (f 123)"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_eval(
                                                  "par-mod-mac-map-get-or-default",
                                                  "(module M\n         (def helper (x) (+ x 10))\n         (def- mk (x) `(helper ,x))\n         (defmacro m1 (x) (map-get-or (map 'a 1) 'missing `(helper ,x)))\n         (defmacro m2 (x) (get-or (map 'a 1) 'missing (mk x)))\n         (export helper m1 m2))\n       (import M :only (m1 m2))\n       (list (m1 5) (m2 7))",
                                                  al_list(int64_t{15}, int64_t{17})
                                                ),
                                                [&]() -> AlVal {
                                                  return xae_check_eval(
                                                    "par-xa-try-nested-jit-call",
                                                    "(xa-try (lambda ()\n         (xa-jit-call '((def f () !try (xa-try (lambda () (error \"inner\"))))) \"f\" nil)))",
                                                    std::vector<AlVal>{al_sym("ok"), std::vector<AlVal>{al_sym("err"), "inner"}}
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
}

/// Suite 15 self-test covering compiled-runtime parity: non-list tolerance, lenient int, BigInt indices, typed guards, TCO, macros, and error wording.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_test_parity() {
  return al_and(
    xae_test_parity_builtins(),
    [&]() -> AlVal {
      return al_and(
        xae_test_parity_guards_and_depth(),
        [&]() -> AlVal {
          return al_and(
            xae_test_parity_macro_expansion(),
            [&]() -> AlVal {
              return al_and(
                xae_test_parity_safe_lookups_and_traps(),
                [&]() -> AlVal {
                  return al_and(
                    xae_test_parity_containers_and_integration(),
                    [&]() -> AlVal {
                      return al_and(
                        xae_parity_state_reuse(),
                        [&]() -> AlVal {
                          return al_and(
                            xae_parity_error_wording(),
                            [&]() -> AlVal {
                              return al_and(xae_parity_wave2_typing(), [&]() -> AlVal { return xae_parity_t7_types(); });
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

/// Check generic def syntax, scoped type parameters, and invalid headers.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_type_parameters() {
  return al_and(
    xae_check_eval(
      "w2-generic-defs",
      "(def (swap a b) ((p (pair a b))) -> (pair b a)\n         (let (((fst a) (car p))\n               ((snd b) (cdr p)))\n           (cons snd fst)))\n       (def- (id a) ((x a)) -> a x)\n       (defun (wrap-pair a b) ((x a) (y b)) -> (pair a b) (cons x y))\n       (defun-local (second-of a b) ((p (pair a b))) -> b (cdr p))\n       (list\n         (swap (cons 1 \"hi\"))\n         (id 42)\n         (id \"ok\")\n         (wrap-pair 'k 9)\n         (second-of (cons \"a\" 7)))",
      al_list(
        al_cons("hi", int64_t{1}),
        int64_t{42},
        "ok",
        al_cons(al_sym("k"), int64_t{9}),
        int64_t{7}
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error(
          "w2-generic-swap-param-guard",
          "(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n       (swap 42)"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "w2-tparam-no-leak-param",
              "(def (fn1 a) ((x a)) -> a x)\n       (def fn2 ((x a)) -> a x)\n       (fn2 1)",
              "Type error:"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "w2-tparam-no-leak-ret",
                  "(def (fn1 a) ((x a)) -> a x)\n       (def fn2 (x) -> a x)\n       (fn2 1)",
                  "Type error:"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "w2-tparam-no-leak-body-let",
                      "(def (fn1 a) ((x a)) -> a (let (((y a) x)) y))\n       (def fn2 (x) (let (((y a) x)) y))\n       (fn1 1)",
                      "Type error:"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "w2-tparam-unbound-in-own-let",
                          "(def (fn1 a) ((x a)) -> a (let (((y b) x)) y))\n       (fn1 1)",
                          "Type error:"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-tparam-no-leak-top-let",
                              "(def (fn1 a) ((x a)) -> a x)\n       (let (((y a) 1)) y)",
                              "Type error:"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg("w2-bad-hdr-empty", "(def (f) (x) x)", "Type error:"),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg("w2-bad-hdr-dup", "(def (f a a) ((x a)) x)", "Type error:"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg("w2-bad-hdr-dup-case", "(def (f a A) ((x a)) x)", "Type error:"),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "w2-bad-hdr-builtin-i64",
                                              "(def (f i64) ((x i64)) x)",
                                              "Type error:"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "w2-bad-hdr-builtin-type",
                                                  "(def (f type) ((x type)) x)",
                                                  "Type error:"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg("w2-bad-hdr-bang", "(def (f !vec) (x) x)", "Type error:"),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg("w2-bad-hdr-slash", "(def (f m/a) (x) x)", "Type error:"),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg("w2-bad-hdr-nonsym", "(def (f 123) (x) x)", "Type error:"),
                                                            [&]() -> AlVal {
                                                              return xae_check_error_msg("w2-bad-hdr-improper", "(def (f a . b) (x) x)", "Type error:");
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
        }
      );
    }
  );
}

/// Check alias expansion, runtime guards, arity, and cycle detection.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_type_aliases() {
  return al_and(
    xae_check_eval("w2-type-alias-noop", "(type Score i64)", nullptr),
    [&]() -> AlVal {
      return al_and(
        xae_check_eval(
          "w2-type-aliases-core",
          "(type Score i64)\n       (type Env (map str Score))\n       (type (Table v) (map str v))\n       (type (Pair2 a) (pair a a))\n       (type Quad (Pair2 (Pair2 Score)))\n       (type (Multi a b) (values a b))\n       (struct RecordT (hi Score) (env Env))\n       (data Entry (EScore (s Score)) (EEmpty))\n       (def add-score ((a Score) (b Score)) -> Score (+ a b))\n       (def (tbl-get v) ((t (Table v)) (k str)) -> v (map-get t k))\n       (def (mk-pair2 a) ((x a)) -> (Pair2 a) (cons x x))\n       (def (dup2 a) ((x a)) -> (Multi a a) (values x x))\n       (let* (((e Env) (map \"x\" 10))\n              ((q Quad) (cons (cons 1 2) (cons 3 4)))\n              (r (make-recordt 99 e))\n              (en (EScore 7)))\n         (bind (u v) (dup2 5)\n           (list (add-score 3 4)\n                 (tbl-get e \"x\")\n                 (mk-pair2 8)\n                 (car (car q))\n                 (recordt-hi r)\n                 (escore-s en)\n                 (+ u v))))",
          al_list(
            int64_t{7},
            int64_t{10},
            al_cons(int64_t{8}, int64_t{8}),
            int64_t{1},
            int64_t{99},
            int64_t{7},
            int64_t{10}
          )
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "w2-alias-param-guard",
              "(type Score i64)\n       (def inc-score ((s Score)) -> Score (+ s 1))\n       (inc-score \"bad\")",
              "Type error: expected i64"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "w2-alias-ret-guard",
                  "(type Score i64)\n       (def bad-ret (x) -> Score x)\n       (bad-ret \"nope\")",
                  "Type error: expected i64"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error(
                      "w2-alias-env-param-guard",
                      "(type Env (map str i64))\n       (def f ((e Env)) -> Env e)\n       (f '(1 2))"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "w2-alias-struct-field-guard",
                          "(type Score i64)\n       (struct S (x Score))\n       (make-s \"bad\")",
                          "Type error: expected i64"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-alias-data-field-guard",
                              "(type Score i64)\n       (data D (DS (x Score)))\n       (DS \"bad\")",
                              "Type error: expected i64"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "w2-alias-cycle-direct",
                                  "(type Loop (list Loop))\n       1",
                                  "Type error: cyclic type alias"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "w2-alias-cycle-self",
                                      "(type A A)\n       1",
                                      "Type error: cyclic type alias"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "w2-alias-cycle-mutual",
                                          "(type A (vec B))\n       (type B (map str A))\n       1",
                                          "Type error: cyclic type alias"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "w2-alias-cycle-param",
                                              "(type (F a) (G a))\n       (type (G b) (pair b (F b)))\n       1",
                                              "Type error: cyclic type alias"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "w2-alias-arity-too-many",
                                                  "(type (Table v) (map str v))\n       (def f ((t (Table i64 str))) t)\n       1",
                                                  "Type error:"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "w2-alias-arity-bare",
                                                      "(type (Table v) (map str v))\n       (def f ((t Table)) t)\n       1",
                                                      "Type error:"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg(
                                                          "w2-alias-arity-on-zero",
                                                          "(type Score i64)\n       (def f ((s (Score i64))) s)\n       1",
                                                          "Type error:"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "w2-alias-unbound-rhs",
                                                              "(type (Bad a) (pair a b))\n       1",
                                                              "Type error:"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "w2-alias-malformed-arity",
                                                                  "(type OnlyName)\n       1",
                                                                  "Type error:"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error_msg(
                                                                      "w2-alias-empty-tparams",
                                                                      "(type (Bad) i64)\n       1",
                                                                      "Type error:"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return xae_check_error_msg("w2-alias-builtin-name", "(type i64 str)\n       1", "Type error:");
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Check module-scoped types and aliases inside function signatures.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_modules_and_fn_types() {
  return al_and(
    xae_check_eval(
      "w2-module-aliases-and-generic-defs",
      "(module M\n         (export Env Table Score swap put-tbl bump)\n         (type PrivInt i64)\n         (type Score PrivInt)\n         (type Env (map str Score))\n         (type (Table v) (map str v))\n         (def (swap a b) ((p (pair a b))) -> (pair b a)\n           (cons (cdr p) (car p)))\n         (def (put-tbl v) ((t (Table v)) (k str) (x v)) -> (Table v)\n           (map-put t k x))\n         (def bump ((s PrivInt)) -> Score (+ s 1)))\n       (import M :as m)\n       (import M :only (Env swap))\n       (def read-env ((e m/Env) (k str)) -> m/Score (map-get e k))\n       (let* (((e Env) (m/put-tbl (map) \"a\" 10))\n              (sw1 (m/swap (cons 1 \"x\")))\n              (sw2 (swap (cons \"y\" 2))))\n         (list (read-env e \"a\") (m/bump 41) sw1 sw2))",
      al_list(int64_t{10}, int64_t{42}, al_cons("x", int64_t{1}), al_cons(int64_t{2}, "y"))
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "w2-module-alias-guard",
          "(module M\n         (export Score bump)\n         (type Score i64)\n         (def bump ((s Score)) -> Score (+ s 1)))\n       (import M :as m)\n       (m/bump \"bad\")",
          "Type error: expected i64"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "w2-module-private-alias-blocked",
              "(module M\n         (export pub)\n         (type Priv i64)\n         (def pub () 1))\n       (import M :as m)\n       (def f ((x m/Priv)) x)\n       1",
              "Module error:"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "w2-fn-types-with-tparams-and-aliases",
                  "(type Score i64)\n       (type (Mapper a b) (fn (a) b))\n       (type (Thunk a) (fn () a))\n       (def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b (f x))\n       (def (apply-mapper a b) ((f (Mapper a b)) (x a)) -> b (f x))\n       (def (run-thunk a) ((f (fn () a))) -> a (f))\n       (def (run-thunk-alias a) ((f (Thunk a))) -> a (f))\n       (def (combine a b c) ((f (fn (a b) c)) (x a) (y b)) -> c (f x y))\n       (def apply-nested ((f (fn ((pair Score str)) (list Score))) (p (pair Score str))) -> (list Score)\n         (f p))\n       (list\n         (apply-fn (lambda (n) (+ n 1)) 41)\n         (apply-mapper (lambda (s) (len s)) \"hello\")\n         (run-thunk (lambda () 99))\n         (run-thunk-alias (lambda () \"ok\"))\n         (combine (lambda (x y) (cons y x)) 1 \"a\")\n         (apply-nested (lambda (p) (list (car p) (+ (car p) 1))) (cons 10 \"k\")))",
                  al_list(
                    int64_t{42},
                    int64_t{5},
                    int64_t{99},
                    "ok",
                    al_cons("a", int64_t{1}),
                    al_list(int64_t{10}, int64_t{11})
                  )
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error(
                      "w2-fn-type-param-guard",
                      "(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b (f x))\n       (apply-fn 123 1)"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error(
                          "w2-fn-thunk-param-guard",
                          "(def (run-thunk a) ((f (fn () a))) -> a (f))\n       (run-thunk 123)"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-fn-type-malformed-noparen",
                              "(def f ((g (fn i64 i64))) g)\n       1",
                              "Type error:"
                            ),
                            [&]() -> AlVal {
                              return xae_check_error_msg(
                                "w2-fn-type-malformed-arity",
                                "(def f ((g (fn (i64)))) g)\n       1",
                                "Type error:"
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

/// Check malformed annotations, uniqueness, and return refinement handling.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_container_types() {
  return al_and(
    xae_check_error_msg(
      "w2-m5-nested-bang-uvec-umap",
      "(def f ((v (!vec (!map str i64)))) v) 1",
      "Type error:"
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "w2-m5-nested-bang-vec-uvec",
          "(def f ((v (vec (!vec i64)))) v) 1",
          "Type error:"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "w2-m5-nested-bang-vec-bare",
              "(def f ((v (vec !vec))) v) 1",
              "Type error:"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "w2-m5-nested-bang-let",
                  "(let (((v (vec !vec)) #(1))) v)",
                  "Type error:"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "w2-m5-nested-bang-via-alias",
                      "(type UVec (!vec i64)) (def f ((xs (list UVec))) xs) 1",
                      "Type error:"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "w2-m5-container-arg-int",
                          "(def f ((v (vec 1))) v) 1",
                          "Type error:"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-m5-container-arg-str",
                              "(def f ((xs (list \"foo\"))) xs) 1",
                              "Type error:"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "w2-m5-container-arg-values",
                                  "(def f ((v (vec values))) v) 1",
                                  "Type error:"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "w2-m5-container-arg-wild",
                                      "(def f ((xs (list _))) xs) 1",
                                      "Type error:"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "w2-m5-container-arg-nil",
                                          "(def f ((p (pair nil i64))) p) 1",
                                          "Type error:"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg("w2-m5-container-arg-t", "(def f ((v (vec t))) v) 1", "Type error:"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "w2-m5-ret-vec-bogus",
                                                  "(def f () -> (vec (Bogus)) #(1)) (f)",
                                                  "Type error:"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "w2-m5-ret-vec-bad-arity",
                                                      "(def f () -> (vec (vec i64 str)) #(1)) (f)",
                                                      "Type error:"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg(
                                                          "w2-m5-ret-pvec-bogus",
                                                          "(def f () -> (pvec (Bogus)) (pvec-empty)) (f)",
                                                          "Type error:"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "w2-m5-ret-uvec-bogus",
                                                              "(def f () -> (!vec (Bogus)) #(1)) (f)",
                                                              "Type error:"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "w2-m5-mod-ret-vec-bogus",
                                                                  "(module M (export f) (def f () -> (vec (Bogus)) #(1))) (import M) (M/f)",
                                                                  "Type error:"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_assert_run(
                                                                      "w2-m5-ret-refinement-still-works",
                                                                      "(def f ((x i64)) -> (list (= x 5)) (list x))\n       (def g () -> (vec (> (vec-len result) 0)) #(1 2))\n       (list (f 5) (vec-len (g)))",
                                                                      al_list(al_list(int64_t{5}), int64_t{2}),
                                                                      xae_make_env_ct()
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_assert_err(
                                                                          "w2-m5-ret-refinement-enforced",
                                                                          "(def f ((x i64)) -> (list (= x 5)) (list x)) (f 6)",
                                                                          xae_make_env_ct()
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return xae_check_eval(
                                                                            "w2-macro-emitted-alias",
                                                                            "(defmacro mk-alias (n ty) `(type ,n ,ty))\n       (mk-alias Score i64)\n       (def (id a) ((x a)) -> a x)\n       (def f ((s Score)) -> Score (+ (id s) 1))\n       (f 41)",
                                                                            int64_t{42}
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

/// Check macro-generated type scopes and map and pair return guards.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_macro_hygiene_and_guards() {
  return al_and(
    xae_assert_run(
      "w2-h1-tparam-named-result",
      "(struct (Box a) (val a))\n       (def (f result) ((x (Box (vec result)))) -> (Box (vec result)) x)\n       (def (g result) ((x (list result))) -> (list result) x)\n       (list (vec-ref (box-val (f (make-box #(10 20)))) 1) (car (g '(7 8))))",
      al_list(int64_t{20}, int64_t{7}),
      xae_make_env_ct()
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "w2-h1-mod-tparam-named-result",
          "(module M\n         (export Box make-box box-val f g)\n         (struct (Box a) (val a))\n         (def (f result) ((x (Box (vec result)))) -> (Box (vec result)) x)\n         (def (g result) ((x (list result))) -> (list result) x))\n       (import M)\n       (list (vec-ref (box-val (f (make-box #(3 4)))) 0) (cadr (g '(5 6))))",
          al_list(int64_t{3}, int64_t{6}),
          xae_make_env_ct()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_eval(
              "w2-h2-mod-macro-generic-def-hygiene",
              "(module M\n         (export Score helper mk-swap)\n         (type Score i64)\n         (type a str)\n         (def helper ((x i64)) -> i64 (+ x 1))\n         (defmacro mk-swap (nm)\n           `(def (,nm a b) ((p (pair a b)) (s Score)) -> (pair b Score)\n              (let (((fst a) (car p))\n                    ((snd b) (cdr p))\n                    ((n Score) (helper s)))\n                (cons snd n)))))\n       (import M :only (mk-swap))\n       (mk-swap do-swap)\n       (do-swap (cons 99 \"ok\") 41)",
              al_cons("ok", int64_t{42})
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "w2-h2-mod-macro-generic-def-alias-guard",
                  "(module M\n         (export Score helper mk-swap)\n         (type Score i64)\n         (def helper ((x i64)) -> i64 (+ x 1))\n         (defmacro mk-swap (nm)\n           `(def (,nm a b) ((p (pair a b)) (s Score)) -> (pair b Score)\n              (cons (cdr p) (helper s)))))\n       (import M :only (mk-swap))\n       (mk-swap do-swap)\n       (do-swap (cons 1 \"ok\") \"bad\")",
                  "Type error: expected i64"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "w2-m1-ret-map-bogus",
                      "(def f () -> (map (Bogus)) (map)) (f)",
                      "Type error:"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "w2-m1-ret-pair-bogus",
                          "(def f () -> (pair (Bogus)) (cons 1 2)) (f)",
                          "Type error:"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-m1-ret-umap-bogus",
                              "(def f () -> (!map (Bogus)) (map)) (f)",
                              "Type error:"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "w2-m1-mod-ret-map-bogus",
                                  "(module M (export f) (def f () -> (map (Bogus)) (map))) (import M) (M/f)",
                                  "Type error:"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_run(
                                      "w2-m1-ret-map-refinement-ok",
                                      "(def f () -> (map (> (len result) 0)) (map \"k\" 1)) (map-get (f) \"k\")",
                                      int64_t{1},
                                      xae_make_env_ct()
                                    ),
                                    [&]() -> AlVal {
                                      return xae_assert_err(
                                        "w2-m1-ret-map-refinement-enforced",
                                        "(def f () -> (map (> (len result) 0)) (map)) (f)",
                                        xae_make_env_ct()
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

/// Check top-level type scope, return predicates, and bounded alias expansion.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing_type_scope_and_expansion() {
  return al_and(
    xae_check_error_msg(
      "w2-m2-nontop-type-in-def",
      "(def f () (type Bad i64) 1) (f)",
      "Unbound symbol: type"
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "w2-m2-nontop-type-in-let",
          "(let ((x 1)) (type Bad i64) x)",
          "Unbound symbol: type"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "w2-m2-nontop-type-in-mod-def",
              "(module M (export f) (def f () (type Bad i64) 1)) (import M) (M/f)",
              "Unbound symbol: type"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "w2-m2-def-and-shadow-type-ok",
                  "(type Score i64)\n       (def type ((x Score)) -> Score (+ x 1))\n       (def f () -> (list i64)\n         (list (type 10)\n               (->> 10 type)\n               (let ((type (lambda (a b) (+ a b)))) (type 10 20))))\n       (f)",
                  al_list(int64_t{11}, int64_t{11}, int64_t{30})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_eval(
                      "w2-m2-mod-def-type-ok",
                      "(module M\n         (export type call-t)\n         (def type ((x i64)) -> i64 (+ x 1))\n         (def call-t () -> i64 (type 10)))\n       (import M)\n       (+ (M/call-t) (M/type 20))",
                      int64_t{32}
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "w2-m2-progn-struct-type-collision",
                          "(progn (struct Foo (x i64)) (type Foo str)) 1",
                          "Unbound variable: struct"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "w2-m2-progn-top-type-rej",
                              "(progn (type Score i64) (let (((x Score) 42)) x))",
                              "Unbound variable: type"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "w2-m2-progn-def-rej",
                                  "(progn 1 (progn (def f () 41))) (f)",
                                  "Unbound variable: def"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_eval(
                                      "w2-m2-progn-macro-spliced-ok",
                                      "(defmacro one () '(def f () 40)) (progn (one) (def g () 2) (progn (def h () 0))) (+ (f) (g) (h))",
                                      int64_t{42}
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "w2-m2-progn-no-macro-in-macro-program-rej",
                                          "(defmacro one () '(def f () 40)) (one) (progn (def g () 2)) (+ (f) (g))",
                                          "Unbound variable: def"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_eval(
                                              "w2-m2-progn-macro-nested-output-ok",
                                              "(defmacro two () '(progn (def f () 40) (progn (def g () 2)))) (two) (+ (f) (g))",
                                              int64_t{42}
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "w2-m2-progn-macro-spliced-priv",
                                                  "(module mb (export s b-get) (def s () 0) (def make-s (x) 1) (def b-get () (make-s 0))) (import mb)\n       (defmacro one () 1) (progn (one) (struct mb/s (x i64))) (b-get)",
                                                  "Module error: identifier cannot contain '/': mb/s"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "w2-m2-progn-import-msg",
                                                      "(progn (import macros)) 1",
                                                      "Module error: (import ...) is only allowed at top level or inside (module ...)"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg(
                                                          "w2-m3-cond-def-clause-type",
                                                          "(let ((def t)) (cond (def (let (((y UnknownType) 1)) y))))",
                                                          "Type error:"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "w2-m3-qq-vec-unquote-type",
                                                              "`#(,(let (((y UnknownType) 1)) y))",
                                                              "Type error:"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_eval(
                                                                  "w2-m3-qq-vec-generic-tparam-ok",
                                                                  "(def (f a) ((x a)) `#(,(let (((y a) x)) y))) (f 7)",
                                                                  std::vector<AlVal>{int64_t{7}}
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_assert_run(
                                                                      "w2-l1-ret-pred-f64-le-ge",
                                                                      "(def f64<= (a b) (or (f64< a b) (f64= a b)))\n       (def f64>= (a b) (or (f64> a b) (f64= a b)))\n       (def f () -> (list (f64<= (f64 1) (f64 2))) '(1))\n       (def g () -> (list (f64>= (f64 2) (f64 1))) '(2))\n       (list (car (f)) (car (g)))",
                                                                      al_list(int64_t{1}, int64_t{2}),
                                                                      xae_make_env_ct()
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_assert_err(
                                                                          "w2-l1-ret-pred-f64-le-enforced",
                                                                          "(def f64<= (a b) (or (f64< a b) (f64= a b)))\n       (def f () -> (list (f64<= (f64 3) (f64 2))) '(1))\n       (f)",
                                                                          xae_make_env_ct()
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_check_error_msg(
                                                                              "w2-alias-exp-blowup-budget",
                                                                              "(type (D0 a) (pair a a))\n       (type (D1 a) (D0 (D0 a)))\n       (type (D2 a) (D1 (D1 a)))\n       (type (D3 a) (D2 (D2 a)))\n       (type (D4 a) (D3 (D3 a)))\n       (type (D5 a) (D4 (D4 a)))\n       (def f ((x (D5 i64))) x)\n       1",
                                                                              "Type error: type alias expansion limit exceeded"
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return xae_check_eval(
                                                                                "thread-compound-head-macro-parity",
                                                                                "(defmacro add10 (x) `(+ ,x 10))\n       (defmacro get-adder (k) `(lambda (x) (+ ,k x)))\n       (list\n         (->> 1 ((lambda (a b) (add10 (+ a b))) (add10 2)))\n         (->> 10 ((get-adder 5))))",
                                                                                al_list(int64_t{23}, int64_t{15})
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

/// Verifies Wave 2 Haskell-style typing parity: generic fn tparams, scoped tparams, type aliases, cycles, modules, and fn types.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_wave2_typing() {
  return al_and(
    xae_parity_wave2_typing_type_parameters(),
    [&]() -> AlVal {
      return al_and(
        xae_parity_wave2_typing_type_aliases(),
        [&]() -> AlVal {
          return al_and(
            xae_parity_wave2_typing_modules_and_fn_types(),
            [&]() -> AlVal {
              return al_and(
                xae_parity_wave2_typing_container_types(),
                [&]() -> AlVal {
                  return al_and(
                    xae_parity_wave2_typing_macro_hygiene_and_guards(),
                    [&]() -> AlVal {
                      return xae_parity_wave2_typing_type_scope_and_expansion();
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

/// Check nullable, tuple, and future type syntax and runtime guards.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_nullable_tuple_future() {
  return al_and(
    xae_check_eval(
      "t7-opt-core",
      "(struct Pt (x i64) (y i64))\n       (struct OptBox (v (? i64)))\n       (data Maybe (Just (v i64)) Nothing)\n       (type OptInt (? i64))\n       (type OptOptInt (? OptInt))\n       (def inc-opt ((x (? i64))) -> (? i64) (if (null x) nil (+ x 1)))\n       (def get-opt2 ((x OptOptInt)) -> (? (? i64)) x)\n       (def opt-str ((s (? str))) -> (? str) s)\n       (def opt-pt ((p (? Pt))) -> (? Pt) p)\n       (def opt-adt ((m (? Maybe))) -> (? Maybe) m)\n       (def opt-list ((xs (? (list i64)))) -> (? (list i64)) xs)\n       (def opt-any ((x (? any))) -> (? any) x)\n       (def opt-bool ((b (? bool))) -> (? bool) b)\n       (list\n         (inc-opt nil)\n         (inc-opt 41)\n         (get-opt2 nil)\n         (get-opt2 9)\n         (opt-str nil)\n         (opt-str \"ok\")\n         (opt-pt nil)\n         (pt-x (opt-pt (make-pt 7 8)))\n         (opt-adt nil)\n         (just-v (opt-adt (Just 5)))\n         (opt-list nil)\n         (opt-list '(1 2))\n         (opt-any \"anything\")\n         (opt-bool nil)\n         (optbox-v (make-optbox nil))\n         (optbox-v (make-optbox 99)))",
      al_list(
        nullptr,
        int64_t{42},
        nullptr,
        int64_t{9},
        nullptr,
        "ok",
        nullptr,
        int64_t{7},
        nullptr,
        int64_t{5},
        nullptr,
        al_list(int64_t{1}, int64_t{2}),
        "anything",
        nullptr,
        nullptr,
        int64_t{99}
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error("t7-opt-param-guard", "(def f ((x (? i64))) -> (? i64) x) (f \"bad\")"),
        [&]() -> AlVal {
          return al_and(
            xae_check_error("t7-opt-ret-guard", "(def f (x) -> (? str) x) (f 123)"),
            [&]() -> AlVal {
              return al_and(
                xae_check_error(
                  "t7-opt-struct-field-guard",
                  "(struct OptBox (v (? i64))) (make-optbox \"bad\")"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error(
                      "t7-opt-struct-ref-guard",
                      "(struct Pt (x i64)) (def f ((p (? Pt))) p) (f 42)"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg("t7-opt-bare-rejected", "(def f ((x ?)) x) 1", "Type error:"),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "t7-opt-arity-rejected",
                              "(def f ((x (? i64 str))) x) 1",
                              "Type error:"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t7-opt-nested-bang-rejected",
                                  "(def f ((x (? !vec))) x) 1",
                                  "Type error:"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_eval(
                                      "t7-tuple-core",
                                      "(type Pair2 (tuple i64 str))\n       (struct WrapT (t (tuple i64 str bool)))\n       (def mk-t ((n i64) (s str)) -> Pair2 (vec n s))\n       (def fst-t ((t (tuple i64 str))) -> i64 (vec-ref t 0))\n       (def opt-t ((t (? (tuple i64 str)))) -> (? (tuple i64 str)) t)\n       (let ((p (mk-t 10 \"hi\"))\n             (w (make-wrapt (vec 1 \"a\" t))))\n         (list (fst-t p) (vec-ref (wrapt-t w) 1) (opt-t nil) (vec-len (opt-t p))))",
                                      al_list(int64_t{10}, "a", nullptr, int64_t{2})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error(
                                          "t7-tuple-wrong-len-param",
                                          "(def f ((t (tuple i64 str))) t) (f #(1 2 3))"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error(
                                              "t7-tuple-non-vec-param",
                                              "(def f ((t (tuple i64 str))) t) (f '(1 \"a\"))"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error("t7-tuple-wrong-len-ret", "(def f () -> (tuple i64 str) #(1)) (f)"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "t7-tuple-empty-rejected",
                                                      "(def f ((t (tuple))) t) 1",
                                                      "Type error:"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg("t7-tuple-bare-rejected", "(def f ((t tuple)) t) 1", "Type error:"),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "t7-tuple-nested-bang-rejected",
                                                              "(def f ((t (tuple !vec i64))) t) 1",
                                                              "Type error:"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_eval(
                                                                  "t7-future-core",
                                                                  "(type IntFut (future i64))\n       (def mk-fut ((x i64)) -> (future i64) (future (+ x 1)))\n       (def run-fut ((f IntFut)) -> i64 (force f))\n       (def run-bare ((f future)) -> i64 (force f))\n       (def opt-fut ((f (? (future i64)))) -> (? i64) (if (null f) nil (force f)))\n       (list (run-fut (mk-fut 41)) (run-bare (future 7)) (opt-fut nil) (opt-fut (future 9)))",
                                                                  al_list(int64_t{42}, int64_t{7}, nullptr, int64_t{9})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error(
                                                                      "t7-future-param-guard-int",
                                                                      "(def f ((x (future i64))) (force x)) (f 42)"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_error(
                                                                          "t7-future-param-guard-clo",
                                                                          "(def f ((x future)) (force x)) (f (lambda () 42))"
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_check_error("t7-future-ret-guard", "(def f () -> (future i64) 42) (f)"),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xae_check_error_msg(
                                                                                  "t7-future-arity-rejected",
                                                                                  "(def f ((x (future i64 str))) x) 1",
                                                                                  "Type error:"
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return xae_check_error_msg(
                                                                                    "t7-future-nested-bang-rejected",
                                                                                    "(def f ((x (future !vec))) x) 1",
                                                                                    "Type error:"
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

/// Check effect-polymorphic defs and validate effect arguments in signatures.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_effects() {
  return al_and(
    xae_check_eval(
      "t7-eff-poly-and-fn-eff",
      "(type (PureFn a b) (fn (a) b !pure))\n       (type (EmptyEffFn a b) (fn (a) b ()))\n       (type (IoFn a b) (fn (a) b !io))\n       (def (apply-eff a b !e) ((f (fn (a) b !e)) (x a)) -> b !e (f x))\n       (def (apply-io-eff a b !e) ((f (fn (a) b (!io !e))) (x a)) -> b (!io !e) (f x))\n       (def (run-only-eff !e) ((f (fn () i64 !e))) -> i64 !e (f))\n       (def (use-pure a b) ((f (PureFn a b)) (g (EmptyEffFn a b)) (x a)) -> (pair b b) (cons (f x) (g x)))\n       (module M\n         (export Box make-box box-v map-box)\n         (struct (Box a) (v a))\n         (def (map-box a b !e) ((bx (Box a)) (f (fn (a) b !e))) -> (Box b) !e\n           (make-box (f (box-v bx)))))\n       (import M :as m)\n       (list\n         (apply-eff (lambda ((n i64)) -> i64 (+ n 1)) 41)\n         (apply-io-eff (lambda ((n i64)) -> i64 (* n 2)) 21)\n         (run-only-eff (lambda () -> i64 99))\n         (use-pure (lambda (x) (+ x 1)) (lambda (x) (+ x 2)) 10)\n         (m/box-v (m/map-box (m/make-box 5) (lambda ((k i64)) -> i64 (* k 3)))))",
      al_list(
        int64_t{42},
        int64_t{42},
        int64_t{99},
        al_cons(int64_t{11}, int64_t{12}),
        int64_t{15}
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "t7-undeclared-eff-in-fn",
          "(def (f a) ((g (fn (a) a !e)) (x a)) -> a (g x)) 1",
          "Type error:"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t7-undeclared-eff-in-cap",
              "(def (f a) ((x a)) -> a !e x) 1",
              "Unknown capability annotation:"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t7-eff-param-builtin-cap-rejected",
                  "(def (f !io) (x) x) 1",
                  "Type error:"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t7-eff-param-pure-rejected",
                      "(def (f !pure) (x) x) 1",
                      "Type error:"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t7-eff-param-dup-rejected",
                          "(def (f !e !E) (x) x) 1",
                          "Type error:"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_eval(
                              "t9b-eff-param-headers-accepted",
                              "(struct (S !e) (x i64))\n       (data (D !e) (Mk (x i64)))\n       (type (TA !e) i64)\n       (def f ((s (S !io)) (d (D !pure)) (n (TA !io))) -> i64 (+ (s-x s) (+ (mk-x d) n)))\n       (f (make-s 2) (Mk 1) 39)",
                              int64_t{42}
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t7-fn-bad-eff-spec-rejected",
                                  "(def f ((g (fn (i64) i64 io))) g) 1",
                                  "Type error:"
                                ),
                                [&]() -> AlVal {
                                  return xae_check_error_msg(
                                    "t7-fn-pure-in-eff-list-rejected",
                                    "(def f ((g (fn (i64) i64 (!pure)))) g) 1",
                                    "Type error:"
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

/// Check typed lambda and multi-value binders, including nested and generic scopes.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_typed_binders() {
  return al_and(
    xae_check_eval(
      "t7-typed-lambda-core",
      "(type Score i64)\n       (module LM\n         (export Pt make-pt pt-x mk-adder)\n         (struct Pt (x i64))\n         (def mk-adder () -> (fn (Pt) Pt)\n           (lambda ((p Pt)) -> Pt (make-pt (+ (pt-x p) 1)))))\n       (import LM :as lm)\n       (def (wrap-lam a !e) ((x a) (f (fn (a) a !e))) -> a !e\n         (let ((g (lambda ((y a)) -> a (f y))))\n           (g x)))\n       (let* ((f1 (lambda ((x Score) y) -> Score (+ x y)))\n              (f2 (lambda ((x i64)) -> (values i64 str) (values (+ x 1) \"ok\")))\n              (f3 (lambda ((x (? i64))) -> (? i64) x))\n              (adder (lm/mk-adder)))\n         (bind ((a i64) (b str)) (f2 41)\n           (list (f1 10 20) a b (f3 nil) (f3 7) (lm/pt-x (adder (lm/make-pt 9)))\n                 (wrap-lam 5 (lambda ((n i64)) -> i64 (* n 4))))))",
      al_list(int64_t{30}, int64_t{42}, "ok", nullptr, int64_t{7}, int64_t{10}, int64_t{20})
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "t7-typed-lambda-param-guard",
          "(let ((f (lambda ((x i64)) -> i64 (+ x 1)))) (f \"bad\"))",
          "Type error: lambda parameter x failed runtime type check"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t7-typed-lambda-ret-guard",
              "(let ((f (lambda (x) -> i64 x))) (f \"bad\"))",
              "Type error: expected i64, got string"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error(
                  "t7-typed-lambda-tuple-guard",
                  "(let ((f (lambda ((t (tuple i64 str))) (vec-ref t 0)))) (f #(1)))"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t7-typed-lambda-bang-param-rejected",
                      "(lambda ((v !vec)) v)",
                      "Type error: uniqueness annotation ! is not supported in lambda/bind"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t7-typed-lambda-bang-uvec-param-rejected",
                          "(lambda ((v (!vec i64))) v)",
                          "Type error: uniqueness annotation ! is not supported in lambda/bind"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "t7-typed-lambda-bang-ret-rejected",
                              "(lambda (v) -> !vec v)",
                              "Type error: uniqueness annotation ! is not supported in lambda/bind"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t7-typed-lambda-bang-alias-rejected",
                                  "(type UV (!vec i64)) (lambda ((v UV)) v)",
                                  "Type error: uniqueness annotation ! is not supported in lambda/bind"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "t7-typed-lambda-empty-body-after-arrow",
                                      "(lambda ((x i64)) -> i64)",
                                      "lambda -> requires return type and body"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "t7-typed-lambda-dup-param",
                                          "(lambda ((x i64) (X str)) x)",
                                          "Duplicate parameter"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error("t7-typed-lambda-malformed-param", "(lambda ((x i64 extra)) x)"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "t7-typed-lambda-unknown-type",
                                                  "(lambda ((x UnknownT)) x)",
                                                  "Type error:"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_eval(
                                                      "t7-typed-bind-core",
                                                      "(module BM\n         (export PairBox make-pairbox pairbox-a run-bm)\n         (struct PairBox (a i64))\n         (def run-bm () -> (tuple i64 str)\n           (bind ((p PairBox) (s str)) (values (make-pairbox 11) \"hi\")\n             (mv-let ((n i64) tag) (values (pairbox-a p) s)\n               (vec n tag)))))\n       (import BM :as bm)\n       (def (swap-mv a b) ((x a) (y b)) -> (pair b a)\n         (bind ((u a) (v b)) (values x y)\n           (cons v u)))\n       (list (bm/run-bm) (swap-mv 1 \"z\"))",
                                                      al_list(std::vector<AlVal>{int64_t{11}, "hi"}, al_cons("z", int64_t{1}))
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg(
                                                          "t7-typed-bind-bang-rejected",
                                                          "(bind ((v !vec)) (values #(1)) v)",
                                                          "Type error: uniqueness annotation ! is not supported in lambda/bind"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "t7-typed-mvlet-bang-uvec-rejected",
                                                              "(mv-let ((v (!vec i64))) (values #(1)) v)",
                                                              "Type error: uniqueness annotation ! is not supported in lambda/bind"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "t7-typed-bind-bang-alias-rejected",
                                                                  "(type UV (!vec i64)) (bind ((v UV)) (values #(1)) v)",
                                                                  "Type error: uniqueness annotation ! is not supported in lambda/bind"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error_msg(
                                                                      "t7-typed-bind-dup-var",
                                                                      "(bind ((a i64) (A str)) (values 1 \"x\") a)",
                                                                      "Duplicate variable"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_error("t7-typed-bind-malformed", "(bind ((a)) (values 1) a)"),
                                                                        [&]() -> AlVal {
                                                                          return xae_check_error_msg(
                                                                            "t7-typed-bind-unknown-type",
                                                                            "(bind ((a UnknownT)) (values 1) a)",
                                                                            "Type error:"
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

/// Check type-name shadowing and multi-value return guards.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_typed_return_regressions() {
  return al_and(
    xae_check_eval(
      "t7-adv-mod-4param-fn-starting-with-fn",
      "(module M\n         (export Pt make-pt pt-x call4 mk)\n         (struct Pt (x i64))\n         (def (call4 !e) ((f (fn (fn i64 i64 Pt) i64 !e)) (g fn) (a i64) (b i64) (p Pt)) -> i64 !e\n           (f g a b p))\n         (defmacro mk ()\n           `(lambda ((f (fn (fn i64 i64 Pt) i64)) (g fn) (a i64) (b i64) (p Pt)) -> i64\n              (f g a b p))))\n       (import M :as m)\n       (let ((h (m/mk)))\n         (list\n           (m/call4 (lambda (g a b p) (+ a b (m/pt-x p))) (lambda (x) x) 10 20 (m/make-pt 12))\n           (h (lambda (g a b p) (+ a b (m/pt-x p))) (lambda (x) x) 1 2 (m/make-pt 3))))",
      al_list(int64_t{42}, int64_t{6})
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t7-adv-user-type-named-result",
          "(data Result (Ok (v i64)) Err)\n       (def f ((x i64)) -> (? Result) (if (> x 0) (Ok x) nil))\n       (def g ((x i64)) -> (tuple Result) (vec (Ok x)))\n       (def h ((x i64)) -> (future Result) (future (Ok x)))\n       (module RM\n         (export Result make-result result-v mk)\n         (struct Result (v i64))\n         (def mk ((x i64)) -> (? Result) (if (> x 0) (make-result x) nil)))\n       (import RM :as rm)\n       (list (f 0) (ok-v (f 42)) (ok-v (vec-ref (g 7) 0)) (ok-v (force (h 9))) (rm/result-v (rm/mk 11)))",
          al_list(nullptr, int64_t{42}, int64_t{7}, int64_t{9}, int64_t{11}),
          xae_make_env_ct()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_eval(
              "t7-adv-macro-named-tuple-in-ret-type",
              "(defmacro tuple (&rest xs) `(vec ,@xs))\n       (def f () -> (? (tuple i64 str)) (tuple 1 \"a\"))\n       (vec-ref (f) 0)",
              int64_t{1}
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t7-h1-lam-mv-ret-slot0",
                  "(def mk (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk \"bad\" 123) a)",
                  "Type error: lambda return slot 0 failed runtime type check"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t7-h1-lam-mv-ret-slot1",
                      "(def mk (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk 42 123) a)",
                      "Type error: lambda return slot 1 failed runtime type check"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t7-h1-lam-mv-ret-missing-slot",
                          "(def mk (x) (funcall (lambda () -> (values i64 str) x)))\n       (bind (a b) (mk 42) a)",
                          "Type error: lambda return slot 1 failed runtime type check"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "t7-h1-lam-mv-1slot-bad",
                              "(def mk (x) (funcall (lambda () -> (values i64) x)))\n       (mk \"bad\")",
                              "Type error: expected i64, got string"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t7-h1-lam-mv-tail-in-def",
                                  "(def f (x y) -> i64 (funcall (lambda () -> (values i64 str) (values x y))))\n       (f 42 123)",
                                  "Type error: lambda return slot 1 failed runtime type check"
                                ),
                                [&]() -> AlVal {
                                  return xae_check_eval(
                                    "t7-h1-lam-mv-ret-ok-and-def-no-mv-guard",
                                    "(def mk-ok (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (def mk-opt (x) (funcall (lambda () -> (values i64 (? str)) x)))\n       (def mk-1 (x) (funcall (lambda () -> (values i64) x)))\n       (def mk-def (x y) -> (values i64 str) (values x y))\n       (def tail-ok (x y) -> i64 (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk-ok 42 \"ok\")\n         (bind (c d) (mk-opt 7)\n           (bind (e f) (mk-def \"raw\" 99)\n             (list a b c d (mk-1 11) e f (tail-ok 5 \"z\")))))",
                                    al_list(
                                      int64_t{42},
                                      "ok",
                                      int64_t{7},
                                      nullptr,
                                      int64_t{11},
                                      "raw",
                                      int64_t{99},
                                      int64_t{5}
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
          );
        }
      );
    }
  );
}

/// Check forged raw representations, tuples, and nullable i64 overflow.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_typed_representation_guards() {
  return al_and(
    xae_check_error_msg(
      "t7-h2-raw-i64-forged-str",
      "(struct Pt (x i64) (y i64))\n       (def f ((p Pt)) -> i64 42)\n       (f (vec '__struct_pt \"bad\" 2))",
      "Runtime type error"
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "t7-h2-raw-i64-forged-ovf",
          "(struct Pt (x i64) (y i64))\n       (def f ((p Pt)) -> i64 42)\n       (f (vec '__struct_pt 99999999999999999999 2))",
          "Runtime type error"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t7-h2-raw-i64-opt-forged",
              "(struct Pt (x i64) (y i64))\n       (def f ((p (? Pt))) -> i64 42)\n       (f (vec '__struct_pt '(1) 2))",
              "Runtime type error"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t7-h2-raw-f64-forged-int",
                  "(struct V2 (x f64) (y f64))\n       (def f ((v V2)) -> i64 42)\n       (f (vec '__struct_v2 1 2))",
                  "Runtime type error"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t7-h2-tup-rejects-raw-i64-struct",
                      "(struct Pt (x i64) (y i64))\n       (def f ((t (tuple any any any))) -> i64 (vec-len t))\n       (f (make-pt 1 2))",
                      "Runtime type error"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t7-h2-tup-rejects-raw-f64-struct",
                          "(struct V2 (x f64) (y f64))\n       (def f ((t (tuple any any any))) -> i64 (vec-len t))\n       (f (make-v2 1.0 2.0))",
                          "Runtime type error"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_eval(
                              "t7-h2-raw-struct-and-tup-valid",
                              "(struct Pt (x i64) (y i64))\n       (struct V2 (x f64) (y f64))\n       (struct Boxed (s str) (n i64))\n       (def fp ((p Pt)) -> i64 (pt-y p))\n       (def fv ((v V2)) -> f64 (v2-x v))\n       (def ft ((t (tuple any any any))) -> i64 (vec-len t))\n       (list (fp (make-pt 2000000000000000000 7))\n             (f64->int (fv (make-v2 3.0 4.0)))\n             (ft (vec 'tag 1 2))\n             (ft (make-boxed \"a\" 1)))",
                              al_list(int64_t{7}, int64_t{3}, int64_t{3}, int64_t{3})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t7-l2-opt-i64-param-bigint-ovf",
                                  "(def f ((x (? i64))) -> (? i64) x)\n       (f 2000000000000000000)",
                                  "Runtime type error"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "t7-l2-opt-i64-ret-bigint-ovf",
                                      "(def f (x) -> (? i64) x)\n       (f 2000000000000000000)",
                                      "i64 overflow:"
                                    ),
                                    [&]() -> AlVal {
                                      return xae_check_error_msg(
                                        "t7-l2-opt-i64-param-non-int",
                                        "(def f ((x (? i64))) -> (? i64) x)\n       (f \"bad\")",
                                        "Runtime type error"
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

/// Check raw and boxed struct parity, including actor round-trips.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_raw_structs() {
  return al_and(
    xae_check_eval(
      "t7-m3-raw-vs-boxed-both-directions",
      "(struct Pt (x i64) (y i64))\n       (struct FPt (x f64) (y f64))\n       (struct Pt1 (x i64))\n       (struct Pt4 (a i64) (b i64) (c i64) (d i64))\n       (def take-pt ((p Pt)) -> i64 (Pt-x p))\n       (def take-fpt ((p FPt)) -> f64 (FPt-x p))\n       (def take-tup3 ((t (tuple any any any))) -> i64 99)\n       (def take-opt-pt ((p (? Pt))) -> i64 (if (null p) -1 (Pt-x p)))\n       (def ok-val (th) !try\n         (let ((r (xa-try th)))\n           (if (and (vecp r) (eq (at r 0) 'ok)) (list 'ok (at r 1)) 'err)))\n       (let* ((rp (make-Pt 1 2))\n              (rfp (make-FPt 1.0 2.0))\n              (fp (vec '__struct_Pt 1 2))\n              (ffp (vec '__struct_FPt 1.0 2.0))\n              (rp2 (Pt-with-x rp 10))\n              (rfp2 (FPt-with-x rfp 10.0))\n              (vs-keep (vec-set rp 1 77))\n              (vs-prom0 (vec-set rp 0 '__struct_Pt))\n              (vs-proms (vec-set rp 1 \"hi\"))\n              (vs-fkeep (vec-set rfp 1 77.0))\n              (vs-fprom (vec-set rfp 1 5))\n              (f-lam-pt (lambda ((p Pt)) -> i64 (Pt-x p)))\n              (f-lam-tup3 (lambda ((t (tuple any any any))) -> i64 99))\n              (m1 (put (map) rp 'from-rp))\n              (m2 (put (map) fp 'from-fp)))\n         (list\n           ;; Forge rejection & real acceptance\n           (ok-val (lambda () (take-pt fp)))\n           (ok-val (lambda () (take-fpt ffp)))\n           (ok-val (lambda () (take-tup3 fp)))\n           (ok-val (lambda () (take-tup3 ffp)))\n           (ok-val (lambda () (take-pt rp)))\n           (ok-val (lambda () (take-tup3 rp)))\n           (ok-val (lambda () (take-tup3 rfp)))\n           (ok-val (lambda () (take-opt-pt fp)))\n           (ok-val (lambda () (take-opt-pt rp)))\n           (ok-val (lambda () (Pt-x fp)))\n           (ok-val (lambda () (FPt-x ffp)))\n           (ok-val (lambda () (Pt-with-x fp 10)))\n           (ok-val (lambda () (FPt-with-x ffp 10.0)))\n           ;; Updaters stay raw\n           (ok-val (lambda () (take-pt rp2)))\n           (ok-val (lambda () (take-tup3 rp2)))\n           (ok-val (lambda () (take-tup3 rfp2)))\n           ;; vec-set preserves on representable field write and promotes on slot-0 / non-representable write\n           (ok-val (lambda () (take-pt vs-keep)))\n           (ok-val (lambda () (take-tup3 vs-keep)))\n           (ok-val (lambda () (take-tup3 vs-prom0)))\n           (ok-val (lambda () (take-pt vs-prom0)))\n           (ok-val (lambda () (take-tup3 vs-proms)))\n           (ok-val (lambda () (take-pt vs-proms)))\n           (ok-val (lambda () (take-tup3 vs-fkeep)))\n           (ok-val (lambda () (take-tup3 vs-fprom)))\n           (ok-val (lambda () (take-fpt vs-fprom)))\n           ;; Typed lambda\n           (ok-val (lambda () (f-lam-pt rp)))\n           (ok-val (lambda () (f-lam-pt fp)))\n           (ok-val (lambda () (f-lam-tup3 rp)))\n           (ok-val (lambda () (f-lam-tup3 fp)))\n           ;; Vector interop, lengths (1/2/4 fields), elt, equal, format-sexp/str, predicates, match, pmap-vec/pfold, maps\n           (vecp rp) (vec-len rp) (len rp) (vec-len (make-Pt1 9)) (vec-len (make-Pt4 1 2 3 4))\n           (length rp) (length (make-Pt1 9)) (length (make-Pt4 1 2 3 4)) (elt rp 0) (elt (make-Pt4 1 2 3 4) 0)\n           (vec-ref rp 0) (vec-ref rp 1) (at rp -1) (vec-get-or rp 2 -1)\n           (equal rp fp) (equal fp rp) (equal rfp ffp) (equal (list rp) (list fp))\n           (format-sexp rp) (str rp)\n           (Pt-p rp) (Pt-p fp) (FPt-p rfp) (FPt-p ffp)\n           (match rp ((Pt x y) (+ x y)) (_ -1))\n           (match fp ((Pt x y) (+ x y)) (_ -1))\n           (ok-val (lambda () (pmap-vec (lambda (x) (str x)) rp)))\n           (ok-val (lambda () (pfold (lambda (a b) (cat a b)) (lambda (x) (str x)) \"\" rp)))\n           (get m1 (make-Pt 1 2)) (get m1 fp) (get m2 rp)\n           (ok-val (lambda () (take-pt (car (map-keys m1)))))))",
      al_list(
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{99}),
        al_list(al_sym("ok"), int64_t{99}),
        al_list(al_sym("ok"), int64_t{1}),
        al_sym("err"),
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{1}),
        al_sym("err"),
        al_sym("err"),
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{10}),
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{77}),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{99}),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{99}),
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{99}),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{1}),
        al_sym("err"),
        al_sym("err"),
        al_list(al_sym("ok"), int64_t{99}),
        true,
        int64_t{3},
        int64_t{3},
        int64_t{2},
        int64_t{5},
        int64_t{3},
        int64_t{2},
        int64_t{5},
        nullptr,
        nullptr,
        al_sym("__struct_pt"),
        int64_t{1},
        int64_t{2},
        int64_t{2},
        true,
        true,
        true,
        true,
        "#(__struct_pt 1 2)",
        "#(__struct_pt 1 2)",
        true,
        nullptr,
        true,
        nullptr,
        int64_t{3},
        int64_t{-1},
        al_sym("err"),
        al_sym("err"),
        al_sym("from-rp"),
        al_sym("from-rp"),
        al_sym("from-fp"),
        al_list(al_sym("ok"), int64_t{1})
      )
    ),
    [&]() -> AlVal {
      return xae_check_eval(
        "t7-m3-raw-struct-actor-roundtrip",
        "(struct Pt (x i64) (y i64))\n       (def take-pt ((p Pt)) -> i64 (Pt-x p))\n       (def take-tup3 ((t (tuple any any any))) -> i64 99)\n       (def echo (dst p) !actors (send dst p))\n       (let* ((rp (make-Pt 41 42))\n              (me (self))\n              (_c (spawn echo (list me rp)))\n              (got (recv))\n              (r-tup (xa-try (lambda () (take-tup3 got)))))\n         (list (take-pt got) (at r-tup 0)))",
        al_list(int64_t{41}, al_sym("err"))
      );
    }
  );
}

/// Check evaluator regressions in equality, actor messaging, and value guards.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_wave8_eval() {
  return al_and(
    (xae_mac_mgid_loop("__mg_1152921504606846975_x", int64_t{5}, int64_t{26}, int64_t{0}) == int64_t{1152921504606846975LL}),
    [&]() -> AlVal {
      return al_and(
        (xae_mac_mgid_loop("__mg_1152921504606846976_x", int64_t{5}, int64_t{26}, int64_t{0}) == int64_t{-1}),
        [&]() -> AlVal {
          return al_and(
            (xae_mac_parse_mg_id(
              "__mg_99999999999999999999999999_x",
              int64_t{5},
              int64_t{33},
              int64_t{0}
            ) == int64_t{-1}),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "w8-eval1-deep-list-equal",
                  "(def mk (n acc) (if (= n 0) acc (mk (- n 1) (cons 1 acc))))\n       (equal (mk 600 nil) (mk 600 nil))",
                  true
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_eval(
                      "w8-eval2-nan-map-raw-send",
                      "(struct Pt (x i64) (y i64))\n       (let ((m (put (map) (f64/ 0.0 0.0) (make-Pt 1 2))))\n         (send (self) m)\n         (let ((got (recv)))\n           (list (len got) (mapp got) (vecp got) (equal got got))))",
                      al_list(int64_t{1}, true, nullptr, nullptr)
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error(
                          "w8-eval2-nan-map-fpt-closure-send",
                          "(struct FPt (x f64) (y f64))\n       (let ((m (put (map) (make-FPt (f64/ 0.0 0.0) 1.0) (lambda (x) x))))\n         (send (self) m))"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error(
                              "w8-eval2-nan-map-merge-closure-send",
                              "(let* ((m0 (put (map) (f64/ 0.0 0.0) (lambda (x) x)))\n              (m1 (map-merge (map) m0)))\n         (send (self) m1))"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_eval(
                                  "w8-eval3-raw-length",
                                  "(struct P1 (a i64))\n       (struct P4 (a i64) (b i64) (c i64) (d i64))\n       (struct F4 (a f64) (b f64) (c f64) (d f64))\n       (list (length (make-P1 1))\n             (length (make-P4 1 2 3 4))\n             (length (make-F4 1.0 2.0 3.0 4.0)))",
                                  al_list(int64_t{2}, int64_t{5}, int64_t{5})
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_eval(
                                      "w8-eval4-lam-def-mv-trunc",
                                      "(def (wrap a) ((x a))\n         (let ((f (lambda () -> a (values x 99))))\n           (bind (u v) (f) (list u v))))\n       (def d1 () -> (values i64) (values 10 20))\n       (def d2 () -> (values any) (values 10 20))\n       (let ((l-any (lambda () -> any (values 10 20)))\n             (l-bool (lambda () -> bool (values 10 20)))\n             (l-opt (lambda () -> (? any) (values 10 20)))\n             (l-mv1 (lambda () -> (values i64 str) (values 10 \"hi\" 30)))\n             (l-mv2 (lambda () -> (values i64 any) (values 10 20 30)))\n             (l-mv-triv (lambda () -> (values any any) (values 10 20 30))))\n         (list\n           (bind (a b) (l-any) (list a b))\n           (bind (a b) (l-bool) (list a b))\n           (bind (a b) (l-opt) (list a b))\n           (wrap 42)\n           (bind (a b c) (l-mv1) (list a b c))\n           (bind (a b c) (l-mv2) (list a b c))\n           (bind (a b c) (l-mv-triv) (list a b c))\n           (bind (a b) (d1) (list a b))\n           (bind (a b) (d2) (list a b))))",
                                      al_list(
                                        al_list(int64_t{10}, nullptr),
                                        al_list(int64_t{10}, nullptr),
                                        al_list(int64_t{10}, nullptr),
                                        al_list(int64_t{42}, nullptr),
                                        al_list(int64_t{10}, "hi", nullptr),
                                        al_list(int64_t{10}, int64_t{20}, nullptr),
                                        al_list(int64_t{10}, int64_t{20}, int64_t{30}),
                                        al_list(int64_t{10}, nullptr),
                                        al_list(int64_t{10}, nullptr)
                                      )
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_eval(
                                          "w8-eval4-lam-mv-nonl-err",
                                          "(let ((f (lambda () -> (values i64 str) (values 10 20))))\n         (xa-try (lambda () (f))))",
                                          std::vector<AlVal>{
                                            al_sym("err"),
                                            "Type error: lambda return slot 1 failed runtime type check",
                                          }
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "w8-eval5-host-err-caught",
                                              "(f64->int (f64/ 0.0 0.0))",
                                              "f64->int:"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_eval(
                                                  "w8-eval6-elt-raw-struct",
                                                  "(struct Pt (x i64) (y i64))\n       (let ((p (make-Pt 10 20)))\n         (list (elt p 0) (elt p 1) (elt p 2)))",
                                                  al_list(nullptr, nullptr, nullptr)
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_eval(
                                                      "w8-eval8-case-vec-datum",
                                                      "(list\n         (case #(1 2) (#(1 2) 'hit-vec) (else 'miss-vec))\n         (case '__xa_vec_lit (#(1 2) 'hit-sym) (else 'miss-sym))\n         (case 1 (#(1 2) 'hit-1) (else 'miss-1))\n         (case #(1 2) ((#(1 2)) 'hit-nested) (else 'miss-nested)))",
                                                      al_list(al_sym("miss-vec"), al_sym("hit-sym"), al_sym("hit-1"), al_sym("hit-nested"))
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_eval(
                                                          "w8-eval9-dag-send-raw",
                                                          "(struct Pt (x i64) (y i64))\n       (def mk-dag (n leaf)\n         (if (= n 0) leaf\n           (let ((s (mk-dag (- n 1) leaf))) (cons s s))))\n       (def walk (n x)\n         (if (= n 0) x (walk (- n 1) (car x))))\n       (let ((d (mk-dag 20 (make-Pt 7 8))))\n         (send (self) d)\n         (Pt-x (walk 20 (recv))))",
                                                          int64_t{7}
                                                        ),
                                                        [&]() -> AlVal {
                                                          return xae_check_eval(
                                                            "w8-eval10-adt-pred-forged-len",
                                                            "(data MyT (MkA (x i64)) (MkB (x i64) (y i64)))\n       (let* ((a (MkA 1))\n              (bad (vec (vec-ref a 0) 1 2 3)))\n         (list (MyT-p a) (MyT-p bad)))",
                                                            al_list(true, true)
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
        }
      );
    }
  );
}

/// Check deep wire data, typed actors, and equality and return guard boundaries.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_wave8_review() {
  return al_and(
    xae_check_eval(
      "w8-rev1-wire-pack-50k-iterative",
      "(struct Pt (x i64) (y i64))\n       (def mk-list (n acc) (if (= n 0) acc (mk-list (- n 1) (cons 1 acc))))\n       (let ((d (cons (make-Pt 9 10) (mk-list 50000 nil))))\n         (send (self) d)\n         (let ((r (recv))) (list (Pt-x (car r)) (len (cdr r)))))",
      al_list(int64_t{9}, int64_t{50000})
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_eval(
          "w8-spot-h1-spawn-typed-lambda",
          "(let ((me (self)))\n         (spawn (lambda ((x i64)) -> i64 (send me (+ x 1)) (+ x 1)) (list 41))\n         (recv))",
          int64_t{42}
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_eval(
              "w8-spot-h2-nan-map-struct-pred",
              "(struct Box (x any) (y any))\n       (def id (x) x)\n       (list (Box-p (id (put (map) (f64/ 0.0 0.0) 1)))\n             (Box-p (id (put (map) 1 (f64/ 0.0 0.0)))))",
              al_list(nullptr, nullptr)
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_eval(
                  "w8-rev2-dag-behind-1024-nodes",
                  "(struct Pt (x i64) (y i64))\n       (def mk-list (n acc) (if (= n 0) acc (mk-list (- n 1) (cons 1 acc))))\n       (def mk-dag (n leaf) (if (= n 0) leaf (let ((s (mk-dag (- n 1) leaf))) (cons s s))))\n       (def walk (n x) (if (= n 0) x (walk (- n 1) (car x))))\n       (let ((d (cons (mk-list 1100 nil) (mk-dag 20 (make-Pt 7 8))))\n             (nan-key (cons (mk-list 1100 nil) (mk-dag 22 1)))\n             (raw-key (cons (mk-list 1100 nil) (mk-dag 22 (make-Pt 1 2)))))\n         (send (self) d)\n         (list (Pt-x (walk 20 (cdr (recv))))\n               (get (put (map) nan-key 99) nan-key)\n               (len (map-keys (put (put (map) raw-key 10) (list 1) 20)))))",
                  al_list(int64_t{7}, int64_t{99}, int64_t{2})
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_eval(
                      "w8-rev3-lam-vs-def-ret-wording",
                      "(def id (x) x)\n       (def d-v1 () -> (values i64) (id \"bad\"))\n       (def d-1 () -> i64 (id \"bad\"))\n       (let ((l-1 (id (lambda () -> i64 (id \"bad\"))))\n             (l-v1 (id (lambda () -> (values i64) (id \"bad\"))))\n             (l-v2 (id (lambda () -> (values i64 str) (values (id \"bad\") (id 99)))))\n             (l-mv (id (lambda () -> (values i64) (funcall (id (lambda () (values \"bad\" 20))))))))\n         (list\n           (xa-try (lambda () (funcall (id d-v1))))\n           (xa-try (lambda () (funcall (id d-1))))\n           (xa-try (lambda () (funcall l-1)))\n           (xa-try (lambda () (funcall l-v1)))\n           (xa-try (lambda () (funcall l-v2)))\n           (xa-try (lambda () (funcall l-mv)))))",
                      al_list(
                        std::vector<AlVal>{al_sym("ok"), "bad"},
                        std::vector<AlVal>{al_sym("err"), "Type error: expected i64, got string\n"},
                        std::vector<AlVal>{al_sym("err"), "Type error: expected i64, got string\n"},
                        std::vector<AlVal>{al_sym("err"), "Type error: expected i64, got string\n"},
                        std::vector<AlVal>{
                          al_sym("err"),
                          "Type error: lambda return slot 0 failed runtime type check",
                        },
                        std::vector<AlVal>{al_sym("err"), "Type error: expected i64, got string\n"}
                      )
                    ),
                    [&]() -> AlVal {
                      return xae_check_eval(
                        "w8-rev4-equal-depth-512-boundary",
                        "(def mk-car (n acc) (if (= n 0) acc (mk-car (- n 1) (cons acc nil))))\n       (def mk-vec (n acc) (if (= n 0) acc (mk-vec (- n 1) (vec acc))))\n       (def eq-car (n) (at (xa-try (lambda () (equal (mk-car n 1) (mk-car n 1)))) 0))\n       (def eq-vec (n) (at (xa-try (lambda () (equal (mk-vec n 1) (mk-vec n 1)))) 0))\n       (list (eq-car 511) (eq-car 512) (eq-car 513)\n             (eq-vec 511) (eq-vec 512) (eq-vec 513))",
                        al_list(
                          al_sym("ok"),
                          al_sym("ok"),
                          al_sym("err"),
                          al_sym("ok"),
                          al_sym("ok"),
                          al_sym("err")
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

/// Check closed unions and actor PID annotations and their guard failures.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_unions_and_pids() {
  return al_and(
    xae_check_eval(
      "t9a-types",
      "(struct RawPt (x i64) (y i64))\n       (type U (or i64 str))\n       (type OptU (? U))\n       (def pick ((x (or i64 str))) -> (or i64 str) x)\n       (def pick-opt ((x (? (or i64 str)))) -> (? (or i64 str)) x)\n       (def pick-nil ((x (or i64 nil))) -> (or nil i64) x)\n       (def pick-alias ((x U)) -> OptU x)\n       (def pick-dup ((x (or i64 i64))) -> i64 x)\n       (def pick-any ((x (or i64 any))) -> bool t)\n       (def shape ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (def pid-arg ((p (pid i64))) -> bool (pidp p))\n       (def rest-def ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n       (def rest-bare ((a i64) &rest xs) -> i64 (+ a (len xs)))\n       (def rest-alias ((a i64) &rest (xs (list U))) -> i64 (+ a (len xs)))\n       (defmacro mk-rest-lam ()\n         `(lambda ((a i64) &rest (ys (list i64))) -> i64 (+ a (len ys))))\n       (module TM\n         (export pick-m rest-m)\n         (def pick-m ((x (or i64 str))) -> (or i64 str) x)\n         (def rest-m ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs))))\n       (import TM :as tm)\n       (let ((lam-rest (mk-rest-lam))\n             (lam-union (lambda ((x (or i64 str))) -> (or i64 str) x)))\n         (list (pick 7) (pick \"s\")\n               (pick-opt nil) (pick-opt 3) (pick-opt \"t\")\n               (pick-nil nil) (pick-nil 5)\n               (pick-alias 9) (pick-dup 4) (pick-any \"anything\")\n               (shape (make-rawpt 1 2)) (shape (vec 3 \"s\"))\n               (pid-arg (self))\n               (rest-def 1 2 3) (rest-bare 1 2 3 4) (rest-alias 2 1)\n               (lam-rest 10 1 2) (lam-union \"u\")\n               (tm/pick-m 4) (tm/rest-m 1 9)))",
      al_list(
        int64_t{7},
        "s",
        nullptr,
        int64_t{3},
        "t",
        nullptr,
        int64_t{5},
        int64_t{9},
        int64_t{4},
        true,
        true,
        true,
        true,
        int64_t{3},
        int64_t{4},
        int64_t{3},
        int64_t{12},
        "u",
        int64_t{4},
        int64_t{2}
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t9a-union-in-ret-type-not-refinement",
          "(def f ((xs (list i64))) -> (list (or i64 str)) xs)\n       (def g ((x i64)) -> (pid (tuple i64 str)) !actors (self))\n       (list (len (f '(1 2))) (pidp (g 1)))",
          al_list(int64_t{2}, true),
          xae_make_env_ct()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_assert_run(
              "r42-nil-nested-union-in-ret-type-not-refinement",
              "(def f () -> (list (or nil i64)) (list 1 nil))\n       (def g () -> (vec (or nil (or nil i64))) (vec 2 nil))\n       (def h () -> (list (or (or i64 str) bool)) (list 1 \"a\" t))\n       (list (len (f)) (vec-len (g)) (len (h)))",
              al_list(int64_t{2}, int64_t{2}, int64_t{3}),
              xae_make_env_ct()
            ),
            [&]() -> AlVal {
              return al_and(
                xae_assert_err_msg(
                  "r42-or-refinement-still-checked",
                  "(def f ((n i64)) -> (list (or nil (= n 1))) (list n)) (f 2)",
                  "Contract violation (ensures) in f",
                  xae_make_env_ct()
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "r42-all-nil-union-in-ret-type-rejected",
                      "(def f () -> (list (or nil nil)) (list nil)) 1",
                      "Type error: union type or cannot contain only nil"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t9a-union-param-guard",
                          "(def f ((x (or i64 str))) -> (or i64 str) x) (f 'sym)",
                          "Type error: expected i64 | str, got symbol"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "t9a-union-ret-guard",
                              "(def f (x) -> (or i64 str) x) (f 1.5)",
                              "Type error: expected i64 | str, got f64"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t9a-opt-union-param-guard",
                                  "(def f ((x (? (or i64 str)))) -> (? (or i64 str)) x) (f 1.5)",
                                  "Type error: expected (? (i64 | str)), got f64"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "t9a-union-struct-tuple-forged-rejected",
                                      "(struct RawPt (x i64) (y i64))\n       (def f ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (f (vec '__struct_rawpt 1 2))",
                                      "Type error: expected rawpt | (tuple 2), got vec"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error(
                                          "t9a-union-struct-tuple-wrong-len-rejected",
                                          "(struct RawPt (x i64) (y i64))\n       (def f ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (f (vec 1 2 3))"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "t9a-union-arity-rejected",
                                              "(def f ((x (or i64))) x) 1",
                                              "Type error: or expects at least 2 type arguments"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "t9a-union-unique-member-rejected",
                                                  "(def f ((x (or i64 !vec))) x) 1",
                                                  "Type error:"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "t9a-union-unknown-member-rejected",
                                                      "(def f ((x (or i64 UnknownT))) x) 1",
                                                      "Type error: unknown type unknownt"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error_msg(
                                                          "t9a-pid-guard",
                                                          "(def f ((p (pid i64))) -> bool t) (f 42)",
                                                          "Runtime type error"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error_msg(
                                                              "t9a-pid-arity0-rejected",
                                                              "(def f ((x (pid))) x) 1",
                                                              "Type error: pid expects 1 type argument"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "t9a-pid-arity2-rejected",
                                                                  "(def f ((x (pid i64 str))) x) 1",
                                                                  "Type error: pid expects 1 type argument"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return xae_check_error_msg(
                                                                    "t9a-pid-unique-arg-rejected",
                                                                    "(def f ((x (pid !vec))) x) 1",
                                                                    "Type error:"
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Check typed rest syntax, list guards, contracts, and dynamic arity.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_typed_rest() {
  return al_and(
    xae_check_error_msg(
      "t9a-rest-non-list-rejected",
      "(def f ((a i64) &rest (xs i64)) a) 1",
      "Type error: &rest parameter annotation must be a list type (xs in defun)"
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "t9a-rest-vec-rejected",
          "(def f (&rest (xs (vec i64))) xs) 1",
          "Type error: &rest parameter annotation must be a list type (xs in defun)"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t9a-rest-unique-rejected",
              "(def f (&rest (xs !vec)) xs) 1",
              "Type error: &rest parameter xs in defun cannot be a !unique type"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t9a-rest-unique-alias-rejected",
                  "(type UV (!vec i64)) (def f (&rest (xs UV)) xs) 1",
                  "Type error: &rest parameter annotation must be a list type (xs in defun)"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t9a-rest-trailing-param-rejected",
                      "(def f ((a i64) &rest xs y) a) 1",
                      "Invalid &rest parameter in defun"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t9a-rest-missing-binder-rejected",
                          "(def f ((a i64) &rest) a) 1",
                          "Invalid &rest parameter in defun"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_eval(
                              "t9a-rest-inline-refinement",
                              "(def sum-rest ((a i64) &rest (xs (list i64) (>= (len xs) 0))) -> i64 (+ a (len xs)))\n       (list (sum-rest 1) (sum-rest 1 2 3))",
                              al_list(int64_t{1}, int64_t{3})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_assert_run(
                                  "t9a-rest-inline-refinement-contract-ok",
                                  "(def need1 ((a i64) &rest (xs (list i64) (>= (len xs) 1))) -> i64 (+ a (len xs)))\n       (list (need1 1 2))",
                                  al_list(int64_t{2}),
                                  xae_make_env_ct()
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_assert_err_msg(
                                      "t9a-rest-inline-refinement-contract-violation",
                                      "(def need1 ((a i64) &rest (xs (list i64) (>= (len xs) 1))) -> i64 (+ a (len xs)))\n       (need1 1)",
                                      "Contract violation (requires) in need1",
                                      xae_make_env_ct()
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "t9a-rest-refined-non-list-rejected",
                                          "(def f ((a i64) &rest (xs i64 (>= (len xs) 0))) a) 1",
                                          "Type error: &rest parameter annotation must be a list type (xs in defun)"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error_msg(
                                              "t9a-rest-four-element-binder-rejected",
                                              "(def f ((a i64) &rest (xs (list i64) (>= (len xs) 0) extra)) a) 1",
                                              "Invalid &rest parameter in defun"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error_msg(
                                                  "t9a-lam-rest-refinement-rejected",
                                                  "(lambda ((a i64) &rest (xs (list i64) (>= (len xs) 0))) a)",
                                                  "Malformed argument list"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error_msg(
                                                      "t9a-lam-rest-non-list-rejected",
                                                      "(lambda ((a i64) &rest (xs (vec i64))) a)",
                                                      "Type error: &rest parameter annotation must be a list type (xs in lambda)"
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_eval(
                                                          "t9a-lam-rest-packed-list-guard",
                                                          "(list ((lambda ((a i64) &rest (xs (list i64))) xs) 1 \"bad\")\n             ((lambda ((a i64) &rest (xs (list i64))) xs) 1))",
                                                          al_list(al_list("bad"), nullptr)
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_eval(
                                                              "t9a-rest-runtime",
                                                              "(def lsum ((xs (list i64)) (acc i64)) -> i64\n         (if (null xs) acc (lsum (cdr xs) (+ acc (car xs)))))\n       (def sum-all ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0)))\n       (def- priv-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0)))\n       (defun old-sum ((a i64) (b i64) &rest (xs (list i64))) -> i64 (+ a (+ b (lsum xs 0))))\n       (defun-local loc-sum (&rest (xs (list i64))) -> i64 (lsum xs 0))\n       (def g (&rest xs) xs)\n       (def bare-fix (a &rest xs) (cons a xs))\n       (let ((f (lambda ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0))))\n             (bf (lambda (a &rest xs) (cons a xs))))\n         (list (sum-all 10)\n               (sum-all 10 1 2 3)\n               (apply sum-all 10 (list 1 2 3))\n               (apply sum-all 10 1 2 (list 3))\n               (apply sum-all (list 10 1 2 3))\n               (apply sum-all (list 10))\n               (apply sum-all 10 nil)\n               (priv-sum 5 2 3)\n               (old-sum 1 2 3 4)\n               (apply old-sum 1 (list 2 3 4))\n               (loc-sum)\n               (loc-sum 1 2 3)\n               (g)\n               (g 1 \"x\" 'y)\n               (apply g (list 7 8))\n               (bare-fix 1 \"mixed\" 'k)\n               (funcall f 10)\n               (funcall f 10 1 2 3)\n               (apply f 10 (list 1 2 3))\n               (apply f (list 10 1 2 3))\n               (funcall bf 1 \"a\" 2)\n               (apply bf (list 1 \"a\" 2))))",
                                                              al_list(
                                                                int64_t{10},
                                                                int64_t{16},
                                                                int64_t{16},
                                                                int64_t{16},
                                                                int64_t{16},
                                                                int64_t{10},
                                                                int64_t{10},
                                                                int64_t{10},
                                                                int64_t{10},
                                                                int64_t{10},
                                                                int64_t{0},
                                                                int64_t{6},
                                                                nullptr,
                                                                al_list(int64_t{1}, "x", al_sym("y")),
                                                                al_list(int64_t{7}, int64_t{8}),
                                                                al_list(int64_t{1}, "mixed", al_sym("k")),
                                                                int64_t{10},
                                                                int64_t{16},
                                                                int64_t{16},
                                                                int64_t{16},
                                                                al_list(int64_t{1}, "a", int64_t{2}),
                                                                al_list(int64_t{1}, "a", int64_t{2})
                                                              )
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_eval(
                                                                  "t9a-rest-def-packed-list-guard",
                                                                  "(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a)\n       (list (sum-all 10 1 \"bad\") (apply sum-all 10 (list 1 \"bad\"))\n             (apply (lambda ((a i64) &rest (xs (list i64))) a) 1 (list 5 \"bad\")))",
                                                                  al_list(int64_t{10}, int64_t{10}, int64_t{1})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error_msg(
                                                                      "t9a-rest-apply-non-list-rejected",
                                                                      "(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (apply sum-all 10 7)",
                                                                      "apply expects a proper list as its last argument"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_error_msg(
                                                                          "t9a-rest-arity-def-err",
                                                                          "(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (sum-all)",
                                                                          "Arity mismatch: sum-all expects at least 1 argument, got 0"
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_check_error_msg(
                                                                              "t9a-rest-arity-apply-err",
                                                                              "(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (apply sum-all nil)",
                                                                              "Arity mismatch: sum-all expects at least 1 argument, got 0"
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return xae_check_error_msg(
                                                                                "t9a-rest-arity-lam-err",
                                                                                "((lambda ((a i64) (b i64) &rest (xs (list i64))) a) 1)",
                                                                                "Arity mismatch: function expects at least 2 arguments, got 1"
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

/// Check effect binders and length-indexed return types under contract checking.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_effect_headers() {
  return al_and(
    xae_check_eval(
      "t9b-types",
      "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n       (data (Box !e) (Mk (f (fn () i64 !e))) Empty)\n       (type (Handler !e) (fn (i64) i64 !e))\n       (type V4 (f64-vec 4))\n       (struct Lanes (v (f64-vec 4)) (b (u8-vec 2)))\n       (def run-io ((r (Router !io)) (x i64)) -> i64 (funcall (router-h r) x))\n       (def run-pure ((h (Handler !pure)) (x i64)) -> i64 (funcall h x))\n       (def (run-poly !e) ((r (Router !e)) (x i64)) -> i64 !e (funcall (router-h r) x))\n       (def boxed ((b (Box !io))) -> bool (box-p b))\n       (def f64-4 ((v (f64-vec 4))) -> (f64-vec 4) v)\n       (def f64-4u ((v (!f64-vec 4))) -> i64 (f64-vec-len v))\n       (def i64-2 ((v (i64-vec 2))) -> (i64-vec 2) v)\n       (def f32-2 ((v (f32-vec 2))) -> i64 (f32-vec-len v))\n       (def i32-2 ((v (i32-vec 2))) -> i64 (i32-vec-len v))\n       (def u8-3 ((v (u8-vec 3))) -> i64 (u8-vec-len v))\n       (def vec-3 ((v (vec i64 3))) -> (vec i64 3) v)\n       (def vec-3u ((v (!vec i64 3))) -> i64 (len v))\n       (def vec-0 ((v (vec i64 0))) -> i64 (len v))\n       (def alias-4 ((v V4)) -> V4 v)\n       (let ((fv (f64-vec-from-list (list 1.0 2.0 3.0 4.0)))\n             (lam (lambda ((x i64)) -> i64 (+ x 1))))\n         (list (run-io (make-router lam \"r\") 41)\n               (run-pure lam 1)\n               (run-poly (make-router lam \"p\") 7)\n               (boxed (Mk (lambda () -> i64 3)))\n               (f64-vec-len (f64-4 fv))\n               (f64-4u fv)\n               (i64-vec-len (i64-2 (i64-vec-make 2 5)))\n               (f32-2 (f32-vec-make 2 1.0))\n               (i32-2 (i32-vec-make 2 1))\n               (u8-3 (u8-vec-make 3 7))\n               (len (vec-3 (vec 1 2 3)))\n               (vec-3u (vec 1 2 3))\n               (vec-0 (vec))\n               (f64-vec-len (alias-4 fv))\n               (u8-vec-len (lanes-b (make-lanes fv (u8-vec-make 2 1))))))",
      al_list(
        int64_t{42},
        int64_t{2},
        int64_t{8},
        true,
        int64_t{4},
        int64_t{4},
        int64_t{2},
        int64_t{2},
        int64_t{2},
        int64_t{3},
        int64_t{3},
        int64_t{3},
        int64_t{0},
        int64_t{4},
        int64_t{2}
      )
    ),
    [&]() -> AlVal {
      return al_and(
        xae_assert_run(
          "t9b-ret-type-not-refinement",
          "(struct (Router !e) (h (fn (i64) i64 !e)))\n       (def mk-f64 ((x i64)) -> (f64-vec 4) (f64-vec-from-list (list 1.0 2.0 3.0 4.0)))\n       (def mk-vec ((x i64)) -> (vec i64 4) (vec 1 2 3 4))\n       (def mk-router ((x i64)) -> (Router !io) (make-router (lambda ((n i64)) -> i64 n)))\n       (list (f64-vec-len (mk-f64 1)) (len (mk-vec 1)) (router-p (mk-router 1)))",
          al_list(int64_t{4}, int64_t{4}, true),
          xae_make_env_ct()
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t9b-struct-concrete-eff-binder-rejected",
              "(struct (R !io) (x i64)) 1",
              "Type error: invalid effect parameter !io in r"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t9b-data-dyn-eff-binder-rejected",
                  "(data (D !dyn) (Mk (x i64))) 1",
                  "Type error: invalid effect parameter !dyn in d"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t9b-alias-pure-eff-binder-rejected",
                      "(type (H !pure) i64) 1",
                      "Type error: invalid effect parameter !pure in h"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t9b-struct-unique-binder-rejected",
                          "(struct (R !vec) (x i64)) 1",
                          "Type error: invalid effect parameter !vec in r"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error_msg(
                              "t9b-struct-dup-eff-binder-rejected",
                              "(struct (R !e !e) (x i64)) 1",
                              "Type error: duplicate effect parameter !e in r"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error_msg(
                                  "t9b-struct-undeclared-eff-rejected",
                                  "(struct (R !e) (h (fn (i64) i64 !q))) 1",
                                  "Type error: unknown effect !q"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error_msg(
                                      "t9b-alias-undeclared-eff-rejected",
                                      "(type (H !e) (fn (i64) i64 !q)) 1",
                                      "Type error: unknown effect !q"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error_msg(
                                          "t9b-eff-type-arg-undeclared-rejected",
                                          "(struct (R !e) (x i64)) (def f ((r (R !bogus))) r) 1",
                                          "Type error: unknown effect !bogus"
                                        ),
                                        [&]() -> AlVal {
                                          return xae_check_error_msg(
                                            "t9b-eff-type-arg-arity-rejected",
                                            "(struct (R !e) (x i64)) (def f ((r (R !io !io))) r) 1",
                                            "Type error: type r expects 1 type argument, got 2"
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

/// Check vector length guards, effect substitution, and kind errors.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types_vector_lengths_and_aliases() {
  return al_and(
    xae_check_error_msg(
      "t9b-vecn-negative-rejected",
      "(def f ((v (vec i64 -1))) v) 1",
      "Type error: vec length index -1 is out of range 0..1048576"
    ),
    [&]() -> AlVal {
      return al_and(
        xae_check_error_msg(
          "t9b-unique-vecn-negative-rejected",
          "(def f ((v (!vec i64 -3))) v) 1",
          "Type error: !vec length index -3 is out of range 0..1048576"
        ),
        [&]() -> AlVal {
          return al_and(
            xae_check_error_msg(
              "t9b-f64vn-overflow-rejected",
              "(def f ((v (f64-vec 1048577))) v) 1",
              "Type error: f64-vec length index 1048577 is out of range 0..1048576"
            ),
            [&]() -> AlVal {
              return al_and(
                xae_check_error_msg(
                  "t9b-vecn-nonint-rejected",
                  "(def f ((v (vec i64 str))) v) 1",
                  "Type error: vec expects 1 type argument"
                ),
                [&]() -> AlVal {
                  return al_and(
                    xae_check_error_msg(
                      "t9b-typed-vecn-arity-rejected",
                      "(def f ((v (u8-vec 1 2))) v) 1",
                      "Type error: type u8-vec expects 0 type arguments, got 2"
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xae_check_error_msg(
                          "t9b-unique-typed-vecn-arity-rejected",
                          "(def f ((v (!u8-vec 1 2))) v) 1",
                          "Type error: uniqueness annotation !u8-vec cannot be parameterized"
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xae_check_error(
                              "t9b-f64vn-len-guard",
                              "(def f ((v (f64-vec 4))) v) (f (f64-vec-from-list (list 1.0 2.0 3.0)))"
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xae_check_error(
                                  "t9b-f64vn-kind-guard",
                                  "(def f ((v (f64-vec 4))) v) (f (i64-vec-make 4 0))"
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_check_error(
                                      "t9b-i64vn-len-guard",
                                      "(def f ((v (i64-vec 2))) v) (f (i64-vec-make 3 0))"
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_check_error(
                                          "t9b-f32vn-len-guard",
                                          "(def f ((v (f32-vec 2))) v) (f (f32-vec-make 3 1.0))"
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_check_error(
                                              "t9b-i32vn-len-guard",
                                              "(def f ((v (i32-vec 2))) v) (f (i32-vec-make 3 1))"
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_check_error(
                                                  "t9b-u8vn-len-guard",
                                                  "(def f ((v (u8-vec 3))) v) (f (u8-vec-make 2 0))"
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_check_error("t9b-vecn-len-guard", "(def f ((v (vec i64 3))) v) (f (vec 1 2))"),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_check_error(
                                                          "t9b-vecn-ret-guard",
                                                          "(def f ((xs (list i64))) -> (vec i64 2) (vec 1 2 3)) (f nil)"
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_check_error(
                                                              "t9b-opt-vecn-guard",
                                                              "(def f ((v (? (f64-vec 4)))) v) (f (f64-vec-from-list (list 1.0)))"
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_check_error_msg(
                                                                  "t9b-union-vecn-expected-name",
                                                                  "(def f ((v (or (f64-vec 4) (i64-vec 2)))) -> bool t) (f (i64-vec-make 3 1))",
                                                                  "Type error: expected (f64-vec 4) | (i64-vec 2), got i64-vec"
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_check_error(
                                                                      "t9b-vecn-raw-struct-rejected",
                                                                      "(struct RawP (x i64) (y i64)) (def f ((v (vec i64 3))) v) (f (make-rawp 1 2))"
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xae_check_eval(
                                                                          "t9b-vecn-boxed-struct-parity",
                                                                          "(struct BoxS (a str) (b str))\n       (def f ((v (vec any 3))) -> i64 (len v))\n       (list (f (make-boxs \"a\" \"b\")) (f (vec 1 2 3)))",
                                                                          al_list(int64_t{3}, int64_t{3})
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xae_assert_run(
                                                                              "t9b-alias-eff-empty-list-and-subst",
                                                                              "(type (Handler !e) (fn (i64) i64 !e))\n       (type (Wrap !e) (fn (i64) i64 (!io !e)))\n       (type (Wrap2 !e) (Handler (!io !e)))\n       (def f1 ((h (Handler ()))) -> (Handler ()) h)\n       (def f2 ((h (Handler (!io !fs)))) -> (Handler (!io !fs)) h)\n       (def f3 ((h (Wrap !pure))) -> i64 (funcall h 41))\n       (def f4 ((h (Wrap ()))) -> i64 (funcall h 41))\n       (def f5 ((h (Wrap (!fs !net)))) -> i64 (funcall h 41))\n       (def f6 ((h (Wrap2 !fs))) -> i64 (funcall h 41))\n       (let ((inc (lambda ((x i64)) -> i64 (+ x 1))))\n         (list (funcall (f1 inc) 41) (funcall (f2 inc) 41) (f3 inc) (f4 inc) (f5 inc) (f6 inc)))",
                                                                              al_list(int64_t{42}, int64_t{42}, int64_t{42}, int64_t{42}, int64_t{42}, int64_t{42}),
                                                                              xae_make_env()
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xae_assert_err_msg(
                                                                                  "t9b-alias-nested-pure-eff-rejected",
                                                                                  "(type (Handler !e) (fn (i64) i64 !e)) (type (Wrap2 !e) (Handler (!io !e))) (def f ((h (Wrap2 !pure))) -> i64 1) 1",
                                                                                  "Type error: a type alias effect parameter needs an effect argument",
                                                                                  xae_make_env()
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xae_assert_err_msg(
                                                                                      "t9b-alias-val-in-used-eff-slot-rejected",
                                                                                      "(type (Handler !e) (fn (i64) i64 !e)) (def f ((h (Handler i64))) -> i64 1) 1",
                                                                                      "Type error: a type alias effect parameter needs an effect argument",
                                                                                      xae_make_env()
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xae_assert_err_msg(
                                                                                          "t9b-nominal-val-in-eff-slot-rejected",
                                                                                          "(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router i64))) -> i64 1) 1",
                                                                                          "Type error: type router expects an effect argument for !e, got i64",
                                                                                          xae_make_env()
                                                                                        ),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xae_assert_err_msg(
                                                                                              "t9b-nominal-eff-in-val-slot-rejected",
                                                                                              "(struct (Box a) (v a)) (def f ((b (Box !io))) -> i64 1) 1",
                                                                                              "Type error: uniqueness annotation ! is only allowed at top level",
                                                                                              xae_make_env()
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xae_assert_err_msg(
                                                                                                  "t9b-nominal-swapped-args-rejected",
                                                                                                  "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e)))) (def f ((p (Pipe !io i64))) -> i64 1) 1",
                                                                                                  "Type error: uniqueness annotation ! is only allowed at top level",
                                                                                                  xae_make_env()
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    xae_assert_err_msg(
                                                                                                      "t9b-nominal-empty-eff-rejected",
                                                                                                      "(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router ()))) -> i64 1) 1",
                                                                                                      "Type error: invalid type argument nil",
                                                                                                      xae_make_env()
                                                                                                    ),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        xae_assert_run(
                                                                                                          "t9b-nominal-list-eff-accepted",
                                                                                                          "(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router (!io !fs)))) -> i64 1) 1",
                                                                                                          int64_t{1},
                                                                                                          xae_make_env()
                                                                                                        ),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xae_assert_run(
                                                                                                              "t9b-alias-val-in-unused-eff-slot-accepted",
                                                                                                              "(type (Phantom !e) i64) (def f ((x (Phantom i64))) -> i64 1) 1",
                                                                                                              int64_t{1},
                                                                                                              xae_make_env()
                                                                                                            ),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                xae_assert_err_msg(
                                                                                                                  "t9b-vecn-float-len-type-err",
                                                                                                                  "(def f ((v (f64-vec 4.0))) -> i64 1) 1",
                                                                                                                  "Type error: type f64-vec expects 0 type arguments, got 1",
                                                                                                                  xae_make_env()
                                                                                                                ),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return xae_assert_run(
                                                                                                                    "t9b-f64-ret-refinement-lit",
                                                                                                                    "(def f ((x f64)) -> (f64 (f64> result 0.0)) x) (f 1.5)",
                                                                                                                    1.5,
                                                                                                                    xae_make_env_ct()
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
            }
          );
        }
      );
    }
  );
}

/// Verifies xae-cli-eval-file rejects FIFO/ELOOP without hanging or trapping and handles f64 xa-cli-main returns cleanly.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] bool xae_parity_cli_eval_file_hardening() {
  const auto mk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "umask 077 && exec /usr/bin/mktemp -d /tmp/xae_cli_st.XXXXXXXX"
  ), "");
  const auto raw_td = al_if((al_nth(int64_t{0}, mk) == int64_t{0}), [&]() { return al_nth(int64_t{1}, mk); }, [&]() { return ""; });
  const auto td = [&]() -> AlVal {
    if ((al_len(raw_td) > int64_t{0}) &&
      (al_at(raw_td, al_fx_sub(al_len(raw_td), int64_t{1})) == int64_t{10})) {
      return al_sub(raw_td, int64_t{0}, al_fx_sub(al_len(raw_td), int64_t{1}));
    } else {
      return raw_td;
    }
  }();
  if (al_len(td) == int64_t{0}) {
    return false;
  } else {
    const auto fifo = al_cat(td, "/in.fifo");
    const auto la = al_cat(td, "/loop_a");
    const auto lb = al_cat(td, "/loop_b");
    const auto f64p = al_cat(td, "/f64_main.aln");
    (void)(al_write_file(f64p, "(def xa-cli-main () 1.5)\n"));
    [[maybe_unused]] const auto _s = al_sys_exec(al_list(
      "/bin/sh",
      "-c",
      "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
      "_",
      fifo,
      la,
      lb
    ), "");
    const auto rc_fifo = xae_cli_eval_file(fifo, "main", nullptr, nullptr, nullptr);
    const auto rc_loop = xae_cli_eval_file(la, "main", nullptr, nullptr, nullptr);
    const auto rc_f64 = xae_cli_eval_file(f64p, "main", nullptr, nullptr, nullptr);
    [[maybe_unused]] const auto _cl = al_sys_exec(al_list("/bin/rm", "-rf", "--", td), "");
    return ((rc_fifo == int64_t{1}) && (rc_loop == int64_t{1}) && (rc_f64 == int64_t{0}));
  }
}

/// Verifies shadowed/redefined fxshl/fxshr keep BigInt literal args unmasked and u64* errors stay caught by xae-try-run.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] bool xae_parity_shift_shadow_and_u64() {
  return (al_truthy(xae_assert_run(
      "fxshl-unshadowed-bigint-lit",
      "(fxshl 1 1152921504606846976)",
      int64_t{1},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_run(
      "fxshl-shadowed-let-bigint-lit",
      "(let ((fxshl (lambda (a b) b))) (fxshl 1 1152921504606846976))",
      int64_t{1152921504606846976LL},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_run(
      "fxshr-shadowed-let-bigint-lit",
      "(let ((fxshr (lambda (a b) b))) (fxshr 1 1152921504606846976))",
      int64_t{1152921504606846976LL},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_run(
      "fxshl-shadowed-match-bigint-lit",
      "(match (lambda (a b) b) (fxshl (fxshl 1 1152921504606846976)))",
      int64_t{1152921504606846976LL},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_run(
      "fxshr-shadowed-param-bigint-lit",
      "(def f (fxshr) (fxshr 1 1152921504606846976)) (f (lambda (a b) b))",
      int64_t{1152921504606846976LL},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_run(
      "fxshl-redef-global-bigint-lit",
      "(def fxshl (a b) b) (fxshl 1 1152921504606846976)",
      int64_t{1152921504606846976LL},
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "u64-div-zero-caught",
      "(u64-div 1 0)",
      "Division by zero",
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "u64-rem-zero-caught",
      "(u64-rem 1 0)",
      "Division by zero",
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "u64-bad-arg-caught",
      "(u64 \"x\")",
      "Expected integer",
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "u64-add-bad-arg-caught",
      "(u64+ 1 \"x\")",
      "Expected integer",
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "u64-cmp-bad-arg-caught",
      "(u64< 1 \"x\")",
      "Expected integer",
      xae_make_env()
    )) &&
    al_truthy(xae_assert_err_msg(
      "bytes-sha256-slice-arity-caught",
      "(bytes-sha256-slice 1)",
      "bytes-sha256-slice expects 4 arguments",
      xae_make_env()
    )));
}

/// Verifies NaN-wrapped maps in T15/T18 record guards/patterns and T12e refined map/vec contracts (including raw structs).
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] bool xae_parity_nan_map_and_raw_vec_guards() {
  return (al_truthy(xae_check_eval(
      "t15-record-guard-nan-val",
      "(def f ((r (record (:a f64)))) -> bool (f64p (get r ':a)))\n       (f (map ':a (f64/ 0.0 0.0)))",
      true
    )) &&
    al_truthy(xae_check_eval(
      "t15-record-guard-nan-key-open-and-closed",
      "(def fopen ((r (record (:a i64) &open))) -> i64 (get r ':a))\n       (def fclosed ((r (record (:a i64)))) -> i64 (get r ':a))\n       (let ((m (map-put (map ':a 42) (f64/ 0.0 0.0) 9)))\n         (list (fopen m) (eq (at (xa-try (lambda () (fclosed m))) 0) 'err)))",
      al_list(int64_t{42}, true)
    )) &&
    al_truthy(xae_check_eval(
      "t18-record-pat-and-type-pat-nan-val",
      "(def f1 (x) (match x ((record (:a v)) (f64p v)) (_ nil)))\n       (def f2 (x) (match x ((: r (record (:a f64))) (f64p (get r ':a))) (_ nil)))\n       (let ((m (map ':a (f64/ 0.0 0.0))))\n         (list (f1 m) (f2 m)))",
      al_list(true, true)
    )) &&
    al_truthy(xae_check_eval(
      "t18-record-pat-nan-key-closed-rejects",
      "(def f1 (x) (match x ((record (:a v)) v) ((record (:a v) &open) (fx+ v 1)) (_ -1)))\n       (def f2 (x) (match x ((: r (record (:a i64))) 1) ((: r (record (:a i64) &open)) 2) (_ 0)))\n       (let ((m (map-put (map ':a 10) (f64/ 0.0 0.0) 99)))\n         (list (f1 m) (f2 m)))",
      al_list(int64_t{11}, int64_t{2})
    )) &&
    al_truthy(xae_assert_run(
      "t12e-refined-map-nan-val-contract",
      "(def f ((m (map str (f64 x (f64= x x))))) -> i64 (map-len m))\n       (let ((r (xa-try (lambda () (f (map \"a\" (f64/ 0.0 0.0)))))))\n         (list (at r 0) (fx>= (string-find (at r 1) \"Contract violation\" 0) 0)))",
      al_list(al_sym("err"), true),
      xae_make_env_ct()
    )) &&
    al_truthy(xae_assert_run(
      "t12e-refined-vec-raw-struct-unwrap",
      "(struct Pt (x f64) (y f64))\n       (struct IPt (x i64) (y i64))\n       (def id (x) x)\n       (def gf ((v (vec (f64 e (or (symbolp e) (f64> e 0.0)))))) -> i64 (len v))\n       (def gi ((v (vec (i64 e (or (symbolp e) (> e 0)))))) -> i64 (len v))\n       (let ((r1 (xa-try (lambda () (gf (id (make-Pt 1.0 2.0))))))\n             (r2 (xa-try (lambda () (gi (id (make-IPt 1 -2)))))))\n         (list r1 (at r2 0) (fx>= (string-find (at r2 1) \"Contract violation\" 0) 0)))",
      al_list(std::vector<AlVal>{al_sym("ok"), int64_t{3}}, al_sym("err"), true),
      xae_make_env_ct()
    )));
}

/// Verifies malformed dotted-list module, struct, and contract forms raise clean errors instead of unhandled host crashes.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] bool xae_parity_malformed_dotted_forms() {
  return (al_truthy(xae_check_error_msg(
      "dotted-module-tail",
      "(module m (def f () 1) . bad)",
      "Module error"
    )) &&
    al_truthy(xae_check_error_msg("dotted-struct-tail", "(struct S . bad)", "Struct error")) &&
    al_truthy(xae_check_error_msg("dotted-defstruct-tail", "(defstruct S . bad)", "Struct error")) &&
    al_truthy(xae_check_error_msg(
      "dotted-requires-clause",
      "(def f (x) (requires (> x 0) . bad) x)",
      "improper argument list"
    )) &&
    al_truthy(xae_check_error_msg(
      "dotted-ensures-clause",
      "(def f (x) (ensures (> result 0) . bad) x)",
      "improper argument list"
    )) &&
    al_truthy(xae_check_error_msg(
      "dotted-decreases-clause",
      "(def f (x) (decreases . x) x)",
      "improper argument list"
    )) &&
    al_truthy(xae_check_error_msg(
      "dotted-impl-decreases-clause",
      "(trait (Show a) (m ((x a)) -> i64)) (impl (Show i64) (def m ((x i64)) -> i64 (decreases . x) 0))",
      "improper argument list"
    )));
}

/// Builds a list of n copies of string s in O(1) stack for deep-quoted-AST parity tests.
// local
[[nodiscard]] std::vector<std::string> xae_test_rep_strs(std::string s, int64_t n, std::vector<std::string> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xae_test_rep_strs(s, al_fx_sub(n, int64_t{1}), al_cons(s, acc));
  }
}

/// Verifies O(1)-stack literal interning in xae-parse-lisp on 20k-deep quoted lists with and without strings/BigInts.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_deep_quoted_intern() {
  const auto op = al_string_join(xae_test_rep_strs("(", int64_t{20000}, {}), "");
  const auto cl = al_string_join(xae_test_rep_strs(")", int64_t{20000}, {}), "");
  const auto src_plain = al_cat("(def main () (pairp '", op, "1", cl, ")) (main)");
  const auto src_lit = al_cat("(def main () (let ((x '", op, "(\"hi\" 11529215046068469760)", cl, "))", " (list (pairp x) (eq \"hi\" \"hi\") (eq 11529215046068469760 11529215046068469760)))) (main)");
  return al_and(
    xae_assert_run("deep-quoted-20k-no-stack-overflow", src_plain, true, xae_make_env()),
    [&]() -> AlVal {
      return xae_assert_run(
        "deep-quoted-20k-intern-eq-parity",
        src_lit,
        al_list(true, true, true),
        xae_make_env()
      );
    }
  );
}

/// Verifies xae-cli-parse rejects conflicting modes and dropped mode-only options while accepting valid flag sets.
// local
[[nodiscard]] bool xae_parity_cli_mode_conflicts() {
  const auto parse = [=](XaeStrList xs) -> std::vector<AlVal> {
    return xae_cli_parse(
      xs,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
  };
  return (al_eq(al_at_c<0>(parse(al_list("--self-test", "--eval", "1"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval", "1", "--eval-file", "a.aln"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval", "1", "--call", "f"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval", "1", "--args", "()"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval-file", "a.aln", "--args", "()"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--self-test", "--raw"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--self-test", "--check-contracts"))), al_sym("err")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval", "1", "--raw", "--check-contracts"))), al_sym("eval-expr")) &&
    al_eq(al_at_c<0>(parse(al_list("--eval-file", "a.aln", "--call", "main", "--args", "()", "--", "--extra"))), al_sym("eval-file")));
}

/// Verifies T7 typing & effect parity: (? T), (tuple ...), (future T)/future, (values ...), (fn ... [eff]), effect-poly defs,
/// typed lambda/bind, plus the Wave-T9A and Wave-T9B surface types layered on top.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_parity_t7_types() {
  return al_and(
    xae_parity_cli_mode_conflicts(),
    [&]() -> AlVal {
      return al_and(
        xae_parity_cli_eval_file_hardening(),
        [&]() -> AlVal {
          return al_and(
            xae_parity_shift_shadow_and_u64(),
            [&]() -> AlVal {
              return al_and(
                xae_parity_nan_map_and_raw_vec_guards(),
                [&]() -> AlVal {
                  return al_and(
                    xae_parity_malformed_dotted_forms(),
                    [&]() -> AlVal {
                      return al_and(
                        xae_parity_deep_quoted_intern(),
                        [&]() -> AlVal {
                          return al_and(
                            xae_parity_t7_types_nullable_tuple_future(),
                            [&]() -> AlVal {
                              return al_and(
                                xae_parity_t7_types_effects(),
                                [&]() -> AlVal {
                                  return al_and(
                                    xae_parity_t7_types_typed_binders(),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xae_parity_t7_types_typed_return_regressions(),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xae_parity_t7_types_typed_representation_guards(),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xae_parity_t7_types_raw_structs(),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xae_parity_t7_types_wave8_eval(),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xae_parity_t7_types_wave8_review(),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xae_parity_t7_types_unions_and_pids(),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xae_parity_t7_types_typed_rest(),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xae_parity_t7_types_effect_headers(),
                                                                    [&]() -> AlVal {
                                                                      return xae_parity_t7_types_vector_lengths_and_aliases();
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Runs the list of self-test suite names, tallying passes and failures and printing the aggregate summary.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] int64_t xae_run_all_suites(XaeStrList suites, XaeStrList passed, XaeStrList failed) {
  if (al_is_null(suites)) {
    if (al_is_null(failed)) {
      (void)(al_print(al_cat("xa_eval_ext self-test PASS (", al_str(al_len(passed)), "/", al_str(al_len(passed)), " suites: ", al_string_join(al_reverse(passed), ", "), ")")));
      return int64_t{0};
    } else {
      (void)(al_print(al_cat("xa_eval_ext self-test FAIL (failed: ", al_string_join(al_reverse(failed), ", "), ")")));
      return int64_t{1};
    }
  } else {
    const auto nm = al_head(suites);
    const auto ok = xae_run_suite_by_name(nm);
    if (al_truthy(ok)) {
      return xae_run_all_suites(al_tail(suites), al_cons(nm, passed), failed);
    } else {
      return xae_run_all_suites(al_tail(suites), passed, al_cons(nm, failed));
    }
  }
}

/// Runs all 22 built-in reference-evaluator verification suites for CLI --self-test (parity last).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] int64_t xae_run_self_test() {
  return xae_run_all_suites(
    al_list(
      "vec",
      "mv",
      "fx",
      "case",
      "pmap",
      "bytes",
      "str",
      "vis",
      "jit",
      "actor",
      "dist",
      "sys",
      "v2",
      "sprint234",
      "t9c",
      "t11",
      "t12",
      "t15",
      "t18",
      "t18c",
      "t18b",
      "t21c",
      "t21a",
      "parity"
    ),
    nullptr,
    nullptr
  );
}

