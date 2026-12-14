// [Alien pure view (cpp) | 95 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_pair(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }
  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);
  else { (void)x; return false; }
}
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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

[[nodiscard]] AlVal xa_be_leaf_st_pick(auto fs, auto fname);
[[nodiscard]] AlVal xa_be_leaf_st_rows(auto st, auto blks, auto b, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_keys(auto st, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_nbail_b(auto bs, auto i, auto n);
[[nodiscard]] AlVal xa_be_leaf_st_has_op_b(auto bs, auto i, auto op, auto attr);
[[nodiscard]] AlVal xa_be_leaf_st_has_op_is(auto is, auto k, auto op, auto attr);
[[nodiscard]] AlVal xa_be_leaf_st_rules_acc(auto sc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_rm_op(auto is, auto op);
[[nodiscard]] AlVal xa_be_leaf_st_rm_op_acc(auto is, auto op, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_swap_at(auto is, auto k);
[[nodiscard]] AlVal xa_be_leaf_st_swap_at_acc(auto is, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_raw_a_p(auto r);
[[nodiscard]] AlVal xa_be_leaf_st_join(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_ret_imms_b(auto bs, auto i, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_r2_iv_cases();
[[nodiscard]] AlVal xa_be_leaf_st_dead_insts(auto n, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_chain_blks(auto k, auto nb, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_brchain_blks(auto i, auto k, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_live_adds(auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_r2_rw_cases();

/// Parse AIR module text src and return its function named fname (or the first function when fname is "").
[[nodiscard]] AlVal xa_be_leaf_st_fn(auto src, auto fname) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-st-fn: AIR parse failed: ", al_str(al_tail(pr)))));
  } else {
    return xa_be_leaf_st_pick(xa_air_mod_funcs(al_tail(pr)), fname);
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_pick(auto fs, auto fname) {
  if (al_is_null(fs)) {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-st-fn: no function ", fname)));
  } else if (al_equal(fname, "") || al_equal(al_str(xa_air_fn_name(al_head(fs))), fname)) {
    return al_head(fs);
  } else {
    return xa_be_leaf_st_pick(al_tail(fs), fname);
  }
}

/// Seeds map from an alist `((pname . tag) ...)`.
[[nodiscard]] AlVal xa_be_leaf_st_seeds(auto al, auto m) {
  if (al_is_null(al)) {
    return m;
  } else {
    return xa_be_leaf_st_seeds(
      al_tail(al),
      al_put(m, al_head(al_head(al)), xa_be_leaf_iv_seed(al_tail(al_head(al))))
    );
  }
}

/// Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
/// `(name reached decision)` followed by the AV of every key in keys.
[[nodiscard]] AlVal xa_be_leaf_st_iv_probe(auto src, auto fname, auto seeds, auto keys) {
  const auto fn = xa_be_leaf_st_fn(src, fname);
  const auto st = xa_be_leaf_iv_analyze(fn, xa_be_leaf_st_seeds(seeds, AlMap{}));
  if (al_eq(st, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    return al_list(
      xa_be_leaf_st_rows(st, al_get(al_get(st, "cfg"), "blks"), int64_t{0}, nullptr),
      xa_be_leaf_st_keys(st, keys, nullptr)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_rows(auto st, auto blks, auto b, auto acc) {
  if (b >= xa_air_v_nblks(blks)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_st_rows(
      st,
      blks,
      al_fx_add(b, int64_t{1}),
      al_cons(al_list(
        xa_air_blk_name(xa_air_v_blk_at(blks, b)),
        xa_be_leaf_iv_reached_p(st, b),
        xa_be_leaf_iv_decision(st, b)
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_keys(auto st, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_st_keys(
      st,
      al_tail(ks),
      al_cons(al_cons(al_head(ks), xa_be_leaf_iv_base(st, al_head(ks))), acc)
    );
  }
}

/// Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked.
[[nodiscard]] AlVal xa_be_leaf_st_loop(auto who, auto cases, auto n) {
  if (al_is_null(cases)) {
    return n;
  } else if (al_equal(al_nth(int64_t{1}, al_head(cases)), al_nth(int64_t{2}, al_head(cases)))) {
    return xa_be_leaf_st_loop(who, al_tail(cases), al_fx_add(n, int64_t{1}));
  } else {
    throw std::runtime_error(al_str(al_cat(who, ": case ", al_nth(int64_t{0}, al_head(cases)), " got ", al_str(al_nth(int64_t{1}, al_head(cases))), " want ", al_str(al_nth(int64_t{2}, al_head(cases))))));
  }
}

/// Run the unified pipeline on fixture text src (first function) for C params cps and C return cret.
[[nodiscard]] AlVal xa_be_leaf_st_unify(auto src, auto cps, auto cret) {
  return xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
}

/// Number of `(trap "leaf_bail")` blocks of AIR function f.
[[nodiscard]] AlVal xa_be_leaf_st_nbail(auto f) {
  return xa_be_leaf_st_nbail_b(xa_air_fn_blocks(f), int64_t{0}, int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_st_nbail_b(auto bs, auto i, auto n) {
  if (i >= xa_air_v_nblks(bs)) {
    return n;
  } else {
    return xa_be_leaf_st_nbail_b(
      bs,
      al_fx_add(i, int64_t{1}),
      al_if(al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i)))), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute).
[[nodiscard]] AlVal xa_be_leaf_st_has_op_p(auto f, auto op, auto attr) {
  return xa_be_leaf_st_has_op_b(xa_air_fn_blocks(f), int64_t{0}, op, attr);
}

[[nodiscard]] AlVal xa_be_leaf_st_has_op_b(auto bs, auto i, auto op, auto attr) {
  if (i >= xa_air_v_nblks(bs)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_st_has_op_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), int64_t{0}, op, attr))) {
    return true;
  } else {
    return xa_be_leaf_st_has_op_b(bs, al_fx_add(i, int64_t{1}), op, attr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_has_op_is(auto is, auto k, auto op, auto attr) {
  if (k >= xa_air_v_ninsts(is)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = xa_air_v_inst_at(is, k);
    return (al_equal(al_str(xa_air_inst_op(x)), op) &&
      (al_is_null(attr) || (!(al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(x), attr))))));
  }())) {
    return true;
  } else {
    return xa_be_leaf_st_has_op_is(is, al_fx_add(k, int64_t{1}), op, attr);
  }
}

/// Rules of a script, in order.
[[nodiscard]] AlVal xa_be_leaf_st_rules(auto sc) {
  return xa_be_leaf_st_rules_acc(sc, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_rules_acc(auto sc, auto acc) {
  if (al_is_null(sc)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_st_rules_acc(
      al_tail(sc),
      al_cons(al_str(al_nth(int64_t{1}, al_head(sc))), acc)
    );
  }
}

/// Summary of a unified result: `(tags rets nbail)` or 'decline.
[[nodiscard]] AlVal xa_be_leaf_st_sum(auto r) {
  if (al_is_null(r)) {
    return al_sym("decline");
  } else {
    return al_list(
      xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(int64_t{1}, r)), al_nth(int64_t{3}, r)),
      xa_air_fn_rets(al_nth(int64_t{1}, r)),
      xa_be_leaf_st_nbail(al_nth(int64_t{1}, r))
    );
  }
}

/// Fixture text with every occurrence of old replaced by new (exactly one occurrence required).
[[nodiscard]] AlVal xa_be_leaf_st_mut(auto src, auto old, auto new_) {
  const auto k = al_string_find(src, old, int64_t{0});
  if ((k < int64_t{0}) || (al_string_find(src, old, al_fx_add(k, int64_t{1})) >= int64_t{0})) {
    throw std::runtime_error(al_str(al_cat("xa-be-leaf-st-mut: pattern not unique: ", old)));
  } else {
    return al_cat(al_sub(src, int64_t{0}, k), new_, al_sub(src, al_fx_add(k, al_len(old)), al_len(src)));
  }
}

/// Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
/// lockstep parameter q from (i 0) stepping (i 32).
[[nodiscard]] AlVal xa_be_leaf_st_loop_src(auto k0) {
  return al_cat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i ", al_str(k0), ")))", " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))", " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))", " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))");
}

/// Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8.
[[nodiscard]] AlVal xa_be_leaf_st_entry_loop_src() {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))", " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))");
}

/// Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`.
[[nodiscard]] AlVal xa_be_leaf_st_dec_loop_src() {
  return al_cat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))");
}

/// Unmatched loop (multiplicative step): the header parameter widens to top under the budget.
[[nodiscard]] AlVal xa_be_leaf_st_mul_loop_src() {
  return al_cat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))", " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))", " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))");
}

/// Irreducible CFG: two blocks a/b each entered from entry and from each other.
[[nodiscard]] AlVal xa_be_leaf_st_irred_src() {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))", " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))");
}

/// AV of key k at block named bn of analysis st, as `(lo hi z)`.
[[nodiscard]] AlVal xa_be_leaf_st_av(auto st, auto bn, auto k) {
  const auto v = xa_be_leaf_iv_at(st, xa_be_leaf_iv_bidx(st, bn), al_list(al_sym("var"), k));
  return al_list(xa_be_leaf_iv_lo(v), xa_be_leaf_iv_hi(v), xa_be_leaf_iv_z(v));
}

/// Analyze AIR text src with seeds alist.
[[nodiscard]] AlVal xa_be_leaf_st_an(auto src, auto seeds) {
  return xa_be_leaf_iv_analyze(xa_be_leaf_st_fn(src, ""), xa_be_leaf_st_seeds(seeds, AlMap{}));
}

