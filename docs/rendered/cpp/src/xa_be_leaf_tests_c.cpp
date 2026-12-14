// [Alien pure view (cpp) | 80 fns, 0 structs | 6 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_leaf_stc_ffff();
[[nodiscard]] AlVal xa_be_leaf_stc_max(auto xs, auto m);
[[nodiscard]] AlVal xa_be_leaf_stc_a64_words(auto ws);
[[nodiscard]] AlVal xa_be_leaf_stc_words_rev(auto ws, auto acc);
[[nodiscard]] AlVal xa_be_leaf_stc_bundle(auto leaf_p);
[[nodiscard]] AlVal xa_be_leaf_stc_macho_shape(auto leaf_p);
[[nodiscard]] AlVal xa_be_leaf_stc_macho_payload();
[[nodiscard]] AlVal xa_be_leaf_stc_drv_tier(auto src, auto c_sym, auto cps, auto cret, auto tgt);
[[nodiscard]] AlVal xa_be_leaf_stc_t9_fast(auto isa, auto c_sym, auto op);
[[nodiscard]] AlVal xa_be_leaf_stc_fm(auto fs, auto m);
[[nodiscard]] AlVal xa_be_leaf_fx_gmc_t(auto p1, auto m1, auto sty);
[[nodiscard]] AlVal xa_be_leaf_stc_ret_imm_b(auto blks, auto b, auto nb, auto found);
[[nodiscard]] AlVal xa_be_leaf_fx_dead_calls_loop(auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_stc_fixw_fast(auto isa, auto c_sym, auto src);

/// `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
[[nodiscard]] AlVal xa_be_leaf_fx_f64wide() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
      "    (block entry ((a val) (b val) (c val) (d val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_0 lb_3))",
      "    (block lb_0 ()",
      "      (= (l_3 val) (h.refine a (fact (tag 5))))",
      "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
      "      (= (l_5 i64) (l.and l_4 (i 248)))",
      "      (= (l_6 b1) (l.eq l_5 (i 216)))",
      "      (br l_6 lb_2 lb_3))",
      "    (block lb_2 ()",
      "      (= (l_8 i64) (l.val.bits b))",
      "      (= (l_9 i64) (l.and l_8 (i 7)))",
      "      (= (l_10 b1) (l.eq l_9 (i 5)))",
      "      (br l_10 lb_4 lb_3))",
      "    (block lb_4 ()",
      "      (= (l_11 val) (h.refine b (fact (tag 5))))",
      "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
      "      (= (l_13 i64) (l.and l_12 (i 248)))",
      "      (= (l_14 b1) (l.eq l_13 (i 216)))",
      "      (br l_14 lb_6 lb_3))",
      "    (block lb_6 ()",
      "      (= (l_16 i64) (l.val.bits c))",
      "      (= (l_17 i64) (l.and l_16 (i 7)))",
      "      (= (l_18 b1) (l.eq l_17 (i 5)))",
      "      (br l_18 lb_7 lb_3))",
      "    (block lb_7 ()",
      "      (= (l_19 val) (h.refine c (fact (tag 5))))",
      "      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
      "      (= (l_21 i64) (l.and l_20 (i 248)))",
      "      (= (l_22 b1) (l.eq l_21 (i 216)))",
      "      (br l_22 lb_9 lb_3))",
      "    (block lb_9 ()",
      "      (= (l_24 i64) (l.val.bits d))",
      "      (= (l_25 i64) (l.and l_24 (i 7)))",
      "      (= (l_26 b1) (l.eq l_25 (i 5)))",
      "      (br l_26 lb_10 lb_3))",
      "    (block lb_10 ()",
      "      (= (l_27 val) (h.refine d (fact (tag 5))))",
      "      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
      "      (= (l_29 i64) (l.and l_28 (i 248)))",
      "      (= (l_30 b1) (l.eq l_29 (i 216)))",
      "      (br l_30 body_0 lb_3))",
      "    (block body_0 ()",
      "      (= (l_32 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_33 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_34 f64) (l.fmul l_32 l_33))",
      "      (= (l_35 f64) (l.load (type f64) c (i 3)))",
      "      (= (l_36 f64) (l.load (type f64) d (i 3)))",
      "      (= (l_37 f64) (l.fmul l_35 l_36))",
      "      (= (l_40 f64) (l.fadd l_32 l_35))",
      "      (= (l_43 f64) (l.fadd l_33 l_36))",
      "      (= (l_44 f64) (l.fsub l_34 l_37))",
      "      (= (l_45 f64) (l.fsub l_40 l_43))",
      "      (= (l_46 f64) (l.fmul l_44 l_45))",
      "      (= (l_47 f64) (l.fadd l_34 l_40))",
      "      (= (l_48 f64) (l.fmul l_46 l_47))",
      "      (= (l_49 f64) (l.fmul l_34 l_43))",
      "      (= (l_50 f64) (l.fadd l_48 l_49))",
      "      (= (l_51 f64) (l.fmul l_37 l_40))",
      "      (= (l_52 f64) (l.fmul l_45 l_47))",
      "      (= (l_53 f64) (l.fsub l_44 l_52))",
      "      (= (l_54 f64) (l.fadd l_51 l_53))",
      "      (= (l_55 f64) (l.fadd l_50 l_54))",
      "      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_56 (i 8) l_55)",
      "      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
      "      (ret r23))",
      "    (block lb_3 ()",
      "      (attrs cold)",
      "      (trap (sym type))))"
    )
  );
}

/// Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
/// draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
/// picker negative of Test #11). cs-p selects the framed callee-saved target.
[[nodiscard]] AlVal xa_be_leaf_stc_w64_mir(auto w64_p, auto cs_p) {
  const auto u = xa_be_leaf_unify(
    xa_be_leaf_st_fn(xa_be_leaf_fx_f64wide(), "f64-wide"),
    xa_be_leaf_stc_ffff(),
    "f64"
  );
  if (al_is_null(u)) {
    return nullptr;
  } else {
    return xa_be_x64_leaf_u_compile(
      al_nth(int64_t{0}, u),
      "f",
      "t",
      al_if(al_truthy(cs_p), [&]() { return xa_be_x64_leaf_ra_tgt_cs(true); }, [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }),
      al_if(al_truthy(w64_p), [&]() { return xa_tgt_lookup("x86-64-pc-windows-msvc"); }, [&]() { return nullptr; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_ffff() {
  return sexp(al_cons("a", "f64"), al_cons("b", "f64"), al_cons("c", "f64"), al_cons("d", "f64"));
}

/// Highest XMM register a MIR names (-1 without XMM operands).
[[nodiscard]] AlVal xa_be_leaf_stc_max_xmm(auto mir) {
  const auto us = xa_be_x64_leaf_xmm_used(mir, nullptr);
  if (al_eq(us, al_sym("unknown"))) {
    return int64_t{99};
  } else {
    return xa_be_leaf_stc_max(us, int64_t{-1});
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_max(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_be_leaf_stc_max(
      al_tail(xs),
      al_if((al_head(xs) > m), [&]() { return al_head(xs); }, [&]() { return m; })
    );
  }
}

/// Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
[[nodiscard]] AlVal xa_be_leaf_stc_w64_tier(auto mir, auto cs_p) {
  if (al_is_null(mir)) {
    return int64_t{-1};
  } else {
    const auto r = xa_be_x64_leaf_u_clone_checked(
      mir,
      "f",
      "t",
      nullptr,
      true,
      cs_p,
      nullptr,
      true,
      nullptr
    );
    if (al_is_null(r)) {
      return int64_t{0};
    } else {
      return al_at_c<1>(r);
    }
  }
}

/// Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
/// selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
/// xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
[[nodiscard]] AlVal xa_be_leaf_stc_xmm_cases() {
  const auto f29 = xa_air_list_to_vec(xa_be_leaf_st_rep(nullptr, int64_t{29}, nullptr));
  const auto fw = xa_be_x64_fr_with_xmm_cands(
    f29,
    sexp(int64_t{5}, int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, int64_t{0})
  );
  const auto nw = xa_be_leaf_stc_w64_mir(true, true);
  const auto no = xa_be_leaf_stc_w64_mir(nullptr, true);
  return al_list(
    al_list(
      "w64-frame-default-candidates",
      xa_be_x64_fr_xmm_cands(f29),
      sexp(int64_t{15}, int64_t{14}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
    ),
    al_list(
      "w64-frame-leaf-candidates",
      xa_be_x64_fr_xmm_cands(fw),
      sexp(int64_t{5}, int64_t{4}, int64_t{3}, int64_t{2}, int64_t{1}, int64_t{0})
    ),
    al_list(
      "w64-frame-nil-candidates-unchanged",
      al_eq(xa_be_x64_fr_with_xmm_cands(f29, nullptr), f29),
      true
    ),
    al_list("w64-picker-first-volatile", xa_be_x64_pick_xmm_temp(fw, nullptr), int64_t{5}),
    al_list(
      "w64-picker-forbid-skips",
      xa_be_x64_pick_xmm_temp(fw, sexp(int64_t{5}, int64_t{4})),
      int64_t{3}
    ),
    al_list(
      "default-picker-unchanged",
      xa_be_x64_pick_xmm_temp(f29, sexp(int64_t{15})),
      int64_t{14}
    ),
    al_list(
      "w64-direct-temps-no-xmm-above-5",
      (xa_be_leaf_stc_max_xmm(nw) <= int64_t{5}),
      true
    ),
    al_list("w64-direct-temps-clone-tier1", xa_be_leaf_stc_w64_tier(nw, true), int64_t{1}),
    al_list(
      "w64-forced-old-picker-names-xmm14-15",
      (xa_be_leaf_stc_max_xmm(no) >= int64_t{14}),
      true
    ),
    al_list(
      "w64-forced-old-picker-clone-rejected",
      xa_be_leaf_stc_w64_tier(no, true),
      int64_t{0}
    )
  );
}

/// A two-record payload: a Tier-2 export and a declined one.
[[nodiscard]] AlVal xa_be_leaf_stc_recs() {
  return al_list(
    std::vector<AlVal>{
      "fa",
      int64_t{2},
      int64_t{16},
      int64_t{8},
      int64_t{32},
      int64_t{12},
      int64_t{48},
      int64_t{40},
    },
    std::vector<AlVal>{
      "nb",
      int64_t{0},
      int64_t{96},
      int64_t{20},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
    }
  );
}

/// Payload s with byte i replaced by v.
[[nodiscard]] AlVal xa_be_leaf_stc_poke(auto s, auto i, auto v) {
  return al_bytes_concat(al_list(
    al_sub(s, int64_t{0}, i),
    xa_dwc_bytes(al_list(v)),
    al_sub(s, al_fx_add(i, int64_t{1}), al_len(s))
  ));
}

[[nodiscard]] AlVal xa_be_leaf_stc_meta_cases() {
  const auto p = xa_be_leaf_gm_encode(xa_be_leaf_stc_recs());
  const auto d = xa_be_leaf_gm_decode(p);
  return al_list(
    al_list(
      "gm-size-exact",
      al_len(p),
      al_fx_add(al_fx_add(int64_t{16}, int64_t{80}), int64_t{6})
    ),
    al_list("gm-magic", al_sub(p, int64_t{0}, int64_t{8}), "ALNLEAF1"),
    al_list(
      "gm-roundtrip-names",
      al_list(al_at_c<0>(al_nth(int64_t{0}, d)), al_at_c<0>(al_nth(int64_t{1}, d))),
      al_list("fa", "nb")
    ),
    al_list(
      "gm-roundtrip-extents",
      al_list(
        al_at_c<3>(al_nth(int64_t{0}, d)),
        al_at_c<4>(al_nth(int64_t{0}, d)),
        al_at_c<5>(al_nth(int64_t{0}, d)),
        al_at_c<6>(al_nth(int64_t{0}, d)),
        al_at_c<7>(al_nth(int64_t{0}, d)),
        al_at_c<8>(al_nth(int64_t{0}, d))
      ),
      al_list(int64_t{16}, int64_t{8}, int64_t{32}, int64_t{12}, int64_t{48}, int64_t{40})
    ),
    al_list(
      "gm-tier0-zero-fields",
      al_list(
        al_at_c<1>(al_nth(int64_t{1}, d)),
        al_at_c<5>(al_nth(int64_t{1}, d)),
        al_at_c<7>(al_nth(int64_t{1}, d))
      ),
      al_list(int64_t{0}, int64_t{0}, int64_t{0})
    ),
    al_list(
      "gm-rejects-bad-magic",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{0}, int64_t{66})),
      nullptr
    ),
    al_list(
      "gm-rejects-version-2",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{8}, int64_t{2})),
      nullptr
    ),
    al_list("gm-rejects-trailing-byte", xa_be_leaf_gm_decode(al_cat(p, "x")), nullptr),
    al_list(
      "gm-rejects-truncated",
      xa_be_leaf_gm_decode(al_sub(p, int64_t{0}, al_fx_sub(al_len(p), int64_t{1}))),
      nullptr
    ),
    al_list(
      "gm-rejects-text-sec-2",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{24}, int64_t{2})),
      nullptr
    ),
    al_list(
      "gm-rejects-reserved",
      xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, int64_t{28}, int64_t{1})),
      nullptr
    ),
    al_list(
      "gm-rejects-tier0-with-fast",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "nb",
              int64_t{0},
              int64_t{96},
              int64_t{20},
              int64_t{120},
              int64_t{4},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-tier1-zero-slow",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{1},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-overlap",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{1},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{40},
            },
            std::vector<AlVal>{
              "nb",
              int64_t{0},
              int64_t{60},
              int64_t{4},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-dup-names",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{0},
              int64_t{16},
              int64_t{8},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            },
            std::vector<AlVal>{
              "fa",
              int64_t{0},
              int64_t{32},
              int64_t{8},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-rejects-tier3",
      xa_be_leaf_gm_decode(
        xa_be_leaf_gm_encode(
          al_list(
            std::vector<AlVal>{
              "fa",
              int64_t{3},
              int64_t{16},
              int64_t{8},
              int64_t{32},
              int64_t{12},
              int64_t{48},
              int64_t{40},
            }
          )
        )
      ),
      nullptr
    ),
    al_list(
      "gm-empty-payload-ok",
      xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(nullptr)),
      nullptr
    ),
    al_list(
      "gm-nops-10",
      xa_dwc_bytes(
        al_reverse(al_list(
          int64_t{102},
          int64_t{46},
          int64_t{15},
          int64_t{31},
          int64_t{132},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ))
      ),
      xa_be_leaf_gm_nops(int64_t{10})
    ),
    al_list("gm-nops-12", al_len(xa_be_leaf_gm_nops(int64_t{12})), int64_t{12}),
    al_list(
      "gm-x64-fill-nops",
      xa_be_leaf_gm_x64_fill_p(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{15})),
        int64_t{1},
        int64_t{16}
      ),
      true
    ),
    al_list(
      "gm-x64-fill-rejects-int3",
      xa_be_leaf_gm_x64_fill_p(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{14}), xa_dwc_bytes(al_list(int64_t{204}))),
        int64_t{1},
        int64_t{16}
      ),
      nullptr
    ),
    al_list(
      "gm-x64-end-before-fill",
      xa_be_leaf_gm_end(
        al_cat(xa_dwc_bytes(al_list(int64_t{195})), xa_be_leaf_gm_nops(int64_t{15})),
        "x86-64",
        int64_t{0},
        int64_t{16}
      ),
      int64_t{1}
    ),
    al_list(
      "gm-a64-end-before-nops",
      xa_be_leaf_gm_end(
        xa_be_leaf_stc_a64_words(
          al_list(
            int64_t{3596551104LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL},
            int64_t{3573751839LL}
          )
        ),
        "aarch64",
        int64_t{0},
        int64_t{32}
      ),
      int64_t{4}
    ),
    al_list(
      "gm-a64-end-no-fill",
      xa_be_leaf_gm_end(
        xa_be_leaf_stc_a64_words(al_list(int64_t{3596551104LL}, int64_t{3596551104LL})),
        "aarch64",
        int64_t{0},
        int64_t{8}
      ),
      int64_t{8}
    ),
    al_list(
      "macho-leaf-header",
      xa_be_leaf_stc_macho_shape(true),
      al_list(int64_t{4}, int64_t{520}, int64_t{4}, "__leaf", int64_t{33554432})
    ),
    al_list(
      "macho-no-leaf-header",
      xa_be_leaf_stc_macho_shape(nullptr),
      al_list(int64_t{4}, int64_t{440}, int64_t{3}, "", int64_t{0})
    ),
    al_list(
      "macho-leaf-g-layout-ok",
      xa_dwo_m_layout_ok_p(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
      true
    ),
    al_list(
      "macho-leaf-shift",
      xa_dwo_m_leaf_d(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
      int64_t{80}
    ),
    al_list("macho-leaf-payload-verbatim", xa_be_leaf_stc_macho_payload(), p),
    al_list("elf-note-padded", (al_len(xa_obj_leaf_elf_note(p)) & int64_t{3}), int64_t{0}),
    al_list("elf-note-desc-roundtrip", xa_be_leaf_note_desc(xa_obj_leaf_elf_note(p)), p),
    al_list(
      "coff-alienlf-flags",
      al_nth(int64_t{4}, al_head(xa_obj_leaf_coff_dsecs(xa_be_leaf_stc_bundle(true), nullptr))),
      int64_t{1110444096}
    )
  );
}

/// Little-endian words as a byte string.
[[nodiscard]] AlVal xa_be_leaf_stc_a64_words(auto ws) {
  return xa_dwc_bytes(xa_be_leaf_stc_words_rev(ws, nullptr));
}

[[nodiscard]] AlVal xa_be_leaf_stc_words_rev(auto ws, auto acc) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_be_leaf_stc_words_rev(al_tail(ws), xa_be_leaf_md_u(al_head(ws), int64_t{4}, acc));
  }
}

/// A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
[[nodiscard]] AlVal xa_be_leaf_stc_bundle(auto leaf_p) {
  const auto b = xa_obj_mk_bundle(
    "aarch64",
    "darwin",
    "macho64",
    true,
    "",
    int64_t{0},
    int64_t{0},
    xa_be_leaf_stc_a64_words(al_list(int64_t{3596551104LL}, int64_t{3596551104LL})),
    nullptr,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    al_list(xa_obj_mk_sym("f", al_sym("text"), int64_t{0}, int64_t{0}, al_sym("func"))),
    nullptr
  );
  if (al_truthy(leaf_p)) {
    return xa_be_leaf_gm_set(b, xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()), nullptr);
  } else {
    return b;
  }
}

/// `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
[[nodiscard]] AlVal xa_be_leaf_stc_macho_shape(auto leaf_p) {
  const auto o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(leaf_p));
  return al_list(
    xa_dwo_rd(o, int64_t{16}, int64_t{4}),
    xa_dwo_rd(o, int64_t{20}, int64_t{4}),
    xa_dwo_rd(o, int64_t{96}, int64_t{4}),
    al_if(al_truthy(leaf_p), [&]() { return xa_be_leaf_gm_cstr(al_sub(o, int64_t{344}, int64_t{360}), int64_t{0}, int64_t{16}); }, [&]() { return ""; }),
    al_if(al_truthy(leaf_p), [&]() { return xa_dwo_rd(o, int64_t{408}, int64_t{4}); }, [&]() { return int64_t{0}; })
  );
}

/// The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
[[nodiscard]] AlVal xa_be_leaf_stc_macho_payload() {
  const auto o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(true));
  return al_sub(o, xa_dwo_rd(o, int64_t{392}, int64_t{4}), al_fx_add(xa_dwo_rd(o, int64_t{392}, int64_t{4}), xa_dwo_rd(o, int64_t{384}, int64_t{8})));
}

/// Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
/// cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
/// pipeline declines.
// effects: (!fs-ro)
[[nodiscard]] AlVal xa_be_leaf_st_replay_file(auto path, auto fname, auto cps, auto cret) {
  const auto f = xa_be_leaf_st_fn(al_read_file(path), fname);
  const auto u = xa_be_leaf_unify(f, cps, cret);
  if (al_is_null(u)) {
    return al_list(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
  } else {
    return al_list(
      true,
      xa_be_leaf_ub_verify_fn(f, al_nth(int64_t{1}, u), cps, cret, al_nth(int64_t{2}, u)),
      xa_be_leaf_ub_verify_air_p(al_nth(int64_t{1}, u), true),
      (xa_list_len(xa_air_fn_rets(al_nth(int64_t{1}, u))) == int64_t{1}),
      xa_be_leaf_ub_attrs_delta_p(al_nth(int64_t{0}, u), al_nth(int64_t{1}, u)),
      xa_be_leaf_ub_tag_list(xa_air_fn_params(f), al_nth(int64_t{3}, u))
    );
  }
}

/// `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
/// parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
[[nodiscard]] AlVal xa_be_leaf_fx_f64addraw() {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func f64-add-raw ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div) loop-opt)",
      "    (block entry ((a val) (b val))",
      "      (= (l_0 i64) (l.val.bits a))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (l_2 b1) (l.eq l_1 (i 5)))",
      "      (br l_2 lb_2 lb_0))",
      "    (block lb_2 ()",
      "      (= (l_3 i64) (l.load (type i64) a (i -5)))",
      "      (= (l_4 i64) (l.and l_3 (i 248)))",
      "      (= (l_5 b1) (l.eq l_4 (i 216)))",
      "      (br l_5 lb_3 lb_0))",
      "    (block lb_3 ()",
      "      (= (l_6 f64) (l.load (type f64) a (i 3)))",
      "      (= (l_7 i64) (l.val.bits b))",
      "      (= (l_8 i64) (l.and l_7 (i 7)))",
      "      (= (l_9 b1) (l.eq l_8 (i 5)))",
      "      (br l_9 lb_4 lb_0))",
      "    (block lb_4 ()",
      "      (= (l_10 i64) (l.load (type i64) b (i -5)))",
      "      (= (l_11 i64) (l.and l_10 (i 248)))",
      "      (= (l_12 b1) (l.eq l_11 (i 216)))",
      "      (br l_12 lb_5 lb_0))",
      "    (block lb_5 ()",
      "      (= (l_13 f64) (l.load (type f64) b (i 3)))",
      "      (= (l_14 f64) (l.fadd l_6 l_13))",
      "      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
      "      (l.store (type f64) l_15 (i 8) l_14)",
      "      (= (l_16 val) (l.tag l_15 (i 5)))",
      "      (jump lb_1 l_16))",
      "    (block lb_0 ()",
      "      (attrs cold)",
      "      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
      "      (jump lb_1 l_17))",
      "    (block lb_1 ((r0 val))",
      "      (ret r0)))"
    )
  );
}

/// Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
[[nodiscard]] AlVal xa_be_leaf_stc_addraw() {
  return xa_be_leaf_unify(
    xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw"),
    sexp(al_cons("a", "f64"), al_cons("b", "f64")),
    "f64"
  );
}

[[nodiscard]] AlVal xa_be_leaf_stc_replay_cases() {
  const auto u = xa_be_leaf_stc_addraw();
  return al_list(
    al_list("f64-add-raw-untyped-unified", (!al_is_null(u)), true),
    al_list(
      "f64-add-raw-untyped-raw-carriers",
      [&]() -> AlVal {
        if (al_is_null(u)) {
          return nullptr;
        } else {
          return xa_be_leaf_ub_tag_list(
            xa_air_fn_params(xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw")),
            al_nth(int64_t{3}, u)
          );
        }
      }(),
      sexp("raw-f64", "raw-f64")
    ),
    al_list(
      "f64-add-raw-untyped-script",
      al_if(al_is_null(u), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, u)); }),
      sexp("r0", "r11f", "r6", "r6final")
    ),
    al_list(
      "f64-add-raw-untyped-no-cold-call",
      al_if(al_is_null(u), [&]() { return true; }, [&]() { return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "call.rt", nullptr); }),
      nullptr
    ),
    al_list(
      "f64-add-raw-untyped-box-gone",
      al_if(al_is_null(u), [&]() { return true; }, [&]() { return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "l.alloc", nullptr); }),
      nullptr
    ),
    al_list(
      "f64-add-raw-untyped-one-ret",
      al_if(al_is_null(u), [&]() { return int64_t{0}; }, [&]() { return xa_list_len(xa_air_fn_rets(al_nth(int64_t{1}, u))); }),
      int64_t{1}
    )
  );
}

