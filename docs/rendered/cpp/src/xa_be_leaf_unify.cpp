// [Alien pure view (cpp) | 88 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    for (const auto& e : xs) { if (al_equal(x, e)) return true; }
    return false;
  } else { (void)x; (void)xs; return false; }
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

[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold_acc(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top_acc(auto ref, auto ns, auto top, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands_acc(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_iw(auto is, auto ops, auto ty, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dp(auto ref, auto bn, auto ps, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_carriers(auto s, auto ps);
[[nodiscard]] AlVal xa_be_leaf_ub_is_ok_p(auto ref, auto is);
[[nodiscard]] AlVal xa_be_leaf_ub_blk_vals_fx_p(auto ref, auto an, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_val_names(auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_val_dsts(auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_names_fx_p(auto an, auto bn, auto ns);
[[nodiscard]] AlVal xa_be_leaf_ub_retreat_p(auto cfg, auto rpo, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_retreat_rs(auto rs, auto b, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_minus_dels_acc(auto es, auto dels, auto sfx, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_blk_index(auto bs, auto i, auto m);
[[nodiscard]] AlVal xa_be_leaf_ub_effects_blks(auto pb, auto lb, auto i, auto n, auto log);
[[nodiscard]] AlVal xa_be_leaf_ub_exits_blks(auto bs, auto i, auto lm, auto log);
[[nodiscard]] AlVal xa_be_leaf_ub_r0_split_p(auto log, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn_ref(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script);
[[nodiscard]] AlVal xa_be_leaf_ub_wits_b(auto bs, auto i, auto nz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_wits_is(auto is, auto k, auto nz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_size_ok_p(auto f);
[[nodiscard]] AlVal xa_be_leaf_ub_cps_ok_p(auto cps);
[[nodiscard]] AlVal xa_be_leaf_ub_attrs_delta_p(auto lfn, auto u);
[[nodiscard]] AlVal xa_be_leaf_fn_bail_blks(auto bs, auto i);
[[nodiscard]] AlVal xa_be_leaf_ub_tag_list_acc(auto fps, auto m, auto acc);
[[nodiscard]] AlVal xa_be_leaf_entry_params_acc(auto params, auto tags, auto acc);

/// Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
/// of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
[[nodiscard]] AlVal xa_be_leaf_ub_step(auto ref, auto step) {
  const auto rnd = al_nth(int64_t{0}, step);
  const auto rule = al_nth(int64_t{1}, step);
  const auto a = al_nth(int64_t{2}, step);
  const auto b = al_nth(int64_t{3}, step);
  const auto ref0 = al_if((rnd > al_get(ref, "round")), [&]() { return xa_be_leaf_rw_dirty(al_put(ref, "round", rnd)); }, [&]() { return ref; });
  if (rnd < al_get(ref, "round")) {
    return al_sym("fail");
  } else if (al_eq(rule, al_sym("r0"))) {
    return xa_be_leaf_rw_r0(ref0, a);
  } else if (al_eq(rule, al_sym("r1"))) {
    return xa_be_leaf_rw_r1(ref0, a);
  } else if (al_eq(rule, al_sym("r2"))) {
    return xa_be_leaf_rw_r2(ref0, a);
  } else if (al_eq(rule, al_sym("r2z"))) {
    return xa_be_leaf_rw_r2z(ref0, a);
  } else if (al_eq(rule, al_sym("r3"))) {
    return xa_be_leaf_rw_r3(ref0, a);
  } else if (al_eq(rule, al_sym("r3w"))) {
    return xa_be_leaf_rw_r3w(ref0, a);
  } else if (al_eq(rule, al_sym("r5"))) {
    return xa_be_leaf_rw_r5(ref0, a);
  } else if (al_eq(rule, al_sym("r5u"))) {
    return xa_be_leaf_rw_r5u(ref0, a);
  } else if (al_eq(rule, al_sym("r5f"))) {
    return xa_be_leaf_rw_r5f(ref0);
  } else if (al_eq(rule, al_sym("r6"))) {
    return xa_be_leaf_rw_r6(ref0, a);
  } else if (al_eq(rule, al_sym("r6final"))) {
    return xa_be_leaf_rw_r6_final(ref0);
  } else if (al_eq(rule, al_sym("r7"))) {
    return xa_be_leaf_rw_r7(ref0, a);
  } else if (al_eq(rule, al_sym("r7b"))) {
    return xa_be_leaf_rw_r7b(ref0);
  } else if (al_eq(rule, al_sym("r8"))) {
    return xa_be_leaf_rw_r8(ref0, a);
  } else if (al_eq(rule, al_sym("r9"))) {
    return xa_be_leaf_rw_r9(ref0, a);
  } else if (al_eq(rule, al_sym("r10"))) {
    return xa_be_leaf_rw_r10(ref0, a);
  } else if (al_eq(rule, al_sym("r10p"))) {
    return xa_be_leaf_rw_r10p(ref0, a, b);
  } else if (al_eq(rule, al_sym("r11u"))) {
    return xa_be_leaf_rw_r11_u64(ref0, a);
  } else if (al_eq(rule, al_sym("r11b"))) {
    return xa_be_leaf_rw_r11_bool(ref0, a);
  } else if (al_eq(rule, al_sym("r11bj"))) {
    return xa_be_leaf_rw_r11_bool_joint(ref0);
  } else if (al_eq(rule, al_sym("r11f"))) {
    return xa_be_leaf_rw_r11_f64(ref0);
  } else {
    return al_sym("fail");
  }
}

/// Search state `(ref script-rev applied-p)`: try step; on success record it.
[[nodiscard]] AlVal xa_be_leaf_ub_try(auto s, auto step) {
  const auto r = xa_be_leaf_ub_step(al_nth(int64_t{0}, s), step);
  if (al_eq(r, al_sym("fail"))) {
    return s;
  } else {
    return al_list(r, al_cons(step, al_nth(int64_t{1}, s)), true);
  }
}

/// Try `(rnd rule x)` for every x of xs.
[[nodiscard]] AlVal xa_be_leaf_ub_try_each(auto s, auto rnd, auto rule, auto xs) {
  if (al_is_null(xs)) {
    return s;
  } else {
    return xa_be_leaf_ub_try_each(
      xa_be_leaf_ub_try(s, al_list(rnd, rule, al_head(xs))),
      rnd,
      rule,
      al_tail(xs)
    );
  }
}

/// Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates).
[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold(auto ref, auto ns) {
  return xa_be_leaf_ub_shared_cold_acc(ref, ns, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold_acc(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(ref, al_head(ns)))) &&
    (xa_list_len(xa_be_leaf_rw_refs_to(ref, al_head(ns))) >= int64_t{2})) {
    return xa_be_leaf_ub_shared_cold_acc(ref, al_tail(ns), al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_shared_cold_acc(ref, al_tail(ns), acc);
  }
}

/// Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top(auto ref, auto ns, auto top) {
  return xa_be_leaf_ub_blks_by_top_acc(ref, ns, top, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top_acc(auto ref, auto ns, auto top, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, al_head(ns))), top)) {
    return xa_be_leaf_ub_blks_by_top_acc(ref, al_tail(ns), top, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_blks_by_top_acc(ref, al_tail(ns), top, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands(auto ref, auto ns) {
  return xa_be_leaf_ub_bail_cands_acc(ref, ns, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands_acc(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    return al_and(
      (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))),
      [&]() -> AlVal {
        return al_or(
          xa_be_leaf_rw_cold_p(b),
          [&]() -> AlVal {
            return al_equal(xa_be_leaf_rw_top(b), "trap");
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_ub_bail_cands_acc(ref, al_tail(ns), al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_bail_cands_acc(ref, al_tail(ns), acc);
  }
}

/// Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
[[nodiscard]] AlVal xa_be_leaf_ub_insts_where(auto ref, auto ns, auto ops, auto ty, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_insts_where(
      ref,
      al_tail(ns),
      ops,
      ty,
      xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), ops, ty, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_iw(auto is, auto ops, auto ty, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_truthy(al_member(xa_be_leaf_rw_op(al_head(is)), ops)) &&
    (al_is_null(ty) || al_equal(xa_be_leaf_rw_dty(al_head(is)), ty))) {
    return xa_be_leaf_ub_iw(al_tail(is), ops, ty, al_cons(xa_be_leaf_rw_d0(al_head(is)), acc));
  } else {
    return xa_be_leaf_ub_iw(al_tail(is), ops, ty, acc);
  }
}

/// Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first.
[[nodiscard]] AlVal xa_be_leaf_ub_dead_params(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_ub_dead_params(
      ref,
      al_tail(ns),
      xa_be_leaf_ub_dp(
        ref,
        al_head(ns),
        xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns))),
        int64_t{0},
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dp(auto ref, auto bn, auto ps, auto j, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (xa_be_leaf_rw_nuses(ref, al_head(al_head(ps))) == int64_t{0}) {
    return xa_be_leaf_ub_dp(
      ref,
      bn,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      al_cons(al_cons(bn, j), acc)
    );
  } else {
    return xa_be_leaf_ub_dp(ref, bn, al_tail(ps), al_fx_add(j, int64_t{1}), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_try_dps(auto s, auto rnd, auto dps) {
  if (al_is_null(dps)) {
    return s;
  } else {
    return xa_be_leaf_ub_try_dps(
      xa_be_leaf_ub_try(
        s,
        al_list(rnd, al_sym("r10p"), al_head(al_head(dps)), al_tail(al_head(dps)))
      ),
      rnd,
      al_tail(dps)
    );
  }
}

/// R10 to a fixpoint over every dead pure instruction.
[[nodiscard]] AlVal xa_be_leaf_ub_dce(auto s, auto rnd, auto fuel) {
  const auto s1 = xa_be_leaf_ub_try_each(
    al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr),
    rnd,
    al_sym("r10"),
    al_reverse(xa_be_leaf_rw_all_dsts(al_nth(int64_t{0}, s)))
  );
  if ((!(al_truthy(al_nth(int64_t{2}, s1)))) || (fuel <= int64_t{0})) {
    return al_list(
      al_nth(int64_t{0}, s1),
      al_nth(int64_t{1}, s1),
      al_or(al_nth(int64_t{2}, s), [&]() -> AlVal { return al_nth(int64_t{2}, s1); })
    );
  } else {
    return xa_be_leaf_ub_dce(
      al_list(al_nth(int64_t{0}, s1), al_nth(int64_t{1}, s1), true),
      rnd,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
/// and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
[[nodiscard]] AlVal xa_be_leaf_ub_phase0(auto s) {
  const auto ref = al_nth(int64_t{0}, s);
  const auto s1 = xa_be_leaf_ub_try_each(
    s,
    int64_t{0},
    al_sym("r0"),
    xa_be_leaf_ub_shared_cold(ref, al_get(ref, "order"))
  );
  const auto s2 = xa_be_leaf_ub_carriers(s1, al_get(al_nth(int64_t{0}, s1), "params"));
  const auto s2b = [&]() -> AlVal {
    if (al_is_pair(xa_be_leaf_rw_pending_bool(
      al_nth(int64_t{0}, s2),
      al_get(al_nth(int64_t{0}, s2), "params")
    ))) {
      return xa_be_leaf_ub_try(s2, al_list(int64_t{0}, al_sym("r11bj")));
    } else {
      return s2;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_is_pair(xa_be_leaf_rw_pending_f64(
      al_nth(int64_t{0}, s2b),
      al_get(al_nth(int64_t{0}, s2b), "params")
    ))) {
      return xa_be_leaf_ub_try(s2b, al_list(int64_t{0}, al_sym("r11f")));
    } else {
      return s2b;
    }
  }();
  const auto s4 = xa_be_leaf_ub_try_each(
    s3,
    int64_t{0},
    al_sym("r2"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s3),
      al_get(al_nth(int64_t{0}, s3), "order"),
      "br"
    )
  );
  const auto s4z = xa_be_leaf_ub_try_each(
    s4,
    int64_t{0},
    al_sym("r2z"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s4),
      al_get(al_nth(int64_t{0}, s4), "order"),
      sexp("l.zext"),
      "i64",
      nullptr
    )
  );
  return xa_be_leaf_ub_try(s4z, al_list(int64_t{0}, al_sym("r5f")));
}

[[nodiscard]] AlVal xa_be_leaf_ub_carriers(auto s, auto ps) {
  if (al_is_null(ps)) {
    return s;
  } else {
    const auto pn = al_head(al_head(ps));
    const auto tg = al_get(al_get(al_nth(int64_t{0}, s), "tags"), pn);
    return xa_be_leaf_ub_carriers(
      [&]() -> AlVal {
        if (al_equal(tg, "val-bool-pending")) {
          return xa_be_leaf_ub_try(s, al_list(int64_t{0}, al_sym("r11b"), pn));
        } else if (al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) {
          return xa_be_leaf_ub_try(s, al_list(int64_t{0}, al_sym("r11u"), pn));
        } else {
          return s;
        }
      }(),
      al_tail(ps)
    );
  }
}

/// One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
/// fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
/// rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
[[nodiscard]] AlVal xa_be_leaf_ub_round(auto s, auto r) {
  const auto s0 = al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr);
  const auto s1 = xa_be_leaf_ub_try_each(
    s0,
    r,
    al_sym("r1"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s0),
      al_get(al_nth(int64_t{0}, s0), "order"),
      "br"
    )
  );
  const auto s2 = xa_be_leaf_ub_try_each(s1, r, al_sym("r3"), al_get(al_nth(int64_t{0}, s1), "order"));
  const auto s2w = xa_be_leaf_ub_try_each(s2, r, al_sym("r3w"), al_get(al_nth(int64_t{0}, s2), "order"));
  const auto s3 = xa_be_leaf_ub_try_each(
    s2w,
    r,
    al_sym("r5"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s2w),
      al_get(al_nth(int64_t{0}, s2w), "order"),
      "ret"
    )
  );
  const auto s3u = xa_be_leaf_ub_try_each(
    s3,
    r,
    al_sym("r5u"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s3),
      al_get(al_nth(int64_t{0}, s3), "order"),
      sexp("call.rt"),
      "val",
      nullptr
    )
  );
  const auto s4 = xa_be_leaf_ub_try_each(
    s3u,
    r,
    al_sym("r7"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s3u),
      al_get(al_nth(int64_t{0}, s3u), "order"),
      sexp("l.select"),
      "val",
      nullptr
    )
  );
  const auto s4b = xa_be_leaf_ub_try(s4, al_list(r, al_sym("r7b")));
  const auto s5 = xa_be_leaf_ub_try(s4b, al_list(r, al_sym("r5f")));
  const auto s6 = xa_be_leaf_ub_dce(s5, r, int64_t{64});
  const auto s7 = xa_be_leaf_ub_try_dps(
    s6,
    r,
    xa_be_leaf_ub_dead_params(
      al_nth(int64_t{0}, s6),
      al_tail(al_get(al_nth(int64_t{0}, s6), "order")),
      nullptr
    )
  );
  const auto s8 = xa_be_leaf_ub_try_each(
    s7,
    r,
    al_sym("r8"),
    xa_be_leaf_ub_bail_cands(
      al_nth(int64_t{0}, s7),
      al_get(al_nth(int64_t{0}, s7), "order")
    )
  );
  return s8;
}

/// Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack).
[[nodiscard]] AlVal xa_be_leaf_ub_rounds(auto s, auto r, auto cap) {
  const auto s1 = xa_be_leaf_ub_round(s, r);
  if ((!(al_truthy(al_nth(int64_t{2}, s1)))) || (r >= cap)) {
    return al_cons(s1, r);
  } else {
    return xa_be_leaf_ub_rounds(s1, al_fx_add(r, int64_t{1}), cap);
  }
}

/// Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
/// `u32` stripping / witnessed `nz`, and dead-code removal.
[[nodiscard]] AlVal xa_be_leaf_ub_finish(auto s, auto f) {
  const auto s1 = xa_be_leaf_ub_try_each(
    al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr),
    f,
    al_sym("r6"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s),
      al_get(al_nth(int64_t{0}, s), "order"),
      "ret"
    )
  );
  const auto s2 = xa_be_leaf_ub_try(s1, al_list(f, al_sym("r6final")));
  const auto s3 = xa_be_leaf_ub_try_each(
    s2,
    f,
    al_sym("r9"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s2),
      al_get(al_nth(int64_t{0}, s2), "order"),
      sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"),
      nullptr,
      nullptr
    )
  );
  const auto s4 = xa_be_leaf_ub_dce(s3, f, int64_t{64});
  return xa_be_leaf_ub_try_dps(
    s4,
    f,
    xa_be_leaf_ub_dead_params(
      al_nth(int64_t{0}, s4),
      al_tail(al_get(al_nth(int64_t{0}, s4), "order")),
      nullptr
    )
  );
}

/// Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
/// memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
[[nodiscard]] AlVal xa_be_leaf_ub_op_ok_p(auto op) {
  return al_or(
    xa_be_x64_leaf_air_op_ok_p(op),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(
        op,
        sexp(
          "l.fadd",
          "l.fsub",
          "l.fmul",
          "l.fdiv",
          "l.fsqrt",
          "l.fmin",
          "l.fmax",
          "l.fcmp",
          "l.cvt.f64.i64",
          "l.bitcast",
          "l.i64.to.ptr",
          "l.load",
          "l.loadx",
          "l.store",
          "l.storex",
          "l.memcpy",
          "l.cvt.f64.f32",
          "l.cvt.f32.f64",
          "l.umulh",
          "l.mulh",
          "l.add.c",
          "l.sub.c",
          "l.add.ovf",
          "l.sub.ovf",
          "l.mul.ovf",
          "l.sdiv",
          "l.srem",
          "l.udiv",
          "l.urem"
        )
      );
    }
  );
}

/// True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
[[nodiscard]] AlVal xa_be_leaf_ub_ptr_p(auto ref, auto o) {
  return (!(al_is_null(xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "l.i64.to.ptr"))));
}

/// Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
/// bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
/// `"u32"` on a division; overflow/division destinations `i64`.
[[nodiscard]] AlVal xa_be_leaf_ub_inst_ok_p(auto ref, auto i) {
  const auto op = xa_be_leaf_rw_op(i);
  const auto a0 = xa_be_leaf_rw_arg(i, int64_t{0});
  const auto as = xa_air_inst_args(i);
  return al_and(
    xa_be_leaf_ub_op_ok_p(op),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_equal(op, "h.const")) {
          return al_and(
            al_equal(xa_be_leaf_rw_dty(i), "val"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(a0),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_head(a0), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.load") ||
          al_equal(op, "l.loadx") ||
          al_equal(op, "l.store") ||
          al_equal(op, "l.storex")) {
          return al_and(
            al_is_pair(a0),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(a0), al_sym("imm-type")),
                [&]() -> AlVal {
                  return al_and(
                    al_member(al_str(al_nth(int64_t{1}, a0)), sexp("i8", "i16", "i32", "i64", "f32", "f64")),
                    [&]() -> AlVal {
                      return xa_be_leaf_ub_ptr_p(ref, xa_be_leaf_rw_arg(i, int64_t{1}));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.memcpy")) {
          return al_and(
            (xa_list_len(as) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_ptr_p(ref, al_nth(int64_t{0}, as)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_ub_ptr_p(ref, al_nth(int64_t{1}, as)),
                    [&]() -> AlVal {
                      return (al_is_pair(al_nth(int64_t{2}, as)) &&
                        al_eq(al_head(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
                        (al_nth(int64_t{1}, al_nth(int64_t{2}, as)) >= int64_t{0}) &&
                        (al_nth(int64_t{1}, al_nth(int64_t{2}, as)) <= int64_t{64}));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.i64.to.ptr")) {
          const auto c = xa_air_v_get_attr(xa_air_inst_attrs(i), "cap");
          return al_and(c, [&]() -> AlVal { return al_equal(al_str(al_tail(c)), "ffi"); });
        } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem")))) {
          return (al_equal(xa_be_leaf_rw_dty(i), "i64") &&
            al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(i), "u32")));
        } else {
          return true;
        }
      }();
    }
  );
}

/// Every instruction of every block satisfies its obligation.
[[nodiscard]] AlVal xa_be_leaf_ub_insts_ok_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_is_ok_p(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return xa_be_leaf_ub_insts_ok_p(ref, al_tail(ns));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_is_ok_p(auto ref, auto is) {
  if (al_is_null(is)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_inst_ok_p(ref, al_head(is)))) {
    return xa_be_leaf_ub_is_ok_p(ref, al_tail(is));
  } else {
    return nullptr;
  }
}

/// Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
/// `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
[[nodiscard]] AlVal xa_be_leaf_ub_terms_ok_p(auto ref, auto ns, auto tch) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto op = xa_be_leaf_rw_top(b);
    return al_or(
      al_member(op, sexp("jump", "br", "switch", "ret")),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)),
          [&]() -> AlVal {
            return (!(al_has(tch, al_head(ns))));
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_ub_terms_ok_p(ref, al_tail(ns), tch);
  } else {
    return nullptr;
  }
}

/// Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
/// `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
[[nodiscard]] AlVal xa_be_leaf_ub_vals_fx_p(auto ref, auto an, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_blk_vals_fx_p(ref, an, al_head(ns)))) {
    return xa_be_leaf_ub_vals_fx_p(ref, an, al_tail(ns));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_vals_fx_p(auto ref, auto an, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return al_and(
    xa_be_leaf_ub_names_fx_p(
      an,
      bn,
      xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(b), nullptr)
    ),
    [&]() -> AlVal {
      return xa_be_leaf_ub_names_fx_p(
        an,
        bn,
        xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(b), nullptr)
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_val_names(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val")) {
    return xa_be_leaf_ub_val_names(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_ub_val_names(al_tail(ps), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_val_dsts(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    return xa_be_leaf_ub_val_dsts(
      al_tail(is),
      xa_be_leaf_ub_val_names(xa_air_inst_dsts(al_head(is)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_names_fx_p(auto an, auto bn, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), al_head(ns)))))) {
    return xa_be_leaf_ub_names_fx_p(an, bn, al_tail(ns));
  } else {
    return nullptr;
  }
}

/// Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
/// `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
[[nodiscard]] AlVal xa_be_leaf_ub_tags_ok_p(auto ref, auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto tg = al_get(al_get(ref, "tags"), al_head(al_head(ps)));
    const auto ty = al_str(xa_air_v_param_type(al_head(ps)));
    if (al_truthy(al_member(tg, sexp("tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32")))) {
      return al_equal(ty, "val");
    } else if (al_truthy(al_member(tg, sexp("raw-u64-mod", "raw-bool")))) {
      return al_equal(ty, "i64");
    } else if (al_equal(tg, "raw-f64")) {
      return al_equal(ty, "f64");
    } else {
      return nullptr;
    }
  }())) {
    return xa_be_leaf_ub_tags_ok_p(ref, al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when ref contains a `(trap "leaf_bail")`.
[[nodiscard]] AlVal xa_be_leaf_ub_has_bail_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_bail_p(ref, al_tail(ns));
  }
}

/// True when some instruction of ref is `l.i64.to.ptr`.
[[nodiscard]] AlVal xa_be_leaf_ub_has_i2p_p(auto ref) {
  return al_is_pair(xa_be_leaf_ub_insts_where(
    ref,
    al_get(ref, "order"),
    sexp("l.i64.to.ptr"),
    nullptr,
    nullptr
  ));
}

/// Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
/// tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
/// return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
[[nodiscard]] AlVal xa_be_leaf_ub_final_ok_p(auto ref) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto ns = al_get(ref1, "order");
  return al_and(
    (!(al_eq(an, al_sym("fail")))),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_ub_tags_ok_p(ref1, al_get(ref1, "params")),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_get(ref1, "rets"), al_list(xa_be_leaf_rw_uniform_ret(al_get(ref1, "cret")))),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_insts_ok_p(ref1, ns),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_ub_terms_ok_p(ref1, ns, xa_be_leaf_rw_touched(ref1)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_ub_vals_fx_p(ref1, an, ns),
                        [&]() -> AlVal {
                          return al_or(
                            (!al_truthy(xa_be_leaf_ub_has_i2p_p(ref1))),
                            [&]() -> AlVal {
                              return xa_air_cap_allowed_p(
                                xa_air_cap_bit("ffi"),
                                [&]() -> AlVal {
                                  const auto c = al_get(ref1, "caps");
                                  if (al_is_null(c)) {
                                    return int64_t{0};
                                  } else {
                                    return c;
                                  }
                                }()
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
[[nodiscard]] AlVal xa_be_leaf_ub_used_eff(auto f) {
  const auto blks = xa_air_fn_blocks(f);
  const auto res = xa_air_v_caps_eff_blks(
    blks,
    int64_t{0},
    xa_air_v_nblks(blks),
    nullptr,
    xa_air_fn_caps(f),
    AlMap{},
    xa_air_fn_name(f),
    int64_t{0},
    nullptr
  );
  const auto cfg = xa_be_leaf_iv_cfg(f);
  const auto rpo = al_if(al_eq(cfg, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_rpo(cfg); });
  const auto pos = xa_be_leaf_iv_rpo_pos(rpo, int64_t{0}, AlMap{});
  const auto loop_p = al_and(
    (!(al_eq(cfg, al_sym("fail")))),
    [&]() -> AlVal {
      return xa_be_leaf_ub_retreat_p(cfg, rpo, pos);
    }
  );
  return (al_head(res) | ((al_truthy(loop_p) && al_is_null(xa_air_v_has_attr_p(xa_air_fn_attrs(f), "total"))) ? int64_t{64} : int64_t{0}));
}

[[nodiscard]] AlVal xa_be_leaf_ub_retreat_p(auto cfg, auto rpo, auto pos) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(cfg, al_head(rpo)), al_head(rpo), pos))) {
    return true;
  } else {
    return xa_be_leaf_ub_retreat_p(cfg, al_tail(rpo), pos);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_retreat_rs(auto rs, auto b, auto pos) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_get(pos, al_nth(int64_t{1}, al_head(rs))) <= al_get(pos, b)) {
    return true;
  } else {
    return xa_be_leaf_ub_retreat_rs(al_tail(rs), b, pos);
  }
}

/// Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
/// `"no-tc"` / `"noguard"`.
[[nodiscard]] AlVal xa_be_leaf_ub_mk_unpriv(auto ref) {
  const auto f0 = xa_be_leaf_rw_to_fn(ref);
  const auto ue = xa_be_leaf_ub_used_eff(f0);
  return xa_air_mk_fn(
    xa_air_fn_name(f0),
    xa_air_fn_params(f0),
    xa_air_fn_rets(f0),
    ue,
    xa_air_fn_caps(f0),
    xa_air_fn_blocks(f0),
    xa_air_fn_valtbl(f0),
    xa_air_fn_valord(f0),
    xa_air_fn_blkidx(f0),
    xa_air_fn_attrs(f0)
  );
}

/// Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
[[nodiscard]] AlVal xa_be_leaf_ub_inst_key(auto i) {
  return al_list(
    xa_air_inst_dsts(i),
    al_str(xa_air_inst_op(i)),
    xa_air_inst_args(i),
    xa_air_inst_attrs(i)
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_term_key(auto tm) {
  return al_list(al_str(xa_air_term_op(tm)), xa_air_term_args(tm));
}

[[nodiscard]] AlVal xa_be_leaf_ub_insts_key(auto is, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_insts_key(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(is, i)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_key(auto b) {
  return al_list(
    xa_air_blk_name(b),
    xa_air_blk_params(b),
    xa_be_leaf_ub_insts_key(
      xa_air_blk_insts(b),
      int64_t{0},
      xa_air_v_ninsts(xa_air_blk_insts(b)),
      nullptr
    ),
    xa_be_leaf_ub_term_key(xa_air_blk_term(b)),
    xa_air_blk_attrs(b)
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_blks_key(auto bs, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_blks_key(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(bs, i)), acc)
    );
  }
}

/// Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
/// every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
[[nodiscard]] AlVal xa_be_leaf_ub_fn_equal_p(auto a, auto b) {
  return al_and(
    al_equal(al_str(xa_air_fn_name(a)), al_str(xa_air_fn_name(b))),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_fn_params(a), xa_air_fn_params(b)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_fn_rets(a), xa_air_fn_rets(b)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_fn_attrs(a), xa_air_fn_attrs(b)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_fn_effects(a), xa_air_fn_effects(b)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_fn_caps(a), xa_air_fn_caps(b)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto ba = xa_air_fn_blocks(a);
                            const auto bb = xa_air_fn_blocks(b);
                            return ((xa_air_v_nblks(ba) == xa_air_v_nblks(bb)) &&
                              al_equal(xa_be_leaf_ub_blks_key(ba, int64_t{0}, xa_air_v_nblks(ba), nullptr), xa_be_leaf_ub_blks_key(bb, int64_t{0}, xa_air_v_nblks(bb), nullptr)));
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

/// Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
[[nodiscard]] AlVal xa_be_leaf_ub_effects(auto is, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    return xa_be_leaf_ub_effects(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(ins))), [&]() { return al_cons(al_cons(xa_be_leaf_rw_op(ins), xa_be_leaf_rw_d0(ins)), acc); }, [&]() { return acc; })
    );
  }
}

/// Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
/// (with the copy suffix); nil for a fresh R6 block.
[[nodiscard]] AlVal xa_be_leaf_ub_origin(auto log, auto bn) {
  if (al_is_null(log)) {
    return al_cons(bn, "");
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r0")) &&
    al_is_pair(al_nth(int64_t{2}, al_head(log))) &&
    al_truthy(al_member(bn, al_nth(int64_t{2}, al_head(log))))) {
    return al_cons(al_nth(int64_t{1}, al_head(log)), al_sub(bn, al_len(al_nth(int64_t{1}, al_head(log))), al_len(bn)));
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r0")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn) &&
    al_eq(al_nth(int64_t{2}, al_head(log)), al_sym("bail"))) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r6ok")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn)) {
    return nullptr;
  } else {
    return xa_be_leaf_ub_origin(al_tail(log), bn);
  }
}

/// Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body.
[[nodiscard]] AlVal xa_be_leaf_ub_deleted(auto log, auto bn, auto acc) {
  if (al_is_null(log)) {
    return acc;
  } else if (al_is_pair(al_head(log)) &&
    (xa_list_len(al_head(log)) == int64_t{4}) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn)) {
    return xa_be_leaf_ub_deleted(
      al_tail(log),
      bn,
      al_cons(al_cons(al_nth(int64_t{3}, al_head(log)), al_nth(int64_t{2}, al_head(log))), acc)
    );
  } else {
    return xa_be_leaf_ub_deleted(al_tail(log), bn, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r8_p(auto log, auto bn) {
  if (al_is_null(log)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r8")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn)) {
    return true;
  } else {
    return xa_be_leaf_ub_r8_p(al_tail(log), bn);
  }
}

/// Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
/// consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
[[nodiscard]] AlVal xa_be_leaf_ub_minus_dels(auto es, auto dels, auto sfx) {
  return xa_be_leaf_ub_minus_dels_acc(es, dels, sfx, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_minus_dels_acc(auto es, auto dels, auto sfx, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else if (al_truthy(al_tail(al_head(es))) &&
    al_truthy(al_member(al_cons(al_head(al_head(es)), al_cat(al_tail(al_head(es)), sfx)), dels))) {
    return xa_be_leaf_ub_minus_dels_acc(al_tail(es), dels, sfx, acc);
  } else if (al_is_null(al_tail(al_head(es))) &&
    al_truthy(al_member(al_cons(al_head(al_head(es)), nullptr), dels))) {
    return xa_be_leaf_ub_minus_dels_acc(
      al_tail(es),
      xa_be_leaf_rw_list_rm(dels, al_cons(al_head(al_head(es)), nullptr)),
      sfx,
      acc
    );
  } else {
    return xa_be_leaf_ub_minus_dels_acc(
      al_tail(es),
      dels,
      sfx,
      al_cons(al_cons(al_head(al_head(es)), al_if(al_truthy(al_tail(al_head(es))), [&]() { return al_cat(al_tail(al_head(es)), sfx); }, [&]() { return nullptr; })), acc)
    );
  }
}

/// Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
/// clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
/// block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
/// rejects.
[[nodiscard]] AlVal xa_be_leaf_ub_effects_ok_p(auto fn_pre, auto lfn, auto log) {
  const auto pb = xa_be_leaf_ub_blk_index(xa_air_fn_blocks(fn_pre), int64_t{0}, AlMap{});
  const auto lb = xa_air_fn_blocks(lfn);
  return xa_be_leaf_ub_effects_blks(pb, lb, int64_t{0}, xa_air_v_nblks(lb), log);
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_index(auto bs, auto i, auto m) {
  if (i >= xa_air_v_nblks(bs)) {
    return m;
  } else {
    return xa_be_leaf_ub_blk_index(
      bs,
      al_fx_add(i, int64_t{1}),
      al_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), xa_air_v_blk_at(bs, i))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_effects_blks(auto pb, auto lb, auto i, auto n, auto log) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(lb, i);
    const auto bn = xa_air_blk_name(b);
    const auto o = xa_be_leaf_ub_origin(log, bn);
    const auto le = xa_be_leaf_ub_effects(
      xa_air_blk_insts(b),
      int64_t{0},
      xa_air_v_ninsts(xa_air_blk_insts(b)),
      nullptr
    );
    return al_and(
      [&]() -> AlVal {
        if (al_is_null(o)) {
          return al_is_null(le);
        } else if (!(al_has(pb, al_head(o)))) {
          return nullptr;
        } else if (al_truthy(xa_be_leaf_ub_r8_p(log, bn))) {
          return al_and(
            al_is_null(le),
            [&]() -> AlVal {
              return xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b));
            }
          );
        } else {
          const auto p = al_get(pb, al_head(o));
          const auto pe = xa_be_leaf_ub_effects(
            xa_air_blk_insts(p),
            int64_t{0},
            xa_air_v_ninsts(xa_air_blk_insts(p)),
            nullptr
          );
          return al_equal(xa_be_leaf_ub_minus_dels(pe, xa_be_leaf_ub_deleted(log, bn, nullptr), al_tail(o)), le);
        }
      }(),
      [&]() -> AlVal {
        return xa_be_leaf_ub_effects_blks(pb, lb, al_fx_add(i, int64_t{1}), n, log);
      }
    );
  }
}

/// True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint).
[[nodiscard]] AlVal xa_be_leaf_ub_removed_p(auto log, auto bn) {
  if (al_is_null(log)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("prune")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn)) {
    return true;
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r0")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn) &&
    al_is_pair(al_nth(int64_t{2}, al_head(log)))) {
    return true;
  } else {
    return xa_be_leaf_ub_removed_p(al_tail(log), bn);
  }
}

/// Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
/// (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
/// the log proves its block removed; the clone never gains an exit the replay does not explain.
[[nodiscard]] AlVal xa_be_leaf_ub_exits_ok_p(auto fn_pre, auto lfn, auto log) {
  return xa_be_leaf_ub_exits_blks(
    xa_air_fn_blocks(fn_pre),
    int64_t{0},
    xa_be_leaf_ub_blk_index(xa_air_fn_blocks(lfn), int64_t{0}, AlMap{}),
    log
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_exits_blks(auto bs, auto i, auto lm, auto log) {
  if (i >= xa_air_v_nblks(bs)) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    const auto bn = xa_air_blk_name(b);
    const auto op = al_str(xa_air_term_op(xa_air_blk_term(b)));
    const auto c = al_if(al_has(lm, bn), [&]() { return al_get(lm, bn); }, [&]() { return nullptr; });
    const auto cop = al_if(al_truthy(c), [&]() { return al_str(xa_air_term_op(xa_air_blk_term(c))); }, [&]() { return ""; });
    return al_and(
      [&]() -> AlVal {
        if (!(al_equal(op, "ret") || al_equal(op, "trap"))) {
          return true;
        } else if (al_is_null(c)) {
          return al_or(
            xa_be_leaf_ub_removed_p(log, bn),
            [&]() -> AlVal {
              return xa_be_leaf_ub_r0_split_p(log, bn);
            }
          );
        } else if (al_equal(op, "ret")) {
          return (al_equal(cop, "ret") || al_equal(cop, "br"));
        } else {
          return al_and(
            xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)),
            [&]() -> AlVal {
              return al_or(
                xa_be_leaf_ub_r8_p(log, bn),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b));
                }
              );
            }
          );
        }
      }(),
      [&]() -> AlVal {
        return xa_be_leaf_ub_exits_blks(bs, al_fx_add(i, int64_t{1}), lm, log);
      }
    );
  }
}

/// True when bn was split by R0 (its exits live on in the copies, each checked through its own origin).
[[nodiscard]] AlVal xa_be_leaf_ub_r0_split_p(auto log, auto bn) {
  if (al_is_null(log)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{0}, al_head(log)), al_sym("r0")) &&
    al_equal(al_nth(int64_t{1}, al_head(log)), bn) &&
    al_is_pair(al_nth(int64_t{2}, al_head(log)))) {
    return true;
  } else {
    return xa_be_leaf_ub_r0_split_p(al_tail(log), bn);
  }
}

/// Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
[[nodiscard]] AlVal xa_be_leaf_ub_replay(auto ref, auto steps) {
  if (al_is_null(steps)) {
    return ref;
  } else {
    const auto r = xa_be_leaf_ub_step(ref, al_head(steps));
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_ub_replay(r, al_tail(steps));
    }
  }
}

/// The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
/// from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
/// `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
/// `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
/// or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script) {
  return (!(al_is_null(xa_be_leaf_ub_verify_fn_ref(fn_pre, lfn_unpriv, cps, cret, script))));
}

/// The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
/// verifiers consume), or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn_ref(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script) {
  const auto ref = [&]() -> AlVal {
    if (al_truthy(xa_be_leaf_ub_size_ok_p(fn_pre)) &&
      al_truthy(xa_be_leaf_ub_size_ok_p(lfn_unpriv))) {
      return xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fn_pre, cps, cret), script);
    } else {
      return al_sym("fail");
    }
  }();
  if ((!(al_eq(ref, al_sym("fail")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "noguard")))) &&
    al_truthy(xa_be_leaf_ub_final_ok_p(ref)) &&
    al_truthy([&]() -> AlVal {
      const auto rf = xa_be_leaf_ub_mk_unpriv(ref);
      const auto de = [&]() -> AlVal {
        const auto e = xa_air_fn_effects(fn_pre);
        if (al_is_null(e)) {
          return int64_t{0};
        } else {
          return e;
        }
      }();
      const auto allow = (de | (al_truthy(xa_be_leaf_ub_has_bail_p(ref, al_get(ref, "order"))) ? int64_t{288} : int64_t{0}));
      const auto ue = xa_air_fn_effects(rf);
      return al_and(
        ((ue & allow) == ue),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_ub_fn_equal_p(rf, lfn_unpriv),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_effects_ok_p(fn_pre, lfn_unpriv, al_get(ref, "log")),
                [&]() -> AlVal {
                  return xa_be_leaf_ub_exits_ok_p(fn_pre, lfn_unpriv, al_get(ref, "log"));
                }
              );
            }
          );
        }
      );
    }())) {
    return ref;
  } else {
    return nullptr;
  }
}

/// Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
/// division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
/// with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
/// division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
/// expected copy-chain shape).
[[nodiscard]] AlVal xa_be_leaf_ub_wits(auto f, auto nz) {
  return xa_be_leaf_ub_wits_b(
    xa_air_fn_blocks(f),
    int64_t{0},
    al_if(al_is_null(nz), [&]() { return AlMap{}; }, [&]() { return nz; }),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_wits_b(auto bs, auto i, auto nz, auto acc) {
  if (i >= xa_air_v_nblks(bs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_wits_b(
      bs,
      al_fx_add(i, int64_t{1}),
      nz,
      xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), int64_t{0}, nz, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_wits_is(auto is, auto k, auto nz, auto acc) {
  if (k >= xa_air_v_ninsts(is)) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(is, k);
    const auto d = xa_be_leaf_rw_d0(ins);
    return xa_be_leaf_ub_wits_is(
      is,
      al_fx_add(k, int64_t{1}),
      nz,
      al_if(al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(ins), sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))), [&]() { return al_cons(al_cons(d, al_if((al_truthy(d) && al_has(nz, d) && al_is_pair(al_get(nz, d))), [&]() { return al_get(nz, d); }, [&]() { return al_cons(al_sym("none"), nullptr); })), acc); }, [&]() { return acc; })
    );
  }
}

/// Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`.
[[nodiscard]] AlVal xa_be_leaf_ub_verify_air_p(auto f, auto allow_leaf_bail_p) {
  return al_head(xa_air_v_verify_fn_opts2(
    f,
    nullptr,
    al_put(AlMap{}, xa_air_fn_name(f), f),
    AlMap{},
    nullptr,
    allow_leaf_bail_p
  ));
}

/// Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
/// enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
[[nodiscard]] AlVal xa_be_leaf_ub_max_blks() {
  return int64_t{96};
}

[[nodiscard]] AlVal xa_be_leaf_ub_max_insts() {
  return int64_t{640};
}

[[nodiscard]] AlVal xa_be_leaf_ub_ninsts(auto bs, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_leaf_ub_ninsts(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(bs, i))))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_size_ok_p(auto f) {
  const auto bs = xa_air_fn_blocks(f);
  const auto nb = xa_air_v_nblks(bs);
  return ((nb <= xa_be_leaf_ub_max_blks()) &&
    (xa_be_leaf_ub_ninsts(bs, int64_t{0}, nb, int64_t{0}) <= xa_be_leaf_ub_max_insts()));
}

/// True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
[[nodiscard]] AlVal xa_be_leaf_ub_sig_p(auto cps, auto cret) {
  return al_and(
    xa_be_x64_leaf_in_p(
      cret,
      sexp("i64", "int", "u64", "i32", "u32", "bool", "void", "f64")
    ),
    [&]() -> AlVal {
      return xa_be_leaf_ub_cps_ok_p(cps);
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_cps_ok_p(auto cps) {
  if (al_is_null(cps)) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    xa_be_x64_param_fty(al_head(cps)),
    sexp("i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64")
  ))) {
    return xa_be_leaf_ub_cps_ok_p(al_tail(cps));
  } else {
    return nullptr;
  }
}

/// Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_search(auto fn_pre, auto cps, auto cret) {
  const auto ref0 = xa_be_leaf_rw_of_fn(fn_pre, cps, cret);
  const auto s0 = xa_be_leaf_ub_phase0(al_list(ref0, nullptr, nullptr));
  const auto rr = xa_be_leaf_ub_rounds(
    s0,
    int64_t{1},
    al_fx_add(xa_list_len(al_get(al_nth(int64_t{0}, s0), "order")), int64_t{8})
  );
  const auto s1 = xa_be_leaf_ub_finish(al_head(rr), al_fx_add(al_tail(rr), int64_t{1}));
  const auto ref = al_nth(int64_t{0}, s1);
  if (al_truthy(xa_be_leaf_ub_final_ok_p(ref))) {
    return al_list(xa_be_leaf_ub_mk_unpriv(ref), al_reverse(al_nth(int64_t{1}, s1)), ref);
  } else {
    return nullptr;
  }
}

/// Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
/// returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
/// witnesses re-derived by the validator's replay, or nil to decline cleanly.
[[nodiscard]] AlVal xa_be_leaf_unify(auto fn, auto cps, auto cret) {
  if ((!(al_truthy(xa_be_leaf_ub_sig_p(cps, cret)))) ||
    (!(xa_list_len(xa_air_fn_params(fn)) == xa_list_len(cps))) ||
    (!al_truthy(xa_be_leaf_ub_size_ok_p(fn))) ||
    (!(al_truthy(xa_be_leaf_ub_verify_air_p(fn, nullptr))))) {
    return nullptr;
  } else {
    const auto sr = xa_be_leaf_ub_search(fn, cps, cret);
    const auto vref = [&]() -> AlVal {
      if (al_truthy(sr) && al_truthy(xa_be_leaf_ub_verify_air_p(al_nth(int64_t{0}, sr), true))) {
        return xa_be_leaf_ub_verify_fn_ref(
          fn,
          al_nth(int64_t{0}, sr),
          cps,
          cret,
          al_nth(int64_t{1}, sr)
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(vref)) {
      return nullptr;
    } else {
      const auto u = al_nth(int64_t{0}, sr);
      const auto lfn = xa_air_mk_fn(
        xa_air_fn_name(u),
        xa_air_fn_params(u),
        xa_air_fn_rets(u),
        xa_air_fn_effects(u),
        xa_air_fn_caps(u),
        xa_air_fn_blocks(u),
        xa_air_fn_valtbl(u),
        xa_air_fn_valord(u),
        xa_air_fn_blkidx(u),
        xa_append_fast(xa_air_fn_attrs(u), al_list("no-tc", "noguard"))
      );
      if (al_truthy(xa_be_leaf_ub_attrs_delta_p(lfn, u))) {
        return al_list(
          lfn,
          u,
          al_nth(int64_t{1}, sr),
          al_get(vref, "tags"),
          xa_be_leaf_ub_wits(u, al_get(vref, "nz"))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
[[nodiscard]] AlVal xa_be_leaf_ub_attrs_delta_p(auto lfn, auto u) {
  return (al_equal(xa_air_fn_attrs(lfn), xa_append_fast(xa_air_fn_attrs(u), al_list("no-tc", "noguard"))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "noguard")))) &&
    al_equal(xa_air_fn_params(lfn), xa_air_fn_params(u)) &&
    al_equal(xa_air_fn_rets(lfn), xa_air_fn_rets(u)) &&
    al_eq(xa_air_fn_blocks(lfn), xa_air_fn_blocks(u)) &&
    al_equal(xa_air_fn_effects(lfn), xa_air_fn_effects(u)) &&
    al_equal(xa_air_fn_caps(lfn), xa_air_fn_caps(u)));
}

/// True when AIR function f contains a `(trap "leaf_bail")` terminator.
[[nodiscard]] AlVal xa_be_leaf_fn_has_bail_p(auto f) {
  return xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(f), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_fn_bail_blks(auto bs, auto i) {
  if (i >= xa_air_v_nblks(bs)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i))))) {
    return true;
  } else {
    return xa_be_leaf_fn_bail_blks(bs, al_fx_add(i, int64_t{1}));
  }
}

/// Representation tags of the C parameters in order, from the unified result's tag map.
[[nodiscard]] AlVal xa_be_leaf_ub_tag_list(auto fps, auto m) {
  return xa_be_leaf_ub_tag_list_acc(fps, m, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_tag_list_acc(auto fps, auto m, auto acc) {
  if (al_is_null(fps)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_tag_list_acc(
      al_tail(fps),
      m,
      al_cons(al_get(m, xa_air_v_param_name(al_head(fps))), acc)
    );
  }
}

/// Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_tags(auto fn, auto params, auto ret_ty) {
  const auto r = xa_be_leaf_unify(fn, params, ret_ty);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_cons(al_nth(int64_t{0}, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), al_nth(int64_t{3}, r)));
  }
}

/// Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
/// module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
[[nodiscard]] AlVal xa_be_leaf_unify_mod(auto fn, auto fn_map, auto cps, auto cret) {
  const auto fn_pre = xa_be_leaf_splice_helpers(fn, fn_map);
  if (al_is_null(fn_pre)) {
    return nullptr;
  } else {
    return xa_be_leaf_unify(fn_pre, cps, cret);
  }
}

/// Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_wits_mod(auto fn, auto fn_map, auto params, auto ret_ty) {
  const auto r = xa_be_leaf_unify_mod(fn, fn_map, params, ret_ty);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_list(
      al_nth(int64_t{0}, r),
      xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), al_nth(int64_t{3}, r)),
      al_nth(int64_t{4}, r)
    );
  }
}

/// Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
/// per-division witnesses in AIR order for the MIR division check), or nil.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_wits(auto fn, auto params, auto ret_ty) {
  return xa_be_leaf_unbox_air_wits_mod(fn, nullptr, params, ret_ty);
}

/// Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil.
[[nodiscard]] AlVal xa_be_leaf_unbox_air(auto fn, auto params, auto ret_ty) {
  const auto r = xa_be_leaf_unbox_air_tags(fn, params, ret_ty);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_head(r);
  }
}

/// True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
[[nodiscard]] AlVal xa_be_leaf_legacy_tags_p(auto tags) {
  if (al_is_null(tags)) {
    return true;
  } else if (al_truthy(al_member(al_head(tags), sexp("tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64")))) {
    return xa_be_leaf_legacy_tags_p(al_tail(tags));
  } else {
    return nullptr;
  }
}

/// Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
/// register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
/// every other parameter keeps its C type.
[[nodiscard]] AlVal xa_be_leaf_entry_params(auto params, auto tags) {
  return xa_be_leaf_entry_params_acc(params, tags, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_entry_params_acc(auto params, auto tags, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto tg = al_if(al_is_pair(tags), [&]() { return al_head(tags); }, [&]() { return nullptr; });
    const auto nm = al_if(al_is_pair(al_head(params)), [&]() { return al_head(al_head(params)); }, [&]() { return "p"; });
    return xa_be_leaf_entry_params_acc(
      al_tail(params),
      al_if(al_is_pair(tags), [&]() { return al_tail(tags); }, [&]() { return nullptr; }),
      al_cons([&]() -> AlVal {
        if (al_equal(tg, "raw-u64-mod")) {
          return al_cons(nm, "leaf-raw64");
        } else if (al_equal(tg, "raw-bool")) {
          return al_cons(nm, "leaf-rawbool");
        } else if (al_equal(tg, "tagged-56-ptr")) {
          return al_cons(nm, "leaf-ptr56");
        } else {
          return al_head(params);
        }
      }(), acc)
    );
  }
}

/// True when entry-packed parameter type fty holds a tagged fixnum after packing.
[[nodiscard]] AlVal xa_be_leaf_tagged_fty_p(auto fty) {
  return al_or(xa_be_x64_leaf_int_fty_p(fty), [&]() -> AlVal { return al_equal(fty, "leaf-ptr56"); });
}

/// MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
[[nodiscard]] AlVal xa_be_leaf_clone_ret_ty(auto lfn) {
  if (al_equal(xa_air_fn_rets(lfn), al_list("f64"))) {
    return "f64";
  } else {
    return "raw";
  }
}