/// Interval-domain unit cases.
[[nodiscard]] AlVal xa_be_leaf_st_iv_cases_a() {
  const auto two63 = al_big_int("9223372036854775808");
  const auto two64 = al_big_int("18446744073709551616");
  const auto top = xa_be_leaf_iv_top();
  return al_list(
    al_list(
      "4k-imm-2^63-s",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two63)),
      (int64_t{0} - two63)
    ),
    al_list("4k-imm-2^63-u", xa_be_leaf_iv_ulo(xa_be_leaf_iv_const(two63)), two63),
    al_list(
      "4k-imm-2^64-zero-word",
      al_list(
        xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two64)),
        xa_be_leaf_iv_z(xa_be_leaf_iv_const(two64))
      ),
      al_list(int64_t{0}, true)
    ),
    al_list(
      "4k-raw-lt-2^63-0-folds-true",
      xa_be_leaf_iv_cmp_eval(
        "l.lt",
        xa_be_leaf_iv_const(two63),
        xa_be_leaf_iv_const(int64_t{0})
      ),
      al_sym("true")
    ),
    al_list(
      "4k-ult-2^63-0-folds-false",
      xa_be_leaf_iv_cmp_eval(
        "l.ult",
        xa_be_leaf_iv_const(two63),
        xa_be_leaf_iv_const(int64_t{0})
      ),
      al_sym("false")
    ),
    al_list(
      "4h-shl-count-64-top",
      xa_be_leaf_iv_top_p(
        xa_be_leaf_iv_xfer(
          "l.shl",
          xa_be_leaf_iv_const(int64_t{1}),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{64}),
          "i64"
        )
      ),
      true
    ),
    al_list(
      "4h-shl-count-65-top",
      xa_be_leaf_iv_top_p(
        xa_be_leaf_iv_xfer(
          "l.shl",
          xa_be_leaf_iv_const(int64_t{1}),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{65}),
          "i64"
        )
      ),
      true
    ),
    al_list(
      "4h-shr-count-neg64-top",
      xa_be_leaf_iv_top_p(
        xa_be_leaf_iv_xfer(
          "l.shr",
          xa_be_leaf_iv_const(int64_t{8}),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{-64}),
          "i64"
        )
      ),
      true
    ),
    al_list(
      "shl-3-low3-zero",
      xa_be_leaf_iv_z(
        xa_be_leaf_iv_xfer(
          "l.shl",
          xa_be_leaf_iv_const(int64_t{5}),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{3}),
          "i64"
        )
      ),
      true
    ),
    al_list(
      "shl-2-no-z",
      xa_be_leaf_iv_z(
        xa_be_leaf_iv_xfer(
          "l.shl",
          xa_be_leaf_iv_const(int64_t{5}),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{2}),
          "i64"
        )
      ),
      nullptr
    ),
    al_list(
      "hconst-2^60-bigint-top",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(sexp(al_sym("imm-i"), int64_t{1152921504606846976LL}), "val")),
      true
    ),
    al_list(
      "hconst-in-range-8n",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(sexp(al_sym("imm-i"), int64_t{-5}), "val")),
      int64_t{-40}
    ),
    al_list(
      "hconst-imm-t-sym-t",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(sexp(al_sym("imm-t")), "val")),
      true
    ),
    al_list(
      "hconst-nil-word-7",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(sexp(al_sym("imm-nil")), "val")),
      int64_t{7}
    ),
    al_list(
      "add-signed-wrap-top",
      xa_be_leaf_iv_hi(
        xa_be_leaf_iv_xfer(
          "l.add",
          xa_be_leaf_iv_const((two63 - int64_t{1})),
          xa_be_leaf_iv_const(int64_t{1}),
          sexp(al_sym("var"), "a"),
          sexp(al_sym("var"), "b"),
          "i64"
        )
      ),
      (two63 - int64_t{1})
    ),
    al_list(
      "add-unsigned-exact",
      xa_be_leaf_iv_uhi(
        xa_be_leaf_iv_xfer(
          "l.add",
          xa_be_leaf_iv_const((two63 - int64_t{1})),
          xa_be_leaf_iv_const(int64_t{1}),
          sexp(al_sym("var"), "a"),
          sexp(al_sym("var"), "b"),
          "i64"
        )
      ),
      two63
    ),
    al_list(
      "and-z-mask-7-zero",
      xa_be_leaf_iv_hi(
        xa_be_leaf_iv_xfer(
          "l.and",
          xa_be_leaf_iv_seed("tagged-61-signed"),
          xa_be_leaf_iv_const(int64_t{7}),
          sexp(al_sym("var"), "a"),
          sexp(al_sym("imm-i"), int64_t{7}),
          "i64"
        )
      ),
      int64_t{0}
    ),
    al_list(
      "mul-const-range",
      al_list(
        xa_be_leaf_iv_lo(
          xa_be_leaf_iv_mul(
            xa_be_leaf_iv_norm(int64_t{1}, int64_t{3}, int64_t{1}, int64_t{3}, nullptr),
            xa_be_leaf_iv_const(int64_t{8}),
            sexp(al_sym("var"), "x"),
            sexp(al_sym("imm-i"), int64_t{8})
          )
        ),
        xa_be_leaf_iv_hi(
          xa_be_leaf_iv_mul(
            xa_be_leaf_iv_norm(int64_t{1}, int64_t{3}, int64_t{1}, int64_t{3}, nullptr),
            xa_be_leaf_iv_const(int64_t{8}),
            sexp(al_sym("var"), "x"),
            sexp(al_sym("imm-i"), int64_t{8})
          )
        )
      ),
      al_list(int64_t{8}, int64_t{24})
    ),
    al_list(
      "ovf-fits-flag-false",
      xa_be_leaf_iv_ovf_fits_p(
        "l.add.ovf",
        xa_be_leaf_iv_norm(int64_t{0}, int64_t{2040}, int64_t{0}, int64_t{2040}, true),
        xa_be_leaf_iv_norm(
          int64_t{0},
          (xa_be_leaf_iv_pow2(int64_t{35}) - int64_t{8}),
          int64_t{0},
          (xa_be_leaf_iv_pow2(int64_t{35}) - int64_t{8}),
          true
        )
      ),
      true
    ),
    al_list(
      "ovf-tagged-61-plus-8-unknown",
      xa_be_leaf_iv_ovf_fits_p(
        "l.add.ovf",
        xa_be_leaf_iv_seed("tagged-61-signed"),
        xa_be_leaf_iv_const(int64_t{8})
      ),
      nullptr
    ),
    al_list(
      "sar-floor-negative",
      xa_be_leaf_iv_lo(
        xa_be_leaf_iv_xfer(
          "l.sar",
          xa_be_leaf_iv_norm(int64_t{-9}, int64_t{-1}, int64_t{0}, xa_be_leaf_iv_umax(), nullptr),
          nullptr,
          sexp(al_sym("var"), "x"),
          sexp(al_sym("imm-i"), int64_t{3}),
          "i64"
        )
      ),
      int64_t{-2}
    ),
    al_list(
      "bridge-signed-nonneg-to-u",
      xa_be_leaf_iv_uhi(xa_be_leaf_iv_norm(int64_t{0}, int64_t{5}, int64_t{0}, xa_be_leaf_iv_umax(), nullptr)),
      int64_t{5}
    ),
    al_list(
      "bridge-unsigned-small-to-s",
      xa_be_leaf_iv_lo(
        xa_be_leaf_iv_norm(
          xa_be_leaf_iv_smin(),
          xa_be_leaf_iv_smax(),
          int64_t{3},
          int64_t{9},
          nullptr
        )
      ),
      int64_t{3}
    ),
    al_list(
      "z-eq-6-folds-false",
      xa_be_leaf_iv_cmp_eval(
        "l.eq",
        xa_be_leaf_iv_seed("tagged-56-ptr"),
        xa_be_leaf_iv_const(int64_t{6})
      ),
      al_sym("false")
    ),
    al_list(
      "seed-raw-u64-mod-no-z",
      xa_be_leaf_iv_z(xa_be_leaf_iv_seed("raw-u64-mod")),
      nullptr
    ),
    al_list(
      "umulh-bound",
      xa_be_leaf_iv_uhi(
        xa_be_leaf_iv_xfer(
          "l.umulh",
          xa_be_leaf_iv_norm(int64_t{0}, int64_t{3}, int64_t{0}, int64_t{3}, nullptr),
          xa_be_leaf_iv_norm(int64_t{0}, int64_t{5}, int64_t{0}, int64_t{5}, nullptr),
          sexp(al_sym("var"), "a"),
          sexp(al_sym("var"), "b"),
          "i64"
        )
      ),
      int64_t{0}
    ),
    al_list(
      "zext-i8",
      xa_be_leaf_iv_hi(xa_be_leaf_iv_xfer("l.zext", top, nullptr, sexp(al_sym("var"), "b"), nullptr, "i8")),
      int64_t{255}
    ),
    al_list(
      "sext-i32",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_xfer("l.sext", top, nullptr, sexp(al_sym("var"), "b"), nullptr, "i32")),
      (int64_t{0} - xa_be_leaf_iv_pow2(int64_t{31}))
    )
  );
}

/// Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
/// and the containment-checked post-fixpoint against forged states.
[[nodiscard]] AlVal xa_be_leaf_st_iv_cases_b() {
  const auto st = xa_be_leaf_st_an(
    xa_be_leaf_st_loop_src(int64_t{0}),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto zt = xa_be_leaf_st_an(
    xa_be_leaf_st_loop_src(int64_t{1000}),
    sexp(al_cons("n", "tagged-61-signed"))
  );
  const auto se = xa_be_leaf_st_an(xa_be_leaf_st_entry_loop_src(), sexp(al_cons("x", "tagged-61-signed")));
  const auto hd = xa_be_leaf_iv_bidx(st, "hd");
  return al_list(
    al_list(
      "f-header-word",
      xa_be_leaf_st_av(st, "hd", "x"),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list(
      "f-continuation-edge",
      xa_be_leaf_st_av(st, "body", "w"),
      al_list(int64_t{0}, int64_t{792}, true)
    ),
    al_list(
      "g-lockstep-header",
      xa_be_leaf_st_av(st, "hd", "q"),
      al_list(int64_t{0}, int64_t{3200}, true)
    ),
    al_list(
      "g-lockstep-continuation",
      xa_be_leaf_st_av(st, "body", "q"),
      al_list(int64_t{0}, int64_t{3168}, true)
    ),
    al_list(
      "g-step-1-derived",
      xa_be_leaf_st_av(st, "body", "qq"),
      al_list(int64_t{1}, int64_t{3169}, nullptr)
    ),
    al_list(
      "f-exit-refined",
      xa_be_leaf_st_av(st, "done", "x"),
      al_list(int64_t{800}, int64_t{800}, true)
    ),
    al_list(
      "zero-trip-decision-exit",
      xa_be_leaf_iv_decision(zt, xa_be_leaf_iv_bidx(zt, "hd")),
      al_sym("false")
    ),
    al_list(
      "zero-trip-body-unreachable",
      xa_be_leaf_iv_reached_p(zt, xa_be_leaf_iv_bidx(zt, "body")),
      nullptr
    ),
    al_list(
      "zero-trip-header-entry-hull",
      xa_be_leaf_st_av(zt, "hd", "x"),
      al_list(int64_t{8000}, int64_t{8000}, true)
    ),
    al_list(
      "zero-trip-q-entry-hull",
      xa_be_leaf_st_av(zt, "hd", "q"),
      al_list(int64_t{0}, int64_t{0}, true)
    ),
    al_list(
      "synthetic-entry-edge-header",
      xa_be_leaf_st_av(se, "entry", "x"),
      al_list(xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - int64_t{8}), true)
    ),
    al_list(
      "synthetic-entry-edge-cont",
      xa_be_leaf_iv_hi(xa_be_leaf_iv_at(se, xa_be_leaf_iv_bidx(se, "body"), sexp(al_sym("var"), "w"))),
      int64_t{792}
    ),
    al_list(
      "irreducible-declines",
      xa_be_leaf_st_an(xa_be_leaf_st_irred_src(), sexp(al_cons("x", "tagged-61-signed"))),
      al_sym("fail")
    ),
    al_list(
      "post-fixpoint-accepts-converged",
      xa_be_leaf_iv_chk_all(st, al_get(st, "rpo")),
      true
    ),
    al_list(
      "post-fixpoint-rejects-narrowed-header",
      xa_be_leaf_iv_chk_all(
        al_put(st, "vals", al_put(al_get(st, "vals"), "x", xa_be_leaf_iv_norm(int64_t{0}, int64_t{792}, int64_t{0}, int64_t{792}, true))),
        al_get(st, "rpo")
      ),
      nullptr
    ),
    al_list(
      "post-fixpoint-rejects-missing-latch",
      xa_be_leaf_iv_chk_all(
        al_put(st, "vals", al_put(al_get(st, "vals"), "q", xa_be_leaf_iv_norm(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, true))),
        al_get(st, "rpo")
      ),
      nullptr
    ),
    al_list(
      "post-fixpoint-rejects-bot-header",
      xa_be_leaf_iv_chk_all(
        al_put(st, "vals", al_put(al_get(st, "vals"), "x", al_sym("bot"))),
        al_get(st, "rpo")
      ),
      nullptr
    ),
    al_list(
      "norm-never-forms-inverted",
      xa_be_leaf_iv_norm(int64_t{9}, int64_t{3}, int64_t{0}, xa_be_leaf_iv_umax(), nullptr),
      al_sym("bot")
    ),
    al_list("reach-header", xa_be_leaf_iv_reached_p(st, hd), true),
    al_list(
      "f-decreasing-header",
      xa_be_leaf_st_av(
        xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), sexp(al_cons("n", "tagged-61-signed"))),
        "hd",
        "x"
      ),
      al_list(int64_t{0}, int64_t{800}, true)
    ),
    al_list(
      "f-decreasing-continuation",
      xa_be_leaf_st_av(
        xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), sexp(al_cons("n", "tagged-61-signed"))),
        "body",
        "w"
      ),
      al_list(int64_t{8}, int64_t{800}, true)
    ),
    al_list(
      "unmatched-loop-widens-top-s",
      xa_be_leaf_iv_hi(
        xa_be_leaf_iv_base(
          xa_be_leaf_st_an(xa_be_leaf_st_mul_loop_src(), sexp(al_cons("n", "tagged-61-signed"))),
          "x"
        )
      ),
      xa_be_leaf_iv_smax()
    )
  );
}

/// Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases.
[[nodiscard]] AlVal xa_be_leaf_st_p2b_iv_cases() {
  const auto top = xa_be_leaf_iv_top();
  const auto z0 = xa_be_leaf_iv_const(int64_t{0});
  const auto pos = xa_be_leaf_iv_norm(int64_t{1}, int64_t{100}, int64_t{1}, int64_t{100}, nullptr);
  const auto neg = xa_be_leaf_iv_norm(int64_t{-10}, int64_t{-1}, int64_t{0}, xa_be_leaf_iv_umax(), nullptr);
  const auto sar_src = al_cat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))", " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))");
  const auto shr_src = al_cat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))", " (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))");
  const auto noz_src = al_cat("(air-module m (func f ((w i64)) -> (i64)", " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret w)) (block nz () (ret w))))");
  const auto st_sar = xa_be_leaf_st_an(sar_src, sexp(al_cons("p", "tagged-56-ptr")));
  const auto st_shr = xa_be_leaf_st_an(shr_src, sexp(al_cons("p", "tagged-56-ptr")));
  const auto st_noz = xa_be_leaf_st_an(noz_src, sexp(al_cons("w", "raw-u64-mod")));
  const auto ctz_top = xa_be_leaf_iv_xfer("l.ctz", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto ctz_z0 = xa_be_leaf_iv_xfer("l.ctz", z0, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto ctz_pos = xa_be_leaf_iv_xfer("l.ctz", pos, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto ctz_neg = xa_be_leaf_iv_xfer("l.ctz", neg, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto clz_top = xa_be_leaf_iv_xfer("l.clz", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto clz_z0 = xa_be_leaf_iv_xfer("l.clz", z0, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto clz_pos = xa_be_leaf_iv_xfer("l.clz", pos, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto pop_top = xa_be_leaf_iv_xfer("l.popcnt", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto pop_z0 = xa_be_leaf_iv_xfer("l.popcnt", z0, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto pop_pos = xa_be_leaf_iv_xfer("l.popcnt", pos, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  const auto pop_neg = xa_be_leaf_iv_xfer("l.popcnt", neg, nullptr, sexp(al_sym("var"), "x"), nullptr, "i64");
  return al_list(
    al_list(
      "ctz-top-0-64",
      al_list(
        xa_be_leaf_iv_lo(ctz_top),
        xa_be_leaf_iv_hi(ctz_top),
        xa_be_leaf_iv_uhi(ctz_top)
      ),
      al_list(int64_t{0}, int64_t{64}, int64_t{64})
    ),
    al_list(
      "ctz-zero-64",
      al_list(xa_be_leaf_iv_lo(ctz_z0), xa_be_leaf_iv_hi(ctz_z0), xa_be_leaf_iv_z(ctz_z0)),
      al_list(int64_t{64}, int64_t{64}, true)
    ),
    al_list(
      "ctz-pos-0-63",
      al_list(xa_be_leaf_iv_lo(ctz_pos), xa_be_leaf_iv_hi(ctz_pos)),
      al_list(int64_t{0}, int64_t{63})
    ),
    al_list(
      "ctz-neg-0-63",
      al_list(xa_be_leaf_iv_lo(ctz_neg), xa_be_leaf_iv_hi(ctz_neg)),
      al_list(int64_t{0}, int64_t{63})
    ),
    al_list(
      "ctz-i32-top",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.ctz", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i32")),
      true
    ),
    al_list(
      "clz-top-0-64",
      al_list(xa_be_leaf_iv_lo(clz_top), xa_be_leaf_iv_hi(clz_top)),
      al_list(int64_t{0}, int64_t{64})
    ),
    al_list(
      "clz-zero-64",
      al_list(xa_be_leaf_iv_lo(clz_z0), xa_be_leaf_iv_hi(clz_z0)),
      al_list(int64_t{64}, int64_t{64})
    ),
    al_list(
      "clz-pos-0-63",
      al_list(xa_be_leaf_iv_lo(clz_pos), xa_be_leaf_iv_hi(clz_pos)),
      al_list(int64_t{0}, int64_t{63})
    ),
    al_list(
      "clz-i32-top",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.clz", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i32")),
      true
    ),
    al_list(
      "popcnt-top-0-64",
      al_list(xa_be_leaf_iv_lo(pop_top), xa_be_leaf_iv_hi(pop_top)),
      al_list(int64_t{0}, int64_t{64})
    ),
    al_list(
      "popcnt-zero-0",
      al_list(xa_be_leaf_iv_lo(pop_z0), xa_be_leaf_iv_hi(pop_z0)),
      al_list(int64_t{0}, int64_t{0})
    ),
    al_list(
      "popcnt-pos-1-64",
      al_list(xa_be_leaf_iv_lo(pop_pos), xa_be_leaf_iv_hi(pop_pos)),
      al_list(int64_t{1}, int64_t{64})
    ),
    al_list(
      "popcnt-neg-1-64",
      al_list(xa_be_leaf_iv_lo(pop_neg), xa_be_leaf_iv_hi(pop_neg)),
      al_list(int64_t{1}, int64_t{64})
    ),
    al_list(
      "popcnt-i32-top",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.popcnt", top, nullptr, sexp(al_sym("var"), "x"), nullptr, "i32")),
      true
    ),
    al_list(
      "sar3-join-nz-refines-ptr",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_sar, xa_be_leaf_iv_bidx(st_sar, "nz"), sexp(al_sym("var"), "p"))),
      int64_t{8}
    ),
    al_list(
      "sar3-join-tz-refines-zero",
      xa_be_leaf_st_av(st_sar, "tz", "p"),
      al_list(int64_t{0}, int64_t{0}, true)
    ),
    al_list(
      "shr3-nz-refines-ptr",
      xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_shr, xa_be_leaf_iv_bidx(st_shr, "nz"), sexp(al_sym("var"), "p"))),
      int64_t{8}
    ),
    al_list(
      "sar3-without-z-does-not-refine",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_at(st_noz, xa_be_leaf_iv_bidx(st_noz, "tz"), sexp(al_sym("var"), "w"))),
      true
    )
  );
}

/// Interval-domain self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_iv_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-iv-selftest",
    xa_append_fast(
      xa_be_leaf_st_iv_cases_a(),
      xa_append_fast(
        xa_be_leaf_st_iv_cases_b(),
        xa_append_fast(xa_be_leaf_st_r2_iv_cases(), xa_be_leaf_st_p2b_iv_cases())
      )
    ),
    int64_t{0}
  )));
}

/// C parameter lists of the fixtures.
[[nodiscard]] AlVal xa_be_leaf_st_pp() {
  return sexp(al_cons("p", "c-ptr"), al_cons("out", "c-ptr"));
}

[[nodiscard]] AlVal xa_be_leaf_st_uu() {
  return sexp(al_cons("a", "u64"), al_cons("b", "u64"));
}

[[nodiscard]] AlVal xa_be_leaf_st_ff() {
  return sexp(al_cons("a", "f64"), al_cons("b", "f64"));
}

/// Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses).
[[nodiscard]] AlVal xa_be_leaf_st_unify_cases_a() {
  const auto pkt = xa_be_leaf_st_unify(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int");
  const auto mix = xa_be_leaf_st_unify(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64");
  const auto add1 = xa_be_leaf_st_unify(xa_be_leaf_fx_add1(), sexp(al_cons("x", "i64")), "i64");
  const auto rd8 = xa_be_leaf_st_unify(xa_be_leaf_fx_readu8(), sexp(al_cons("p", "c-ptr")), "i64");
  const auto wr32 = xa_be_leaf_st_unify(
    xa_be_leaf_fx_writei32(),
    sexp(al_cons("p", "c-ptr"), al_cons("v", "i64")),
    "i64"
  );
  const auto rd64 = xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64(), sexp(al_cons("p", "c-ptr")), "int");
  const auto rdbe = xa_be_leaf_st_unify(xa_be_leaf_fx_rdu64be(), sexp(al_cons("p", "c-ptr")), "u64");
  return al_list(
    al_list(
      "pkt-parse-tier1",
      xa_be_leaf_st_sum(pkt),
      al_list(sexp("tagged-56-ptr", "tagged-56-ptr"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "pkt-parse-store-kept",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, pkt), "l.store", nullptr),
      true
    ),
    al_list(
      "pkt-parse-no-tc-load",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, pkt), "l.tc.load", nullptr),
      nullptr
    ),
    al_list(
      "pkt-parse-lfn-attrs",
      al_and(
        xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(int64_t{0}, pkt)), "no-tc"),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(int64_t{0}, pkt)), "noguard");
        }
      ),
      true
    ),
    al_list(
      "pkt-parse-unpriv-attrs",
      al_or(
        xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(int64_t{1}, pkt)), "no-tc"),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(int64_t{1}, pkt)), "noguard");
        }
      ),
      nullptr
    ),
    al_list(
      "u64-mix-raw-carriers",
      xa_be_leaf_st_sum(mix),
      al_list(sexp("raw-u64-mod", "raw-u64-mod"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "u64-mix-script",
      xa_be_leaf_st_rules(al_nth(int64_t{2}, mix)),
      sexp("r11u", "r11u", "r5", "r6", "r6final")
    ),
    al_list(
      "add1-tier2-one-bail",
      xa_be_leaf_st_sum(add1),
      al_list(sexp("tagged-61-signed"), sexp("i64"), int64_t{1})
    ),
    al_list(
      "read-u8-tier1",
      xa_be_leaf_st_sum(rd8),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "write-i32-tier2-two-bails",
      xa_be_leaf_st_sum(wr32),
      al_list(sexp("tagged-56-ptr", "tagged-61-signed"), sexp("i64"), int64_t{2})
    ),
    al_list(
      "read-i64-collapsed-tier1",
      xa_be_leaf_st_sum(rd64),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "read-i64-r3",
      (!(al_is_null(al_member("r3", xa_be_leaf_st_rules(al_nth(int64_t{2}, rd64)))))),
      true
    ),
    al_list(
      "read-i64-no-cold-call",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, rd64), "call.rt", nullptr),
      nullptr
    ),
    al_list(
      "read-u64-be-r3-unsigned",
      (!(al_is_null(al_member("r3", xa_be_leaf_st_rules(al_nth(int64_t{2}, rdbe)))))),
      true
    ),
    al_list(
      "read-u64-be-neg-ret-pre-check",
      xa_be_leaf_st_sum(rdbe),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{1})
    )
  );
}

/// Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline.
[[nodiscard]] AlVal xa_be_leaf_st_unify_cases_b() {
  const auto divs = xa_be_leaf_st_unify(
    xa_be_leaf_fx_divs(),
    sexp(al_cons("a", "i64"), al_cons("b", "i64")),
    "i64"
  );
  const auto divg = xa_be_leaf_st_unify(xa_be_leaf_fx_divg(), xa_be_leaf_st_uu(), "u64");
  const auto fadd = xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64");
  const auto flt = xa_be_leaf_st_unify(xa_be_leaf_fx_f64lt(), xa_be_leaf_st_ff(), "bool");
  const auto fmax = xa_be_leaf_st_unify(xa_be_leaf_fx_f64max(), xa_be_leaf_st_ff(), "f64");
  const auto mix4 = xa_be_leaf_st_unify(
    xa_be_leaf_fx_mix4(),
    sexp(
      al_cons("a", "f64"),
      al_cons("n", "i64"),
      al_cons("b", "f64"),
      al_cons("c", "bool")
    ),
    "f64"
  );
  const auto mri = xa_be_leaf_st_unify(
    xa_be_leaf_fx_mixreti64(),
    sexp(al_cons("a", "f64"), al_cons("b", "f64"), al_cons("n", "i64")),
    "i64"
  );
  return al_list(
    al_list(
      "div-s-w2-nz",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, divs), "l.sdiv", "nz"),
      true
    ),
    al_list(
      "div-u64-w2-nz-through-param",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, divg), "l.udiv", "nz"),
      true
    ),
    al_list(
      "div-u64-no-u32",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, divg), "l.udiv", "u32"),
      nullptr
    ),
    al_list(
      "f64-add-raw",
      xa_be_leaf_st_sum(fadd),
      al_list(sexp("raw-f64", "raw-f64"), sexp("f64"), int64_t{0})
    ),
    al_list(
      "f64-add-box-gone",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, fadd), "l.alloc", nullptr),
      nullptr
    ),
    al_list(
      "f64-add-fadd-kept",
      xa_be_leaf_st_has_op_p(al_nth(int64_t{1}, fadd), "l.fadd", nullptr),
      true
    ),
    al_list(
      "f64-lt-bool-ret",
      xa_be_leaf_st_sum(flt),
      al_list(sexp("raw-f64", "raw-f64"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "f64-max-select-promoted",
      xa_be_leaf_st_sum(fmax),
      al_list(sexp("raw-f64", "raw-f64"), sexp("f64"), int64_t{0})
    ),
    al_list(
      "mix-4-carriers",
      xa_be_leaf_st_sum(mix4),
      al_list(
        sexp("raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"),
        sexp("f64"),
        int64_t{0}
      )
    ),
    al_list(
      "mix-ret-i64",
      xa_be_leaf_st_sum(mri),
      al_list(sexp("raw-f64", "raw-f64", "tagged-61-signed"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "e-s3-f64-truthiness-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_s3(), sexp(al_cons("x", "f64")), "i64"),
      nullptr
    ),
    al_list(
      "noop-alloc-declines",
      xa_be_leaf_st_unify(xa_be_leaf_fx_noop(), sexp(al_cons("x", "i64")), "i64"),
      nullptr
    ),
    al_list(
      "read-i64-fx-never-collapses",
      xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64fx(), sexp(al_cons("p", "c-ptr")), "i64"),
      nullptr
    ),
    al_list(
      "f32-param-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_fx_f64add(),
        sexp(al_cons("a", "f32"), al_cons("b", "f32")),
        "f32"
      ),
      nullptr
    )
  );
}

/// Unified-pipeline self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_unify_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-unify-selftest",
    xa_append_fast(xa_be_leaf_st_unify_cases_a(), xa_be_leaf_st_unify_cases_b()),
    int64_t{0}
  )));
}

/// Rebuild AIR function f with function attributes attrs.
[[nodiscard]] AlVal xa_be_leaf_st_with_attrs(auto f, auto attrs) {
  return xa_air_mk_fn(
    xa_air_fn_name(f),
    xa_air_fn_params(f),
    xa_air_fn_rets(f),
    xa_air_fn_effects(f),
    xa_air_fn_caps(f),
    xa_air_fn_blocks(f),
    xa_air_fn_valtbl(f),
    xa_air_fn_valord(f),
    xa_air_fn_blkidx(f),
    attrs
  );
}

/// A forged clone from replay-state ref keeping f's effect mask (only the mutation differs).
[[nodiscard]] AlVal xa_be_leaf_st_forge(auto f, auto ref) {
  const auto g = xa_be_leaf_rw_to_fn(ref);
  return xa_air_mk_fn(
    xa_air_fn_name(g),
    xa_air_fn_params(g),
    xa_air_fn_rets(g),
    xa_air_fn_effects(f),
    xa_air_fn_caps(g),
    xa_air_fn_blocks(g),
    xa_air_fn_valtbl(g),
    xa_air_fn_valord(g),
    xa_air_fn_blkidx(g),
    xa_air_fn_attrs(g)
  );
}