/// A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
[[nodiscard]] AlVal xa_be_leaf_stc_hb(auto words, auto data, auto locals, auto globals) {
  return xa_be_leaf_gm_set(
    xa_obj_mk_bundle(
      "aarch64",
      "darwin",
      "macho64",
      true,
      "",
      int64_t{0},
      int64_t{0},
      xa_be_leaf_stc_a64_words(words),
      xa_dwc_bytes(data),
      int64_t{0},
      nullptr,
      nullptr,
      locals,
      globals,
      nullptr
    ),
    xa_be_leaf_gm_encode(nullptr),
    nullptr
  );
}

/// An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
[[nodiscard]] AlVal xa_be_leaf_stc_ir(auto code, auto data, auto globals) {
  return xa_be_leaf_gm_set(
    xa_be_a64_emit_obj_bundle(
      code,
      data,
      int64_t{0},
      globals,
      nullptr,
      xa_tgt_lookup("aarch64-apple-darwin"),
      nullptr
    ),
    xa_be_leaf_gm_encode(nullptr),
    nullptr
  );
}

/// The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
/// one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
/// merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
/// another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
/// label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
/// "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
/// root that moves T to another atom).
[[nodiscard]] AlVal xa_be_leaf_stc_hb_kind(auto kind) {
  const auto nop = int64_t{3573751839LL};
  const auto ret = int64_t{3596551104LL};
  const auto d8 = al_list(
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  if (al_equal(kind, "ws4")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{1409286208}, int64_t{2483027971LL}, ret, int64_t{0}, ret, ret),
      al_list(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      ),
      al_list(
        xa_obj_mk_sym("L_intra", al_sym("text"), int64_t{8}, int64_t{0}, al_sym("func")),
        xa_obj_mk_sym("d_off8", al_sym("data"), int64_t{8}, int64_t{8}, al_sym("obj"))
      ),
      al_list(
        xa_obj_mk_sym("fn_live", al_sym("text"), int64_t{0}, int64_t{16}, al_sym("func")),
        xa_obj_mk_sym("fn_helper", al_sym("text"), int64_t{16}, int64_t{4}, al_sym("func")),
        xa_obj_mk_sym("fn_dead", al_sym("text"), int64_t{20}, int64_t{4}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "backspan")) {
    return xa_be_leaf_stc_hb(
      al_list(nop, ret, nop, int64_t{1426063264}, ret, ret),
      d8,
      al_list(xa_obj_mk_sym("L_mid", al_sym("text"), int64_t{8}, int64_t{0}, al_sym("func"))),
      al_list(
        xa_obj_mk_sym("fn_a", al_sym("text"), int64_t{0}, int64_t{16}, al_sym("func")),
        xa_obj_mk_sym("fn_b", al_sym("text"), int64_t{20}, int64_t{4}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "globalonly")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{2483027972LL}, ret, nop, nop, nop, ret),
      d8,
      nullptr,
      al_list(
        xa_obj_mk_sym("fn_main", al_sym("text"), int64_t{0}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("fn_c", al_sym("text"), int64_t{8}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("g", al_sym("text"), int64_t{16}, int64_t{8}, al_sym("func"))
      )
    );
  } else if (al_equal(kind, "pageoff1")) {
    return xa_be_leaf_stc_ir(
      al_list(
        al_list(al_sym("lbl"), "pf_main"),
        al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "pf_tbl", int64_t{64}, int64_t{16}),
        al_list(al_sym("adrp-ldr-lbl"), int64_t{9}, "pf_tbl", int64_t{8}, int64_t{1}),
        al_list(al_sym("ret"))
      ),
      al_list(
        al_list(al_sym("lbl"), "pf_tbl"),
        al_list(al_sym("u64"), int64_t{1}),
        al_list(al_sym("u64"), int64_t{2}),
        al_list(al_sym("u64"), int64_t{3})
      ),
      al_list("pf_main")
    );
  } else if (al_equal(kind, "xid-a") || al_equal(kind, "xid-b")) {
    return xa_be_leaf_stc_ir(
      al_list(
        al_list(al_sym("lbl"), "xi_f"),
        al_if(al_equal(kind, "xid-a"), [&]() { return al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "xi_b", int64_t{64}, int64_t{0}); }, [&]() { return al_list(al_sym("adrp-ldr-lbl"), int64_t{8}, "xi_a", int64_t{64}, int64_t{8}); }),
        al_list(al_sym("ret"))
      ),
      al_list(
        al_list(al_sym("lbl"), "xi_a"),
        al_list(al_sym("u64"), int64_t{1}),
        al_list(al_sym("lbl"), "xi_b"),
        al_list(al_sym("u64"), int64_t{2})
      ),
      al_list("xi_f")
    );
  } else if (al_equal(kind, "xpart-a") || al_equal(kind, "xpart-b")) {
    return xa_be_leaf_stc_hb(
      al_list(int64_t{2483027973LL}, ret, nop, ret, nop, nop, ret),
      d8,
      [&]() -> AlVal {
        if (al_equal(kind, "xpart-a")) {
          return al_list(xa_obj_mk_sym("xp_t", al_sym("text"), int64_t{20}, int64_t{0}, al_sym("func")));
        } else {
          return al_list(
            xa_obj_mk_sym("xp_u", al_sym("text"), int64_t{16}, int64_t{0}, al_sym("func")),
            xa_obj_mk_sym("xp_t", al_sym("text"), int64_t{20}, int64_t{0}, al_sym("func"))
          );
        }
      }(),
      al_list(
        xa_obj_mk_sym("xp_main", al_sym("text"), int64_t{0}, int64_t{8}, al_sym("func")),
        xa_obj_mk_sym("xp_r", al_sym("text"), int64_t{8}, int64_t{8}, al_sym("func"))
      )
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-stc-hb-kind: unknown kind ", kind)));
  }
}

/// Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
/// symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_bundle(auto kind, auto path) {
  const auto b = xa_be_leaf_stc_hb_kind(kind);
  (void)(al_write_file(path, xa_obj_macho_emit(b)));
  (void)(al_write_file(al_cat(path, ".twin.o"), xa_obj_elf_emit(b)));
  (void)(al_write_file(al_cat(path, ".manifest"), xa_obj_leaf_manifest(b)));
  return true;
}

/// The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
/// `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
[[nodiscard]] AlVal xa_be_leaf_fx_sdivu(auto op) {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func sdiv-u ((a val) (b val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
      "    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 orok_3 orn_1))",
      "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
      "    (block ortr_4 () (attrs cold) (trap (sym type)))",
      "    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
      "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
      "    (block ortr_9 () (attrs cold) (trap (sym type)))",
      "    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
      "    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
      "    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
      "    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
      "      (br l_17 lb_3 lb_4))",
      "    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
      "    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
      "    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
      "    (block z_7 () (attrs cold) (trap (sym div0)))",
      al_cat("    (block ok_6 () (= (q_8 i64) (", op, " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
    )
  );
}

/// Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
/// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV,
/// AArch64 and, through the full leaf driver, Win64 with the `--win64-leaf-tier2` opt-in (declining without it).
[[nodiscard]] AlVal xa_be_leaf_stc_t9_cases() {
  const auto uu = sexp(al_cons("a", "u64"), al_cons("b", "u64"));
  const auto d = xa_be_leaf_fx_sdivu("l.sdiv");
  const auto r = xa_be_leaf_fx_sdivu("l.srem");
  const auto ud = xa_be_leaf_st_unify(d, uu, "u64");
  const auto ur = xa_be_leaf_st_unify(r, uu, "u64");
  return al_list(
    al_list(
      "t9-sdiv-full-replay",
      xa_be_leaf_st_sum(ud),
      al_list(sexp("raw-u64-mod", "raw-u64-mod"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t9-srem-full-replay",
      xa_be_leaf_st_sum(ur),
      al_list(sexp("raw-u64-mod", "raw-u64-mod"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t9-sdiv-script",
      al_if(al_is_null(ud), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, ud)); }),
      sexp("r11u", "r11u", "r5", "r8", "r6", "r6final", "r9")
    ),
    al_list(
      "t9-sdiv-witnessed-nz",
      al_and(
        ud,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ud), "l.sdiv", "nz");
        }
      ),
      true
    ),
    al_list(
      "t9-srem-witnessed-nz",
      al_and(
        ur,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ur), "l.srem", "nz");
        }
      ),
      true
    ),
    al_list(
      "t9-sdiv-w2-witness-no-sar",
      al_if(al_is_null(ud), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, ud); }),
      sexp(sexp("q_8", al_sym("w2")))
    ),
    al_list(
      "t9-sdiv-box-collapsed",
      al_and(
        ud,
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, ud), "call.rt", nullptr);
        }
      ),
      nullptr
    ),
    al_list(
      "t9-sdiv-x64-sysv-tier2",
      xa_be_leaf_st_x64_tier(d, uu, "u64", nullptr),
      int64_t{2}
    ),
    al_list(
      "t9-srem-x64-sysv-tier2",
      xa_be_leaf_st_x64_tier(r, uu, "u64", nullptr),
      int64_t{2}
    ),
    al_list("t9-sdiv-a64-tier2", xa_be_leaf_st_a64_tier(d, uu, "u64"), int64_t{2}),
    al_list("t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(r, uu, "u64"), int64_t{2}),
    al_list(
      "t9-sdiv-x64-win64-driver-tier2",
      xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "win64-t2"),
      int64_t{2}
    ),
    al_list(
      "t9-srem-x64-win64-driver-tier2",
      xa_be_leaf_stc_drv_tier(r, "sremu", uu, "u64", "win64-t2"),
      int64_t{2}
    ),
    al_list(
      "t9-sdiv-x64-sysv-driver-tier2",
      xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "x86-64-linux"),
      int64_t{2}
    ),
    al_list(
      "win64-driver-add1-tier2",
      xa_be_leaf_stc_drv_tier(
        xa_be_leaf_fx_add1(),
        "add1",
        sexp(al_cons("x", "i64")),
        "i64",
        "win64-t2"
      ),
      int64_t{2}
    ),
    al_list(
      "win64-driver-write-i32-tier2",
      xa_be_leaf_stc_drv_tier(
        xa_be_leaf_fx_writei32(),
        "wri32",
        sexp(al_cons("p", "c-ptr"), al_cons("v", "i64")),
        "i64",
        "win64-t2"
      ),
      int64_t{2}
    ),
    al_list(
      "t9-sdiv-x64-win64-default-declines",
      xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "x86-64-pc-windows-msvc"),
      int64_t{0}
    ),
    al_list(
      "win64-default-add1-declines",
      xa_be_leaf_stc_drv_tier(
        xa_be_leaf_fx_add1(),
        "add1",
        sexp(al_cons("x", "i64")),
        "i64",
        "x86-64-pc-windows-msvc"
      ),
      int64_t{0}
    ),
    al_list(
      "win64-driver-read-u8-tier1",
      xa_be_leaf_stc_drv_tier(
        xa_be_leaf_fx_readu8(),
        "rdu8",
        sexp(al_cons("p", "c-ptr")),
        "i64",
        "x86-64-pc-windows-msvc"
      ),
      int64_t{1}
    ),
    al_list(
      "win64-t2-read-u8-tier1",
      xa_be_leaf_stc_drv_tier(
        xa_be_leaf_fx_readu8(),
        "rdu8",
        sexp(al_cons("p", "c-ptr")),
        "i64",
        "win64-t2"
      ),
      int64_t{1}
    ),
    al_list(
      "win64-arg-regs-int-f64-int-f64",
      xa_be_x64_leaf_arg_regs(
        sexp(al_cons("x", "i64"), al_cons("a", "f64"), al_cons("y", "i64"), al_cons("b", "f64")),
        true,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr
      ),
      sexp(
        al_cons(al_sym("g"), int64_t{1}),
        al_cons(al_sym("f"), int64_t{1}),
        al_cons(al_sym("g"), int64_t{8}),
        al_cons(al_sym("f"), int64_t{3})
      )
    ),
    al_list(
      "win64-arg-regs-f64-f64-f64-int",
      xa_be_x64_leaf_arg_regs(
        sexp(al_cons("a", "f64"), al_cons("b", "f64"), al_cons("c", "f64"), al_cons("x", "i64")),
        true,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr
      ),
      sexp(
        al_cons(al_sym("f"), int64_t{0}),
        al_cons(al_sym("f"), int64_t{1}),
        al_cons(al_sym("f"), int64_t{2}),
        al_cons(al_sym("g"), int64_t{9})
      )
    ),
    al_list(
      "sysv-arg-regs-int-f64-int-f64",
      xa_be_x64_leaf_arg_regs(
        sexp(al_cons("x", "i64"), al_cons("a", "f64"), al_cons("y", "i64"), al_cons("b", "f64")),
        nullptr,
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr
      ),
      sexp(
        al_cons(al_sym("g"), int64_t{7}),
        al_cons(al_sym("f"), int64_t{0}),
        al_cons(al_sym("g"), int64_t{6}),
        al_cons(al_sym("f"), int64_t{1})
      )
    )
  );
}

/// Tier the full x86-64 leaf driver `xa-be-x64-leaf-u-try` selects for fixture src exported as c-sym with C params cps
/// and return cret on target tgt (`"win64-t2"`: Win64 with the opt-in marker): 1 or 2, or 0 for the general trampoline.
[[nodiscard]] AlVal xa_be_leaf_stc_drv_tier(auto src, auto c_sym, auto cps, auto cret, auto tgt) {
  const auto f = xa_be_leaf_st_fn(src, "");
  const auto d = xa_ffi_mk_export(c_sym, al_str(xa_air_fn_name(f)), cps, cret);
  const auto td0 = xa_tgt_lookup(al_if(al_equal(tgt, "win64-t2"), [&]() { return "x86-64-pc-windows-msvc"; }, [&]() { return tgt; }));
  const auto cl = xa_be_x64_leaf_u_try(
    d,
    "f",
    al_put(AlMap{}, "f", al_list(f)),
    al_if(al_equal(tgt, "win64-t2"), [&]() { return xa_tgt_with_win64_leaf_tier2(td0); }, [&]() { return td0; })
  );
  if (al_is_null(cl)) {
    return int64_t{0};
  } else {
    return al_at_c<3>(cl);
  }
}

/// Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
/// `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
/// each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
/// path. Returns t, or nil when either export declines.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_t9(auto isa, auto path) {
  const auto cd = xa_be_leaf_stc_t9_fast(isa, "sdivu", "l.sdiv");
  const auto cr = xa_be_leaf_stc_t9_fast(isa, "sremu", "l.srem");
  if (al_is_null(cd) || al_is_null(cr)) {
    return nullptr;
  } else {
    const auto b = [&]() -> AlVal {
      if (al_equal(isa, "x86-64")) {
        return xa_emit_x64_obj_bundle(
          xa_append_fast(cd, cr),
          nullptr,
          int64_t{0},
          al_list("xa_lf_fast_sdivu", "xa_lf_fast_sremu"),
          nullptr,
          nullptr
        );
      } else {
        return xa_be_a64_emit_obj_bundle(
          xa_append_fast(cd, cr),
          nullptr,
          int64_t{0},
          al_list("xa_lf_fast_sdivu", "xa_lf_fast_sremu"),
          nullptr,
          xa_tgt_lookup("aarch64-linux"),
          nullptr
        );
      }
    }();
    (void)(al_write_file(path, xa_obj_elf_emit(b)));
    return true;
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_t9_fast(auto isa, auto c_sym, auto op) {
  const auto f = xa_be_leaf_st_fn(xa_be_leaf_fx_sdivu(op), "");
  const auto d = xa_ffi_mk_export(c_sym, "sdiv-u", sexp(al_cons("a", "u64"), al_cons("b", "u64")), "u64");
  const auto idx = al_put(AlMap{}, "f", al_list(f));
  const auto cl = al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux")); }, [&]() { return xa_be_a64_leaf_u_try(d, "f", idx); });
  if (al_is_null(cl) || (!(al_at_c<3>(cl) == int64_t{2}))) {
    return nullptr;
  } else if (al_equal(isa, "x86-64")) {
    return xa_append_fast(
      al_at_c<1>(cl),
      al_list(
        al_list(int64_t{0}, xa_be_leaf_slow_lbl(c_sym)),
        al_list(int64_t{4}, int64_t{0}, int64_t{3735928559LL}),
        al_list(int64_t{21})
      )
    );
  } else {
    return xa_append_fast(
      al_at_c<1>(cl),
      al_list(
        al_list(al_sym("lbl"), xa_be_leaf_slow_lbl(c_sym)),
        al_list(al_sym("movz"), int64_t{0}, int64_t{48879}, int64_t{0}),
        al_list(al_sym("movk"), int64_t{0}, int64_t{57005}, int64_t{1}),
        al_list(al_sym("ret"))
      )
    );
  }
}

/// `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
[[nodiscard]] AlVal xa_be_leaf_fx_u64inc(auto sym) {
  return xa_be_leaf_fx_mod(
    al_list(
      "  (func u64-inc ((p val)) -> (val)",
      "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
      "    (block entry ((p val))",
      "      (= (l_0 i64) (l.val.bits p))",
      "      (= (l_1 i64) (l.and l_0 (i 7)))",
      "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
      "      (br mgk1 body_0 orn_1))",
      "    (block orn_1 ()",
      "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
      "      (br mgk3 body_0 ortr_4))",
      "    (block ortr_4 ()",
      "      (attrs cold)",
      "      (trap (sym type)))",
      "    (block body_0 ()",
      "      (= (v6 val) (h.const (i 0)) (facts fix))",
      "      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
      "      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
      "      (br sbc8 ffcl_5 sbo_7))",
      "    (block sbo_7 ()",
      "      (= (fpf11 b1) (l.eq l_1 (i 0)))",
      "      (br fpf11 ffp_8 ffcl_5))",
      "    (block ffp_8 ()",
      "      (= (fpp12 b1) (l.gt l_0 (i 0)))",
      "      (br fpp12 ffo_9 ffcl_5))",
      "    (block ffo_9 ()",
      "      (= (ffb18 i64) (l.shr l_0 (i 3)))",
      "      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
      "      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
      "      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
      "      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
      "      (= (ffq24 b1) (l.eq ffk23 ffv21))",
      "      (br ffq24 ffok_12 ffcl_5))",
      "    (block ffok_12 ()",
      "      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
      "      (jump ffjn_6 ffx25))",
      "    (block ffcl_5 ()",
      "      (attrs cold)",
      "      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
      "      (jump ffjn_6 ffc26))",
      "    (block ffjn_6 ((ffr_27 val))",
      "      (= (l_5 i64) (l.val.bits ffr_27))",
      "      (= (l_6 i64) (l.and l_5 (i 7)))",
      "      (= (l_7 b1) (l.eq l_6 (i 0)))",
      "      (br l_7 lb_0 lb_1))",
      "    (block lb_0 ()",
      "      (= (l_8 i64) (l.sar l_5 (i 3)))",
      "      (jump lb_2 l_8))",
      "    (block lb_1 ()",
      "      (attrs cold)",
      al_cat("      (= (l_9 i64) (call.rt (sym ", sym, ") ffr_27))"),
      "      (jump lb_2 l_9))",
      "    (block lb_2 ((l_4 i64))",
      "      (= (l_10 i64) (l.add l_4 (i 1)))",
      "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
      "      (ret r29)))"
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_stc_t15b_cases() {
  const auto cp = sexp(al_cons("p", "c-ptr"));
  const auto src = xa_be_leaf_fx_u64inc("rt_w1d_val_to_low_u64");
  const auto u = xa_be_leaf_st_unify(src, cp, "u64");
  return al_list(
    al_list(
      "t15b-u64inc-full-replay",
      xa_be_leaf_st_sum(u),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "t15b-u64inc-r3-consumes-r4",
      al_if(al_is_null(u), [&]() { return nullptr; }, [&]() { return xa_be_leaf_st_rules(al_nth(int64_t{2}, u)); }),
      sexp(
        "r0",
        "r2",
        "r1",
        "r1",
        "r5",
        "r10",
        "r10",
        "r10",
        "r8",
        "r3",
        "r10",
        "r6",
        "r6final"
      )
    ),
    al_list(
      "t15b-u64inc-no-val-reads",
      al_and(
        u,
        [&]() -> AlVal {
          return ((!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "call.rt", nullptr)))) &&
            (!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u), "l.val.bits", nullptr)))));
        }
      ),
      nullptr
    ),
    al_list(
      "t15b-u64inc-x64-tier2",
      xa_be_leaf_st_x64_tier(src, cp, "u64", nullptr),
      int64_t{2}
    ),
    al_list("t15b-u64inc-a64-tier2", xa_be_leaf_st_a64_tier(src, cp, "u64"), int64_t{2}),
    al_list(
      "t15b-u64inc-other-cold-routine-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_u64inc("rt_w1d_val_to_u64"), cp, "u64"),
      nullptr
    ),
    al_list(
      "t15b-u64inc-u64-box-under-c-i64-return-declines",
      xa_be_leaf_st_sum(xa_be_leaf_st_unify(src, cp, "i64")),
      al_sym("decline")
    )
  );
}

/// Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
/// CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
/// AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
/// Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_be_leaf_st_obj_cli_short_catch() {
  return xa_compile_air_obj_cli_opts(al_put(xa_obj_cli_parse(xa_obj_cli_after_dd(al_sys_argv()), xa_obj_cli_hosted_defaults()), "leaf-test-short-catch", true));
}

/// Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname.
[[nodiscard]] AlVal xa_be_leaf_stc_mod_unify(auto src, auto rname, auto cps, auto cret) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-stc-mod-unify: parse failed: ", al_str(al_tail(pr)))));
  } else {
    const auto fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(al_tail(pr)), AlMap{});
    return xa_be_leaf_unify_mod(al_get(fm, rname), fm, cps, cret);
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_fm(auto fs, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else {
    return xa_be_leaf_stc_fm(
      al_tail(fs),
      al_put(m, al_str(xa_air_fn_name(al_head(fs))), al_head(fs))
    );
  }
}

/// Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src.
[[nodiscard]] AlVal xa_be_leaf_stc_mod_splice(auto src, auto rname) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-stc-mod-splice: parse failed: ", al_str(al_tail(pr)))));
  } else {
    const auto fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(al_tail(pr)), AlMap{});
    return xa_be_leaf_splice_helpers(al_get(fm, rname), fm);
  }
}

/// Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`.
[[nodiscard]] AlVal xa_be_leaf_fx_r2z(auto cmp, auto k) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read))", " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))", " (= (c b1) (", cmp, " sb (i ", al_str(k), "))) (= (z i64) (l.zext (type i64) c))", " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))", " (= (r val) (l.fix.word s)) (ret r))))");
}

/// Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100).
[[nodiscard]] AlVal xa_be_leaf_fx_gm(auto m) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i ", al_str(m), "))) (= (t2 i64) (l.sub u t1))", " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))", " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
}

/// Fixture for R5u bounded-dividend GM remainder `x - umulh(x, m) * 100` with `x = u & mask` (mask nil: unmasked `u`),
/// the fixup-free shape `xa-air-opt-kd-div-rw` emits when the dividend bound admits magic m.
[[nodiscard]] AlVal xa_be_leaf_fx_gmb(auto mask, auto m) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) ", al_if(al_is_null(mask), [&]() { return "(l.add u (i 0))"; }, [&]() { return al_cat("(l.and u (i ", al_str(mask), "))"); }), ")", " (= (q i64) (l.umulh um (i ", al_str(m), "))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub um qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
}

/// Fixture for R5u chained bounded GM remainders `(x & 65535) % d1 % 100` where the inner `q * d1` is the
/// strength-reduced `p1` form over `s1 = q1 << 8` with inner magic `m1` (d1 = 257: `(l.add s1 q1)`; d1 = 255:
/// `(l.sub s1 q1)`), as `xa-air-opt-kd-div-rw` + SR emit.
[[nodiscard]] AlVal xa_be_leaf_fx_gmc(auto p1, auto m1) {
  return xa_be_leaf_fx_gmc_t(p1, m1, "i64");
}

/// `xa-be-leaf-fx-gmc` with destination type `sty` for `s1 = q1 << 8` (a narrow type wraps the product).
[[nodiscard]] AlVal xa_be_leaf_fx_gmc_t(auto p1, auto m1, auto sty) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.and u (i 65535))) (= (q1 i64) (l.umulh um (i ", al_str(m1), ")))", " (= (s1 ", sty, ") (l.shl q1 (i 8))) (= (p1 i64) ", p1, ") (= (r1 i64) (l.sub um p1))", " (= (q i64) (l.umulh r1 (i 184467440737095517))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub r1 qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))");
}

/// Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`.
[[nodiscard]] AlVal xa_be_leaf_fx_vsh(auto lim) {
  return al_cat("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))", " (= (ok b1) (l.ule u (i ", al_str(lim), "))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))");
}

/// Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`).
[[nodiscard]] AlVal xa_be_leaf_fx_r7b_join() {
  return al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))");
}

[[nodiscard]] AlVal xa_be_leaf_fx_r7b_eq() {
  return al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))", " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))", " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select eqb k1 k0)) (ret rv))))");
}

[[nodiscard]] AlVal xa_be_leaf_fx_r11bj() {
  return al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select c k1 k0)) (ret rv))))");
}

/// Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp).
[[nodiscard]] AlVal xa_be_leaf_fx_r3w(auto box_rt, auto mask, auto guard_p, auto disp) {
  return al_cat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))", (al_truthy(guard_p) ? " (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" : " (jump go))"), " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64))", al_if(al_truthy(mask), [&]() { return al_cat(" (= (um i64) (l.and u (i ", al_str(mask), "))) (= (bx val) (call.rt (sym ", box_rt, ") um))"); }, [&]() { return al_cat(" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym ", box_rt, ") um))"); }), " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i ", al_str(disp), ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))");
}

/// Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box).
[[nodiscard]] AlVal xa_be_leaf_fx_r3w_u64be() {
  return al_cat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))", " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))", " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))", " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)", " (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))");
}

/// B0 / interval / rewrite positive and negative cases.
[[nodiscard]] AlVal xa_be_leaf_stc_w4a2_b0_cases() {
  const auto cp1 = sexp(al_cons("x", "i64"));
  const auto cu1 = sexp(al_cons("x", "u64"));
  const auto cp2 = sexp(al_cons("a", "i64"), al_cons("b", "i64"));
  const auto cpu = sexp(al_cons("p", "c-ptr"), al_cons("x", "u64"));
  const auto u_r2z_ne = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.ne", int64_t{2}), cp1, "i64");
  const auto u_r2z_eq = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", int64_t{2}), cp1, "i64");
  const auto u_gm = xa_be_leaf_st_unify(xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}), cu1, "i64");
  const auto u_vsh = xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(int64_t{32}), sexp(al_cons("k", "i32")), "i64");
  const auto u_r7j = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_join(), cp2, "bool");
  const auto u_r7e = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_eq(), cp2, "i64");
  const auto u_11bj = xa_be_leaf_st_unify(
    xa_be_leaf_fx_r11bj(),
    sexp(al_cons("a", "bool"), al_cons("b", "bool")),
    "i64"
  );
  const auto u_r3w62 = xa_be_leaf_st_unify(
    xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", int64_t{4611686018427387903LL}, true, int64_t{0}),
    cpu,
    "i64"
  );
  const auto u_r3wi64 = xa_be_leaf_st_unify(
    xa_be_leaf_fx_r3w("rt_w1d_i64_to_val", nullptr, true, int64_t{0}),
    cpu,
    "i64"
  );
  const auto u_r3wbe = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w_u64be(), cpu, "i64");
  const auto uiv2_an = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))", " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))", " (block done () (ret n))))"),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto lsub_an = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))", " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto sym_an = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  return al_list(
    al_list(
      "w4a2-r2z-ne-tier1",
      (al_is_pair(u_r2z_ne) &&
        (!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u_r2z_ne), "l.tc.load", nullptr))))),
      true
    ),
    al_list(
      "w4a2-r2z-eq-tier1",
      (al_is_pair(u_r2z_eq) &&
        (!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u_r2z_eq), "l.tc.load", nullptr))))),
      true
    ),
    al_list(
      "w4a2-r2z-eq-3-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", int64_t{3}), cp1, "i64"),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-rem-100-tier1",
      xa_be_leaf_st_sum(u_gm),
      al_list(sexp("raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-gm-bad-magic-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_gm(int64_t{5165088340638674452LL}), cu1, "i64"),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-bounded-1023-tier1",
      xa_be_leaf_st_sum(
        xa_be_leaf_st_unify(
          xa_be_leaf_fx_gmb(int64_t{1023}, int64_t{184467440737095517LL}),
          cu1,
          "i64"
        )
      ),
      al_list(sexp("raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-gm-bounded-unmasked-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmb(nullptr, int64_t{184467440737095517LL}),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-chained-shl-add-tier1",
      xa_be_leaf_st_sum(
        xa_be_leaf_st_unify(
          xa_be_leaf_fx_gmc("(l.add s1 q1)", int64_t{71777214294589696LL}),
          cu1,
          "i64"
        )
      ),
      al_list(sexp("raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-gm-chained-shl-add-commuted-tier1",
      xa_be_leaf_st_sum(
        xa_be_leaf_st_unify(
          xa_be_leaf_fx_gmc("(l.add q1 s1)", int64_t{71777214294589696LL}),
          cu1,
          "i64"
        )
      ),
      al_list(sexp("raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-gm-chained-wrong-addend-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmc("(l.add s1 um)", int64_t{71777214294589696LL}),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-chained-sub-form-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmc("(l.sub s1 q1)", int64_t{71777214294589696LL}),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-chained-shl-sub-255-tier1",
      xa_be_leaf_st_sum(
        xa_be_leaf_st_unify(
          xa_be_leaf_fx_gmc("(l.sub s1 q1)", int64_t{72340172838076674LL}),
          cu1,
          "i64"
        )
      ),
      al_list(sexp("raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-gm-narrow-quotient-shr-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (q i64) (l.shr t4",
          "(= (q i8) (l.shr t4"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-narrow-umulh-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (t1 i64) (l.umulh",
          "(= (t1 i8) (l.umulh"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-narrow-t2-sub-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (t2 i64) (l.sub",
          "(= (t2 i32) (l.sub"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-narrow-t3-shr-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (t3 i64) (l.shr",
          "(= (t3 i32) (l.shr"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-narrow-t4-add-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (t4 i64) (l.add",
          "(= (t4 i32) (l.add"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-narrow-qd-mul-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_fx_gm(int64_t{5165088340638674453LL}),
          "(= (qd i64) (l.mul",
          "(= (qd i32) (l.mul"
        ),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-chained-narrow-shl-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmc_t("(l.add s1 q1)", int64_t{71777214294589696LL}, "i8"),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-chained-sub-commuted-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmc("(l.sub q1 s1)", int64_t{72340172838076674LL}),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-gm-bounded-too-wide-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_gmb(int64_t{4611686018427387903LL}, int64_t{184467440737095517LL}),
        cu1,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r5u-vsh-32-tier1",
      xa_be_leaf_st_sum(u_vsh),
      al_list(sexp("raw-i32"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r5u-vsh-64-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(int64_t{64}), sexp(al_cons("k", "i32")), "i64"),
      nullptr
    ),
    al_list(
      "w4a2-r7b-bool-join-ret-tier1",
      (al_is_pair(u_r7j) &&
        (!(al_truthy(xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u_r7j), "h.const", nullptr))))),
      true
    ),
    al_list(
      "w4a2-r7b-bool-eq-tier1",
      xa_be_leaf_st_sum(u_r7e),
      al_list(sexp("tagged-61-signed", "tagged-61-signed"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r11bj-two-bool-params-tier1",
      xa_be_leaf_st_sum(u_11bj),
      al_list(sexp("raw-bool", "raw-bool"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r3w-write-i64-62bit-tier1",
      xa_be_leaf_st_sum(u_r3w62),
      al_list(sexp("tagged-56-ptr", "raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r3w-write-i64-unbounded-u64-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", nullptr, true, int64_t{0}),
        cpu,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r3w-write-i64-signed-box-tier1",
      xa_be_leaf_st_sum(u_r3wi64),
      al_list(sexp("tagged-56-ptr", "raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r3w-write-u64be-tier1",
      xa_be_leaf_st_sum(u_r3wbe),
      al_list(sexp("tagged-56-ptr", "raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-r3w-missing-base-guard-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w(
          "rt_w1d_u64_to_val",
          int64_t{4611686018427387903LL},
          nullptr,
          int64_t{0}
        ),
        cpu,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-r3w-wrong-disp-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", int64_t{4611686018427387903LL}, true, int64_t{8}),
        cpu,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4a2-iv-uiv2-step-bounds",
      xa_be_leaf_st_av(uiv2_an, "body", "i"),
      al_list(int64_t{0}, int64_t{99}, nullptr)
    ),
    al_list(
      "w4a2-iv-lsub-countdown-bounds",
      xa_be_leaf_st_av(lsub_an, "body", "x"),
      al_list(int64_t{8}, int64_t{400}, true)
    ),
    al_list(
      "w4a2-iv-symmetric-bound",
      xa_be_leaf_st_av(sym_an, "body", "i"),
      al_list(int64_t{0}, int64_t{99}, nullptr)
    )
  );
}

/// Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
/// verify O(V+E) upfront size-DP rejection with zero exponential cloning.
[[nodiscard]] AlVal xa_be_leaf_fx_diamond_dag(auto k, auto acc) {
  if (k > int64_t{7}) {
    return al_cat("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))", acc, " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))");
  } else {
    const auto nm = al_cat("a", al_str(k));
    const auto nxt = al_if((k == int64_t{0}), [&]() { return "leaf"; }, [&]() { return al_cat("a", al_str(al_fx_sub(k, int64_t{1}))); });
    return xa_be_leaf_fx_diamond_dag(
      al_fx_add(k, int64_t{1}),
      al_cat(acc, " (func ", nm, " ((x val)) -> (val) (block e ((x val))", " (= (r1 val) (call (sym ", nxt, ") x)) (= (r2 val) (call (sym ", nxt, ") r1)) (ret r2)))")
    );
  }
}

/// Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a2_sp_cases() {
  const auto cp1 = sexp(al_cons("x", "i64"));
  const auto s_ct = al_cat("(air-module m", " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))", " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))", "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))");
  const auto s_2c = al_cat("(air-module m", " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))");
  const auto s_cu = al_cat("(air-module m", " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))", " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))", "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))");
  const auto s_lp = al_cat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
  const auto s_zr = al_cat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))", "  (block ok () (ret x))", "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))");
  const auto s_rec = "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))";
  const auto s_mut = "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))";
  const auto s_unk = "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))";
  const auto s_mv = "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_rg = "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))";
  const auto s_cap = "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_eff = "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_prv = "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_ty = "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_alc = "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))";
  const auto s_tc = "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))";
  const auto u_ct = xa_be_leaf_stc_mod_unify(s_ct, "w", cp1, "i64");
  const auto u_2c = xa_be_leaf_stc_mod_unify(s_2c, "w", cp1, "i64");
  const auto u_cu = xa_be_leaf_stc_mod_unify(s_cu, "w", sexp(al_cons("x", "f64")), "f64");
  const auto u_lp = xa_be_leaf_stc_mod_unify(s_lp, "w", sexp(al_cons("n", "i32")), "i64");
  const auto u_zr = xa_be_leaf_stc_mod_unify(s_zr, "w", cp1, "i64");
  const auto sp_ct = xa_be_leaf_stc_mod_splice(s_ct, "w");
  const auto sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w");
  const auto lp_orig = xa_be_leaf_st_fn(s_lp, "lp");
  const auto w_lp = xa_be_leaf_st_fn(s_lp, "w");
  const auto w_ct = xa_be_leaf_st_fn(s_ct, "w");
  return al_list(
    al_list(
      "w4a2-sp-call-to-tailcall-tier1",
      xa_be_leaf_st_sum(u_ct),
      al_list(sexp("tagged-61-signed"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-sp-call-to-tailcall-post-code-kept",
      al_and(
        al_is_pair(u_ct),
        [&]() -> AlVal {
          return xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, u_ct), "l.add", nullptr);
        }
      ),
      true
    ),
    al_list(
      "w4a2-sp-two-calls-and-join-name-tier1",
      xa_be_leaf_st_sum(u_2c),
      al_list(sexp("tagged-61-signed"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-sp-call-u-f64-tier1",
      xa_be_leaf_st_sum(u_cu),
      al_list(sexp("raw-f64"), sexp("f64"), int64_t{0})
    ),
    al_list(
      "w4a2-sp-self-loop-entry-tier1",
      xa_be_leaf_st_sum(u_lp),
      al_list(sexp("raw-i32"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "w4a2-sp-zero-ret-pruned-tier2",
      xa_be_leaf_st_sum(u_zr),
      al_list(sexp("tagged-61-signed"), sexp("i64"), int64_t{1})
    ),
    al_list("w4a2-sp-direct-rec-declines", xa_be_leaf_stc_mod_splice(s_rec, "w"), nullptr),
    al_list("w4a2-sp-mutual-rec-declines", xa_be_leaf_stc_mod_splice(s_mut, "w"), nullptr),
    al_list(
      "w4a2-sp-unknown-callee-declines",
      xa_be_leaf_stc_mod_splice(s_unk, "w"),
      nullptr
    ),
    al_list("w4a2-sp-multi-value-declines", xa_be_leaf_stc_mod_splice(s_mv, "w"), nullptr),
    al_list("w4a2-sp-ret-guard-declines", xa_be_leaf_stc_mod_splice(s_rg, "w"), nullptr),
    al_list("w4a2-sp-cap-widening-declines", xa_be_leaf_stc_mod_splice(s_cap, "w"), nullptr),
    al_list("w4a2-sp-eff-widening-declines", xa_be_leaf_stc_mod_splice(s_eff, "w"), nullptr),
    al_list("w4a2-sp-priv-callee-declines", xa_be_leaf_stc_mod_splice(s_prv, "w"), nullptr),
    al_list("w4a2-sp-type-mismatch-declines", xa_be_leaf_stc_mod_splice(s_ty, "w"), nullptr),
    al_list(
      "w4a2-sp-alloc-helper-declines",
      xa_be_leaf_stc_mod_unify(s_alc, "w", cp1, "i64"),
      nullptr
    ),
    al_list(
      "w4a2-sp-tc-helper-declines",
      xa_be_leaf_stc_mod_unify(s_tc, "w", cp1, "i64"),
      nullptr
    ),
    al_list(
      "w4a2-sp-oversize-diamond-declines",
      xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_diamond_dag(int64_t{0}, ""), "w"),
      nullptr
    ),
    al_list(
      "w4a2-sp-verify-rejects-corrupt-edge-arg",
      ((!al_is_null(sp_lp)) &&
        (!(al_truthy(xa_be_leaf_sp_verify(
          w_lp,
          sp_lp,
          al_list(
            al_list(
              "_li0_",
              lp_orig,
              "go",
              al_list(sexp(al_sym("var"), "n"), sexp(al_sym("var"), "z0")),
              nullptr
            )
          )
        ))))),
      true
    ),
    al_list(
      "w4a2-sp-verify-rejects-wrong-cont",
      ((!al_is_null(sp_ct)) &&
        (!(al_truthy(xa_be_leaf_sp_verify(
          w_ct,
          sp_ct,
          al_list(
            al_list(
              "_li1_",
              xa_be_leaf_st_fn(s_ct, "a"),
              "e",
              al_list(sexp(al_sym("var"), "x")),
              nullptr
            )
          )
        ))))),
      true
    )
  );
}

/// Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0.
[[nodiscard]] AlVal xa_be_leaf_fx_fixw(auto k, auto cmp_val, auto attr_s) {
  return al_cat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (v val) (l.fix.word (i ", al_str(k), "))", attr_s, ")", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", al_str(cmp_val), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))");
}

/// Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`.
[[nodiscard]] AlVal xa_be_leaf_fx_fixw_var(auto k, auto cmp_val) {
  return al_cat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (k i64) (l.add (i 0) (i ", al_str(k), "))) (= (v val) (l.fix.word k))", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", al_str(cmp_val), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))");
}

/// Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad.
[[nodiscard]] AlVal xa_be_leaf_stc_ret_imm(auto u) {
  if (al_is_null(u)) {
    return al_sym("bad");
  } else {
    const auto f = al_nth(int64_t{1}, u);
    const auto blks = xa_air_fn_blocks(f);
    return xa_be_leaf_stc_ret_imm_b(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_ret_imm_b(auto blks, auto b, auto nb, auto found) {
  if (b >= nb) {
    if (al_is_null(found)) {
      return al_sym("bad");
    } else {
      return al_head(found);
    }
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, b));
    const auto op = al_str(xa_air_term_op(tm));
    const auto as = xa_air_term_args(tm);
    if (al_equal(op, "ret")) {
      if (al_is_null(found) &&
        al_is_pair(as) &&
        al_is_pair(al_head(as)) &&
        al_eq(al_head(al_head(as)), al_sym("imm-i"))) {
        return xa_be_leaf_stc_ret_imm_b(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          al_list(al_nth(int64_t{1}, al_head(as)))
        );
      } else {
        return al_sym("bad");
      }
    } else {
      return xa_be_leaf_stc_ret_imm_b(blks, al_fx_add(b, int64_t{1}), nb, found);
    }
  }
}

/// Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1).
[[nodiscard]] AlVal xa_be_leaf_fx_dead_calls(auto n) {
  return al_cat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y0 val) (call (sym tr) x))", xa_be_leaf_fx_dead_calls_loop(int64_t{1}, n, ""), " (ret y", al_str(n), "))))");
}

[[nodiscard]] AlVal xa_be_leaf_fx_dead_calls_loop(auto i, auto n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    return xa_be_leaf_fx_dead_calls_loop(
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, " (= (y", al_str(i), " val) (call (sym id) y", al_str(al_fx_sub(i, int64_t{1})), "))")
    );
  }
}

/// Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
/// reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
/// in trap-only callee and 50 unreachable calls after non-returning call).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a2_r2_cases() {
  const auto cp1 = sexp(al_cons("x", "i64"));
  const auto iv_unaligned = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))", " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto iv_nonz = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto an_forged = xa_be_leaf_st_an(
    xa_be_leaf_fx_fixw(int64_t{7}, int64_t{7}, " (attr tag0 t)"),
    sexp(al_cons("x", "tagged-61-signed"))
  );
  const auto f_forged_ret = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))";
  const auto s_lp = al_cat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
  const auto w_lp = xa_be_leaf_st_fn(s_lp, "w");
  const auto lp_orig = xa_be_leaf_st_fn(s_lp, "lp");
  const auto sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w");
  const auto rec_lp = al_list(
    al_list(
      "_li0_",
      lp_orig,
      "go",
      al_list(sexp(al_sym("var"), "z0"), sexp(al_sym("var"), "n")),
      nullptr
    )
  );
  const auto w_del = xa_be_leaf_st_fn(
    "(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
    "w"
  );
  const auto sp_lp_bad_inst = xa_be_leaf_stc_mod_splice(
    xa_be_leaf_st_mut(s_lp, "(l.add wi (i 8))", "(l.add wi (i 16))"),
    "w"
  );
  const auto s_deadret = al_cat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))");
  const auto sp_dr = xa_be_leaf_stc_mod_splice(s_deadret, "w");
  const auto sp_50 = xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_dead_calls(int64_t{50}), "w");
  const auto s_unreach = al_cat("(air-module m", " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))", " (func w ((x val)) -> (val)", "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))", "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))");
  const auto sp_ur = xa_be_leaf_stc_mod_splice(s_unreach, "w");
  return al_list(
    al_list(
      "r2-sol-h1-fixw-imm-7-eq-7-returns-0",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{7}, int64_t{7}, ""), cp1, "i64")),
      int64_t{0}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-7-eq-0-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{7}, int64_t{0}, ""), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-13-eq-8-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{13}, int64_t{8}, ""), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{-1}, int64_t{-1}, ""), cp1, "i64")),
      int64_t{0}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{-1}, int64_t{-8}, ""), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-16-aligned-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{16}, int64_t{16}, ""), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(int64_t{-16}, int64_t{-16}, ""), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-var-7-eq-7-returns-0",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(int64_t{7}, int64_t{7}), cp1, "i64")),
      int64_t{0}
    ),
    al_list(
      "r2-sol-h1-fixw-var-7-eq-0-returns-1",
      xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(int64_t{7}, int64_t{0}), cp1, "i64")),
      int64_t{1}
    ),
    al_list(
      "r2-sol-h1-fixw-forged-tag0-no-fold",
      xa_be_leaf_iv_decision(an_forged, xa_be_leaf_iv_bidx(an_forged, "entry")),
      nullptr
    ),
    al_list(
      "r2-sol-h1-fixw-forged-tag0-declines",
      xa_be_leaf_st_unify(f_forged_ret, cp1, "i64"),
      nullptr
    ),
    al_list(
      "r2-sol-h1-val-iv-unaligned-lsub-widens",
      al_nth(int64_t{0}, xa_be_leaf_st_av(iv_unaligned, "done", "x")),
      xa_be_leaf_iv_smin()
    ),
    al_list(
      "r2-sol-h1-val-iv-nonz-entry-widens",
      al_nth(int64_t{0}, xa_be_leaf_st_av(iv_nonz, "hd", "x")),
      xa_be_leaf_iv_smin()
    ),
    al_list(
      "r2-sol-h2-sp-verify-good-accepts",
      al_and(
        (!al_is_null(sp_lp)),
        [&]() -> AlVal {
          return xa_be_leaf_sp_verify(w_lp, sp_lp, rec_lp);
        }
      ),
      true
    ),
    al_list(
      "r2-sol-h2-sp-verify-rejects-deleted-call-path",
      al_and(
        xa_be_leaf_ub_verify_air_p(w_del, nullptr),
        [&]() -> AlVal {
          return (!(al_truthy(xa_be_leaf_sp_verify(w_lp, w_del, rec_lp))));
        }
      ),
      true
    ),
    al_list(
      "r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
      (!(al_truthy(xa_be_leaf_sp_verify(w_lp, sp_lp_bad_inst, rec_lp)))),
      true
    ),
    al_list(
      "r2-sol-m1-dead-ret-callee-2blks",
      al_and(
        (!al_is_null(sp_dr)),
        [&]() -> AlVal {
          return al_and(
            (xa_air_v_nblks(xa_air_fn_blocks(sp_dr)) == int64_t{2}),
            [&]() -> AlVal {
              return xa_be_leaf_ub_verify_air_p(sp_dr, nullptr);
            }
          );
        }
      ),
      true
    ),
    al_list(
      "r2-sol-m1-50-dead-calls-after-noret-2blks",
      al_and(
        (!al_is_null(sp_50)),
        [&]() -> AlVal {
          return al_and(
            (xa_air_v_nblks(xa_air_fn_blocks(sp_50)) == int64_t{2}),
            [&]() -> AlVal {
              return xa_be_leaf_ub_verify_air_p(sp_50, nullptr);
            }
          );
        }
      ),
      true
    ),
    al_list(
      "r2-sol-m1-unreach-caller-blk-pruned",
      ((!al_is_null(sp_ur)) &&
        (xa_air_v_nblks(xa_air_fn_blocks(sp_ur)) == int64_t{2}) &&
        (!al_truthy(xa_be_leaf_fn_has_calls_p(sp_ur)))),
      true
    )
  );
}

/// Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
/// the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_fixw(auto isa, auto path) {
  const auto c1 = xa_be_leaf_stc_fixw_fast(isa, "fw_pos7", xa_be_leaf_fx_fixw(int64_t{7}, int64_t{7}, ""));
  const auto c2 = xa_be_leaf_stc_fixw_fast(
    isa,
    "fw_neg1",
    xa_be_leaf_fx_fixw(int64_t{-1}, int64_t{-8}, "")
  );
  const auto c3 = xa_be_leaf_stc_fixw_fast(
    isa,
    "fw_al16",
    xa_be_leaf_fx_fixw(int64_t{16}, int64_t{16}, "")
  );
  const auto c4 = xa_be_leaf_stc_fixw_fast(isa, "fw_var7", xa_be_leaf_fx_fixw_var(int64_t{7}, int64_t{7}));
  if (al_is_null(c1) || al_is_null(c2) || al_is_null(c3) || al_is_null(c4)) {
    return nullptr;
  } else {
    const auto code = xa_append_fast(c1, xa_append_fast(c2, xa_append_fast(c3, c4)));
    const auto globs = al_list(
      "xa_lf_fast_fw_pos7",
      "xa_lf_fast_fw_neg1",
      "xa_lf_fast_fw_al16",
      "xa_lf_fast_fw_var7"
    );
    const auto b = [&]() -> AlVal {
      if (al_equal(isa, "x86-64")) {
        return xa_emit_x64_obj_bundle(code, nullptr, int64_t{0}, globs, nullptr, nullptr);
      } else {
        return xa_be_a64_emit_obj_bundle(
          code,
          nullptr,
          int64_t{0},
          globs,
          nullptr,
          xa_tgt_lookup("aarch64-linux"),
          nullptr
        );
      }
    }();
    (void)(al_write_file(path, xa_obj_elf_emit(b)));
    return true;
  }
}

[[nodiscard]] AlVal xa_be_leaf_stc_fixw_fast(auto isa, auto c_sym, auto src) {
  const auto f = xa_be_leaf_st_fn(src, "f");
  const auto d = xa_ffi_mk_export(c_sym, "f", sexp(al_cons("x", "i64")), "i64");
  const auto idx = al_put(AlMap{}, "f", al_list(f));
  const auto cl = al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux")); }, [&]() { return xa_be_a64_leaf_u_try(d, "f", idx); });
  if ((!al_is_null(cl)) && (al_at_c<3>(cl) == int64_t{1})) {
    return al_at_c<1>(cl);
  } else {
    return nullptr;
  }
}

/// Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
/// explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
// effects: (!fs)
[[nodiscard]] AlVal xa_be_leaf_st_write_fill(auto kind, auto path) {
  const auto nop = int64_t{3573751839LL};
  const auto ret = int64_t{3596551104LL};
  const auto b4 = int64_t{335544321};
  const auto mov1 = int64_t{3531604000LL};
  const auto spec = [&]() -> AlVal {
    if (al_equal(kind, "a64-ok")) {
      return al_list(
        "aarch64",
        xa_be_leaf_stc_a64_words(al_list(b4, int64_t{3019899104LL}, ret, nop, nop, nop, nop, nop, mov1, ret, ret)),
        int64_t{4},
        int64_t{36},
        int64_t{40},
        int64_t{4}
      );
    } else if (al_equal(kind, "a64-mis")) {
      return al_list(
        "aarch64",
        xa_be_leaf_stc_a64_words(al_list(b4, int64_t{3019899072LL}, ret, nop, nop, nop, nop, mov1, ret, ret)),
        int64_t{4},
        int64_t{32},
        int64_t{36},
        int64_t{4}
      );
    } else if (al_equal(kind, "a64-trail")) {
      return al_list(
        "aarch64",
        xa_be_leaf_stc_a64_words(al_list(b4, mov1, ret, nop, ret, ret)),
        int64_t{4},
        int64_t{16},
        int64_t{20},
        int64_t{4}
      );
    } else if (al_equal(kind, "x64-ok")) {
      return al_list(
        "x86-64",
        xa_dwc_bytes(
          al_reverse(al_list(
            int64_t{235},
            int64_t{0},
            int64_t{72},
            int64_t{133},
            int64_t{255},
            int64_t{116},
            int64_t{9},
            int64_t{195},
            int64_t{15},
            int64_t{31},
            int64_t{132},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{144},
            int64_t{195},
            int64_t{195}
          ))
        ),
        int64_t{2},
        int64_t{16},
        int64_t{18},
        int64_t{1}
      );
    } else if (al_equal(kind, "x64-mis")) {
      return al_list(
        "x86-64",
        xa_dwc_bytes(
          al_reverse(al_list(
            int64_t{235},
            int64_t{0},
            int64_t{72},
            int64_t{133},
            int64_t{255},
            int64_t{116},
            int64_t{7},
            int64_t{195},
            int64_t{102},
            int64_t{15},
            int64_t{31},
            int64_t{68},
            int64_t{0},
            int64_t{0},
            int64_t{144},
            int64_t{195},
            int64_t{195}
          ))
        ),
        int64_t{2},
        int64_t{14},
        int64_t{16},
        int64_t{1}
      );
    } else if (al_equal(kind, "x64-trail")) {
      return al_list(
        "x86-64",
        xa_dwc_bytes(
          al_reverse(al_list(
            int64_t{235},
            int64_t{0},
            int64_t{195},
            int64_t{144},
            int64_t{195},
            int64_t{195}
          ))
        ),
        int64_t{2},
        int64_t{3},
        int64_t{5},
        int64_t{1}
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-leaf-st-write-fill: unknown kind ", kind)));
    }
  }();
  const auto arch = al_nth(int64_t{0}, spec);
  const auto tb = al_nth(int64_t{1}, spec);
  const auto clen = al_nth(int64_t{2}, spec);
  const auto flen = al_nth(int64_t{3}, spec);
  const auto soff = al_nth(int64_t{4}, spec);
  const auto slen = al_nth(int64_t{5}, spec);
  const auto locs = al_list(
    xa_obj_mk_sym("xa_lf_fast_f", al_sym("text"), clen, flen, al_sym("func")),
    xa_obj_mk_sym("xa_lf_slow_f", al_sym("text"), soff, slen, al_sym("func"))
  );
  const auto globs = al_list(xa_obj_mk_sym("f", al_sym("text"), int64_t{0}, clen, al_sym("func")));
  const auto b0 = xa_obj_mk_bundle(
    arch,
    "linux",
    "elf64",
    true,
    "",
    int64_t{0},
    int64_t{0},
    tb,
    nullptr,
    int64_t{0},
    nullptr,
    nullptr,
    locs,
    globs,
    nullptr
  );
  const auto b1 = xa_be_leaf_gm_set(
    b0,
    xa_be_leaf_gm_encode(al_list(std::vector<AlVal>{"f", int64_t{1}, int64_t{0}, clen, clen, flen, soff, slen})),
    nullptr
  );
  (void)(al_write_file(path, xa_obj_elf_emit(b1)));
  return true;
}

/// `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733).
[[nodiscard]] AlVal xa_be_leaf_stc_csh_cases() {
  const auto sd = sexp(al_cons("n", "tagged-61-signed"));
  const auto an_inc = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0) (i 0)))", " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_dec = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_sym = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 56) (i 0)))", " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_zt = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_w1 = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 1152921504606846976)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_w2 = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sd
  );
  const auto an_w3 = xa_be_leaf_st_an(
    al_cat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
    sd
  );
  return al_list(
    al_list(
      "w4a2-csh-inc-uiv2-body-i-0-6",
      xa_be_leaf_st_av(an_inc, "body", "i"),
      al_list(int64_t{0}, int64_t{6}, nullptr)
    ),
    al_list(
      "w4a2-csh-inc-lockstep-q-0-192",
      xa_be_leaf_st_av(an_inc, "body", "q"),
      al_list(int64_t{0}, int64_t{192}, true)
    ),
    al_list(
      "w4a2-csh-dec-nonmult8-body-i-1-10",
      xa_be_leaf_st_av(an_dec, "body", "i"),
      al_list(int64_t{1}, int64_t{10}, nullptr)
    ),
    al_list(
      "w4a2-csh-sym-passthrough-body-i-0-6",
      xa_be_leaf_st_av(an_sym, "body", "i"),
      al_list(int64_t{0}, int64_t{6}, nullptr)
    ),
    al_list(
      "w4a2-csh-zero-trip-safe-folds",
      xa_be_leaf_iv_decision(an_zt, xa_be_leaf_iv_bidx(an_zt, "hd")),
      al_sym("true")
    ),
    al_list(
      "w4a2-csh-zero-trip-wrap-2p60-no-fold",
      xa_be_leaf_iv_decision(an_w1, xa_be_leaf_iv_bidx(an_w1, "hd")),
      nullptr
    ),
    al_list(
      "w4a2-csh-inc-wrap-smax-widens",
      al_nth(int64_t{1}, xa_be_leaf_st_av(an_w2, "hd", "i")),
      xa_be_leaf_iv_smax()
    ),
    al_list(
      "w4a2-csh-dec-wrap-smin-widens",
      al_nth(int64_t{0}, xa_be_leaf_st_av(an_w3, "hd", "i")),
      xa_be_leaf_iv_smin()
    )
  );
}

/// Wave 4A-3 classifier, signature-gate, and `xa-be-x64-load-tier2-params` emitted `r11`-pair self-tests (Section 3.5, 3.8, Test #10).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_cls_cases() {
  const auto td_lin = xa_tgt_lookup("x86-64-linux");
  const auto td_w64 = xa_tgt_lookup("x86-64-pc-windows-msvc");
  const auto td_a64 = xa_tgt_lookup("aarch64-linux");
  const auto td_mac = xa_tgt_lookup("aarch64-apple-darwin");
  const auto p8f = sexp(
    al_cons("a", "f64"),
    al_cons("b", "f64"),
    al_cons("c", "f64"),
    al_cons("d", "f64"),
    al_cons("e", "f64"),
    al_cons("f", "f64"),
    al_cons("g", "f64"),
    al_cons("h", "f64")
  );
  const auto p10i = sexp(
    al_cons("a", "i64"),
    al_cons("b", "i64"),
    al_cons("c", "i64"),
    al_cons("d", "i64"),
    al_cons("e", "i64"),
    al_cons("f", "i64"),
    al_cons("g", "i64"),
    al_cons("h", "i64"),
    al_cons("i", "bool"),
    al_cons("j", "i32")
  );
  const auto p16i = xa_append_fast(
    p10i,
    sexp(
      al_cons("k", "i64"),
      al_cons("l", "i64"),
      al_cons("m", "i64"),
      al_cons("n", "i64"),
      al_cons("o", "i64"),
      al_cons("p", "i64")
    )
  );
  const auto p17i = al_cons(al_cons("q", "i64"), p16i);
  const auto cw64 = xa_ffi_classify_args(p8f, td_w64, int64_t{0});
  const auto ca64 = xa_be_a64_classify_args(p10i, td_a64, int64_t{0});
  const auto cmac = xa_be_a64_classify_args(p10i, td_mac, int64_t{0});
  const auto fr_t2 = [&]() -> AlVal {
    const auto f = xa_air_list_to_vec(xa_be_leaf_st_rep(nullptr, int64_t{29}, nullptr));
    return al_put(f, int64_t{9}, al_put(AlMap{}, int64_t{0}, int64_t{-24}));
  }();
  const auto t2_st = xa_be_x64_load_tier2_params(
    al_list(al_cons(int64_t{4}, al_list(al_sym("raw-slot"), int64_t{0}))),
    fr_t2,
    al_list(nullptr, nullptr, nullptr)
  );
  const auto t2_ins = al_reverse(al_head(t2_st));
  const auto t2_body = xa_air_list_to_vec(
    xa_append_fast(
      al_list(sexp(int64_t{0}, ".L0")),
      xa_append_fast(
        t2_ins,
        al_list(
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{21})
        )
      )
    )
  );
  const auto t2_desc = al_list(al_list(int64_t{48}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-24})));
  return al_list(
    al_list("w4a3-sig-10-sysv-ok", xa_be_x64_leaf_u_sig_p(p10i, "i64", nullptr), true),
    al_list("w4a3-sig-10-win64-ok", xa_be_x64_leaf_u_sig_p(p10i, "i64", true), true),
    al_list("w4a3-sig-10-a64-ok", xa_be_a64_leaf_u_sig_p(p10i, "i64"), true),
    al_list("w4a3-sig-16-sysv-ok", xa_be_x64_leaf_u_sig_p(p16i, "i64", nullptr), true),
    al_list("w4a3-sig-16-win64-ok", xa_be_x64_leaf_u_sig_p(p16i, "i64", true), true),
    al_list("w4a3-sig-16-a64-ok", xa_be_a64_leaf_u_sig_p(p16i, "i64"), true),
    al_list(
      "w4a3-sig-17-sysv-reject",
      xa_be_x64_leaf_u_sig_p(p17i, "i64", nullptr),
      nullptr
    ),
    al_list("w4a3-sig-17-win64-reject", xa_be_x64_leaf_u_sig_p(p17i, "i64", true), nullptr),
    al_list("w4a3-sig-17-a64-reject", xa_be_a64_leaf_u_sig_p(p17i, "i64"), nullptr),
    al_list(
      "w4a3-win64-sum8-slots",
      al_list(
        al_nth(int64_t{2}, al_nth(int64_t{4}, cw64)),
        al_nth(int64_t{2}, al_nth(int64_t{5}, cw64)),
        al_nth(int64_t{2}, al_nth(int64_t{6}, cw64)),
        al_nth(int64_t{2}, al_nth(int64_t{7}, cw64))
      ),
      sexp(int64_t{32}, int64_t{40}, int64_t{48}, int64_t{56})
    ),
    al_list(
      "w4a3-win64-sum8-arg-regs-only4",
      xa_be_x64_leaf_arg_regs_cls(cw64, true, nullptr),
      sexp(
        al_cons(al_sym("f"), int64_t{0}),
        al_cons(al_sym("f"), int64_t{1}),
        al_cons(al_sym("f"), int64_t{2}),
        al_cons(al_sym("f"), int64_t{3})
      )
    ),
    al_list(
      "w4a3-linux-a64-stack-slots",
      al_list(
        al_nth(int64_t{2}, al_nth(int64_t{8}, ca64)),
        al_nth(int64_t{2}, al_nth(int64_t{9}, ca64))
      ),
      sexp(int64_t{0}, int64_t{8})
    ),
    al_list(
      "w4a3-apple-a64-packed-slots",
      al_list(
        al_nth(int64_t{2}, al_nth(int64_t{8}, cmac)),
        al_nth(int64_t{3}, al_nth(int64_t{8}, cmac)),
        al_nth(int64_t{2}, al_nth(int64_t{9}, cmac)),
        al_nth(int64_t{3}, al_nth(int64_t{9}, cmac))
      ),
      sexp(int64_t{0}, int64_t{1}, int64_t{4}, int64_t{4})
    ),
    al_list(
      "w4a3-load-tier2-params-emits-r11-pair",
      t2_ins,
      sexp(
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{48}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{11})
      )
    ),
    al_list(
      "w4a3-load-tier2-params-pair-passes-mir-prefix",
      xa_be_leaf_prefix_ok_ex_p(
        t2_body,
        "x86-64",
        ".Lb",
        t2_desc,
        int64_t{-32},
        int64_t{-16},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-frameless-desc-with-stack-rejected",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "sysv", nullptr, true, nullptr, int64_t{0}, nullptr),
        int64_t{2}
      ),
      nullptr
    )
  );
}

/// Helper: run `xa-be-leaf-prefix-ok-ex-p` on instruction list xs with explicit caller-stack descriptor and bounds.
[[nodiscard]] AlVal xa_be_leaf_stc_stk_ok(auto xs, auto isa, auto bail, auto desc, auto flo, auto fhi, auto w64) {
  return xa_be_leaf_prefix_ok_ex_p(xa_air_list_to_vec(xs), isa, bail, desc, flo, fhi, w64);
}

/// Wave 4A-3 Section 3.5 caller-stack MIR prefix exception positives & adversarial negatives (Test #10).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_mir_cases() {
  const auto d_all = al_list(
    al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})),
    al_list(
      int64_t{24},
      "tagged-60-unsigned",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{10})
    ),
    al_list(int64_t{32}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{8})),
    al_list(int64_t{40}, "raw-u32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{9})),
    al_list(int64_t{48}, "raw-bool", int64_t{1}, al_cons(al_sym("gpr"), int64_t{7})),
    al_list(int64_t{56}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{4}))
  );
  const auto d_k2 = al_list(
    al_list(int64_t{64}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-104})),
    al_list(int64_t{72}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-112}))
  );
  const auto d_i32 = al_list(al_list(int64_t{16}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{0})));
  const auto d_a64 = al_list(
    al_list(int64_t{16}, "raw-bool", int64_t{1}, al_cons(al_sym("gpr"), int64_t{8})),
    al_list(int64_t{17}, "raw-bool", int64_t{1}, al_cons(al_sym("gpr"), int64_t{9})),
    al_list(int64_t{20}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{10})),
    al_list(
      int64_t{24},
      "tagged-60-unsigned",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    ),
    al_list(int64_t{32}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{4})),
    al_list(int64_t{40}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-48}))
  );
  return al_list(
    al_list(
      "w4a3-x64-all-tags-t2-prefix-ok",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{34}, int64_t{0}, int64_t{3}),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{24}),
          sexp(int64_t{34}, int64_t{10}, int64_t{3}),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{32}),
          sexp(int64_t{145}, int64_t{32}, int64_t{8}, int64_t{11}),
          sexp(int64_t{34}, int64_t{8}, int64_t{3}),
          sexp(int64_t{135}, int64_t{9}, int64_t{5}, int64_t{40}),
          sexp(int64_t{34}, int64_t{9}, int64_t{3}),
          sexp(int64_t{38}, int64_t{7}, int64_t{5}, int64_t{48}),
          sexp(int64_t{95}, int64_t{4}, int64_t{5}, int64_t{56}),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{86}, int64_t{0}, int64_t{4}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-x64-k2-n96-two-spilled-f64-r11-pairs-ok",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-104}, int64_t{11}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{72}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-112}, int64_t{11}),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-112}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-a64-apple-packed-t2-prefix-ok",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-b"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-b"), int64_t{9}, int64_t{29}, int64_t{17}),
          sexp(al_sym("ldrsw-x"), int64_t{10}, int64_t{29}, int64_t{20}),
          sexp(al_sym("ldr-x"), int64_t{11}, int64_t{29}, int64_t{24}),
          sexp(al_sym("ldr-d"), int64_t{4}, int64_t{29}, int64_t{32}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{40}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-48}),
          sexp(al_sym("cbz"), int64_t{0}, ".Lb"),
          sexp(al_sym("fadd-d"), int64_t{0}, int64_t{0}, int64_t{4}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        ".Lb",
        d_a64,
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-neg-x64-write-caller-stack-gpr",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{3}, int64_t{5}, int64_t{16}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-write-caller-stack-xmm",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{96}, int64_t{5}, int64_t{56}, int64_t{4}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-a64-write-caller-stack",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{29}, int64_t{24}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        d_a64,
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-retaddr-rbp8",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-saved-rbp0",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-undeclared-rbp80",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{80}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-a64-load-saved-lr-x29-8",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{8}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        d_a64,
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-a64-unaligned-desc-4b",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldrsw-x"), int64_t{10}, int64_t{29}, int64_t{18}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        al_list(al_list(int64_t{18}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{10}))),
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-wrong-width-8b-on-u32",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{40}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-wrong-width-8b-on-bool",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{48}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-wrong-width-4b-on-i64",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-a64-wrong-width-ldrx-on-bool",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        d_a64,
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-after-store",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{6}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-after-fp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{86}, int64_t{0}, int64_t{1}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-x64-load-after-branch-label",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".L1"),
          sexp(int64_t{0}, ".L1"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_all,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-a64-load-after-store",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{11}, int64_t{29}, int64_t{24}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        ".Lb",
        d_a64,
        int64_t{-64},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-lone-mov-rm32",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{34}, int64_t{0}, int64_t{3}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-movsx-wrong-src",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{6}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-movsx-width-16",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{16}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-separated-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{1}, int64_t{10}, int64_t{6}),
          sexp(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-label-between-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{0}, ".Lm"),
          sexp(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-indexed-120",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{120}, int64_t{0}, int64_t{5}, int64_t{11}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-i32-scratch-read-after-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{11}),
          sexp(int64_t{23}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32,
        int64_t{-64},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-wrong-arg-slot",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-112}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-temp-slot",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-cs-slot-8",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-8}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        al_list(al_list(int64_t{64}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-8}))),
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-cs-slot-16",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        al_list(al_list(int64_t{64}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-16}))),
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-below-alloc-120",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{72}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-120}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        al_list(al_list(int64_t{72}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-120}))),
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-store-wrong-width-mr32",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{136}, int64_t{5}, int64_t{-104}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-wrong-scratch-r10",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-104}, int64_t{10}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-separated-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{1}, int64_t{10}, int64_t{7}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-104}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-jump-lands-on-store",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{0}, ".Ls"),
          sexp(int64_t{3}, int64_t{5}, int64_t{-104}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-f64-r11-read-after-store",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{64}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-104}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        ".Lb",
        d_k2,
        int64_t{-112},
        int64_t{-16},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-neg-win64-xmm6-stack-load",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{95}, int64_t{6}, int64_t{5}, int64_t{48}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        al_list(al_list(int64_t{48}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{6}))),
        int64_t{-64},
        int64_t{0},
        true
      ),
      nullptr
    )
  );
}