/// Clone f with the first instruction of opcode op in block bn deleted.
[[nodiscard]] AlVal xa_be_leaf_st_drop_op(auto f, auto bn, auto op) {
  const auto ref = xa_be_leaf_rw_of_fn(f, nullptr, nullptr);
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return xa_be_leaf_st_forge(
    f,
    xa_be_leaf_rw_put_blk(
      ref,
      xa_be_leaf_rb_mk(
        bn,
        xa_be_leaf_rb_params(b),
        xa_be_leaf_st_rm_op(xa_be_leaf_rb_insts(b), op),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_rm_op(auto is, auto op) {
  return xa_be_leaf_st_rm_op_acc(is, op, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_rm_op_acc(auto is, auto op, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), op)) {
    return xa_rev_prepend(acc, al_tail(is));
  } else {
    return xa_be_leaf_st_rm_op_acc(al_tail(is), op, al_cons(al_head(is), acc));
  }
}

/// Clone f with the instructions k and k+1 of block bn swapped.
[[nodiscard]] AlVal xa_be_leaf_st_swap2(auto f, auto bn, auto k) {
  const auto ref = xa_be_leaf_rw_of_fn(f, nullptr, nullptr);
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return xa_be_leaf_st_forge(
    f,
    xa_be_leaf_rw_put_blk(
      ref,
      xa_be_leaf_rb_mk(
        bn,
        xa_be_leaf_rb_params(b),
        xa_be_leaf_st_swap_at(xa_be_leaf_rb_insts(b), k),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_swap_at(auto is, auto k) {
  return xa_be_leaf_st_swap_at_acc(is, k, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_swap_at_acc(auto is, auto k, auto acc) {
  if (k == int64_t{0}) {
    return xa_rev_prepend(
      acc,
      al_cons(al_nth(int64_t{1}, is), al_cons(al_head(is), al_tail(al_tail(is))))
    );
  } else {
    return xa_be_leaf_st_swap_at_acc(
      al_tail(is),
      al_fx_sub(k, int64_t{1}),
      al_cons(al_head(is), acc)
    );
  }
}

/// Clone f with block bn's terminator replaced by tm, or its parameters dropped.
[[nodiscard]] AlVal xa_be_leaf_st_set_term(auto f, auto bn, auto tm) {
  return xa_be_leaf_st_forge(
    f,
    xa_be_leaf_rw_set_term(xa_be_leaf_rw_of_fn(f, nullptr, nullptr), bn, tm)
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_drop_params(auto f, auto bn) {
  const auto ref = xa_be_leaf_rw_of_fn(f, nullptr, nullptr);
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return xa_be_leaf_st_forge(
    f,
    xa_be_leaf_rw_put_blk(
      ref,
      xa_be_leaf_rb_mk(
        bn,
        nullptr,
        xa_be_leaf_rb_insts(b),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      )
    )
  );
}

/// Validator verdict on fixture src with clone u and script sc.
[[nodiscard]] AlVal xa_be_leaf_st_val(auto src, auto cps, auto cret, auto u, auto sc) {
  return xa_be_leaf_ub_verify_fn(xa_be_leaf_st_fn(src, ""), u, cps, cret, sc);
}

/// Script without its k-th step / with its last two steps swapped / with an extra step.
[[nodiscard]] AlVal xa_be_leaf_st_drop_nth(auto xs, auto k) {
  return xa_be_leaf_rw_drop_nth(xs, k);
}

[[nodiscard]] AlVal xa_be_leaf_st_swap_last2(auto xs) {
  const auto r = al_reverse(xs);
  return al_reverse(al_cons(al_nth(int64_t{1}, r), al_cons(al_head(r), al_tail(al_tail(r)))));
}

/// Forged-clone and forged-script rejections on real kernels.
[[nodiscard]] AlVal xa_be_leaf_st_replay_cases_a() {
  const auto pk = xa_be_leaf_fx_pkt();
  const auto pp = xa_be_leaf_st_pp();
  const auto r = xa_be_leaf_st_unify(pk, pp, "int");
  const auto u = al_nth(int64_t{1}, r);
  const auto sc = al_nth(int64_t{2}, r);
  const auto fm = xa_be_leaf_fx_mix4();
  const auto fcp = sexp(
    al_cons("a", "f64"),
    al_cons("n", "i64"),
    al_cons("b", "f64"),
    al_cons("c", "bool")
  );
  const auto rm = xa_be_leaf_st_unify(fm, fcp, "f64");
  const auto fpre = xa_be_leaf_st_fn(fm, "");
  return al_list(
    al_list("sanity-pkt-validates", xa_be_leaf_st_val(pk, pp, "int", u, sc), true),
    al_list(
      "sanity-mix4-validates",
      xa_be_leaf_st_val(fm, fcp, "f64", al_nth(int64_t{1}, rm), al_nth(int64_t{2}, rm)),
      true
    ),
    al_list(
      "missing-step-rejects",
      xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_drop_nth(sc, int64_t{4})),
      nullptr
    ),
    al_list(
      "reordered-steps-reject",
      xa_be_leaf_st_val(pk, pp, "int", u, xa_append_fast(al_tail(sc), al_list(al_head(sc)))),
      nullptr
    ),
    al_list(
      "commuting-r10-steps-still-validate",
      xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_swap_last2(sc)),
      true
    ),
    al_list(
      "extra-step-rejects",
      xa_be_leaf_st_val(
        pk,
        pp,
        "int",
        u,
        xa_append_fast(sc, al_list(al_list(int64_t{99}, al_sym("r1"), "entry")))
      ),
      nullptr
    ),
    al_list(
      "unproven-fold-rejects",
      xa_be_leaf_st_val(
        pk,
        pp,
        "int",
        u,
        al_cons(al_list(int64_t{1}, al_sym("r1"), "lb_0"), al_tail(al_tail(al_tail(al_tail(sc)))))
      ),
      nullptr
    ),
    al_list(
      "no-tc-on-unpriv-rejects",
      xa_be_leaf_st_val(
        pk,
        pp,
        "int",
        xa_be_leaf_st_with_attrs(u, al_cons("no-tc", xa_air_fn_attrs(u))),
        sc
      ),
      nullptr
    ),
    al_list(
      "noguard-on-unpriv-rejects",
      xa_be_leaf_st_val(
        pk,
        pp,
        "int",
        xa_be_leaf_st_with_attrs(u, al_cons("noguard", xa_air_fn_attrs(u))),
        sc
      ),
      nullptr
    ),
    al_list(
      "deleted-store-rejects",
      xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"), sc),
      nullptr
    ),
    al_list(
      "deleted-store-effects-check",
      xa_be_leaf_ub_effects_ok_p(
        xa_be_leaf_st_fn(pk, ""),
        xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"),
        al_get(xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc), "log")
      ),
      nullptr
    ),
    al_list(
      "reordered-fp-effects-check",
      xa_be_leaf_ub_effects_ok_p(
        fpre,
        xa_be_leaf_st_swap2(al_nth(int64_t{1}, rm), "thn_0", int64_t{1}),
        al_get(xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fpre, fcp, "f64"), al_nth(int64_t{2}, rm)), "log")
      ),
      nullptr
    ),
    al_list(
      "reordered-fp-rejects",
      xa_be_leaf_st_val(
        fm,
        fcp,
        "f64",
        xa_be_leaf_st_swap2(al_nth(int64_t{1}, rm), "thn_0", int64_t{1}),
        al_nth(int64_t{2}, rm)
      ),
      nullptr
    ),
    al_list(
      "dropped-ret-for-bail-rejects",
      xa_be_leaf_st_val(
        pk,
        pp,
        "int",
        xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()),
        sc
      ),
      nullptr
    ),
    al_list(
      "dropped-ret-exits-check",
      xa_be_leaf_ub_exits_ok_p(
        xa_be_leaf_st_fn(pk, ""),
        xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()),
        al_get(xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc), "log")
      ),
      nullptr
    ),
    al_list(
      "exits-check-accepts-real-clone",
      xa_be_leaf_ub_exits_ok_p(
        xa_be_leaf_st_fn(pk, ""),
        u,
        al_get(xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc), "log")
      ),
      true
    ),
    al_list(
      "param-pruned-arg-kept-rejects",
      xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_params(u, "ffjn_14"), sc),
      nullptr
    )
  );
}

/// Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
/// the carrier falls back to its tagged tag).
[[nodiscard]] AlVal xa_be_leaf_st_replay_cases_b() {
  const auto rd = xa_be_leaf_fx_rdi64();
  const auto p1 = sexp(al_cons("p", "c-ptr"));
  const auto mx = xa_be_leaf_fx_u64mix();
  const auto uu = xa_be_leaf_st_uu();
  const auto fa = xa_be_leaf_fx_f64add();
  return al_list(
    al_list(
      "r3-wrong-offset-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          rd,
          "(= (v8 val) (h.const (i 0)) (facts fix))",
          "(= (v8 val) (h.const (i 1)) (facts fix))"
        ),
        p1,
        "int"
      ),
      nullptr
    ),
    al_list(
      "r3-other-builtin-fits-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"),
        p1,
        "int"
      ),
      nullptr
    ),
    al_list(
      "r3-missing-base-positive-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          xa_be_leaf_st_mut(rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"),
          "(= (fpp14 b1) (l.gt fpw11 (i 0)))",
          "(= (fpp14 b1) (l.ge fpw11 (i 0)))"
        ),
        p1,
        "int"
      ),
      nullptr
    ),
    al_list(
      "r3-ffok-store-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          rd,
          "(jump ffjn_8 ffx27)",
          "(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)"
        ),
        p1,
        "int"
      ),
      nullptr
    ),
    al_list(
      "r3-narrow-ret-guard-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"),
        p1,
        "int"
      ),
      nullptr
    ),
    al_list(
      "r3-u64-ret-of-signed-post-effect-declines",
      xa_be_leaf_st_unify(rd, p1, "u64"),
      nullptr
    ),
    al_list(
      "r3-cold-sunk-offset-const-collapses",
      [&]() -> AlVal {
        const auto sunk = xa_be_leaf_st_mut(
          xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
          "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
          "(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
        );
        return xa_be_leaf_st_sum(xa_be_leaf_st_unify(sunk, p1, "int"));
      }(),
      al_list(sexp("tagged-56-ptr"), sexp("i64"), int64_t{0})
    ),
    al_list(
      "r3-cold-sunk-extra-store-declines",
      [&]() -> AlVal {
        const auto bad = xa_be_leaf_st_mut(
          rd,
          "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
          "(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
        );
        return xa_be_leaf_st_unify(bad, p1, "int");
      }(),
      nullptr
    ),
    al_list(
      "r3-cold-sunk-wrong-offset-declines",
      [&]() -> AlVal {
        const auto bad = xa_be_leaf_st_mut(
          xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
          "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
          "(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
        );
        return xa_be_leaf_st_unify(bad, p1, "int");
      }(),
      nullptr
    ),
    al_list(
      "r4-shr-fast-arm-no-raw",
      al_head(al_head(xa_be_leaf_st_sum(
        xa_be_leaf_st_unify(
          xa_be_leaf_st_mut(mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"),
          uu,
          "u64"
        )
      ))),
      "tagged-60-unsigned"
    ),
    al_list(
      "r4-swapped-polarity-no-raw",
      xa_be_leaf_st_raw_a_p(
        xa_be_leaf_st_unify(
          xa_be_leaf_st_mut(mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"),
          uu,
          "u64"
        )
      ),
      nullptr
    ),
    al_list(
      "r11-leftover-use-no-raw",
      xa_be_leaf_st_raw_a_p(
        xa_be_leaf_st_unify(
          xa_be_leaf_st_mut(mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"),
          uu,
          "u64"
        )
      ),
      nullptr
    ),
    al_list(
      "r5f-box-escapes-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_mut(
          fa,
          "(ret r4)",
          "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"
        ),
        xa_be_leaf_st_ff(),
        "f64"
      ),
      nullptr
    ),
    al_list(
      "hconst-out-of-range-declines",
      xa_be_leaf_st_unify(
        "(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))",
        sexp(al_cons("x", "i64")),
        "i64"
      ),
      nullptr
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_raw_a_p(auto r) {
  return (al_is_pair(r) && al_equal(al_head(al_head(xa_be_leaf_st_sum(r))), "raw-u64-mod"));
}

/// Replay-validator self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_replay_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-replay-selftest",
    xa_append_fast(
      xa_be_leaf_st_replay_cases_a(),
      xa_append_fast(xa_be_leaf_st_replay_cases_b(), xa_be_leaf_st_r2_rw_cases())
    ),
    int64_t{0}
  )));
}

/// `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
/// `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
[[nodiscard]] AlVal xa_be_leaf_st_v5(auto src) {
  const auto f = xa_be_leaf_st_fn(src, "");
  const auto r = xa_air_v_verify_fn_opts(
    f,
    nullptr,
    al_put(AlMap{}, xa_air_fn_name(f), f),
    AlMap{},
    nullptr
  );
  return al_cons(al_head(r), xa_be_leaf_st_join(al_nth(int64_t{1}, r), ""));
}

[[nodiscard]] AlVal xa_be_leaf_st_v6(auto src, auto lb) {
  const auto f = xa_be_leaf_st_fn(src, "");
  const auto r = xa_air_v_verify_fn_opts2(
    f,
    nullptr,
    al_put(AlMap{}, xa_air_fn_name(f), f),
    AlMap{},
    nullptr,
    lb
  );
  return al_cons(al_head(r), xa_be_leaf_st_join(al_nth(int64_t{1}, r), ""));
}

[[nodiscard]] AlVal xa_be_leaf_st_join(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_leaf_st_join(al_tail(xs), al_cat(acc, al_str(al_head(xs)), "; "));
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_says_p(auto r, auto needle) {
  return ((!al_truthy(al_head(r))) && (al_string_find(al_tail(r), needle, int64_t{0}) >= int64_t{0}));
}

/// Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p.
[[nodiscard]] AlVal xa_be_leaf_st_trap_errs(auto targs, auto lb) {
  return xa_list_len(xa_air_v_check_trap_term(targs, "f", "b", nullptr, lb, nullptr));
}

/// Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
/// deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
[[nodiscard]] AlVal xa_be_leaf_st_verify_cases() {
  const auto ng = "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))";
  const auto nt = "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))";
  const auto lb = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))";
  const auto lbx = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))";
  const auto ok = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
  return al_list(
    al_list(
      "noguard-only-opts",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v5(ng), "noguard requires privileged module"),
      true
    ),
    al_list(
      "noguard-only-opts2",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v6(ng, true), "noguard requires privileged module"),
      true
    ),
    al_list(
      "no-tc-only-opts",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "no-tc requires privileged module"),
      true
    ),
    al_list(
      "no-tc-only-opts2",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v6(nt, true), "no-tc requires privileged module"),
      true
    ),
    al_list(
      "no-tc-only-no-noguard-msg",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "noguard"),
      nullptr
    ),
    al_list("plain-fn-accepted", al_head(xa_be_leaf_st_v5(ok)), true),
    al_list(
      "leaf-bail-opts-5arg-rejects",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v5(lb), "leaf_bail is reserved"),
      true
    ),
    al_list(
      "leaf-bail-opts2-nil-rejects",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lb, nullptr), "leaf_bail is reserved"),
      true
    ),
    al_list("leaf-bail-opts2-t-accepts", al_head(xa_be_leaf_st_v6(lb, true)), true),
    al_list(
      "leaf-bail-extra-operand-rejects",
      xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lbx, true), "takes no extra operands"),
      true
    ),
    al_list(
      "inject-imm-kind",
      xa_be_leaf_st_trap_errs(al_list(al_list(al_sym("imm-kind"), "leaf_bail")), nullptr),
      int64_t{1}
    ),
    al_list(
      "inject-imm-sym",
      xa_be_leaf_st_trap_errs(al_list(al_list(al_sym("imm-sym"), "leaf_bail")), nullptr),
      int64_t{1}
    ),
    al_list(
      "inject-imm-str",
      xa_be_leaf_st_trap_errs(al_list(al_list(al_sym("imm-str"), "leaf_bail")), nullptr),
      int64_t{1}
    ),
    al_list(
      "inject-bare-string",
      xa_be_leaf_st_trap_errs(al_list("leaf_bail"), nullptr),
      int64_t{1}
    ),
    al_list(
      "inject-bare-symbol",
      xa_be_leaf_st_trap_errs(al_list(al_sym("leaf_bail")), nullptr),
      int64_t{1}
    ),
    al_list(
      "inject-allowed-imm-str",
      xa_be_leaf_st_trap_errs(al_list(al_list(al_sym("imm-str"), "leaf_bail")), true),
      int64_t{0}
    ),
    al_list(
      "inject-allowed-bare-symbol",
      xa_be_leaf_st_trap_errs(al_list(al_sym("leaf_bail")), true),
      int64_t{0}
    ),
    al_list(
      "inject-type-trap-unchanged",
      xa_be_leaf_st_trap_errs(al_list(al_list(al_sym("imm-sym"), "type")), nullptr),
      int64_t{0}
    )
  );
}

/// Verifier self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_verify_selftest() {
  return al_cat("OK ", al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-verify-selftest",
    xa_be_leaf_st_verify_cases(),
    int64_t{0}
  )));
}