/// Round-2 Wave 4A-3 adversarial MIR & descriptor regressions (Sol-H1, Opus-L1, Sol-M1, Opus-L2, Opus-L4).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_r2_cases() {
  const auto d_i32_0 = al_list(al_list(int64_t{16}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{0})));
  const auto d_i32_1 = al_list(al_list(int64_t{16}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{1})));
  const auto d_i64_0 = al_list(al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})));
  const auto d_two = al_list(
    al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{10})
    )
  );
  const auto d_f64_4 = al_list(al_list(int64_t{48}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{4})));
  const auto d_i32_m = al_list(al_list(int64_t{24}, "raw-i32", int64_t{4}, al_cons(al_sym("mem"), int64_t{-16})));
  const auto da_i64 = al_list(al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{8})));
  const auto da_f64 = al_list(al_list(int64_t{32}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{4})));
  const auto da_f64m = al_list(al_list(int64_t{16}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-16})));
  const auto p7 = sexp(
    al_cons(al_sym("a"), "i32"),
    al_cons(al_sym("b"), "i32"),
    al_cons(al_sym("c"), "i32"),
    al_cons(al_sym("d"), "i32"),
    al_cons(al_sym("e"), "i32"),
    al_cons(al_sym("f"), "i32"),
    al_cons(al_sym("g"), "i32")
  );
  const auto s7 = al_cat("(air-module m (func f7 ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))", "  (= (wa i64) (l.val.bits a)) (= (wg i64) (l.val.bits g)) (= (s i64) (l.add wa wg))", "  (= (r val) (l.fix.word s)) (ret r))))");
  const auto u7 = xa_be_leaf_st_unify(
    s7,
    sexp(
      al_cons("a", "i32"),
      al_cons("b", "i32"),
      al_cons("c", "i32"),
      al_cons("d", "i32"),
      al_cons("e", "i32"),
      al_cons("f", "i32"),
      al_cons("g", "i32")
    ),
    "i64"
  );
  const auto tdx = xa_tgt_lookup("x86-64-linux");
  const auto cls7 = xa_ffi_classify_args(p7, tdx, int64_t{0});
  const auto tags7 = al_if(al_is_null(u7), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(int64_t{0}, u7)), al_nth(int64_t{3}, u7)); });
  const auto plan7 = al_if(al_is_null(u7), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{al_sym("leaf-c-abi"), cls7, tags7, tdx}; });
  const auto c7 = [&]() -> AlVal {
    if (al_is_null(u7)) {
      return nullptr;
    } else {
      return xa_be_x64_leaf_u_compile_plan(
        al_nth(int64_t{0}, u7),
        "f7",
        "f7",
        xa_be_x64_leaf_ra_tgt_sysv(),
        tdx,
        plan7
      );
    }
  }();
  const auto h7 = al_if(al_is_pair(c7), [&]() { return al_tail(c7); }, [&]() { return nullptr; });
  const auto g7_home = al_if(al_is_pair(h7), [&]() { return al_nth(int64_t{3}, al_head(h7)); }, [&]() { return nullptr; });
  const auto g7_wrong = [&]() -> AlVal {
    if (al_is_pair(g7_home) &&
      al_eq(al_head(g7_home), al_sym("gpr")) &&
      (al_tail(g7_home) == int64_t{0})) {
      return int64_t{10};
    } else {
      return int64_t{0};
    }
  }();
  const auto p9 = sexp(
    al_cons(al_sym("a"), "i32"),
    al_cons(al_sym("b"), "i32"),
    al_cons(al_sym("c"), "i32"),
    al_cons(al_sym("d"), "i32"),
    al_cons(al_sym("e"), "i32"),
    al_cons(al_sym("f"), "i32"),
    al_cons(al_sym("g"), "i32"),
    al_cons(al_sym("h"), "i32"),
    al_cons(al_sym("i"), "i32")
  );
  const auto s9 = al_cat("(air-module m (func f9 ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val))", "  (= (wa i64) (l.val.bits a)) (= (wi i64) (l.val.bits i)) (= (s i64) (l.add wa wi))", "  (= (r val) (l.fix.word s)) (ret r))))");
  const auto u9 = xa_be_leaf_st_unify(
    s9,
    sexp(
      al_cons("a", "i32"),
      al_cons("b", "i32"),
      al_cons("c", "i32"),
      al_cons("d", "i32"),
      al_cons("e", "i32"),
      al_cons("f", "i32"),
      al_cons("g", "i32"),
      al_cons("h", "i32"),
      al_cons("i", "i32")
    ),
    "i64"
  );
  const auto tda = xa_tgt_lookup("aarch64-linux");
  const auto cls9 = xa_be_a64_classify_args(p9, tda, int64_t{0});
  const auto tags9 = al_if(al_is_null(u9), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(int64_t{0}, u9)), al_nth(int64_t{3}, u9)); });
  const auto plan9 = al_if(al_is_null(u9), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{al_sym("leaf-c-abi"), cls9, tags9, tda}; });
  const auto c9 = [&]() -> AlVal {
    if (al_is_null(u9)) {
      return nullptr;
    } else {
      return xa_be_a64_leaf_u_compile_plan(
        al_nth(int64_t{0}, u9),
        "f9",
        "f9",
        xa_be_a64_leaf_ra_tgt(),
        plan9
      );
    }
  }();
  const auto h9 = al_if(al_is_pair(c9), [&]() { return al_tail(c9); }, [&]() { return nullptr; });
  const auto i9_home = al_if(al_is_pair(h9), [&]() { return al_nth(int64_t{3}, al_head(h9)); }, [&]() { return nullptr; });
  const auto i9_wrong = [&]() -> AlVal {
    if (al_is_pair(i9_home) && al_eq(al_head(i9_home), al_sym("gpr"))) {
      if (al_tail(i9_home) == int64_t{8}) {
        return int64_t{9};
      } else {
        return int64_t{8};
      }
    } else {
      return int64_t{9};
    }
  }();
  const auto da_n0 = xa_be_a64_leaf_mk_desc_ex(nullptr, nullptr, nullptr, int64_t{0}, true);
  const auto pa_n0 = xa_be_a64_leaf_prologue(da_n0);
  const auto mda_n0 = xa_be_leaf_md_desc(
    xa_append_fast(
      pa_n0,
      sexp(
        sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{16}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )
    ),
    "k",
    "aarch64",
    "aapcs64"
  );
  return al_list(
    al_list(
      "w4a3-r2-neg-reg-wildcard-rejected",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        sexp(sexp(int64_t{16}, "raw-i32", int64_t{4}, al_sym("reg"))),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-i32-wrong-dst-reg",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{1}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-f64-wrong-dst-xmm",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{95}, int64_t{3}, int64_t{5}, int64_t{48}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_f64_4,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-i64-wrong-dst-reg",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-missing-load",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-missing-one-of-two",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_two,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-duplicate-load",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-disp-exceeds-i32",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{4294967312LL}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        al_list(
          al_list(
            int64_t{4294967312LL},
            "tagged-61-signed",
            int64_t{8},
            al_cons(al_sym("gpr"), int64_t{0})
          )
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-loop-to-entry-lbl0",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{7}, ".L0")
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-spilled-int-wrong-slot",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{145}, int64_t{32}, int64_t{11}, int64_t{11}),
          sexp(int64_t{34}, int64_t{11}, int64_t{3}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_m,
        int64_t{-32},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-pos-x64-spilled-int-exact-slot",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{145}, int64_t{32}, int64_t{11}, int64_t{11}),
          sexp(int64_t{34}, int64_t{11}, int64_t{3}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_m,
        int64_t{-32},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-r2-neg-a64-wrong-dst-gpr",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{9}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-wrong-dst-fpr",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-d"), int64_t{5}, int64_t{29}, int64_t{32}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_f64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-missing-load",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-duplicate-load",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-overlapping-desc",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldrsw-x"), int64_t{9}, int64_t{29}, int64_t{20}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        al_list(
          al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{8})),
          al_list(int64_t{20}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{9}))
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-prod-x64-home-exact-gpr",
      (al_is_pair(g7_home) && al_eq(al_head(g7_home), al_sym("gpr"))),
      true
    ),
    al_list(
      "w4a3-r2-prod-x64-mut-wrong-reg-rejected",
      xa_be_leaf_stc_stk_ok(
        al_list(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          al_list(int64_t{145}, int64_t{32}, g7_wrong, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        h7,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-prod-x64-mut-missing-rejected",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{0}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        h7,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-prod-x64-mut-dup-rejected",
      xa_be_leaf_stc_stk_ok(
        al_list(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          al_list(int64_t{145}, int64_t{32}, al_tail(g7_home), int64_t{11}),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{16}),
          al_list(int64_t{145}, int64_t{32}, al_tail(g7_home), int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        h7,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-prod-a64-home-exact-gpr",
      (al_is_pair(i9_home) && al_eq(al_head(i9_home), al_sym("gpr"))),
      true
    ),
    al_list(
      "w4a3-r2-prod-a64-mut-wrong-reg-rejected",
      xa_be_leaf_stc_stk_ok(
        al_list(
          sexp(al_sym("lbl"), ".L0"),
          al_list(al_sym("ldrsw-x"), i9_wrong, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        h9,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-i32-scratch-rax-escapes-ret",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{1}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_1,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-pos-x64-i32-scratch-rax-killed-before-ret",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{1}, int64_t{0}),
          sexp(int64_t{4}, int64_t{0}, int64_t{7}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_1,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-r2-neg-x64-i32-scratch-rdx-escapes-ret",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{135}, int64_t{2}, int64_t{5}, int64_t{16}),
          sexp(int64_t{145}, int64_t{32}, int64_t{1}, int64_t{2}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i32_1,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-f64-x16-read-mov",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_f64m,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-f64-x16-read-cbz",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("cbz"), int64_t{16}, ".Lb"),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        ".Lb",
        da_f64m,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-f64-x16-read-tbz",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("tbz"), int64_t{16}, int64_t{0}, ".Lb"),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        ".Lb",
        da_f64m,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-f64-x16-read-after-branch",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("b"), ".L1"),
          sexp(al_sym("lbl"), ".L1"),
          sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_f64m,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-pos-a64-f64-x16-killed-before-read",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_f64m,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-r2-neg-x64-lock-xadd-rbp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{72}, int64_t{5}, int64_t{16}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-movdqu-store-rbp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{151}, int64_t{5}, int64_t{16}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-vsib-rbp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{210}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{0}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-add-rbp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{11}, int64_t{5}, int64_t{8}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-mov-rbp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-x64-sub-rsp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{12}, int64_t{4}, int64_t{16}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        d_i64_0,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-add-x29",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("add-i"), int64_t{29}, int64_t{29}, int64_t{8}),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-stp-pre-x29",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stp-pre"), int64_t{0}, int64_t{1}, int64_t{29}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-str-pre-x29",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("str-pre"), int64_t{0}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-neg-a64-sub-sp",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r2-a64-n0-prologue-no-sub-sp0",
      pa_n0,
      sexp(
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})
      )
    ),
    al_list(
      "w4a3-r2-a64-n0-md-desc-roundtrip",
      al_and(
        (!al_is_null(mda_n0)),
        [&]() -> AlVal {
          return al_and(
            (xa_be_leaf_desc_n(al_at_c<0>(mda_n0)) == int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_desc_framed_p(al_at_c<0>(mda_n0)),
                [&]() -> AlVal {
                  return (xa_be_leaf_md_npro(al_at_c<0>(mda_n0)) == int64_t{2});
                }
              );
            }
          );
        }
      ),
      true
    )
  );
}

/// Round-3 Wave 4A-3 Sol-R2-H1 assembler regressions (misdirected/copy-misdirected/omitted/double-promoted non-f64 spills).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_r3_asm_cases() {
  const auto tdx = xa_tgt_lookup("x86-64-linux");
  const auto tda = xa_tgt_lookup("aarch64-linux");
  const auto p7u = sexp(
    al_cons("a", "u64"),
    al_cons("b", "u64"),
    al_cons("c", "u64"),
    al_cons("d", "u64"),
    al_cons("e", "u64"),
    al_cons("f", "u64"),
    al_cons("g", "u64")
  );
  const auto p8u = xa_append_fast(p7u, sexp(al_cons("h", "u64")));
  const auto t7u = sexp(
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod"
  );
  const auto t8u = al_cons("raw-u64-mod", t7u);
  const auto c7x = xa_ffi_classify_args(p7u, tdx, int64_t{0});
  const auto c8x = xa_ffi_classify_args(p8u, tdx, int64_t{0});
  const auto hx1 = al_list(al_list(int64_t{16}, "raw-u64-mod", int64_t{8}, al_cons(al_sym("mem"), int64_t{-24})));
  const auto hx2 = al_list(
    al_list(int64_t{16}, "raw-u64-mod", int64_t{8}, al_cons(al_sym("mem"), int64_t{-24})),
    al_list(int64_t{24}, "raw-u64-mod", int64_t{8}, al_cons(al_sym("mem"), int64_t{-32}))
  );
  const auto p9u = xa_append_fast(p8u, sexp(al_cons("i", "u64")));
  const auto p10u = xa_append_fast(p9u, sexp(al_cons("j", "u64")));
  const auto t9u = al_cons("raw-u64-mod", t8u);
  const auto t10u = al_cons("raw-u64-mod", t9u);
  const auto c9a = xa_be_a64_classify_args(p9u, tda, int64_t{0});
  const auto c10a = xa_be_a64_classify_args(p10u, tda, int64_t{0});
  const auto x_ok = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{11}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-24}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_fwd = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_mis = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_cmis = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{1}, int64_t{10}, int64_t{11}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_omit = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_dbl = xa_be_x64_leaf_u_assemble(
    "f",
    p8u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
        sexp(int64_t{1}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{24},
      int64_t{8},
      hx2,
    },
    tdx,
    t8u,
    c8x
  );
  const auto a_ok = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_fwd = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_mis = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_cmis = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("mov-rr"), int64_t{9}, int64_t{16}),
        sexp(al_sym("stur-x"), int64_t{9}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_omit = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_dbl = xa_be_a64_leaf_u_assemble(
    "f",
    p10u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{24},
      int64_t{8},
      hx2,
    },
    t10u,
    c10a
  );
  return al_list(
    al_list(
      "w4a3-r3-pos-x64-asm-exact-spill",
      ((!al_is_null(x_ok)) && al_eq(al_at_c<0>(x_ok), al_sym("leaf-clone"))),
      true
    ),
    al_list(
      "w4a3-r3-pos-x64-asm-genuine-forwarded-r11",
      ((!al_is_null(x_fwd)) && al_eq(al_at_c<0>(x_fwd), al_sym("leaf-clone"))),
      true
    ),
    al_list("w4a3-r3-neg-x64-asm-sol-r2-h1-misdirected-store", x_mis, nullptr),
    al_list("w4a3-r3-neg-x64-asm-copy-misdirected-store", x_cmis, nullptr),
    al_list("w4a3-r3-neg-x64-asm-omitted-dead-store", x_omit, nullptr),
    al_list("w4a3-r3-neg-x64-asm-double-promoted-r11", x_dbl, nullptr),
    al_list(
      "w4a3-r3-pos-a64-asm-exact-spill",
      ((!al_is_null(a_ok)) && al_eq(al_at_c<0>(a_ok), al_sym("leaf-clone"))),
      true
    ),
    al_list(
      "w4a3-r3-pos-a64-asm-genuine-forwarded-x16",
      ((!al_is_null(a_fwd)) && al_eq(al_at_c<0>(a_fwd), al_sym("leaf-clone"))),
      true
    ),
    al_list("w4a3-r3-neg-a64-asm-sol-r2-h1-misdirected-store", a_mis, nullptr),
    al_list("w4a3-r3-neg-a64-asm-copy-misdirected-store", a_cmis, nullptr),
    al_list("w4a3-r3-neg-a64-asm-omitted-dead-store", a_omit, nullptr),
    al_list("w4a3-r3-neg-a64-asm-double-promoted-x16", a_dbl, nullptr)
  );
}

/// Round-3 Wave 4A-3 Opus-R2-M1 & Sol/Opus-R2-L1 MIR verifier regressions (XP1..XP4, AP1..AP3, XN6G, AN1F, AE1..AE4,
/// duplicate GPR/FPR homes, and standalone implicit SP/LR writers push/pop/push-i/call/call-r/bl/blr).
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_r3_mir_cases() {
  const auto dx_pm = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    )
  );
  const auto dx_mp = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    )
  );
  const auto dx_pp = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    )
  );
  const auto dx_pf = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    ),
    al_list(int64_t{24}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-16}))
  );
  const auto dx_pi = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{11})
    ),
    al_list(int64_t{24}, "raw-i32", int64_t{4}, al_cons(al_sym("gpr"), int64_t{1}))
  );
  const auto dx_tm = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    )
  );
  const auto dx_im = al_list(al_list(int64_t{24}, "raw-i32", int64_t{4}, al_cons(al_sym("mem"), int64_t{-16})));
  const auto dx_i64 = al_list(al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})));
  const auto da_pm = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{16})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    )
  );
  const auto da_mp = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{16})
    )
  );
  const auto da_pp = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{16})
    ),
    al_list(
      int64_t{24},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{16})
    )
  );
  const auto da_pf = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("gpr"), int64_t{16})
    ),
    al_list(int64_t{24}, "raw-f64", int64_t{8}, al_cons(al_sym("mem"), int64_t{-16}))
  );
  const auto da_tm = al_list(
    al_list(
      int64_t{16},
      "tagged-61-signed",
      int64_t{8},
      al_cons(al_sym("mem"), int64_t{-16})
    )
  );
  const auto da_bm = al_list(al_list(int64_t{16}, "raw-bool", int64_t{1}, al_cons(al_sym("mem"), int64_t{-16})));
  const auto da_i64 = al_list(al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{8})));
  return al_list(
    al_list(
      "w4a3-r3-neg-xp1-promoted-r11-clobbered-by-mem-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_pm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-xp1b-promoted-r11-clobbered-no-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_pm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-xp2-double-promoted-r11",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_pp,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-xp3-promoted-r11-clobbered-by-f64-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_pf,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-xp4-promoted-r11-clobbered-by-i32-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{145}, int64_t{32}, int64_t{1}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_pi,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ap1-promoted-x16-clobbered-by-mem-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_pm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ap1b-promoted-x16-clobbered-no-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_pm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ap2-double-promoted-x16",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_pp,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ap3-promoted-x16-clobbered-by-f64-pair",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_pf,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-xn6g-tag-mem-clobber-r11",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{1}, int64_t{11}, int64_t{7}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_tm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-an1f-tag-mem-clobber-x16",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("mov-rr"), int64_t{16}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_tm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ae1-a64-tag-mem-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_tm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ae2-x64-tag-mem-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_tm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ae3-x64-i32-mem-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{135}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{145}, int64_t{32}, int64_t{11}, int64_t{11}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_im,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-ae4-a64-bool-mem-postread",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-b"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_bm,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-dup-gpr-home",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{24}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        al_list(
          al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})),
          al_list(int64_t{24}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0}))
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-dup-fpr-home",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{24}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        al_list(
          al_list(int64_t{16}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{0})),
          al_list(int64_t{24}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{0}))
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-a64-dup-gpr-home",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{24}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        al_list(
          al_list(int64_t{16}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0})),
          al_list(int64_t{24}, "tagged-61-signed", int64_t{8}, al_cons(al_sym("gpr"), int64_t{0}))
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-a64-dup-fpr-home",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{29}, int64_t{16}),
          sexp(al_sym("ldr-d"), int64_t{0}, int64_t{29}, int64_t{24}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        al_list(
          al_list(int64_t{16}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{0})),
          al_list(int64_t{24}, "raw-f64", int64_t{8}, al_cons(al_sym("fpr"), int64_t{0}))
        ),
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-pos-x64-mem-pair-then-promoted-r11",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{24}),
          sexp(int64_t{1}, int64_t{0}, int64_t{11}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_mp,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-r3-pos-a64-mem-pair-then-promoted-x16",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{24}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{16}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_mp,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      true
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-push-rax",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{18}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-push-pop-rcx",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{18}, int64_t{1}),
          sexp(int64_t{19}, int64_t{1}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-pop-rcx",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{19}, int64_t{1}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-push-imm",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{20}, int64_t{7}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-call",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{9}, "g"),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-call-r",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{59}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-x64-implicit-win64-probe",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          sexp(int64_t{182}, int64_t{4096}),
          sexp(int64_t{21})
        ),
        "x86-64",
        nullptr,
        dx_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-a64-implicit-bl",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("bl"), "g"),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4a3-r3-neg-a64-implicit-blr",
      xa_be_leaf_stc_stk_ok(
        sexp(
          sexp(al_sym("lbl"), "f"),
          sexp(al_sym("ldr-x"), int64_t{8}, int64_t{29}, int64_t{16}),
          sexp(al_sym("blr"), int64_t{9}),
          sexp(al_sym("ret"))
        ),
        "aarch64",
        nullptr,
        da_i64,
        int64_t{-16},
        int64_t{0},
        nullptr
      ),
      nullptr
    )
  );
}

/// Round-4 Wave 4A-3 Sol-R3-H1 / Opus-R3-L1 sound scratch-promotion assembler regressions: non-`mov` copies (`lea`,
/// `add #0`, `orr xzr`, `cmov`/`csel`, 32-bit `mov`), in-place identities (`lea r11,[r11]`, `add x16,x16,#0`),
/// GPR-to-FPR copies + `movsd`/`stur d`, private stores after scratch kill, and `rsp`/`sp` stores MUST all be rejected
/// through BOTH real `xa-be-x64-leaf-u-assemble` and `xa-be-a64-leaf-u-assemble` entry points, while genuine
/// Tier-2 forwarded positives (zero reachable private stores after promoted load) still promote cleanly.
[[nodiscard]] AlVal xa_be_leaf_stc_w4a3_r4_asm_cases() {
  const auto tdx = xa_tgt_lookup("x86-64-linux");
  const auto tda = xa_tgt_lookup("aarch64-linux");
  const auto p7u = sexp(
    al_cons("a", "u64"),
    al_cons("b", "u64"),
    al_cons("c", "u64"),
    al_cons("d", "u64"),
    al_cons("e", "u64"),
    al_cons("f", "u64"),
    al_cons("g", "u64")
  );
  const auto t7u = sexp(
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod",
    "raw-u64-mod"
  );
  const auto c7x = xa_ffi_classify_args(p7u, tdx, int64_t{0});
  const auto hx1 = al_list(al_list(int64_t{16}, "raw-u64-mod", int64_t{8}, al_cons(al_sym("mem"), int64_t{-24})));
  const auto p9u = xa_append_fast(p7u, sexp(al_cons("h", "u64"), al_cons("i", "u64")));
  const auto t9u = al_cons("raw-u64-mod", al_cons("raw-u64-mod", t7u));
  const auto c9a = xa_be_a64_classify_args(p9u, tda, int64_t{0});
  const auto x_lea = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{14}, int64_t{10}, int64_t{11}, int64_t{0}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_id = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{0}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_fpr = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{79}, int64_t{0}, int64_t{11}),
        sexp(int64_t{96}, int64_t{5}, int64_t{-16}, int64_t{0}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_cmov = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{28}, int64_t{0}, int64_t{0}),
        sexp(int64_t{76}, "ne", int64_t{10}, int64_t{11}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_m32 = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{56}, int64_t{10}, int64_t{11}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_kill = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{4}, int64_t{11}, int64_t{0}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_rsp = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_t2_ok = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{28}, int64_t{0}, int64_t{0}),
        sexp(int64_t{5}, "e", ".Lleaf_bail_f"),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{2},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto x_t2_bad = xa_be_x64_leaf_u_assemble(
    "f",
    p7u,
    std::vector<AlVal>{
      sexp(
        sexp(int64_t{0}, ".Lleaf_f"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
        sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{16}),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        sexp(int64_t{28}, int64_t{0}, int64_t{0}),
        sexp(int64_t{5}, "e", ".Lleaf_bail_f"),
        sexp(int64_t{79}, int64_t{0}, int64_t{11}),
        sexp(int64_t{96}, int64_t{5}, int64_t{-16}, int64_t{0}),
        sexp(int64_t{23}, int64_t{0}, int64_t{11}),
        sexp(int64_t{21})
      ),
      int64_t{2},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    tdx,
    t7u,
    c7x
  );
  const auto a_add0 = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("add-i"), int64_t{9}, int64_t{16}, int64_t{0}),
        sexp(al_sym("stur-x"), int64_t{9}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_id = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{0}),
        sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_fpr = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{16}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_orr = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("orr-r"), int64_t{9}, int64_t{31}, int64_t{16}),
        sexp(al_sym("stur-x"), int64_t{9}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_csel = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
        sexp(al_sym("csel"), int64_t{9}, int64_t{16}, int64_t{16}, "eq"),
        sexp(al_sym("stur-x"), int64_t{9}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_kill = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_sp = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{1},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_t2_ok = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("cbz"), int64_t{0}, ".Lleaf_bail_f"),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{2},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  const auto a_t2_bad = xa_be_a64_leaf_u_assemble(
    "f",
    p9u,
    std::vector<AlVal>{
      sexp(
        sexp(al_sym("lbl"), ".Lleaf_f"),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{16}),
        sexp(al_sym("ldur-x"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("cbz"), int64_t{0}, ".Lleaf_bail_f"),
        sexp(al_sym("fmov-dx"), int64_t{0}, int64_t{16}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("add-r"), int64_t{0}, int64_t{0}, int64_t{16}),
        sexp(al_sym("ret"))
      ),
      int64_t{2},
      nullptr,
      int64_t{16},
      int64_t{8},
      hx1,
    },
    t9u,
    c9a
  );
  return al_list(
    al_list("w4a3-r4-neg-x64-asm-lea-copy-priv-store", x_lea, nullptr),
    al_list("w4a3-r4-neg-x64-asm-inplace-lea-id-priv-store", x_id, nullptr),
    al_list("w4a3-r4-neg-x64-asm-gpr-fpr-movsd-priv-store", x_fpr, nullptr),
    al_list("w4a3-r4-neg-x64-asm-cmov-copy-priv-store", x_cmov, nullptr),
    al_list("w4a3-r4-neg-x64-asm-mov32-copy-priv-store", x_m32, nullptr),
    al_list("w4a3-r4-neg-x64-asm-kill-then-priv-store", x_kill, nullptr),
    al_list("w4a3-r4-neg-x64-asm-rsp-priv-store", x_rsp, nullptr),
    al_list(
      "w4a3-r4-pos-x64-asm-t2-genuine-forwarded-r11",
      ((!al_is_null(x_t2_ok)) && al_eq(al_at_c<0>(x_t2_ok), al_sym("leaf-clone"))),
      true
    ),
    al_list("w4a3-r4-neg-x64-asm-t2-priv-store-after-bail", x_t2_bad, nullptr),
    al_list("w4a3-r4-neg-a64-asm-add0-copy-priv-store", a_add0, nullptr),
    al_list("w4a3-r4-neg-a64-asm-inplace-add0-id-priv-store", a_id, nullptr),
    al_list("w4a3-r4-neg-a64-asm-gpr-fpr-sturd-priv-store", a_fpr, nullptr),
    al_list("w4a3-r4-neg-a64-asm-orr-xzr-copy-priv-store", a_orr, nullptr),
    al_list("w4a3-r4-neg-a64-asm-csel-copy-priv-store", a_csel, nullptr),
    al_list("w4a3-r4-neg-a64-asm-kill-then-priv-store", a_kill, nullptr),
    al_list("w4a3-r4-neg-a64-asm-sp-priv-store", a_sp, nullptr),
    al_list(
      "w4a3-r4-pos-a64-asm-t2-genuine-forwarded-x16",
      ((!al_is_null(a_t2_ok)) && al_eq(al_at_c<0>(a_t2_ok), al_sym("leaf-clone"))),
      true
    ),
    al_list("w4a3-r4-neg-a64-asm-t2-priv-store-after-bail", a_t2_bad, nullptr)
  );
}

/// Wave 4C Part A/B unit regressions: loop-header constant offset `(l.le (l.add X k) B)` (wrap/zero-trip/non-8-aligned
/// negatives), R10m jump-chain merge & chronological effect accounting, R1b constant-BigInt comparison collapse,
/// ordered W2 division witnesses + `cmov`/`csel` zwalk + AArch64 `ccmp-i` chain + verified non-trapping div in PRE.
[[nodiscard]] AlVal xa_be_leaf_stc_w4c_air_cases() {
  const auto off_ok = xa_be_leaf_st_an(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 1))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 32))) (= (c b1) (l.le w1 (i 2048))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 32))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto off_n8 = xa_be_leaf_st_an(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 0))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 4))) (= (c b1) (l.lt w1 (i 8))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto off_wrap = xa_be_leaf_st_an(
    "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 9223372036854775800))) (block hd ((x i64)) (= (w1 i64) (l.add x (i 32))) (= (c b1) (l.lt w1 (i 100))) (br c body done)) (block body () (= (x2 i64) (l.add x (i 8))) (jump hd x2)) (block done () (ret n))))",
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto r1b_src = al_cat("(air-module m (data bi_lo bigint -9223372036854775808) (data bi_hi bigint 9223372036854775807)", " (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((x val)) (= (k val) (h.const (data bi_lo))) (= (wx i64) (l.val.bits x)) (= (wk i64) (l.val.bits k))", "   (= (o i64) (l.or wx wk)) (= (t1 i64) (l.and o (i 7))) (= (c b1) (l.eq t1 (i 0))) (br c f1 c1))", "  (block f1 () (= (cf b1) (l.ge wx wk)) (br cf ok bad))", "  (block c1 () (attrs cold) (= (rv val) (call.rt (sym rt_b_ge) x k)) (= (rw i64) (l.val.bits rv)) (= (rc b1) (l.ne rw (i 7))) (br rc ok bad))", "  (block ok () (= (k2 val) (h.const (data bi_hi))) (= (wk2 i64) (l.val.bits k2)) (= (o2 i64) (l.or wx wk2))", "   (= (t2 i64) (l.and o2 (i 7))) (= (c2 b1) (l.eq t2 (i 0))) (br c2 f2 c2b))", "  (block f2 () (= (cf2 b1) (l.gt wx wk2)) (br cf2 bad retok))", "  (block c2b () (attrs cold) (= (rv2 val) (call.rt (sym rt_b_gt) x k2)) (= (rw2 i64) (l.val.bits rv2)) (= (rc2 b1) (l.ne rw2 (i 7))) (br rc2 bad retok))", "  (block retok () (ret x))", "  (block bad () (= (m val) (h.const (i -1))) (ret m))))");
  const auto r1b_mod = al_tail(xa_air_parse_str(r1b_src));
  const auto r1b_fn = al_head(xa_air_mod_funcs(r1b_mod));
  const auto r1b_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(r1b_mod));
  const auto r1b_ok = xa_be_leaf_unify_data(r1b_fn, sexp(al_cons("x", "i64")), "i64", r1b_md);
  const auto r1b_nomd = xa_be_leaf_unify_data(r1b_fn, sexp(al_cons("x", "i64")), "i64", nullptr);
  const auto r1b_inrng = xa_be_leaf_mod_data_pack(al_list(al_list("bi_fx", "bigint", int64_t{42})));
  const auto m_cold = xa_be_leaf_rw_of_fn(
    xa_be_leaf_st_fn(
      "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump c)) (block c () (attrs cold) (ret x))))",
      ""
    ),
    sexp(al_cons("x", "i64")),
    "i64"
  );
  const auto m_conv = al_put(xa_be_leaf_rw_of_fn(
    xa_be_leaf_st_fn(
      "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
      ""
    ),
    sexp(al_cons("x", "i64")),
    "i64"
  ), "conv", al_put(AlMap{}, "b", true));
  return al_list(
    al_list(
      "w4c-iv-hdr-off-body",
      xa_be_leaf_st_av(off_ok, "body", "x"),
      al_list(int64_t{8}, int64_t{2016}, true)
    ),
    al_list(
      "w4c-iv-hdr-off-hdr",
      xa_be_leaf_st_av(off_ok, "hd", "x"),
      al_list(int64_t{8}, int64_t{2048}, true)
    ),
    al_list(
      "w4c-iv-hdr-off-non8-not-zerotrip",
      xa_be_leaf_iv_reached_p(off_n8, xa_be_leaf_iv_bidx(off_n8, "body")),
      true
    ),
    al_list(
      "w4c-iv-hdr-off-wrap-unmatched",
      al_list(
        xa_be_leaf_iv_lo(xa_be_leaf_iv_base(off_wrap, "x")),
        xa_be_leaf_iv_reached_p(off_wrap, xa_be_leaf_iv_bidx(off_wrap, "body"))
      ),
      al_list(xa_be_leaf_iv_smin(), true)
    ),
    al_list(
      "w4c-r1b-bigint-bounds-unifies",
      (al_is_pair(r1b_ok) && (xa_be_leaf_st_nbail(al_nth(int64_t{1}, r1b_ok)) == int64_t{0})),
      true
    ),
    al_list("w4c-r1b-no-data-declines", r1b_nomd, nullptr),
    al_list(
      "w4c-r1b-inrange-bigint-excluded",
      al_has(xa_be_leaf_md_bigs(r1b_inrng), "bi_fx"),
      nullptr
    ),
    al_list(
      "w4c-r10m-refuses-cold-target",
      xa_be_leaf_rw_r10m(m_cold, "entry"),
      al_sym("fail")
    ),
    al_list(
      "w4c-r10m-refuses-post-r6-conv",
      xa_be_leaf_rw_r10m(m_conv, "entry"),
      al_sym("fail")
    ),
    al_list(
      "w4c-eff-replay-rejects-double-merge",
      xa_be_leaf_ub_effects_ok_p(
        xa_be_leaf_st_fn(
          "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
          ""
        ),
        xa_be_leaf_st_fn(
          "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))",
          ""
        ),
        al_list(al_list(al_sym("r10m"), "entry", "b"), al_list(al_sym("r10m"), "entry", "b"))
      ),
      nullptr
    )
  );
}

/// Wave 4C MIR regressions: ordered W2 witnesses on x86-64 & AArch64, `same-val-p` copy aliases, AArch64 `ccmp-i`
/// chains, `cmov`/`csel` zwalk, and verified non-trapping division in PRE (`div-pre-ok-p = t` vs `nil`).
[[nodiscard]] AlVal xa_be_leaf_stc_w4c_mir_cases() {
  const auto x_le = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{5}, "le", ".Lb"),
    sexp(int64_t{1}, int64_t{1}, int64_t{6}),
    sexp(int64_t{36}, int64_t{1}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(int64_t{21})
  );
  const auto x_alias = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{1}, int64_t{1}, int64_t{2}),
    sexp(int64_t{28}, int64_t{2}, int64_t{2}),
    sexp(int64_t{5}, "le", ".Lb"),
    sexp(int64_t{4}, int64_t{2}, int64_t{0}),
    sexp(int64_t{1}, int64_t{8}, int64_t{1}),
    sexp(int64_t{36}, int64_t{8}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{8}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{8})
      )
    ),
    sexp(int64_t{21})
  );
  const auto x_alias_bad = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{1}, int64_t{1}, int64_t{2}),
    sexp(int64_t{28}, int64_t{2}, int64_t{2}),
    sexp(int64_t{4}, int64_t{1}, int64_t{0}),
    sexp(int64_t{5}, "le", ".Lb"),
    sexp(int64_t{1}, int64_t{8}, int64_t{1}),
    sexp(int64_t{36}, int64_t{8}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{8}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{8})
      )
    ),
    sexp(int64_t{21})
  );
  const auto x_cmov = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{4}, int64_t{1}, int64_t{800}),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{76}, "g", int64_t{1}, int64_t{6}),
    sexp(int64_t{28}, int64_t{1}, int64_t{1}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{36}, int64_t{1}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(int64_t{21})
  );
  const auto x_cmov_bad = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{4}, int64_t{1}, int64_t{801}),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{76}, "g", int64_t{1}, int64_t{6}),
    sexp(int64_t{28}, int64_t{1}, int64_t{1}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{36}, int64_t{1}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(int64_t{21})
  );
  const auto a_ccmp = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{4}, "gt"),
    sexp(al_sym("bcond"), "le", ".Lb"),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{0},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_first = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{4}, "gt"),
    sexp(al_sym("bcond"), "le", ".Lb"),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{0}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_pos_ctrl = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{4}, "gt"),
    sexp(al_sym("bcond"), "le", ".Lb"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_bad = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{0}, "gt"),
    sexp(al_sym("bcond"), "le", ".Lb"),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{0},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_mi = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{8}, "gt"),
    sexp(al_sym("bcond"), "mi", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_mi_asr = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{8}, "gt"),
    sexp(al_sym("bcond"), "mi", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{0}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_pl = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{0}, "gt"),
    sexp(al_sym("bcond"), "pl", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_e = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{4}, "gt"),
    sexp(al_sym("bcond"), "e", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_vs = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{1}, "gt"),
    sexp(al_sym("bcond"), "vs", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_ccmp_al = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("ccmp-i"), int64_t{1}, int64_t{0}, int64_t{0}, "gt"),
    sexp(al_sym("bcond"), "al", ".Lt"),
    sexp(al_sym("b"), ".Lb"),
    sexp(al_sym("lbl"), ".Lt"),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{0},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_alias = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("bcond"), "le", ".Lb"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{5}, int64_t{0}),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{19}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{3},
      int64_t{1},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{1}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_csel = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("movz"), int64_t{2}, int64_t{800}, int64_t{0}),
    sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    sexp(al_sym("csel"), int64_t{3}, int64_t{2}, int64_t{1}, "gt"),
    sexp(al_sym("cbz"), int64_t{3}, ".Lb"),
    sexp(al_sym("sbfm"), int64_t{4}, int64_t{3}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{0},
      int64_t{0},
      int64_t{4},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{4})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto a_csel_bad = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("movz"), int64_t{2}, int64_t{801}, int64_t{0}),
    sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
    sexp(al_sym("csel"), int64_t{3}, int64_t{2}, int64_t{1}, "gt"),
    sexp(al_sym("cbz"), int64_t{3}, ".Lb"),
    sexp(al_sym("sbfm"), int64_t{4}, int64_t{3}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("sdiv"),
      int64_t{0},
      int64_t{0},
      int64_t{4},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{4})
      )
    ),
    sexp(al_sym("ret"))
  );
  return al_list(
    al_list(
      "w4c-x64-w2-test-jle-accepted",
      xa_be_x64_leaf_div_ok_p(
        x_le,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      true
    ),
    al_list(
      "w4c-x64-w2-cmp-neg1-jle-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{10}, int64_t{6}, int64_t{-1}),
          sexp(int64_t{5}, "le", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "w4c-x64-w2-cmp-0-jl-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{10}, int64_t{6}, int64_t{0}),
          sexp(int64_t{5}, "l", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "w4c-x64-w2-sar-jle-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{36}, int64_t{6}, int64_t{3}),
          sexp(int64_t{5}, "le", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "w4c-x64-w2-copy-alias-accepted",
      xa_be_x64_leaf_div_ok_p(
        x_alias,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{2})
      ),
      true
    ),
    al_list(
      "w4c-x64-w2-copy-alias-clobbered-rejected",
      xa_be_x64_leaf_div_ok_p(
        x_alias_bad,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{2})
      ),
      nullptr
    ),
    al_list(
      "w4c-x64-zwalk-cmov-accepted",
      xa_be_x64_leaf_div_ok_p(
        x_cmov,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      true
    ),
    al_list(
      "w4c-x64-zwalk-cmov-nonz-rejected",
      xa_be_x64_leaf_div_ok_p(
        x_cmov_bad,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-second-accepted",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      true
    ),
    al_list(
      "w4c-a64-w2-ccmp-first-accepted",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_first,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      true
    ),
    al_list(
      "w4c-a64-w2-ccmp-gt-ble-pos-control",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_pos_ctrl,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      true
    ),
    al_list(
      "w4c-a64-w2-ccmp-wrong-nzcv-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_bad,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-unknown-mi-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_mi,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-unknown-mi-asr-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_mi_asr,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-unknown-pl-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_pl,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-alias-e-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_e,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-unknown-vs-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_vs,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-ccmp-unknown-al-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_ccmp_al,
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-reg31-same-val-rejected",
      xa_be_a64_leaf_same_val_p(
        xa_air_list_to_vec(sexp(sexp(al_sym("lbl"), ".L0"), sexp(al_sym("mov-rr"), int64_t{0}, int64_t{31}))),
        int64_t{1},
        int64_t{31},
        int64_t{31}
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-reg31-cmp-reg-rejected",
      xa_be_a64_leaf_cmp_reg(sexp(al_sym("cmp-i"), int64_t{31}, int64_t{0})),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-cmp-1-blt-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{1}),
          sexp(al_sym("bcond"), "ge", ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-w2-copy-alias-accepted",
      xa_be_a64_leaf_div_ok_p(
        a_alias,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      true
    ),
    al_list(
      "w4c-a64-zwalk-csel-accepted",
      xa_be_a64_leaf_div_ok_p(
        a_csel,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      true
    ),
    al_list(
      "w4c-a64-zwalk-csel-nonz-rejected",
      xa_be_a64_leaf_div_ok_p(
        a_csel_bad,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "w4c-x64-pre-div-verified-accepted",
      xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}),
            sexp(int64_t{7}, ".Lb")
          )
        ),
        "x86-64",
        ".Lb",
        nullptr,
        int64_t{-4096},
        int64_t{0},
        nullptr,
        true
      ),
      true
    ),
    al_list(
      "w4c-x64-pre-div-unverified-rejected",
      xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}),
            sexp(int64_t{7}, ".Lb")
          )
        ),
        "x86-64",
        ".Lb",
        nullptr,
        int64_t{-4096},
        int64_t{0},
        nullptr,
        nullptr
      ),
      nullptr
    ),
    al_list(
      "w4c-a64-pre-sdiv-verified-accepted",
      xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(
          sexp(
            sexp(al_sym("lbl"), ".L0"),
            sexp(al_sym("sdiv"), int64_t{0}, int64_t{0}, int64_t{1}),
            sexp(al_sym("b"), ".Lb")
          )
        ),
        "aarch64",
        ".Lb",
        nullptr,
        int64_t{-256},
        int64_t{0},
        nullptr,
        true
      ),
      true
    ),
    al_list(
      "w4c-a64-pre-sdiv-unverified-rejected",
      xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(
          sexp(
            sexp(al_sym("lbl"), ".L0"),
            sexp(al_sym("sdiv"), int64_t{0}, int64_t{0}, int64_t{1}),
            sexp(al_sym("b"), ".Lb")
          )
        ),
        "aarch64",
        ".Lb",
        nullptr,
        int64_t{-256},
        int64_t{0},
        nullptr,
        nullptr
      ),
      nullptr
    )
  );
}

/// Wave 4D AIR-L unit & adversarial negatives: multi-value exact-arity splicing (+ arity mismatch / root-mv / mutated
/// return rejection), R5u immediate bounds (0, 2^60-1 vs 2^60, -1), R5u64 closed-network u64 box/unbox + <0 + mod
/// collapse (+ escape / unguarded divisor / forged R5u64add op rejection), R1bt BigInt tag-6 fold (+ non-BigInt data
/// rejection), and x86-64 / AArch64 leaf-index alignment skip.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_air_cases() {
  const auto mv_ok = al_cat("(air-module m", " (func pair ((a val) (b val)) -> (val val)", "  (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "   (= (s i64) (l.add wa wb)) (= (d i64) (l.sub wa wb))", "   (= (vs val) (l.fix.word s)) (= (vd val) (l.fix.word d)) (ret vs vd)))", " (func w ((x val) (y val)) -> (val)", "  (block e ((x val) (y val)) (= ((r0 val) (r1 val)) (call (sym pair) x y))", "   (= (w0 i64) (l.val.bits r0)) (= (w1 i64) (l.val.bits r1))", "   (= (q i64) (l.xor w0 w1)) (= (vq val) (l.fix.word q)) (ret vq))))");
  const auto mv_bad = al_cat("(air-module m", " (func tri ((a val)) -> (val val val) (block e ((a val)) (ret a a a)))", " (func w ((x val)) -> (val) (block e ((x val)) (= ((r0 val) (r1 val)) (call (sym tri) x)) (ret r0))))");
  const auto mv_root = "(air-module m (func id ((a val)) -> (val) (block e ((a val)) (ret a))) (func w ((x val)) -> (val val) (block e ((x val)) (= (y val) (call (sym id) x)) (ret y y))))";
  const auto sp_ok = xa_be_leaf_stc_mod_splice(mv_ok, "w");
  const auto sp_bad = xa_be_leaf_stc_mod_splice(mv_bad, "w");
  const auto sp_root = xa_be_leaf_stc_mod_splice(mv_root, "w");
  const auto r5u_ok = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846975))) (ret v))))";
  const auto r5u_ov = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846976))) (ret v))))";
  const auto r5u_neg = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i -1))) (ret v))))";
  const auto r5u64_ok = al_cat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
  const auto r5u64_esc = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u)) (ret bv))))");
  const auto r5u64_unw = al_cat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
  const auto r1bt_mod = al_tail(xa_air_parse_str("(air-module m (data bi0 bigint 18446744073709551616) (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data bi0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
  const auto r1bt_str = al_tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data s0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
  const auto u_r5u64 = xa_be_leaf_st_unify(r5u64_ok, sexp(al_cons("x", "i64"), al_cons("d", "i64")), "i64");
  const auto u_mv = [&]() -> AlVal {
    if (al_truthy(sp_ok)) {
      return xa_be_leaf_unify_data(
        sp_ok,
        sexp(al_cons("x", "i64"), al_cons("y", "i64")),
        "i64",
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  return al_list(
    al_list("w4d-mv-splice-2ret-ok", ((!al_is_null(sp_ok)) && al_is_pair(u_mv)), true),
    al_list("w4d-mv-splice-arity-mismatch-rejects", sp_bad, nullptr),
    al_list("w4d-mv-splice-root-2ret-rejects", sp_root, nullptr),
    al_list(
      "w4d-r5u-imm-max-fix-ok",
      al_is_pair(xa_be_leaf_st_unify(r5u_ok, sexp(al_cons("x", "i64")), "i64")),
      true
    ),
    al_list(
      "w4d-r5u-imm-2p60-declines",
      xa_be_leaf_st_unify(r5u_ov, sexp(al_cons("x", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "w4d-r5u-imm-neg1-declines",
      xa_be_leaf_st_unify(r5u_neg, sexp(al_cons("x", "i64")), "i64"),
      nullptr
    ),
    al_list("w4d-r5u64-closed-mod-ok", al_is_pair(u_r5u64), true),
    al_list(
      "w4d-r5u64-escape-declines",
      xa_be_leaf_st_unify(r5u64_esc, sexp(al_cons("x", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "w4d-r5u64-unguarded-div-declines",
      xa_be_leaf_st_unify(r5u64_unw, sexp(al_cons("x", "i64"), al_cons("d", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "w4d-r5u64-forged-add-op-rejected",
      xa_be_leaf_ub_eff_replay(
        al_list(al_list(al_sym("r5u64add"), "go", "r", "l.sdiv", al_sym("add"))),
        al_put(AlMap{}, "go", nullptr),
        AlMap{}
      ),
      al_sym("fail")
    ),
    al_list(
      "w4d-r1bt-bigint-tag6-folds",
      al_is_pair(xa_be_leaf_unify_data(
        al_head(xa_air_mod_funcs(r1bt_mod)),
        sexp(al_cons("x", "i64")),
        "i64",
        xa_be_leaf_mod_data_pack(xa_air_mod_data(r1bt_mod))
      )),
      true
    ),
    al_list(
      "w4d-r1bt-nonbigint-bytes-declines",
      xa_be_leaf_unify_data(
        al_head(xa_air_mod_funcs(r1bt_str)),
        sexp(al_cons("x", "i64")),
        "i64",
        xa_be_leaf_mod_data_pack(xa_air_mod_data(r1bt_str))
      ),
      nullptr
    ),
    al_list(
      "w4d-x64-first-lbl-skips-align",
      xa_be_x64_leaf_first_lbl(
        sexp(
          sexp(int64_t{51}),
          sexp(int64_t{191}),
          sexp(int64_t{0}, "xfn_9"),
          sexp(int64_t{21})
        )
      ),
      "xfn_9"
    ),
    al_list(
      "w4d-a64-first-lbl-skips-align",
      xa_be_a64_leaf_first_lbl(
        sexp(
          sexp(al_sym("align16")),
          sexp(al_sym("align32")),
          sexp(al_sym("lbl"), "xfn_9"),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_9"
    )
  );
}

/// Wave 4D IV unit & adversarial negatives: checked `imp` (n > 0 => p >= 8) with derived sub-counts and non-ptr /
/// weak-guard negatives, binary-search midpoint convexity (`l.and -8` and `l.shl (l.sar d 4) 3` + overflow negative),
/// directional Cousot-Cousot widening, path-sensitive `l.select`, and `mask-rem` `floor8` negative.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_iv_cases() {
  const auto imp_ok = al_cat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (en i64) (l.and wn (i -64))) (= (rm i64) (l.sub wn en)) (jump go2))", " (block go2 () (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))");
  const auto imp_weak = al_cat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.ge wn (i 0))) (br cz go bad))", " (block go () (= (cr b1) (l.gt wn (i 0))) (br cr use bad))", " (block use () (ret p)) (block bad () (ret p))))");
  const auto bs_shl = al_cat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (z val) (h.const (i 0))) (= (h val) (h.const (i 128))) (jump hd z h))", " (block hd ((lo val) (hi val)) (= (l0 i64) (l.val.bits lo)) (= (l1 i64) (l.val.bits hi))", "  (= (c b1) (l.ge l0 l1)) (br c done body))", " (block done () (ret lo))", " (block body () (= (d i64) (l.sub l1 l0)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add l0 m)) (= (mv val) (l.fix.word mid)) (= (p i64) (l.add mid (i 8)))", "  (= (pv val) (l.fix.word p)) (= (c2 b1) (l.lt l0 (i 64))) (br c2 t1 t2))", " (block t1 () (jump hd pv hi)) (block t2 () (jump hd lo mv))))");
  const auto mid_ovf = al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (la i64) (l.val.bits a)) (= (lb i64) (l.val.bits b))", "  (= (d i64) (l.sub lb la)) (= (s i64) (l.sar d (i 1))) (= (mid i64) (l.add la s)) (ret a))))");
  const auto sel_u32 = al_cat("(air-module m (func f ((x val)) -> (val)", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c0 b1) (l.ge w (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le w (i 34359738360))) (br c1 ok bad))", " (block ok () (= (sub i64) (l.sub w (i 34359738368))) (= (vs val) (l.fix.word sub))", "  (= (ws i64) (l.val.bits vs)) (= (s1 i64) (l.sar ws (i 3))) (= (s2 i64) (l.sar w (i 3)))", "  (= (cg b1) (l.ge w (i 17179869184))) (= (sel i64) (l.select cg s1 s2)) (ret x))", " (block bad () (ret x))))");
  const auto mrem_fw = al_cat("(air-module m (func f ((w i64)) -> (i64)", " (block e ((w i64)) (= (c0 b1) (l.ge w (i 0))) (br c0 ok bad))", " (block ok () (= (a i64) (l.and w (i -4))) (= (v val) (l.fix.word a))", "  (= (wv i64) (l.val.bits v)) (= (r i64) (l.sub w wv)) (ret r)) (block bad () (ret w))))");
  const auto an_imp = xa_be_leaf_st_an(
    imp_ok,
    sexp(al_cons("p", "tagged-56-ptr"), al_cons("n", "tagged-61-signed"))
  );
  const auto an_imp_nonptr = xa_be_leaf_st_an(
    imp_ok,
    sexp(al_cons("p", "tagged-61-signed"), al_cons("n", "tagged-61-signed"))
  );
  const auto an_imp_weak = xa_be_leaf_st_an(
    imp_weak,
    sexp(al_cons("p", "tagged-56-ptr"), al_cons("n", "tagged-61-signed"))
  );
  const auto an_bs = xa_be_leaf_st_an(bs_shl, sexp(al_cons("n", "tagged-61-signed")));
  const auto an_ovf = xa_be_leaf_st_an(
    mid_ovf,
    sexp(al_cons("a", "tagged-61-signed"), al_cons("b", "tagged-61-signed"))
  );
  const auto an_sel = xa_be_leaf_st_an(sel_u32, sexp(al_cons("x", "tagged-61-signed")));
  const auto an_mr = xa_be_leaf_st_an(mrem_fw, sexp(al_cons("w", "i64")));
  return al_list(
    al_list(
      "w4d-iv-imp-maskrem-proves-ptr-ge-8",
      al_nth(int64_t{0}, xa_be_leaf_st_av(an_imp, "use", "p")),
      int64_t{8}
    ),
    al_list(
      "w4d-iv-imp-nonptr-does-not-fire",
      (al_nth(int64_t{0}, xa_be_leaf_st_av(an_imp_nonptr, "use", "p")) <= int64_t{0}),
      true
    ),
    al_list(
      "w4d-iv-imp-weak-ge0-does-not-fire",
      al_nth(int64_t{0}, xa_be_leaf_st_av(an_imp_weak, "use", "p")),
      int64_t{0}
    ),
    al_list(
      "w4d-iv-bsearch-shl-sar-exact-lo",
      al_nth(int64_t{0}, xa_be_leaf_st_av(an_bs, "body", "mid")),
      int64_t{0}
    ),
    al_list(
      "w4d-iv-bsearch-shl-sar-exact-hi",
      al_nth(int64_t{1}, xa_be_leaf_st_av(an_bs, "body", "mid")),
      int64_t{1016}
    ),
    al_list(
      "w4d-iv-mid-overflow-stays-sound",
      (al_nth(int64_t{0}, xa_be_leaf_st_av(an_ovf, "e", "mid")) <= xa_be_leaf_iv_smin()),
      true
    ),
    al_list(
      "w4d-iv-select-u32-to-i32-lo",
      al_nth(int64_t{0}, xa_be_leaf_st_av(an_sel, "ok", "sel")),
      int64_t{-2147483648}
    ),
    al_list(
      "w4d-iv-select-u32-to-i32-hi",
      al_nth(int64_t{1}, xa_be_leaf_st_av(an_sel, "ok", "sel")),
      int64_t{2147483647}
    ),
    al_list(
      "w4d-iv-maskrem-fixword-floor8-hi",
      (al_nth(int64_t{1}, xa_be_leaf_st_av(an_mr, "ok", "r")) >= int64_t{7}),
      true
    )
  );
}