/// A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context).
[[nodiscard]] AlVal xa_be_leaf_st_bail_fn() {
  return xa_be_leaf_st_fn(
    "(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))",
    ""
  );
}

/// Compile it for x86-64 (must raise the hard compiler error).
[[nodiscard]] AlVal xa_be_leaf_st_bail_lower_x64() {
  const auto f = xa_be_leaf_st_bail_fn();
  return xa_be_x64_compile_fn_ra_sv_td_nhr(
    f,
    al_put(AlMap{}, xa_air_fn_name(f), al_list("f", "")),
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_x64_leaf_ra_tgt_sysv(),
    AlMap{},
    nullptr,
    nullptr,
    nullptr
  );
}

/// Compile it for AArch64 (must raise the hard compiler error).
[[nodiscard]] AlVal xa_be_leaf_st_bail_lower_a64() {
  const auto f = xa_be_leaf_st_bail_fn();
  return xa_be_a64_compile_fn_with_tgt_sv_nhr(
    f,
    al_put(AlMap{}, xa_air_fn_name(f), al_list("f", "")),
    AlMap{},
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_a64_leaf_ra_tgt(),
    AlMap{},
    nullptr
  );
}

/// Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
/// non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
[[nodiscard]] AlVal xa_be_leaf_st_ne_ptr_src() {
  return al_cat("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))", " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))", " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))");
}

[[nodiscard]] AlVal xa_be_leaf_st_ne_int_src() {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))", " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))", " (block out () (ret x))))");
}

/// Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return.
[[nodiscard]] AlVal xa_be_leaf_st_umulh_src() {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))", " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))", " (block pos () (= (z val) (h.const (i 0))) (ret z))))");
}

/// Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
/// bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
[[nodiscard]] AlVal xa_be_leaf_st_le_self_src() {
  return al_cat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))", " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))", " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))");
}

[[nodiscard]] AlVal xa_be_leaf_st_nested_src() {
  return al_cat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))", " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))", " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))", " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))");
}

/// Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width.
[[nodiscard]] AlVal xa_be_leaf_st_sel32_src() {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))", " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))");
}

/// Values `(imm-i v)` returned by the `ret` terminators of AIR function f.
[[nodiscard]] AlVal xa_be_leaf_st_ret_imms(auto f) {
  return xa_be_leaf_st_ret_imms_b(xa_air_fn_blocks(f), int64_t{0}, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_ret_imms_b(auto bs, auto i, auto acc) {
  if (i >= xa_air_v_nblks(bs)) {
    return al_reverse(acc);
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(bs, i));
    const auto a = xa_air_term_args(tm);
    return xa_be_leaf_st_ret_imms_b(
      bs,
      al_fx_add(i, int64_t{1}),
      [&]() -> AlVal {
        if (al_equal(al_str(xa_air_term_op(tm)), "ret") &&
          al_is_pair(a) &&
          al_is_pair(al_head(a)) &&
          al_eq(al_head(al_head(a)), al_sym("imm-i"))) {
          return al_cons(al_nth(int64_t{1}, al_head(a)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Round-2 interval-domain cases.
[[nodiscard]] AlVal xa_be_leaf_st_r2_iv_cases() {
  const auto top = xa_be_leaf_iv_top();
  const auto umax = xa_be_leaf_iv_umax();
  const auto np = xa_be_leaf_st_an(xa_be_leaf_st_ne_ptr_src(), sexp(al_cons("p", "tagged-56-ptr")));
  const auto ni = xa_be_leaf_st_an(xa_be_leaf_st_ne_int_src(), sexp(al_cons("x", "tagged-61-signed")));
  const auto ls = xa_be_leaf_st_an(xa_be_leaf_st_le_self_src(), sexp(al_cons("n", "tagged-61-signed")));
  const auto ns = xa_be_leaf_st_an(xa_be_leaf_st_nested_src(), sexp(al_cons("n", "tagged-61-signed")));
  const auto sl = xa_be_leaf_st_an(xa_be_leaf_st_sel32_src(), sexp(al_cons("x", "tagged-61-signed")));
  const auto mh = xa_be_leaf_iv_xfer(
    "l.umulh",
    top,
    top,
    sexp(al_sym("var"), "a"),
    sexp(al_sym("var"), "b"),
    "i64"
  );
  const auto mm = xa_be_leaf_iv_xfer(
    "l.umulh",
    xa_be_leaf_iv_const(int64_t{-1}),
    xa_be_leaf_iv_const(int64_t{-1}),
    sexp(al_sym("imm-i"), int64_t{-1}),
    sexp(al_sym("imm-i"), int64_t{-1}),
    "i64"
  );
  const auto rf = xa_be_leaf_iv_refine(
    "l.ne",
    xa_be_leaf_iv_norm(
      int64_t{0},
      int64_t{576460752303423480LL},
      int64_t{0},
      int64_t{576460752303423480LL},
      true
    ),
    xa_be_leaf_iv_norm(int64_t{-8}, int64_t{-8}, int64_t{0}, umax, true),
    true
  );
  const auto ru = xa_be_leaf_iv_refine(
    "l.ne",
    xa_be_leaf_iv_norm(int64_t{-1}, int64_t{10}, int64_t{0}, umax, nullptr),
    xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), umax, umax, nullptr),
    true
  );
  const auto ub = xa_be_leaf_st_unify(xa_be_leaf_st_umulh_src(), sexp(al_cons("x", "i64")), "i64");
  return al_list(
    al_list(
      "r2-ne-computed-neg-singleton-keeps-zero",
      xa_be_leaf_iv_lo(al_head(rf)),
      int64_t{0}
    ),
    al_list(
      "r2-ne-unsigned-singleton-strips-its-signed-word",
      al_list(xa_be_leaf_iv_lo(al_head(ru)), xa_be_leaf_iv_uhi(al_head(ru))),
      al_list(int64_t{0}, int64_t{10})
    ),
    al_list(
      "r2-ne-cptr-l-sub-neg-branch-undecided",
      xa_be_leaf_iv_decision(np, xa_be_leaf_iv_bidx(np, "no")),
      nullptr
    ),
    al_list(
      "r2-ne-cptr-zero-arm-reachable",
      xa_be_leaf_iv_reached_p(np, xa_be_leaf_iv_bidx(np, "z")),
      true
    ),
    al_list(
      "r2-ne-int-l-neg-branch-undecided",
      xa_be_leaf_iv_decision(ni, xa_be_leaf_iv_bidx(ni, "yes")),
      nullptr
    ),
    al_list(
      "r2-ne-int-zero-arm-reachable",
      xa_be_leaf_iv_reached_p(ni, xa_be_leaf_iv_bidx(ni, "z")),
      true
    ),
    al_list(
      "r2-umulh-top-top-s-full",
      al_list(xa_be_leaf_iv_lo(mh), xa_be_leaf_iv_hi(mh)),
      al_list(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax())
    ),
    al_list(
      "r2-umulh-top-top-u",
      al_list(xa_be_leaf_iv_ulo(mh), xa_be_leaf_iv_uhi(mh)),
      al_list(int64_t{0}, (umax - int64_t{1}))
    ),
    al_list(
      "r2-umulh-max-max-not-nonneg",
      al_list(xa_be_leaf_iv_lo(mm), xa_be_leaf_iv_uhi(mm)),
      al_list(xa_be_leaf_iv_smin(), (umax - int64_t{1}))
    ),
    al_list(
      "r2-umulh-small-bridges-to-s",
      xa_be_leaf_iv_hi(
        xa_be_leaf_iv_xfer(
          "l.umulh",
          xa_be_leaf_iv_norm(int64_t{0}, int64_t{3}, int64_t{0}, int64_t{3}, nullptr),
          xa_be_leaf_iv_norm(int64_t{0}, int64_t{5}, int64_t{0}, int64_t{5}, nullptr),
          sexp(al_sym("var"), "a"),
          sexp(al_sym("var"), "b"),
          "i64"
        )
      ),
      int64_t{0}
    ),
    al_list(
      "r2-umulh-negative-branch-replay-keeps-minus-2",
      (al_is_pair(ub) &&
        (!(al_is_null(al_member(int64_t{-2}, xa_be_leaf_st_ret_imms(al_nth(int64_t{1}, ub))))))),
      true
    ),
    al_list(
      "r2-le-self-not-a-loop-bound",
      al_get(al_get(al_get(ls, "loops"), xa_be_leaf_iv_bidx(ls, "h")), "f"),
      nullptr
    ),
    al_list(
      "r2-le-self-body-undecided",
      xa_be_leaf_iv_decision(ls, xa_be_leaf_iv_bidx(ls, "body")),
      nullptr
    ),
    al_list(
      "r2-le-self-step-reachable",
      xa_be_leaf_iv_reached_p(ls, xa_be_leaf_iv_bidx(ls, "step")),
      true
    ),
    al_list(
      "r2-nested-inner-body-reachable",
      xa_be_leaf_iv_reached_p(ns, xa_be_leaf_iv_bidx(ns, "ibody")),
      true
    ),
    al_list(
      "r2-nested-inner-header-undecided",
      xa_be_leaf_iv_decision(ns, xa_be_leaf_iv_bidx(ns, "ih")),
      nullptr
    ),
    al_list(
      "r2-nested-no-stale-ef",
      xa_be_leaf_iv_ef_stale(al_get(ns, "ef"), xa_be_leaf_iv_bidx(ns, "ih"), nullptr),
      nullptr
    ),
    al_list(
      "r2-chk-rejects-stale-bot-ef",
      xa_be_leaf_iv_chk_all(
        al_put(ns, "ef", al_put(al_get(ns, "ef"), al_cat(al_str(xa_be_leaf_iv_bidx(ns, "ih")), ":1"), al_sym("bot"))),
        al_get(ns, "rpo")
      ),
      nullptr
    ),
    al_list("r2-select-i32-top", xa_be_leaf_iv_top_p(xa_be_leaf_iv_base(sl, "s")), true)
  );
}

/// Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
/// in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
/// dominating `(l.gt sum 0)` guard) stays a positive control.
[[nodiscard]] AlVal xa_be_leaf_st_p4_head() {
  return al_list(
    "  (func p4c ((p val) (o val)) -> (val)",
    "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
    "    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
    "      (br mgk1 orok_3 orn_1))",
    "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
    "    (block ortr_4 () (attrs cold) (trap (sym type)))",
    "    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
    "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
    "    (block ortr_9 () (attrs cold) (trap (sym type)))",
    "    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
    "    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
    "    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
    "      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
    "    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
    "    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
    "      (br fpf18 ffp_15 ffcl_12))",
    "    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
    "    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))"
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_p4_tail() {
  return al_list(
    "    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
    "      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
    "      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
    "    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
    "    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
    "    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
    "      (br mgk36 orok_23 orn_21))",
    "    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
    "    (block ortr_24 () (attrs cold) (trap (sym type)))",
    "    (block orok_23 () (ret ffr_34))",
    "    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))"
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_p4c_src() {
  return xa_be_leaf_fx_mod(
    xa_append_fast(
      xa_be_leaf_st_p4_head(),
      xa_append_fast(
        al_list(
          "      (br fof22 okp ffcl_12))",
          "    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
          "    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))"
        ),
        xa_be_leaf_st_p4_tail()
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_p4_src() {
  return xa_be_leaf_fx_mod(
    xa_append_fast(
      xa_be_leaf_st_p4_head(),
      xa_append_fast(
        al_list(
          "      (br fof22 ffs_17 ffcl_12))",
          "    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))"
        ),
        xa_be_leaf_st_p4_tail()
      )
    )
  );
}

/// Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop.
[[nodiscard]] AlVal xa_be_leaf_st_eff_src(auto inst) {
  return al_cat("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))", " ", inst, " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))");
}

[[nodiscard]] AlVal xa_be_leaf_st_eff_insts() {
  return al_list(
    al_list("o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"),
    al_list("q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"),
    al_list("o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"),
    al_list("s", "l.sys", "(= (s i64) (l.sys getpid))")
  );
}

/// Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting.
[[nodiscard]] AlVal xa_be_leaf_st_eff_cases(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    const auto f = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(al_nth(int64_t{2}, x)), "");
    const auto ref = xa_be_leaf_rw_of_fn(f, sexp(al_cons("p", "c-ptr")), "i64");
    return xa_be_leaf_st_eff_cases(
      al_tail(xs),
      al_cons(al_list(
        al_cat("r2-replay-rejects-dropped-unused-", al_nth(int64_t{1}, x)),
        xa_be_leaf_ub_effects_ok_p(
          f,
          xa_be_leaf_st_drop_op(f, "entry", al_nth(int64_t{1}, x)),
          nullptr
        ),
        nullptr
      ), al_cons(al_list(
        al_cat("r2-r10-refuses-unused-", al_nth(int64_t{1}, x)),
        xa_be_leaf_rw_r10(ref, al_nth(int64_t{0}, x)),
        al_sym("fail")
      ), al_cons(al_list(
        al_cat("r2-effect-class-", al_nth(int64_t{1}, x)),
        xa_be_leaf_rw_effect_op_p(al_nth(int64_t{1}, x)),
        true
      ), acc)))
    );
  }
}

/// Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
/// call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
/// escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
[[nodiscard]] AlVal xa_be_leaf_st_r8_src(auto cold_body) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))", " (block cl () (attrs cold) ", cold_body, ") (block sink ((v val)) (ret v))))");
}

[[nodiscard]] AlVal xa_be_leaf_st_r8(auto cold_body) {
  return xa_be_leaf_rw_r8(
    xa_be_leaf_rw_of_fn(
      xa_be_leaf_st_fn(xa_be_leaf_st_r8_src(cold_body), ""),
      sexp(al_cons("x", "i64")),
      "i64"
    ),
    "cl"
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_r8_cases() {
  const auto box = "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))";
  const auto q = "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))";
  return al_list(
    al_list(
      "r2-r8-dead-boxing-accepted",
      al_eq(xa_be_leaf_st_r8(al_cat(box, " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")), al_sym("fail")),
      nullptr
    ),
    al_list(
      "r2-r8-trap-block-accepted",
      al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (trap (sym type))"), al_sym("fail")),
      nullptr
    ),
    al_list(
      "r2-r8-effect-after-call-declines",
      xa_be_leaf_st_r8(al_cat(q, " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
      al_sym("fail")
    ),
    al_list(
      "r2-r8-second-call-declines",
      xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
      al_sym("fail")
    ),
    al_list(
      "r2-r8-box-stored-as-value-declines",
      xa_be_leaf_st_r8(al_cat(box, " ", q, " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
      al_sym("fail")
    ),
    al_list(
      "r2-r8-box-escapes-terminator-declines",
      xa_be_leaf_st_r8(al_cat(box, " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
      al_sym("fail")
    ),
    al_list(
      "r2-r8-no-call-no-trap-declines",
      xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (jump ok)"),
      al_sym("fail")
    ),
    al_list(
      "r3-r8-pure-add-after-call-declines",
      xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
      al_sym("fail")
    ),
    al_list(
      "r3-r8-pure-after-call-then-jump-declines",
      xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
      al_sym("fail")
    ),
    al_list(
      "r3-r8-pure-before-terminal-call-accepted",
      al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)"), al_sym("fail")),
      nullptr
    ),
    al_list(
      "r3-r8-terminal-call-then-jump-accepted",
      al_eq(xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)"), al_sym("fail")),
      nullptr
    )
  );
}

/// Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
/// (ni + 1 AIR-L instructions in all).
[[nodiscard]] AlVal xa_be_leaf_st_chain_src(auto nb, auto ni) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", xa_be_leaf_st_dead_insts(ni, int64_t{0}, ""), ((nb > int64_t{1}) ? " (jump c1))" : " (= (r val) (h.const (i 1))) (ret r))"), xa_be_leaf_st_chain_blks(int64_t{1}, nb, ""), "))");
}

[[nodiscard]] AlVal xa_be_leaf_st_dead_insts(auto n, auto k, auto acc) {
  if (k >= n) {
    return acc;
  } else {
    return xa_be_leaf_st_dead_insts(
      n,
      al_fx_add(k, int64_t{1}),
      al_cat(acc, " (= (d", al_str(k), " i64) (l.add (i ", al_str(k), ") (i 1)))")
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_chain_blks(auto k, auto nb, auto acc) {
  if (k >= nb) {
    return acc;
  } else if (k == al_fx_sub(nb, int64_t{1})) {
    return al_cat(acc, " (block c", al_str(k), " () (= (r val) (h.const (i 1))) (ret r))");
  } else {
    return xa_be_leaf_st_chain_blks(
      al_fx_add(k, int64_t{1}),
      nb,
      al_cat(acc, " (block c", al_str(k), " () (jump c", al_str(al_fx_add(k, int64_t{1})), "))")
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_chain(auto nb, auto ni) {
  return xa_be_leaf_st_unify(xa_be_leaf_st_chain_src(nb, ni), sexp(al_cons("x", "i64")), "i64");
}

/// Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
/// `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
[[nodiscard]] AlVal xa_be_leaf_st_brchain_src(auto k) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (jump b0))", xa_be_leaf_st_brchain_blks(int64_t{0}, k, ""), "))");
}

[[nodiscard]] AlVal xa_be_leaf_st_brchain_blks(auto i, auto k, auto acc) {
  if (i >= k) {
    return al_cat(acc, " (block b", al_str(i), " () (ret x))");
  } else {
    return xa_be_leaf_st_brchain_blks(
      al_fx_add(i, int64_t{1}),
      k,
      al_cat(acc, " (block b", al_str(i), " () (= (c", al_str(i), " b1) (l.eq w (i ", al_str(al_fx_mul(al_fx_add(i, int64_t{1}), int64_t{8})), ")))", " (br c", al_str(i), " t", al_str(i), " b", al_str(al_fx_add(i, int64_t{1})), "))", " (block t", al_str(i), " () (= (r", al_str(i), " val) (h.const (i ", al_str(i), "))) (ret r", al_str(i), "))")
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_liveinst_src(auto n) {
  return al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))", xa_be_leaf_st_live_adds(int64_t{1}, n, ""), " (= (r val) (l.fix.word a", al_str(n), ")) (ret r))))");
}

[[nodiscard]] AlVal xa_be_leaf_st_live_adds(auto i, auto n, auto acc) {
  if (i > n) {
    return acc;
  } else {
    return xa_be_leaf_st_live_adds(
      al_fx_add(i, int64_t{1}),
      n,
      al_cat(acc, " (= (a", al_str(i), " i64) (l.add a", al_str(al_fx_sub(i, int64_t{1})), " (i 8)))")
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_size_cases() {
  const auto c96 = xa_be_leaf_st_chain(int64_t{96}, int64_t{0});
  const auto f385 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(int64_t{385}, int64_t{0}), "");
  const auto f769 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(int64_t{769}, int64_t{0}), "");
  const auto md_str_mod = al_tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))"));
  const auto md_str_fn = al_head(xa_air_mod_funcs(md_str_mod));
  const auto md_str_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_str_mod));
  const auto md_live_mod = al_tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))"));
  const auto md_live_fn = al_head(xa_air_mod_funcs(md_live_mod));
  const auto md_live_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_live_mod));
  const auto c512 = xa_be_leaf_st_chain(int64_t{512}, int64_t{0});
  const auto mref = [&]() -> AlVal {
    if (al_is_pair(c512)) {
      return xa_be_leaf_ub_replay(
        xa_be_leaf_rw_of_fn(
          xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(int64_t{512}, int64_t{0}), ""),
          sexp(al_cons("x", "i64")),
          "i64"
        ),
        al_nth(int64_t{2}, c512)
      );
    } else {
      return nullptr;
    }
  }();
  return al_list(
    al_list("r2-cap-96-blocks-accepted", al_is_pair(c96), true),
    al_list("w4c-cap-pre-512-blocks-collapses-accepted", al_is_pair(c512), true),
    al_list(
      "w4c-cap-pre-512-idx-clean",
      (al_is_map(mref) &&
        (xa_list_len(al_get(mref, "order")) == int64_t{1}) &&
        (al_len(al_get(mref, "pc")) == int64_t{0})),
      true
    ),
    al_list(
      "w4e-cap-pre-768-blocks-collapses-accepted",
      al_is_pair(xa_be_leaf_st_chain(int64_t{768}, int64_t{0})),
      true
    ),
    al_list(
      "w4e-cap-pre-769-blocks-declines",
      xa_be_leaf_st_chain(int64_t{769}, int64_t{0}),
      nullptr
    ),
    al_list(
      "w4e-cap-pre-4096-insts-dce-accepted",
      al_is_pair(xa_be_leaf_st_chain(int64_t{2}, int64_t{4095})),
      true
    ),
    al_list(
      "w4e-cap-pre-4097-insts-declines",
      xa_be_leaf_st_chain(int64_t{2}, int64_t{4096}),
      nullptr
    ),
    al_list(
      "w4d-cap-post-383-live-blocks-accepted",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_st_brchain_src(int64_t{191}),
        sexp(al_cons("x", "i64")),
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-cap-post-385-live-blocks-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_brchain_src(int64_t{192}),
        sexp(al_cons("x", "i64")),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4d-cap-post-3000-live-insts-accepted",
      al_is_pair(xa_be_leaf_st_unify(
        xa_be_leaf_st_liveinst_src(int64_t{3000}),
        sexp(al_cons("x", "i64")),
        "i64"
      )),
      true
    ),
    al_list(
      "w4d-cap-post-3073-live-insts-declines",
      xa_be_leaf_st_unify(
        xa_be_leaf_st_liveinst_src(int64_t{3073}),
        sexp(al_cons("x", "i64")),
        "i64"
      ),
      nullptr
    ),
    al_list(
      "w4c-r3-dead-nonbigint-data-accepted",
      al_is_pair(xa_be_leaf_unify_data(md_str_fn, sexp(al_cons("x", "i64")), "i64", md_str_md)),
      true
    ),
    al_list(
      "w4c-r3-live-nonbigint-data-declines",
      xa_be_leaf_unify_data(md_live_fn, sexp(al_cons("x", "i64")), "i64", md_live_md),
      nullptr
    ),
    al_list("r2-cap-size-ok-385-blocks", xa_be_leaf_ub_size_ok_p(f385), nullptr),
    al_list("w4e-cap-pre-size-ok-769-blocks", xa_be_leaf_ub_pre_size_ok_p(f769), nullptr),
    al_list(
      "r2-cap-validator-rejects-oversize-fn-pre",
      [&]() -> AlVal {
        if (al_is_pair(c96)) {
          return xa_be_leaf_ub_verify_fn(
            f769,
            al_nth(int64_t{1}, c96),
            sexp(al_cons("x", "i64")),
            "i64",
            al_nth(int64_t{2}, c96)
          );
        } else {
          return al_sym("no-clone");
        }
      }(),
      nullptr
    ),
    al_list(
      "w4c-cap-validator-rejects-oversize-lfn",
      [&]() -> AlVal {
        if (al_is_pair(c96)) {
          return xa_be_leaf_ub_verify_fn(
            xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(int64_t{96}, int64_t{0}), ""),
            f385,
            sexp(al_cons("x", "i64")),
            "i64",
            al_nth(int64_t{2}, c96)
          );
        } else {
          return al_sym("no-clone");
        }
      }(),
      nullptr
    ),
    al_list(
      "r2-cap-validator-accepts-96",
      [&]() -> AlVal {
        if (al_is_pair(c96)) {
          return xa_be_leaf_ub_verify_fn(
            xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(int64_t{96}, int64_t{0}), ""),
            al_nth(int64_t{1}, c96),
            sexp(al_cons("x", "i64")),
            "i64",
            al_nth(int64_t{2}, c96)
          );
        } else {
          return al_sym("no-clone");
        }
      }(),
      true
    )
  );
}

/// Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps.
[[nodiscard]] AlVal xa_be_leaf_st_alias_dag_blks(auto i, auto k, auto acc) {
  if (i >= k) {
    return al_cat(acc, " (block b", al_str(i), " () (ret x))");
  } else {
    return xa_be_leaf_st_alias_dag_blks(
      al_fx_add(i, int64_t{1}),
      k,
      al_cat(acc, " (block b", al_str(i), " () (= (w", al_str(i), " i64) (l.val.bits x)) (= (c", al_str(i), " b1) (l.eq w", al_str(i), " (i ", al_str(al_fx_mul(al_fx_add(i, int64_t{1}), int64_t{8})), ")))", " (br c", al_str(i), " t", al_str(i), " b", al_str(al_fx_add(i, int64_t{1})), "))", " (block t", al_str(i), " () (= (r", al_str(i), " val) (h.const (i ", al_str(i), "))) (ret r", al_str(i), "))")
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_scale_cases() {
  const auto dag_src = al_cat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))", xa_be_leaf_st_alias_dag_blks(int64_t{0}, int64_t{150}, ""), "))");
  const auto dag_fn = xa_be_leaf_st_fn(dag_src, "");
  const auto dag_an = xa_be_leaf_iv_analyze(
    dag_fn,
    al_put(AlMap{}, "x", xa_be_leaf_iv_seed("tagged-61-signed"))
  );
  const auto r6_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))";
  const auto r0 = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(r6_src, ""), sexp(al_cons("x", "i64")), "i64");
  const auto r1 = xa_be_leaf_ub_step(r0, sexp(int64_t{1}, al_sym("r6"), "t0"));
  const auto r2 = al_if(al_eq(r1, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_ub_step(r1, sexp(int64_t{1}, al_sym("r10"), "dead")); });
  const auto r3 = al_if(al_eq(r2, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_leaf_ub_step(r2, sexp(int64_t{1}, al_sym("r6"), "b1")); });
  return al_list(
    al_list(
      "iv-dependents-ck-301-lvalbits-dag-succeeds",
      ((!(al_eq(dag_an, al_sym("fail")))) && al_is_map(dag_an)),
      true
    ),
    al_list(
      "r6-an-cached-after-inplace-r6",
      ((!(al_eq(r1, al_sym("fail")))) && (!(al_is_null(al_get(r1, "r6-an"))))),
      true
    ),
    al_list(
      "r6-an-cleared-by-non-r6-step",
      ((!(al_eq(r2, al_sym("fail")))) && al_is_null(al_get(r2, "r6-an"))),
      true
    ),
    al_list(
      "r6-after-non-r6-step-reproves",
      ((!(al_eq(r3, al_sym("fail")))) && (!(al_is_null(al_get(r3, "r6-an"))))),
      true
    )
  );
}

/// Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection.
[[nodiscard]] AlVal xa_be_leaf_st_r735_cases() {
  const auto sc_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))";
  const auto sc_fn = xa_be_leaf_st_fn(sc_src, "");
  const auto sc_an = xa_be_leaf_iv_analyze(
    sc_fn,
    al_put(AlMap{}, "x", xa_be_leaf_iv_seed("tagged-61-signed"))
  );
  const auto sc_bi = al_if(al_eq(sc_an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_br_info(sc_an, int64_t{0}); });
  const auto r6_src = "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))";
  const auto r6_ref = xa_be_leaf_rw_of_fn(
    xa_be_leaf_st_fn(r6_src, ""),
    sexp(al_cons("p", "c-ptr"), al_cons("x", "i64")),
    "u32"
  );
  return al_list(
    al_list(
      "rf-map-same-key-bot-normalized",
      (al_is_pair(sc_bi) && al_eq(al_nth(int64_t{1}, sc_bi), al_sym("bot"))),
      true
    ),
    al_list(
      "rf-map-same-key-proves-false",
      (al_is_pair(sc_bi) && al_eq(al_nth(int64_t{0}, sc_bi), al_sym("false"))),
      true
    ),
    al_list(
      "r6-rejects-chk-bail-after-own-block-store",
      xa_be_leaf_rw_r6(r6_ref, "entry"),
      al_sym("fail")
    )
  );
}

/// Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
/// non-deleted head l.select; R5s aliased mutable subtag-104 vector).
[[nodiscard]] AlVal xa_be_leaf_st_w4e_rt_cases() {
  const auto md = xa_be_leaf_mod_data_pack(
    al_list(
      al_list("bg_u64max", "bigint", al_big_int("18446744073709551615")),
      al_list("bg_smin", "bigint", int64_t{-9223372036854775807LL-1})
    )
  );
  const auto p_fa = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))", "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))", "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))", "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))", "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))", "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))", "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const auto p_fc = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))", "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const auto p_rc = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))", "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))", "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))", "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))", "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))", "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))", "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))", "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))", "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))", "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const auto p_hs = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (s val) (l.select c0 u x)) (ret s))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const auto p_vm = al_cat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))", "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))", " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)", "  (= (v val) (l.load (type val) b (i 11))) (ret v))))");
  const auto p_nc4 = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))", "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  const auto p_ge = al_cat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))", "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))", "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))");
  return al_list(
    al_list(
      "w4e-rt-r5u64a-fake-head-arith-declines",
      xa_be_leaf_rw_r5u64a(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_fa, ""),
          sexp(al_cons("n", "int"), al_cons("x", "int")),
          "i64",
          xa_be_leaf_md_bigs(md)
        )
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-rt-r5u64a-fake-head-cmp-declines",
      xa_be_leaf_rw_r5u64a(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_fc, ""),
          sexp(al_cons("n", "int"), al_cons("x", "int")),
          "i64",
          xa_be_leaf_md_bigs(md)
        )
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
      xa_be_leaf_rw_r5u64a(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_nc4, ""),
          sexp(al_cons("n", "int"), al_cons("x", "int")),
          "i64",
          xa_be_leaf_md_bigs(md)
        )
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
      xa_be_leaf_rw_r5u64a(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_ge, ""),
          sexp(al_cons("n", "int"), al_cons("b", "int")),
          "i64",
          xa_be_leaf_md_bigs(md)
        )
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
      al_is_pair(xa_be_leaf_unify_data(
        xa_be_leaf_st_fn(p_rc, ""),
        sexp(al_cons("n", "int"), al_cons("m", "int"), al_cons("b", "int")),
        "i64",
        md
      )),
      true
    ),
    al_list(
      "w4e-rt-r5u64a-head-select-escape-declines",
      xa_be_leaf_rw_r5u64a(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_hs, ""),
          sexp(al_cons("n", "int"), al_cons("x", "int")),
          "i64",
          xa_be_leaf_md_bigs(md)
        )
      ),
      al_sym("fail")
    ),
    al_list(
      "w4e-rt-r5s-aliased-vec-mut-declines",
      xa_be_leaf_rw_r5s(
        xa_be_leaf_rw_of_fn_ex(
          xa_be_leaf_st_fn(p_vm, ""),
          sexp(al_cons("x", "int")),
          "i64",
          AlMap{}
        ),
        "p"
      ),
      al_sym("fail")
    )
  );
}

/// Round-2 rewrite / replay / admission cases.
[[nodiscard]] AlVal xa_be_leaf_st_r2_rw_cases() {
  const auto p4 = xa_be_leaf_st_unify(
    xa_be_leaf_st_p4_src(),
    sexp(al_cons("p", "c-ptr"), al_cons("o", "i32")),
    "int"
  );
  const auto p4c = xa_be_leaf_st_unify(
    xa_be_leaf_st_p4c_src(),
    sexp(al_cons("p", "c-ptr"), al_cons("o", "i32")),
    "int"
  );
  const auto xadd = xa_be_leaf_st_unify(
    xa_be_leaf_st_eff_src(al_nth(int64_t{2}, al_head(xa_be_leaf_st_eff_insts()))),
    sexp(al_cons("p", "c-ptr")),
    "i64"
  );
  return xa_append_fast(
    al_list(
      al_list(
        "r2-p4-dominating-sum-guard-r3",
        (al_is_pair(p4) &&
          (!(al_is_null(al_member("r3", xa_be_leaf_st_rules(al_nth(int64_t{2}, p4))))))),
        true
      ),
      al_list("r2-p4c-sibling-sum-declines", p4c, nullptr),
      al_list("r2-live-unused-xadd-declines", xadd, nullptr),
      al_list(
        "r2-effects-ok-identity",
        [&]() -> AlVal {
          const auto f = xa_be_leaf_st_fn(
            xa_be_leaf_st_eff_src(al_nth(int64_t{2}, al_head(xa_be_leaf_st_eff_insts()))),
            ""
          );
          return xa_be_leaf_ub_effects_ok_p(f, f, nullptr);
        }(),
        true
      ),
      al_list("r2-pure-op-whitelist-l-add", xa_be_leaf_rw_pure_op_p("l.add"), true),
      al_list("r2-unknown-op-effectful", xa_be_leaf_rw_effect_op_p("l.future.op"), true),
      al_list("r2-fp-op-effectful", xa_be_leaf_rw_effect_op_p("l.fadd"), true)
    ),
    xa_append_fast(
      xa_be_leaf_st_eff_cases(xa_be_leaf_st_eff_insts(), nullptr),
      xa_append_fast(
        xa_be_leaf_st_r8_cases(),
        xa_append_fast(
          xa_be_leaf_st_size_cases(),
          xa_append_fast(
            xa_be_leaf_st_scale_cases(),
            xa_append_fast(xa_be_leaf_st_r735_cases(), xa_be_leaf_st_w4e_rt_cases())
          )
        )
      )
    )
  );
}

/// All Part A and Part B self-tests: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_selftest_all() {
  const auto a = xa_be_leaf_iv_selftest();
  const auto b = xa_be_leaf_unify_selftest();
  const auto c = xa_be_leaf_replay_selftest();
  const auto d = xa_be_leaf_verify_selftest();
  const auto e = xa_be_leaf_backend_selftest();
  const auto f = xa_be_leaf_partc_selftest();
  return al_cat("OK iv=", a, " unify=", b, " replay=", c, " verify=", d, " backend=", e, " partc=", f);
}