/// Wave 4D Round-2 IV adversarial regressions: Opus-R1-C1 + Sol-R1-H2 live-in `imp` restriction (and independent
/// `imp-sound-p` backstop), Opus-R1-H1 `mid1` `(l.shl (l.sar d 5) 4)` negative, and Opus-R1-M2 directional-widening
/// outgoing edge-env (`eenv`) post-fixpoint regression (modeling `w4d-unrolled-diff` step-58 `_li2_cel_14`).
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_r2_iv_cases() {
  const auto imp_stale = al_cat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (i i64)) (= (n i64) (l.sub i (i 5))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))");
  const auto imp_stale2 = al_cat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (wn i64) (l.val.bits n0)) (jump hd p wn))", " (block hd ((pb val) (i i64)) (= (n i64) (l.and i (i 255))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))");
  const auto imp_sol_h2 = al_cat("(air-module m (func f ((p val) (q val)) -> (val)", " (block e ((p val) (q val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (c i64)) (= (k i64) (l.sub c (i 0))) (= (ck b1) (l.gt k (i 0))) (br ck use latch))", " (block use () (ret pb)) (block latch () (= (o i64) (h.const (i 1))) (jump hd q o))", " (block bad () (ret p))))");
  const auto mid54 = al_cat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 5))) (= (m i64) (l.shl s (i 4)))", "  (= (mid i64) (l.add a8 m)) (= (cm b1) (l.lt mid (i 0))) (br cm neg pos))", " (block neg () (ret x)) (block pos () (ret y)) (block bad () (ret x))))");
  const auto mid43 = al_cat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add a8 m)) (ret mid)) (block bad () (ret x))))");
  const auto step58 = al_cat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (wn i64) (l.val.bits n)) (= (c0 b1) (l.le wn (i 0))) (br c0 bad e1))", " (block e1 () (= (c1 b1) (l.gt wn (i 32768))) (br c1 bad pre))", " (block pre () (= (z val) (h.const (i 0))) (jump hd z n))", " (block hd ((cnt val) (cap val)) (= (lc i64) (l.val.bits cnt)) (jump brk))", " (block brk () (= (lp i64) (l.val.bits cap)) (= (cg b1) (l.ge lc lp)) (br cg done cel))", " (block cel () (= (nx i64) (l.add lc (i 8))) (= (nv val) (l.fix.word nx)) (jump hd nv cap))", " (block done () (ret cnt)) (block bad () (ret n))))");
  const auto imp_local_sub = al_cat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (rm i64) (l.and wn (i 56))) (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))");
  const auto a1 = xa_be_leaf_st_an(
    imp_stale,
    sexp(
      al_cons("p", "tagged-56-ptr"),
      al_cons("q", "tagged-56-ptr"),
      al_cons("n0", "tagged-61-signed")
    )
  );
  const auto a2 = xa_be_leaf_st_an(
    imp_stale2,
    sexp(
      al_cons("p", "tagged-56-ptr"),
      al_cons("q", "tagged-56-ptr"),
      al_cons("n0", "tagged-61-signed")
    )
  );
  const auto a3 = xa_be_leaf_st_an(
    imp_sol_h2,
    sexp(al_cons("p", "tagged-56-ptr"), al_cons("q", "tagged-56-ptr"))
  );
  const auto a4 = xa_be_leaf_st_an(
    imp_local_sub,
    sexp(al_cons("p", "tagged-56-ptr"), al_cons("n", "tagged-61-signed"))
  );
  const auto hd1 = al_if(al_eq(a1, al_sym("fail")), [&]() { return int64_t{0}; }, [&]() { return xa_be_leaf_iv_bidx(a1, "hd"); });
  const auto frs1 = al_if(al_eq(a1, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_feasible(a1, xa_be_leaf_iv_preds(al_get(a1, "cfg"), hd1), nullptr); });
  const auto am54 = xa_be_leaf_st_an(mid54, sexp(al_cons("x", "i64"), al_cons("y", "i64")));
  const auto am43 = xa_be_leaf_st_an(mid43, sexp(al_cons("x", "i64"), al_cons("y", "i64")));
  const auto as58 = xa_be_leaf_st_an(step58, sexp(al_cons("n", "tagged-61-signed")));
  return al_list(
    al_list(
      "w4d-r2-c1-imp-stale-sub-use-lo-0",
      ((!(al_eq(a1, al_sym("fail")))) &&
        (al_nth(int64_t{0}, xa_be_leaf_st_av(a1, "use", "pb")) == int64_t{0})),
      true
    ),
    al_list(
      "w4d-r2-c1-imp-stale-and-use-lo-0",
      ((!(al_eq(a2, al_sym("fail")))) &&
        (al_nth(int64_t{0}, xa_be_leaf_st_av(a2, "use", "pb")) == int64_t{0})),
      true
    ),
    al_list(
      "w4d-r2-h2-imp-backedge-nullable-lo-0",
      ((!(al_eq(a3, al_sym("fail")))) &&
        (al_nth(int64_t{0}, xa_be_leaf_st_av(a3, "use", "pb")) == int64_t{0})),
      true
    ),
    al_list(
      "w4d-r2-c1-imp-sameblk-subcount-pos",
      ((!(al_eq(a4, al_sym("fail")))) &&
        (al_nth(int64_t{0}, xa_be_leaf_st_av(a4, "use", "p")) == int64_t{8})),
      true
    ),
    al_list(
      "w4d-r2-c1-imp-sound-rejects-non-livein",
      ((!(al_eq(a1, al_sym("fail")))) &&
        (!(al_truthy(xa_be_leaf_iv_imp_sound_p(a1, hd1, frs1, al_put(AlMap{}, "n", al_list("pb"))))))),
      true
    ),
    al_list(
      "w4d-r2-h1-mid54-lo-negative",
      ((!(al_eq(am54, al_sym("fail")))) &&
        (al_nth(int64_t{0}, xa_be_leaf_st_av(am54, "ok", "mid")) < int64_t{0})),
      true
    ),
    al_list(
      "w4d-r2-h1-mid54-cmp-not-false",
      ((!(al_eq(am54, al_sym("fail")))) &&
        al_is_null(xa_be_leaf_iv_b1_of(am54, al_list(al_sym("var"), "cm")))),
      true
    ),
    al_list(
      "w4d-r2-h1-mid43-pos-control",
      xa_be_leaf_st_av(am43, "ok", "mid"),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list("w4d-r2-m2-step58-fresh-an-ok", (!(al_eq(as58, al_sym("fail")))), true),
    al_list(
      "w4d-r2-m2-step58-cel-cnt-widened",
      xa_be_leaf_st_av(as58, "cel", "cnt"),
      al_list(int64_t{0}, int64_t{32760}, true)
    )
  );
}

/// Build an R5u64 constant-divisor modulo AIR fixture for divisor `dk` with custom fast-arm body `fbody` and tail `ftail`.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_gm_mod(auto dk, auto fbody, auto ftail) {
  return al_cat("(air-module m (func f ((x val) (d0 val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d0 val)) (= (wx i64) (l.val.bits x)) (= (d val) (h.const (i ", dk, ")))", "  (= (wd i64) (l.val.bits d)) (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7)))", "  (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) ", fbody, " ", ftail, ")", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
}

/// Build an R5u64 `dk = 1000000000` signed Granlund-Montgomery AIR fixture for multiplier `ms` and shift `sh`.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_gm_1e9(auto ms, auto sh) {
  return xa_be_leaf_stc_w4d_gm_mod(
    "1000000000",
    al_cat("(= (hh i64) (l.mulh s0 (i ", ms, "))) (= (sh i64) (l.sar hh (i ", sh, ")))", " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000000000)))"),
    "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"
  );
}

/// Build an R5u64 `dk = 1000003` negative-magic signed Granlund-Montgomery AIR fixture with shift step `add-s`.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_gm_neg(auto add_s) {
  return xa_be_leaf_stc_w4d_gm_mod(
    "1000003",
    al_cat("(= (hh i64) (l.mulh s0 (i -8775366530925146571))) ", add_s, " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000003)))"),
    "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)"
  );
}

/// Wave 4D Round-2/Round-3 R5u64 adversarial regressions: Sol-R1-H1 fast-arm equivalence, Opus-R1-M1 direct
/// `xa-be-leaf-rw-r5u64` closure completeness, Opus-R2-M1 `(q<<k)-/+q` & `_c64_` shapes, and Sol-R2-L1 signed-GM bounds.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_r2_rw_cases() {
  const auto pfx = al_cat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad)) (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))");
  const auto sfx = al_cat(" (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
  const auto h1_retd = al_cat(pfx, " (block mfast () (jump mjn d))", sfx);
  const auto h1_swap = al_cat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s1 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx);
  const auto h1_unrel = al_cat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (rm i64) (l.srem s0 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx);
  const auto h1_3bad = al_cat(pfx, " (block mfast () (= (cz b1) (l.eq wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx);
  const auto h1_3ok = al_cat(pfx, " (block mfast () (= (cz b1) (l.ne wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (sgn i64) (l.sar wd (i 63))) (= (flp i64) (l.xor rm sgn)) (= (dr i64) (l.sub flp sgn))", "  (= (msk i64) (l.sar dr (i 63))) (= (adj i64) (l.and msk s1)) (= (flr i64) (l.add rm adj))", "  (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx);
  const auto stray_sel = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (t0 i64) (l.and w0 (i 7))) (= (c0 b1) (l.eq t0 (i 0)))", "  (= (s i64) (l.sar w0 (i 3))) (= (sel i64) (l.select c0 s (i 5))) (= (sh i64) (l.shl sel (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))");
  const auto stray_sar = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (s i64) (l.sar w0 (i 3))) (= (sh i64) (l.shl s (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))");
  const auto stray_lt = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (c b1) (l.lt w0 (i 0))) (= (z i64) (l.zext (type i64) c))", "  (= (sh i64) (l.shl z (i 3))) (= (rv val) (l.fix.word sh)) (ret rv))))");
  const auto gtail = "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)";
  const auto q7 = "(= (hh i64) (l.mulh s0 (i 5270498306774157605))) (= (sh i64) (l.sar hh (i 1))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) ";
  const auto q9 = "(= (hh i64) (l.mulh s0 (i 2049638230412172402))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add hh sg)) ";
  const auto qmax = al_cat("(= (hh i64) (l.mulh s0 (i -9223372036854775799))) (= (v1 i64) (l.add hh s0))", " (= (sh i64) (l.sar v1 (i 59))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg))", " (= (c64 i64) (l.add (i 1152921504606846975) (i 0))) (= (qd i64) (l.mul q c64))");
  const auto qmax_tail = al_cat("(= (rm i64) (l.sub s0 qd)) (= (msk i64) (l.sar rm (i 63))) (= (adj i64) (l.and msk c64))", " (= (flr i64) (l.add rm adj)) (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)");
  const auto cps2 = sexp(al_cons("x", "i64"), al_cons("d", "i64"));
  const auto cps2k = sexp(al_cons("x", "i64"), al_cons("d0", "i64"));
  const auto cps1 = sexp(al_cons("x", "i64"));
  return al_list(
    al_list(
      "w4d-r2-h1-mod-ret-divisor-declines",
      xa_be_leaf_st_unify(h1_retd, cps2, "i64"),
      nullptr
    ),
    al_list(
      "w4d-r2-h1-mod-swapped-srem-declines",
      xa_be_leaf_st_unify(h1_swap, cps2, "i64"),
      nullptr
    ),
    al_list(
      "w4d-r2-h1-mod-unrelated-srem-declines",
      xa_be_leaf_st_unify(h1_unrel, cps2, "i64"),
      nullptr
    ),
    al_list(
      "w4d-r2-h1-mod-3arm-inverted-declines",
      xa_be_leaf_st_unify(h1_3bad, cps2, "i64"),
      nullptr
    ),
    al_list(
      "w4d-r2-h1-mod-3arm-valid-floored-ok",
      al_is_pair(xa_be_leaf_st_unify(h1_3ok, cps2, "i64")),
      true
    ),
    al_list(
      "w4d-r2-m1-direct-r5u64-stray-select-fail",
      xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_sel, ""), cps1, "i64", AlMap{})),
      al_sym("fail")
    ),
    al_list(
      "w4d-r2-m1-direct-r5u64-stray-sar-fail",
      xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_sar, ""), cps1, "i64", AlMap{})),
      al_sym("fail")
    ),
    al_list(
      "w4d-r2-m1-direct-r5u64-stray-lt-fail",
      xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_lt, ""), cps1, "i64", AlMap{})),
      al_sym("fail")
    ),
    al_list(
      "w4d-r3-m1-mod7-shlsub-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "7",
          al_cat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
          gtail
        ),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-m1-mod9-shladd-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "9",
          al_cat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
          gtail
        ),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-m1-mod9-shladd-comm-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "9",
          al_cat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add q mk))"),
          gtail
        ),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-m1-modmax-c64-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod("1152921504606846975", qmax, qmax_tail),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-m1-mod7-shlsub-k2-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "7",
          al_cat(q7, "(= (mk i64) (l.shl q (i 2))) (= (qd i64) (l.sub mk q))"),
          gtail
        ),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-m1-mod7-shladd-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "7",
          al_cat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"),
          gtail
        ),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-m1-mod7-shlsub-s0-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "7",
          al_cat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk s0))"),
          gtail
        ),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-m1-mod7-subswap-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "7",
          al_cat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub q mk))"),
          gtail
        ),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-m1-mod9-shlsub-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_mod(
          "9",
          al_cat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"),
          gtail
        ),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-l1-gm-1e9-canon-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "26"),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-l1-gm-1e9-m-minus1-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_1e9("1237940039285380274", "26"),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-l1-gm-1e9-m-plus1-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_1e9("1237940039285380276", "26"),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-l1-gm-1e9-s-minus1-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "25"),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-l1-gm-1e9-s-plus1-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "27"),
        cps2k,
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-r3-l1-gm-neg-add-ok",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_neg("(= (v1 i64) (l.add hh s0)) (= (sh i64) (l.sar v1 (i 19)))"),
        cps2k,
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-r3-l1-gm-neg-noadd-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_stc_w4d_gm_neg("(= (sh i64) (l.sar hh (i 19)))"),
        cps2k,
        "i64"
      ),
      nullptr
    )
  );
}

/// Wave 4D path-sensitive `l.select` `'bot` propagation and R5/R5u64 signed `rp` provenance preservation regressions.
[[nodiscard]] AlVal xa_be_leaf_stc_w4d_sel_rp_cases() {
  const auto sel_pfx = al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "  (= (c0 b1) (l.ge wa (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le wa (i 800))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge wb (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le wb (i 800))) (br c3 e4 bad))", " (block e4 () (= (z i64) (l.sub wa (i 160))) (= (cz b1) (l.ge z (i 0))) (br cz ok bad))", " (block bad () (= (zz val) (h.const (i 0))) (ret zz))");
  const auto sel_fw = al_cat(sel_pfx, " (block ok () (= (zf val) (l.fix.word z) (attr tag0 t)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr val) (l.select cs zf b)) (ret sr))))");
  const auto sel_shl = al_cat(sel_pfx, " (block ok () (= (y i64) (l.shl z (i 1))) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
  const auto sel_add = al_cat(sel_pfx, " (block ok () (= (y i64) (l.add z wb)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
  const auto afw = xa_be_leaf_st_an(
    sel_fw,
    sexp(al_cons("a", "tagged-61-signed"), al_cons("b", "tagged-61-signed"))
  );
  const auto ashl = xa_be_leaf_st_an(
    sel_shl,
    sexp(al_cons("a", "tagged-61-signed"), al_cons("b", "tagged-61-signed"))
  );
  const auto aadd = xa_be_leaf_st_an(
    sel_add,
    sexp(al_cons("a", "tagged-61-signed"), al_cons("b", "tagged-61-signed"))
  );
  const auto rp_ret = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w))", "  (ret bv))))");
  const auto rp_mod = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (d val) (h.const (i 7))) (= (wd i64) (l.val.bits d))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w)) (= (w0 i64) (l.val.bits bv))", "  (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3)))", "  (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
  const auto ref_r5 = [&]() -> AlVal {
    const auto r0 = xa_be_leaf_rw_of_fn_ex(
      xa_be_leaf_st_fn(rp_ret, ""),
      sexp(al_cons("x", "i64")),
      "u64",
      AlMap{}
    );
    return al_put(r0, "rp", al_put(al_get(r0, "rp"), "w", al_sym("signed")));
  }();
  const auto ref_m = [&]() -> AlVal {
    const auto r0 = xa_be_leaf_rw_of_fn_ex(
      xa_be_leaf_st_fn(rp_mod, ""),
      sexp(al_cons("x", "i64")),
      "u64",
      AlMap{}
    );
    return al_put(r0, "rp", al_put(al_get(r0, "rp"), "w", al_sym("signed")));
  }();
  const auto res_m = xa_be_leaf_rw_r5u64(ref_m);
  return al_list(
    al_list(
      "w4d-sel-bot-fixword-exact-live-arm",
      xa_be_leaf_st_av(afw, "ok", "sr"),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list(
      "w4d-sel-bot-shl-exact-live-arm",
      xa_be_leaf_st_av(ashl, "ok", "sr"),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list(
      "w4d-sel-bot-add-exact-live-arm",
      xa_be_leaf_st_av(aadd, "ok", "sr"),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list(
      "w4d-r5-signed-rp-conflict-declines",
      xa_be_leaf_rw_r5(ref_r5, "e"),
      al_sym("fail")
    ),
    al_list(
      "w4d-r5u64-signed-rp-ret-conflict-declines",
      xa_be_leaf_rw_r5u64(ref_r5),
      al_sym("fail")
    ),
    al_list(
      "w4d-r5u64-signed-rp-nonret-preserves-signed",
      ((!(al_eq(res_m, al_sym("fail")))) &&
        al_eq(al_get(al_get(res_m, "rp"), "w"), al_sym("signed"))),
      true
    )
  );
}

/// Wave 4E IV unit and adversarial tests: 4-corner `l.mul`, strength-reduced `3*x`, exact 64-bit `l.and`, rule (g)
/// loop-invariant `val` step and bounded loop-body accumulator, and 0-threshold widening.
[[nodiscard]] AlVal xa_be_leaf_stc_w4e_iv_cases() {
  const auto a1 = xa_be_leaf_iv_norm(
    int64_t{-10},
    int64_t{20},
    int64_t{0},
    al_big_int("18446744073709551615"),
    nullptr
  );
  const auto b1 = xa_be_leaf_iv_norm(int64_t{3}, int64_t{5}, int64_t{3}, int64_t{5}, nullptr);
  const auto m1 = xa_be_leaf_iv_mul(a1, b1, sexp(al_sym("var"), "a"), sexp(al_sym("var"), "b"));
  const auto abig = xa_be_leaf_iv_norm(
    int64_t{0},
    int64_t{4294967296LL},
    int64_t{0},
    int64_t{4294967296LL},
    nullptr
  );
  const auto mbig = xa_be_leaf_iv_mul(abig, abig, sexp(al_sym("var"), "a"), sexp(al_sym("var"), "b"));
  const auto u1 = xa_be_leaf_iv_uand(int64_t{10344}, int64_t{248});
  const auto u2 = xa_be_leaf_iv_uand(al_big_int("18446744073709551615"), int64_t{248});
  const auto sr_src = al_cat("(air-module m (func f ((w val)) -> (val)", " (block entry ((w val)) (= (wb i64) (l.val.bits w)) (= (c0 b1) (l.gt wb (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le wb (i 8000))) (br c1 b2 bad))", " (block b2 () (= (s1 i64) (l.shl wb (i 1))) (= (s3 i64) (l.add s1 wb)) (= (fw val) (l.fix.word s3)) (ret fw))", " (block bad () (ret w))))");
  const auto sr_an = xa_be_leaf_iv_analyze(
    xa_be_leaf_st_fn(sr_src, ""),
    al_put(AlMap{}, "w", xa_be_leaf_iv_seed("tagged-61-signed"))
  );
  const auto sr_av = xa_be_leaf_rw_av(sr_an, "b2", sexp(al_sym("var"), "s3"));
  const auto g_src = al_cat("(air-module m (func f ((w val) (d val)) -> (val)", " (block entry ((w val) (d val)) (= (ww i64) (l.val.bits w)) (= (dw i64) (l.val.bits d))", "  (= (c0 b1) (l.ge ww (i 8))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le ww (i 8000))) (br c1 b2 bad))", " (block b2 () (= (c2 b1) (l.ge dw (i 8))) (br c2 b3 bad))", " (block b3 () (= (c3 b1) (l.le dw (i 64))) (br c3 b4 bad))", " (block b4 () (= (z0 val) (l.fix.word (i 0))) (jump lh z0 z0))", " (block lh ((i val) (rb val)) (= (iw i64) (l.val.bits i)) (= (cl b1) (l.lt iw dw)) (br cl body done))", " (block body () (= (rw i64) (l.val.bits rb)) (= (rn i64) (l.add rw ww)) (= (rb1 val) (l.fix.word rn))", "  (= (in i64) (l.add iw (i 8))) (= (i1 val) (l.fix.word in)) (jump lh i1 rb1))", " (block done () (ret rb)) (block bad () (ret w))))");
  const auto g_an = xa_be_leaf_iv_analyze(
    xa_be_leaf_st_fn(g_src, ""),
    al_put(al_put(AlMap{}, "w", xa_be_leaf_iv_seed("tagged-61-signed")), "d", xa_be_leaf_iv_seed("tagged-61-signed"))
  );
  const auto g_av = xa_be_leaf_rw_av(g_an, "body", sexp(al_sym("var"), "rb"));
  return al_list(
    al_list("w4e-iv-mul-4corner-lo", xa_be_leaf_iv_lo(m1), int64_t{-50}),
    al_list("w4e-iv-mul-4corner-hi", xa_be_leaf_iv_hi(m1), int64_t{100}),
    al_list("w4e-iv-mul-overflow-top", xa_be_leaf_iv_hi(mbig), xa_be_leaf_iv_smax()),
    al_list("w4e-iv-uand-struct-hdr", u1, int64_t{104}),
    al_list("w4e-iv-uand-u64max", u2, int64_t{248}),
    al_list("w4e-iv-sr-lin-3x-lo", xa_be_leaf_iv_lo(sr_av), int64_t{24}),
    al_list("w4e-iv-sr-lin-3x-hi", xa_be_leaf_iv_hi(sr_av), int64_t{24000}),
    al_list("w4e-iv-rule-g-inv-val-lo", xa_be_leaf_iv_lo(g_av), int64_t{0}),
    al_list("w4e-iv-rule-g-inv-val-hi", (xa_be_leaf_iv_hi(g_av) <= int64_t{64000}), true)
  );
}

/// Wave 4E AIR rewrite unit and adversarial tests: R3-eq ret-select, R7b nested select, R5s struct/pair SRA, R8nc
/// profitability, and R9g guarded division W2 injection.
[[nodiscard]] AlVal xa_be_leaf_stc_w4e_rw_cases() {
  const auto r5s_ok = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val))", "  (= (s val) (h.const (sym __struct_demo/pair2)))", "  (= (p ptr) (l.alloc (i 40) (i 10344)))", "  (l.store (type i64) p (i 8) (i 3))", "  (l.store (type val) p (i 16) s)", "  (l.store (type val) p (i 24) x)", "  (l.store (type val) p (i 32) x)", "  (= (b val) (l.tag p (i 5)))", "  (= (h i64) (l.load (type i64) b (i -5)))", "  (= (hm i64) (l.and h (i 248)))", "  (= (hc b1) (l.eq hm (i 104)))", "  (br hc ok err))", " (block ok () (= (v val) (l.load (type val) b (i 19))) (ret v))", " (block err () (trap (sym type)))))");
  const auto r5s_esc = al_cat("(air-module m (func f ((x val) (dst val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val) (dst val))", "  (= (p ptr) (l.alloc (i 24) (i 6152)))", "  (l.store (type val) p (i 8) x)", "  (l.store (type val) p (i 16) dst)", "  (= (b val) (l.tag p (i 1)))", "  (= (r val) (call.rt (sym rt_b_cons) b dst))", "  (ret r))))");
  const auto r9g_src = al_cat("(air-module m (func f ((a val) (b val)) -> (val) (attrs (effects trap div noreturn))", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (au i64) (l.sar aw (i 3))) (= (bu i64) (l.sar bw (i 3)))", "  (= (q i64) (l.sdiv au bu))", "  (= (qs i64) (l.shl q (i 3))) (= (rv val) (l.fix.word qs)) (ret rv))))");
  const auto r8nc_stub = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 0))) (br c e1 b1))", " (block e1 () (= (v1 val) (h.const (i -1))) (jump jn v1))", " (block b1 () (= (c2 b1) (l.gt w (i 80))) (br c2 e2 slow))", " (block e2 () (= (v2 val) (h.const (i -2))) (jump jn v2))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))", " (block jn ((rv val)) (ret rv))))");
  const auto r8nc_good = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 80))) (br c fast slow))", " (block fast () (= (r val) (l.fix.word w)) (ret r))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))))");
  const auto r7b_nest = al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (c1 b1) (l.eq aw (i 8))) (= (c2 b1) (l.eq bw (i 8)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (s1 val) (l.select c1 vt vn)) (= (w1 i64) (l.val.bits s1))", "  (= (s2 i64) (l.select c2 w1 (i 7)))", "  (= (c3 b1) (l.ne s2 (i 7)))", "  (= (r i64) (l.select c3 (i 8) (i 0))) (= (rv val) (l.fix.word r)) (ret rv))))");
  const auto r7b_sib = al_cat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))");
  const auto r7b_sib_rw = xa_be_leaf_rw_r7b(
    xa_be_leaf_rw_of_fn_ex(
      xa_be_leaf_st_fn(r7b_sib, ""),
      sexp(al_cons("x", "i64")),
      "bool",
      AlMap{}
    )
  );
  const auto r7b_sib_shr = al_cat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (ext b1) (l.eq sib (i 15)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))");
  const auto r7b_sib_shr_ref = xa_be_leaf_rw_of_fn_ex(
    xa_be_leaf_st_fn(r7b_sib_shr, ""),
    sexp(al_cons("x", "i64")),
    "bool",
    AlMap{}
  );
  const auto r5s_bad_hdr = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 24) (i 6160)))", "  (l.store (type val) p (i 8) x) (l.store (type val) p (i 16) x)", "  (= (b val) (l.tag p (i 5))) (= (v val) (l.load (type val) b (i 3))) (ret v))))");
  const auto r5u_ref = xa_be_leaf_rw_of_fn_ex(
    xa_be_leaf_st_fn(
      al_cat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (neg val) (h.const -4611686018427387904))", "  (= (pos val) (h.const 18446744073709551615))", "  (jump jn neg))", " (block jn ((p val)) (ret p))))"),
      ""
    ),
    sexp(al_cons("a", "i64"), al_cons("b", "i64")),
    "i64",
    AlMap{}
  );
  const auto r5u_cm = al_put(al_put(AlMap{}, "a", al_sym("s")), "b", al_sym("u"));
  const auto iv_mix_f = xa_be_leaf_st_fn(
    al_cat("(air-module m (func f ((side b1) (d i64)) -> (i64)", " (block entry ((side b1) (d i64)) (jump h (i 0) (i 0)))", " (block h ((i i64) (q i64)) (= (c b1) (l.lt i (i 4))) (br c body done))", " (block body () (br side a b))", " (block a () (= (i1 i64) (l.add i (i 1))) (= (q1 i64) (l.add q d)) (jump h i1 q1))", " (block b () (= (d2 i64) (l.and i (i 1))) (= (i2 i64) (l.add i (i 1))) (= (q2 i64) (l.add q d2)) (jump h i2 q2))", " (block done () (ret q))))"),
    ""
  );
  const auto iv_mix_cfg = xa_be_leaf_iv_cfg(iv_mix_f);
  const auto iv_mix_rpo = xa_be_leaf_iv_rpo(iv_mix_cfg);
  const auto iv_mix_idom = xa_be_leaf_iv_idom(
    iv_mix_cfg,
    iv_mix_rpo,
    xa_be_leaf_iv_rpo_pos(iv_mix_rpo, int64_t{0}, AlMap{})
  );
  const auto iv_mix_loops = xa_be_leaf_iv_loops(iv_mix_cfg, iv_mix_rpo, iv_mix_idom, AlMap{});
  const auto iv_mix_gs = al_get(al_get(iv_mix_loops, al_get(al_get(iv_mix_cfg, "bidx"), "h")), "g");
  const auto iv_mix_ps = al_tail(al_nth(int64_t{2}, al_head(iv_mix_gs)));
  return al_list(
    al_list(
      "w4e-r5s-struct-sra-ok",
      al_is_pair(xa_be_leaf_st_unify(r5s_ok, sexp(al_cons("x", "i64")), "i64")),
      true
    ),
    al_list(
      "w4e-r5s-escaping-alloc-declines",
      xa_be_leaf_st_unify(r5s_esc, sexp(al_cons("x", "i64"), al_cons("dst", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "w4e-r5s-bad-hdr-declines",
      xa_be_leaf_rw_r5s(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(r5s_bad_hdr, ""),
          sexp(al_cons("x", "i64")),
          "i64",
          AlMap{}
        ),
        "p"
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-r9g-unwitnessed-sdiv-ok",
      al_is_pair(xa_be_leaf_st_unify(r9g_src, sexp(al_cons("a", "i64"), al_cons("b", "i64")), "i64")),
      true
    ),
    al_list(
      "w4e-r8nc-neg-phi-stub-declines",
      xa_be_leaf_st_unify(r8nc_stub, sexp(al_cons("x", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "w4e-r8nc-good-fastpath-ok",
      al_is_pair(xa_be_leaf_st_unify(r8nc_good, sexp(al_cons("x", "i64")), "i64")),
      true
    ),
    al_list(
      "w4e-r7b-nested-select-ok",
      al_is_pair(xa_be_leaf_st_unify(r7b_nest, sexp(al_cons("a", "i64"), al_cons("b", "i64")), "i64")),
      true
    ),
    al_list(
      "w4e-r7b-sib-sel-rewrites-arms-to-01",
      xa_air_inst_args(xa_be_leaf_rw_dinst(r7b_sib_rw, "sib")),
      sexp(
        sexp(al_sym("var"), "d"),
        sexp(al_sym("imm-i"), int64_t{1}),
        sexp(al_sym("imm-i"), int64_t{0})
      )
    ),
    al_list(
      "w4e-r7b-sib-multiuse-declines",
      xa_be_leaf_rw_bool_sel_op_p(
        r7b_sib_shr_ref,
        sexp("sel"),
        sexp(al_sym("var"), "sib"),
        "sw"
      ),
      nullptr
    ),
    al_list(
      "w4e-r5u64a-jpreds-s-into-u-declines",
      xa_be_leaf_rw_r5u64a_jpreds_ok_p(
        r5u_ref,
        al_list(al_list("entry", al_sym("jump"), al_list(sexp(al_sym("var"), "a")))),
        AlMap{},
        r5u_cm,
        al_sym("u")
      ),
      nullptr
    ),
    al_list(
      "w4e-r5u64a-jpreds-u-into-s-declines",
      xa_be_leaf_rw_r5u64a_jpreds_ok_p(
        r5u_ref,
        al_list(al_list("entry", al_sym("jump"), al_list(sexp(al_sym("var"), "b")))),
        AlMap{},
        r5u_cm,
        al_sym("s")
      ),
      nullptr
    ),
    al_list(
      "w4e-r5u64a-jpreds-neg-bigint-into-u-declines",
      xa_be_leaf_rw_r5u64a_jpreds_ok_p(
        r5u_ref,
        al_list(al_list("entry", al_sym("jump"), al_list(sexp(al_sym("var"), "neg")))),
        AlMap{},
        r5u_cm,
        al_sym("u")
      ),
      nullptr
    ),
    al_list(
      "w4e-r5u64a-jpreds-uconst-into-s-declines",
      xa_be_leaf_rw_r5u64a_jpreds_ok_p(
        r5u_ref,
        al_list(al_list("entry", al_sym("jump"), al_list(sexp(al_sym("var"), "pos")))),
        AlMap{},
        r5u_cm,
        al_sym("s")
      ),
      nullptr
    ),
    al_list(
      "w4e-r5u64a-jpreds-same-sort-ok",
      xa_be_leaf_rw_r5u64a_jpreds_ok_p(
        r5u_ref,
        al_list(al_list("entry", al_sym("jump"), al_list(sexp(al_sym("var"), "b")))),
        AlMap{},
        r5u_cm,
        al_sym("u")
      ),
      true
    ),
    al_list(
      "w4e-iv-ruleg-mixed-latch-distinct-ids",
      (!(al_head(al_nth(int64_t{0}, iv_mix_ps)) == al_head(al_nth(int64_t{1}, iv_mix_ps)))),
      true
    )
  );
}

/// Wave 4E MIR verifier unit and adversarial tests: coinductive loop-invariant wwalk/zwalk, private spill-slot wwalk,
/// rax dividend-load exemption in b1, peephole-inverted `je` fallthrough in sdiv-ex, op 142 private immediate spill,
/// and 16B leaf fast-entry alignment.
[[nodiscard]] AlVal xa_be_leaf_stc_w4e_mir_cases() {
  const auto wits = sexp(sexp("d1", al_sym("w2")));
  const auto wits_s = sexp(al_cons("d1", al_cons(al_sym("w2"), true)));
  const auto loop_ok = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{12}, int64_t{12}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{0}, ".Lh"),
    sexp(int64_t{1}, int64_t{11}, int64_t{12}),
    sexp(int64_t{4}, int64_t{0}, int64_t{-1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("imm"), al_big_int("18446744073709551615")),
        al_cons(al_sym("gpr"), int64_t{12})
      )
    ),
    sexp(int64_t{5}, "ne", ".Lh"),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto loop_bad = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{12}, int64_t{12}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{0}, ".Lh"),
    sexp(int64_t{1}, int64_t{11}, int64_t{12}),
    sexp(int64_t{4}, int64_t{0}, int64_t{-1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("imm"), al_big_int("18446744073709551615")),
        al_cons(al_sym("gpr"), int64_t{12})
      )
    ),
    sexp(int64_t{12}, int64_t{12}, int64_t{1}),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{5}, "ne", ".Lh"),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto rax_ok = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{0}, int64_t{0}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{1}, int64_t{11}, int64_t{0}),
    sexp(int64_t{4}, int64_t{0}, int64_t{-1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("imm"), al_big_int("18446744073709551615")),
        al_cons(al_sym("gpr"), int64_t{0})
      )
    ),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto je_ok = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{1}, int64_t{0}, int64_t{7}),
    sexp(int64_t{1}, int64_t{2}, int64_t{8}),
    sexp(int64_t{1}, int64_t{11}, int64_t{2}),
    sexp(int64_t{10}, int64_t{2}, int64_t{-1}),
    sexp(int64_t{5}, "ne", ".Lok"),
    sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
    sexp(int64_t{22}, int64_t{0}, int64_t{2}),
    sexp(int64_t{5}, "e", ".Lovf"),
    sexp(int64_t{0}, ".Lok"),
    sexp(int64_t{52}),
    sexp(
      int64_t{66},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lovf"),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto je_bad = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{8}, int64_t{8}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{1}, int64_t{0}, int64_t{7}),
    sexp(int64_t{1}, int64_t{2}, int64_t{8}),
    sexp(int64_t{1}, int64_t{11}, int64_t{2}),
    sexp(int64_t{10}, int64_t{2}, int64_t{-1}),
    sexp(int64_t{5}, "ne", ".Lok"),
    sexp(int64_t{4}, int64_t{2}, int64_t{0}),
    sexp(int64_t{22}, int64_t{0}, int64_t{2}),
    sexp(int64_t{5}, "e", ".Lovf"),
    sexp(int64_t{0}, ".Lok"),
    sexp(int64_t{52}),
    sexp(
      int64_t{66},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lovf"),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto sp_ok = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
    sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{4}, int64_t{0}, int64_t{10}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("imm"), int64_t{10}),
        al_cons(al_sym("mem"), int64_t{-16})
      )
    ),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto sp_bad = al_list(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
    sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{0}),
    sexp(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{4}, int64_t{0}, int64_t{10}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "d1",
        al_cons(al_sym("imm"), int64_t{10}),
        al_cons(al_sym("mem"), int64_t{-16})
      )
    ),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lb"),
    sexp(int64_t{21})
  );
  const auto mo = std::vector<AlVal>{nullptr, int64_t{-48}, int64_t{-8}, nullptr};
  return al_list(
    al_list(
      "w4e-mir-loop-inv-wwalk-ok",
      xa_be_x64_leaf_div_ok_p(loop_ok, wits, nullptr),
      true
    ),
    al_list(
      "w4e-mir-loop-mutated-wwalk-rejects",
      xa_be_x64_leaf_div_ok_p(loop_bad, wits, nullptr),
      nullptr
    ),
    al_list(
      "w4e-mir-rax-divisor-b1-ok",
      xa_be_x64_leaf_div_ok_p(rax_ok, wits, nullptr),
      true
    ),
    al_list(
      "w4e-mir-sdiv-je-fallthrough-ok",
      xa_be_x64_leaf_div_ok_p(je_ok, wits, nullptr),
      true
    ),
    al_list(
      "w4e-mir-sdiv-je-wrong-imm-rejects",
      xa_be_x64_leaf_div_ok_p(je_bad, wits, nullptr),
      nullptr
    ),
    al_list(
      "w4e-mir-spill-slot-wwalk-ok",
      xa_be_x64_leaf_div_ok_p(sp_ok, wits, nullptr),
      true
    ),
    al_list(
      "w4e-mir-spill-slot-clobbered-rejects",
      xa_be_x64_leaf_div_ok_p(sp_bad, wits, nullptr),
      nullptr
    ),
    al_list(
      "w4e-mir-op142-priv-spill-ok",
      xa_be_x64_leaf_spill_p(sexp(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{800}), mo),
      true
    ),
    al_list(
      "w4e-mir-op142-pos-slot-rejects",
      xa_be_x64_leaf_spill_p(sexp(int64_t{142}, int64_t{5}, int64_t{16}, int64_t{800}), mo),
      nullptr
    ),
    al_list(
      "w4e-mir-op142-pre-ok",
      xa_be_x64_leaf_pre_ins_ex_p(
        sexp(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{800}),
        int64_t{-48},
        int64_t{-8}
      ),
      true
    ),
    al_list(
      "w4e-mir-op142-remap-ok",
      xa_be_x64_leaf_remap_spills(
        al_list(sexp(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{800})),
        int64_t{-16},
        nullptr
      ),
      al_list(sexp(int64_t{142}, int64_t{5}, int64_t{-56}, int64_t{800}))
    ),
    al_list(
      "w4e-mir-zwalk-sar-loop-ok",
      xa_be_x64_leaf_div_ok_p(
        al_list(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{0}, ".Lh"),
          sexp(int64_t{1}, int64_t{11}, int64_t{7}),
          sexp(int64_t{36}, int64_t{11}, int64_t{3}),
          sexp(int64_t{4}, int64_t{0}, int64_t{-1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "d1",
              al_cons(al_sym("imm"), al_big_int("18446744073709551615")),
              al_cons(al_sym("gpr"), int64_t{11})
            )
          ),
          sexp(int64_t{11}, int64_t{7}, int64_t{16}),
          sexp(int64_t{5}, "ne", ".Lh"),
          sexp(int64_t{21}),
          sexp(int64_t{0}, ".Lb"),
          sexp(int64_t{21})
        ),
        wits_s,
        sexp(int64_t{7})
      ),
      true
    ),
    al_list(
      "w4e-mir-zwalk-sar-loop-unaligned-rejects",
      xa_be_x64_leaf_div_ok_p(
        al_list(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{0}, ".Lh"),
          sexp(int64_t{1}, int64_t{11}, int64_t{7}),
          sexp(int64_t{36}, int64_t{11}, int64_t{3}),
          sexp(int64_t{4}, int64_t{0}, int64_t{-1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "d1",
              al_cons(al_sym("imm"), al_big_int("18446744073709551615")),
              al_cons(al_sym("gpr"), int64_t{11})
            )
          ),
          sexp(int64_t{11}, int64_t{7}, int64_t{1}),
          sexp(int64_t{5}, "ne", ".Lh"),
          sexp(int64_t{21}),
          sexp(int64_t{0}, ".Lb"),
          sexp(int64_t{21})
        ),
        wits_s,
        sexp(int64_t{7})
      ),
      nullptr
    ),
    al_list(
      "w4e-a64-slot-partial-overlap-detected",
      xa_be_a64_leaf_slot_written_p(
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-20}),
        int64_t{-16}
      ),
      true
    ),
    al_list(
      "w4e-a64-slot-disjoint-not-written",
      xa_be_a64_leaf_slot_written_p(
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
        int64_t{-16}
      ),
      nullptr
    )
  );
}

/// Part C self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_partc_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-partc-selftest",
    xa_append_fast(
      xa_be_leaf_stc_xmm_cases(),
      xa_append_fast(
        xa_be_leaf_stc_meta_cases(),
        xa_append_fast(
          xa_be_leaf_stc_replay_cases(),
          xa_append_fast(
            xa_be_leaf_stc_t9_cases(),
            xa_append_fast(
              xa_be_leaf_stc_t15b_cases(),
              xa_append_fast(
                xa_be_leaf_stc_w4a2_b0_cases(),
                xa_append_fast(
                  xa_be_leaf_stc_w4a2_sp_cases(),
                  xa_append_fast(
                    xa_be_leaf_stc_w4a2_r2_cases(),
                    xa_append_fast(
                      xa_be_leaf_stc_csh_cases(),
                      xa_append_fast(
                        xa_be_leaf_stc_w4a3_cls_cases(),
                        xa_append_fast(
                          xa_be_leaf_stc_w4a3_mir_cases(),
                          xa_append_fast(
                            xa_be_leaf_stc_w4a3_r2_cases(),
                            xa_append_fast(
                              xa_be_leaf_stc_w4a3_r3_asm_cases(),
                              xa_append_fast(
                                xa_be_leaf_stc_w4a3_r3_mir_cases(),
                                xa_append_fast(
                                  xa_be_leaf_stc_w4a3_r4_asm_cases(),
                                  xa_append_fast(
                                    xa_be_leaf_stc_w4c_air_cases(),
                                    xa_append_fast(
                                      xa_be_leaf_stc_w4c_mir_cases(),
                                      xa_append_fast(
                                        xa_be_leaf_stc_w4d_air_cases(),
                                        xa_append_fast(
                                          xa_be_leaf_stc_w4d_iv_cases(),
                                          xa_append_fast(
                                            xa_be_leaf_stc_w4d_r2_iv_cases(),
                                            xa_append_fast(
                                              xa_be_leaf_stc_w4d_r2_rw_cases(),
                                              xa_append_fast(
                                                xa_be_leaf_stc_w4d_sel_rp_cases(),
                                                xa_append_fast(
                                                  xa_be_leaf_stc_w4e_iv_cases(),
                                                  xa_append_fast(xa_be_leaf_stc_w4e_rw_cases(), xa_be_leaf_stc_w4e_mir_cases())
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    ),
    int64_t{0}
  )));
}

