// [Alien pure view (cpp) | 70 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_leaf_idx_fn_map_ks(auto idx, auto ks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_has_calls_blks(auto blks, auto b, auto nb);
[[nodiscard]] AlVal xa_be_leaf_sp_has_calls_is(auto is, auto i, auto n);
[[nodiscard]] AlVal xa_be_leaf_sp_has_ret_blks(auto blks, auto b, auto nb);
[[nodiscard]] AlVal xa_be_leaf_sp_param_tys(auto ps, auto m);
[[nodiscard]] AlVal xa_be_leaf_sp_blk_tys(auto blks, auto b, auto nb, auto m);
[[nodiscard]] AlVal xa_be_leaf_sp_inst_tys(auto is, auto i, auto n, auto m);
[[nodiscard]] AlVal xa_be_leaf_sp_dst_tys(auto ds, auto m);
[[nodiscard]] AlVal xa_be_leaf_sp_dfs(auto stk, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo);
[[nodiscard]] AlVal xa_be_leaf_sp_dfs_inst(auto stk, auto fr, auto rest, auto blks, auto work, auto seen, auto rblks, auto sites, auto mr, auto cb, auto ci, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo);
[[nodiscard]] AlVal xa_be_leaf_sp_dfs_term(auto stk, auto fr, auto rest, auto blks, auto work, auto seen, auto rblks, auto sites, auto mr, auto cb, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo);
[[nodiscard]] AlVal xa_be_leaf_sp_size_dp(auto topo, auto sm, auto rm, auto bm_r, auto fm, auto bm, auto im);
[[nodiscard]] AlVal xa_be_leaf_sp_sum_sites(auto ss, auto bm, auto im, auto rm, auto nb, auto ni);
[[nodiscard]] AlVal xa_be_leaf_sp_fn_names(auto fn, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_blk_names(auto blks, auto b, auto nb, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_inst_names(auto is, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_ren_ops(auto os, auto pfx, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_clone_blks(auto blks, auto b, auto nb, auto pfx, auto join_blk, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_reach_rbs_loop(auto blks, auto b, auto nb, auto rblks, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_scan_blks(auto wl, auto smap, auto used, auto k, auto out, auto recs);
[[nodiscard]] AlVal xa_be_leaf_sp_build_fn(auto caller, auto rbs);
[[nodiscard]] AlVal xa_be_leaf_sp_mk_blks(auto rbs, auto i, auto acc);
[[nodiscard]] AlVal xa_be_leaf_sp_insts_eq_loop(auto iv, auto i, auto n, auto es);
[[nodiscard]] AlVal xa_be_leaf_sp_verify(auto caller, auto f, auto recs);
[[nodiscard]] AlVal xa_be_leaf_sp_verify_recs(auto recs, auto bm, auto rmap, auto pfxs, auto cseen);
[[nodiscard]] AlVal xa_be_leaf_sp_verify_cblks(auto cblks, auto b, auto nb, auto pfx, auto cont, auto bm, auto cseen);
[[nodiscard]] AlVal xa_be_leaf_sp_term_eq_p(auto ot, auto st, auto pfx, auto cont);
[[nodiscard]] AlVal xa_be_leaf_sp_verify_caller(auto caller, auto f, auto bm, auto rmap, auto cseen, auto nf);
[[nodiscard]] AlVal xa_be_leaf_sp_verify_cwalk(auto wl, auto vis, auto obm, auto bm, auto rmap, auto cseen, auto exp_, auto urecs, auto nf);
[[nodiscard]] AlVal xa_be_leaf_sp_verify_blk_chain(auto cn, auto cb, auto ois, auto otm, auto bm, auto rmap, auto exp_, auto urecs);
[[nodiscard]] AlVal xa_be_leaf_sp_enq_names(auto ns, auto wl, auto vis);
[[nodiscard]] AlVal xa_be_leaf_sp_topo_loop(auto topo, auto sm, auto bm_r, auto fm, auto used, auto k, auto smap);

/// Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`).
[[nodiscard]] AlVal xa_be_leaf_idx_fn_map(auto idx) {
  if (al_is_null(idx)) {
    return AlMap{};
  } else {
    return xa_be_leaf_idx_fn_map_ks(idx, al_map_keys(idx), AlMap{});
  }
}

[[nodiscard]] AlVal xa_be_leaf_idx_fn_map_ks(auto idx, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto hit = al_get(idx, al_head(ks));
    return xa_be_leaf_idx_fn_map_ks(
      idx,
      al_tail(ks),
      al_if((al_is_pair(hit) && (!al_is_null(al_head(hit)))), [&]() { return al_put(acc, al_str(xa_air_fn_name(al_head(hit))), al_head(hit)); }, [&]() { return acc; })
    );
  }
}

/// True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`).
[[nodiscard]] AlVal xa_be_leaf_sp_call_op_p(auto op) {
  return (al_equal(op, "call") || al_equal(op, "call.u"));
}

[[nodiscard]] AlVal xa_be_leaf_sp_tcall_op_p(auto op) {
  return (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
}

/// Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil.
[[nodiscard]] AlVal xa_be_leaf_sp_callee_name(auto args) {
  if (al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_eq(al_head(al_head(args)), al_sym("imm-sym"))) {
    return al_str(al_nth(int64_t{1}, al_head(args)));
  } else {
    return nullptr;
  }
}

/// Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`.
[[nodiscard]] AlVal xa_be_leaf_fn_has_calls_p(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_leaf_sp_has_calls_blks(blks, int64_t{0}, xa_air_v_nblks(blks));
}

[[nodiscard]] AlVal xa_be_leaf_sp_has_calls_blks(auto blks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto tm = xa_air_blk_term(blk);
    return al_or(
      xa_be_leaf_sp_tcall_op_p(al_str(xa_air_term_op(tm))),
      [&]() -> AlVal {
        return xa_be_leaf_sp_has_calls_is(
          xa_air_blk_insts(blk),
          int64_t{0},
          xa_air_v_ninsts(xa_air_blk_insts(blk))
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_leaf_sp_has_calls_blks(blks, al_fx_add(b, int64_t{1}), nb);
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_has_calls_is(auto is, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_sp_call_op_p(al_str(xa_air_inst_op(xa_air_v_inst_at(is, i)))))) {
    return true;
  } else {
    return xa_be_leaf_sp_has_calls_is(is, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when AIR function fn contains at least one `ret` terminator.
[[nodiscard]] AlVal xa_be_leaf_sp_has_ret_p(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_leaf_sp_has_ret_blks(blks, int64_t{0}, xa_air_v_nblks(blks));
}

[[nodiscard]] AlVal xa_be_leaf_sp_has_ret_blks(auto blks, auto b, auto nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_term_op(xa_air_blk_term(xa_air_v_blk_at(blks, b)))), "ret")) {
    return true;
  } else {
    return xa_be_leaf_sp_has_ret_blks(blks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Normalized numeric bitmask (0 when nil).
[[nodiscard]] AlVal xa_be_leaf_sp_mask(auto x) {
  if (al_is_int(x)) {
    return x;
  } else {
    return int64_t{0};
  }
}

/// Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts).
[[nodiscard]] AlVal xa_be_leaf_sp_val_tys(auto fn) {
  const auto m0 = xa_be_leaf_sp_param_tys(xa_air_fn_params(fn), AlMap{});
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_leaf_sp_blk_tys(blks, int64_t{0}, xa_air_v_nblks(blks), m0);
}

[[nodiscard]] AlVal xa_be_leaf_sp_param_tys(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xa_be_leaf_sp_param_tys(
      al_tail(ps),
      al_put(m, xa_air_v_param_name(al_head(ps)), al_str(xa_air_v_param_type(al_head(ps))))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_blk_tys(auto blks, auto b, auto nb, auto m) {
  if (b >= nb) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto m1 = xa_be_leaf_sp_param_tys(xa_air_blk_params(blk), m);
    const auto is = xa_air_blk_insts(blk);
    return xa_be_leaf_sp_blk_tys(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_leaf_sp_inst_tys(is, int64_t{0}, xa_air_v_ninsts(is), m1)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_inst_tys(auto is, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_leaf_sp_inst_tys(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_leaf_sp_dst_tys(xa_air_inst_dsts(xa_air_v_inst_at(is, i)), m)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dst_tys(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    return xa_be_leaf_sp_dst_tys(
      al_tail(ds),
      al_put(m, xa_air_v_dst_name(al_head(ds)), al_str(xa_air_v_dst_type(al_head(ds))))
    );
  }
}

/// AIR type string of operand o under val-type map vt, or "" when untyped/unsupported.
[[nodiscard]] AlVal xa_be_leaf_sp_op_ty(auto o, auto vt) {
  if (!al_is_pair(o)) {
    return "";
  } else if (al_eq(al_head(o), al_sym("var"))) {
    if (al_has(vt, al_nth(int64_t{1}, o))) {
      return al_get(vt, al_nth(int64_t{1}, o));
    } else {
      return "";
    }
  } else if (al_eq(al_head(o), al_sym("imm-i"))) {
    return "i64";
  } else if (al_eq(al_head(o), al_sym("imm-f"))) {
    return "f64";
  } else if (al_eq(al_head(o), al_sym("imm-nil")) || al_eq(al_head(o), al_sym("imm-t"))) {
    return "val";
  } else {
    return "";
  }
}

/// True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type.
[[nodiscard]] AlVal xa_be_leaf_sp_args_match_p(auto aops, auto cparams, auto vt) {
  if (al_is_null(aops) && al_is_null(cparams)) {
    return true;
  } else if (al_is_null(aops) || al_is_null(cparams)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_sp_op_ty(al_head(aops), vt), al_str(xa_air_v_param_type(al_head(cparams))))) {
    return xa_be_leaf_sp_args_match_p(al_tail(aops), al_tail(cparams), vt);
  } else {
    return nullptr;
  }
}

/// True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
/// single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
[[nodiscard]] AlVal xa_be_leaf_sp_ty_list(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_sp_ty_list(al_tail(rs), al_cons(al_str(al_head(rs)), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dsts_match_rets_p(auto ds, auto rs) {
  if (al_is_null(ds) && al_is_null(rs)) {
    return true;
  } else if (al_is_null(ds) || al_is_null(rs)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_v_dst_type(al_head(ds))), al_str(al_head(rs)))) {
    return xa_be_leaf_sp_dsts_match_rets_p(al_tail(ds), al_tail(rs));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dsts_params(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_sp_dsts_params(
      al_tail(ds),
      al_cons(al_list(xa_air_v_dst_name(al_head(ds)), xa_air_v_dst_type(al_head(ds)), nullptr), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_callee_ok_p(auto callee, auto root_caps, auto root_eff) {
  const auto at = xa_air_fn_attrs(callee);
  const auto cc = xa_be_leaf_sp_mask(xa_air_fn_caps(callee));
  const auto ce = xa_be_leaf_sp_mask(xa_air_fn_effects(callee));
  const auto rs = xa_air_fn_rets(callee);
  const auto blks = xa_air_fn_blocks(callee);
  return (al_is_pair(rs) &&
    (xa_air_v_nblks(blks) > int64_t{0}) &&
    al_equal(xa_be_x64_leaf_names(xa_air_fn_params(callee), nullptr), xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0})), nullptr)) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "privileged")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "noguard")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "var-results")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))) &&
    ((cc & root_caps) == cc) &&
    ((ce & root_eff) == ce));
}

/// Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil.
[[nodiscard]] AlVal xa_be_leaf_sp_call_callee(auto ins, auto fm, auto vt, auto rc, auto re) {
  const auto as = xa_air_inst_args(ins);
  const auto ds = xa_air_inst_dsts(ins);
  const auto cn = xa_be_leaf_sp_callee_name(as);
  const auto cfn = al_if((al_truthy(cn) && al_has(fm, cn)), [&]() { return al_get(fm, cn); }, [&]() { return nullptr; });
  if (al_truthy(cfn) &&
    al_is_pair(ds) &&
    al_truthy(xa_be_leaf_sp_callee_ok_p(cfn, rc, re)) &&
    al_truthy(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(cfn))) &&
    al_truthy(xa_be_leaf_sp_args_match_p(al_tail(as), xa_air_fn_params(cfn), vt))) {
    return cn;
  } else {
    return nullptr;
  }
}

/// Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil.
[[nodiscard]] AlVal xa_be_leaf_sp_tcall_callee(auto tm, auto fm, auto vt, auto rtys, auto rc, auto re) {
  const auto as = xa_air_term_args(tm);
  const auto cn = xa_be_leaf_sp_callee_name(as);
  const auto cfn = al_if((al_truthy(cn) && al_has(fm, cn)), [&]() { return al_get(fm, cn); }, [&]() { return nullptr; });
  if (al_truthy(cfn) &&
    al_is_null(xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard")) &&
    al_truthy(xa_be_leaf_sp_callee_ok_p(cfn, rc, re)) &&
    al_equal(xa_be_leaf_sp_ty_list(xa_air_fn_rets(cfn), nullptr), rtys) &&
    al_truthy(xa_be_leaf_sp_args_match_p(al_tail(as), xa_air_fn_params(cfn), vt))) {
    return cn;
  } else {
    return nullptr;
  }
}

/// Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
/// for function nm, or 'fail when its signature or block table is malformed.
[[nodiscard]] AlVal xa_be_leaf_sp_mk_frame(auto nm, auto fn) {
  const auto frets = xa_air_fn_rets(fn);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto bidx = al_if((al_is_pair(frets) && (nb > int64_t{0})), [&]() { return xa_be_leaf_iv_cfg_names(blks, int64_t{0}, nb, AlMap{}); }, [&]() { return al_sym("fail"); });
  if (al_eq(bidx, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    return std::vector<AlVal>{
      nm,
      fn,
      blks,
      bidx,
      xa_be_leaf_sp_val_tys(fn),
      xa_be_leaf_sp_ty_list(frets, nullptr),
      al_list(int64_t{0}),
      al_put(AlMap{}, int64_t{0}, true),
      AlMap{},
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
    };
  }
}

/// Clone frame fr with updated mutable scan fields.
[[nodiscard]] AlVal xa_be_leaf_sp_fr_set(auto fr, auto work, auto seen, auto rblks, auto sites, auto mr, auto cb, auto ci) {
  return std::vector<AlVal>{
    al_at_c<0>(fr),
    al_at_c<1>(fr),
    al_at_c<2>(fr),
    al_at_c<3>(fr),
    al_at_c<4>(fr),
    al_at_c<5>(fr),
    work,
    seen,
    rblks,
    sites,
    mr,
    cb,
    ci,
  };
}

/// Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target.
[[nodiscard]] AlVal xa_be_leaf_sp_enq_refs(auto rs, auto bidx, auto work, auto seen) {
  if (al_is_null(rs)) {
    return al_cons(work, seen);
  } else if (!(al_has(bidx, al_nth(int64_t{1}, al_head(rs))))) {
    return al_sym("fail");
  } else {
    const auto idx = al_get(bidx, al_nth(int64_t{1}, al_head(rs)));
    if (al_has(seen, idx)) {
      return xa_be_leaf_sp_enq_refs(al_tail(rs), bidx, work, seen);
    } else {
      return xa_be_leaf_sp_enq_refs(al_tail(rs), bidx, al_cons(idx, work), al_put(seen, idx, true));
    }
  }
}

/// Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
/// returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
/// `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
/// off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
[[nodiscard]] AlVal xa_be_leaf_sp_dag(auto root_fn, auto fn_map) {
  const auto rnm = al_str(xa_air_fn_name(root_fn));
  const auto rrets = xa_air_fn_rets(root_fn);
  const auto rc = xa_be_leaf_sp_mask(xa_air_fn_caps(root_fn));
  const auto re = xa_be_leaf_sp_mask(xa_air_fn_effects(root_fn));
  const auto fm1 = al_put(fn_map, rnm, root_fn);
  const auto fr0 = al_if((al_is_pair(rrets) && al_is_null(al_tail(rrets))), [&]() { return xa_be_leaf_sp_mk_frame(rnm, root_fn); }, [&]() { return al_sym("fail"); });
  if (al_eq(fr0, al_sym("fail"))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_sp_dfs(
      al_list(fr0),
      fm1,
      rc,
      re,
      al_put(AlMap{}, rnm, true),
      AlMap{},
      AlMap{},
      AlMap{},
      AlMap{},
      nullptr
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dfs(auto stk, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo) {
  if (al_is_null(stk)) {
    return al_list(al_reverse(topo), sm, rm, bm_r);
  } else {
    const auto fr = al_head(stk);
    const auto rest = al_tail(stk);
    const auto nm = al_at_c<0>(fr);
    const auto blks = al_at_c<2>(fr);
    const auto work = al_at_c<6>(fr);
    const auto seen = al_at_c<7>(fr);
    const auto rblks = al_at_c<8>(fr);
    const auto sites = al_at_c<9>(fr);
    const auto mr = al_at_c<10>(fr);
    const auto cb = al_at_c<11>(fr);
    const auto ci = al_at_c<12>(fr);
    if (al_is_null(cb)) {
      if (al_is_null(work)) {
        return xa_be_leaf_sp_dfs(
          rest,
          fm,
          rc,
          re,
          al_del(grey, nm),
          al_put(black, nm, true),
          al_put(sm, nm, al_reverse(sites)),
          al_put(rm, nm, mr),
          al_put(bm_r, nm, rblks),
          al_cons(nm, topo)
        );
      } else {
        return xa_be_leaf_sp_dfs(
          al_cons(xa_be_leaf_sp_fr_set(
            fr,
            al_tail(work),
            seen,
            rblks,
            sites,
            mr,
            al_head(work),
            int64_t{0}
          ), rest),
          fm,
          rc,
          re,
          grey,
          black,
          sm,
          rm,
          bm_r,
          topo
        );
      }
    } else if (ci >= int64_t{0}) {
      return xa_be_leaf_sp_dfs_inst(
        stk,
        fr,
        rest,
        blks,
        work,
        seen,
        rblks,
        sites,
        mr,
        cb,
        ci,
        fm,
        rc,
        re,
        grey,
        black,
        sm,
        rm,
        bm_r,
        topo
      );
    } else {
      return xa_be_leaf_sp_dfs_term(
        stk,
        fr,
        rest,
        blks,
        work,
        seen,
        rblks,
        sites,
        mr,
        cb,
        fm,
        rc,
        re,
        grey,
        black,
        sm,
        rm,
        bm_r,
        topo
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dfs_inst(auto stk, auto fr, auto rest, auto blks, auto work, auto seen, auto rblks, auto sites, auto mr, auto cb, auto ci, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo) {
  const auto is = xa_air_blk_insts(xa_air_v_blk_at(blks, cb));
  const auto n = xa_air_v_ninsts(is);
  if (ci >= n) {
    return xa_be_leaf_sp_dfs(
      al_cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, int64_t{-1}), rest),
      fm,
      rc,
      re,
      grey,
      black,
      sm,
      rm,
      bm_r,
      topo
    );
  } else {
    const auto ins = xa_air_v_inst_at(is, ci);
    const auto op = al_str(xa_air_inst_op(ins));
    if (!al_truthy(xa_be_leaf_sp_call_op_p(op))) {
      return xa_be_leaf_sp_dfs(
        al_cons(xa_be_leaf_sp_fr_set(fr, work, seen, rblks, sites, mr, cb, al_fx_add(ci, int64_t{1})), rest),
        fm,
        rc,
        re,
        grey,
        black,
        sm,
        rm,
        bm_r,
        topo
      );
    } else {
      const auto cn = xa_be_leaf_sp_call_callee(ins, fm, al_at_c<4>(fr), rc, re);
      if (al_is_null(cn) || al_has(grey, cn)) {
        return al_sym("fail");
      } else if (!(al_has(black, cn))) {
        const auto nfr = xa_be_leaf_sp_mk_frame(cn, al_get(fm, cn));
        if (al_eq(nfr, al_sym("fail"))) {
          return al_sym("fail");
        } else {
          return xa_be_leaf_sp_dfs(
            al_cons(nfr, stk),
            fm,
            rc,
            re,
            al_put(grey, cn, true),
            black,
            sm,
            rm,
            bm_r,
            topo
          );
        }
      } else if (al_truthy(al_get(rm, cn))) {
        return xa_be_leaf_sp_dfs(
          al_cons(xa_be_leaf_sp_fr_set(
            fr,
            work,
            seen,
            rblks,
            al_cons(al_cons(al_sym("call"), cn), sites),
            mr,
            cb,
            al_fx_add(ci, int64_t{1})
          ), rest),
          fm,
          rc,
          re,
          grey,
          black,
          sm,
          rm,
          bm_r,
          topo
        );
      } else {
        return xa_be_leaf_sp_dfs(
          al_cons(xa_be_leaf_sp_fr_set(
            fr,
            work,
            seen,
            al_put(rblks, cb, al_cons(al_sym("cut"), ci)),
            al_cons(al_cons(al_sym("call"), cn), sites),
            mr,
            nullptr,
            int64_t{0}
          ), rest),
          fm,
          rc,
          re,
          grey,
          black,
          sm,
          rm,
          bm_r,
          topo
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_dfs_term(auto stk, auto fr, auto rest, auto blks, auto work, auto seen, auto rblks, auto sites, auto mr, auto cb, auto fm, auto rc, auto re, auto grey, auto black, auto sm, auto rm, auto bm_r, auto topo) {
  const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, cb));
  const auto op = al_str(xa_air_term_op(tm));
  if (al_truthy(xa_be_leaf_sp_tcall_op_p(op))) {
    const auto cn = xa_be_leaf_sp_tcall_callee(tm, fm, al_at_c<4>(fr), al_at_c<5>(fr), rc, re);
    if (al_is_null(cn) || al_has(grey, cn)) {
      return al_sym("fail");
    } else if (!(al_has(black, cn))) {
      const auto nfr = xa_be_leaf_sp_mk_frame(cn, al_get(fm, cn));
      if (al_eq(nfr, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_sp_dfs(
          al_cons(nfr, stk),
          fm,
          rc,
          re,
          al_put(grey, cn, true),
          black,
          sm,
          rm,
          bm_r,
          topo
        );
      }
    } else {
      return xa_be_leaf_sp_dfs(
        al_cons(xa_be_leaf_sp_fr_set(
          fr,
          work,
          seen,
          al_put(rblks, cb, al_sym("full")),
          al_cons(al_cons(al_sym("tail"), cn), sites),
          al_or(mr, [&]() -> AlVal { return al_get(rm, cn); }),
          nullptr,
          int64_t{0}
        ), rest),
        fm,
        rc,
        re,
        grey,
        black,
        sm,
        rm,
        bm_r,
        topo
      );
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp("tailcall.clo", "tailcall.rt", "h.catch-ret")))) {
    return al_sym("fail");
  } else if (al_equal(op, "ret")) {
    return xa_be_leaf_sp_dfs(
      al_cons(xa_be_leaf_sp_fr_set(
        fr,
        work,
        seen,
        al_put(rblks, cb, al_sym("full")),
        sites,
        true,
        nullptr,
        int64_t{0}
      ), rest),
      fm,
      rc,
      re,
      grey,
      black,
      sm,
      rm,
      bm_r,
      topo
    );
  } else {
    const auto enq = xa_be_leaf_sp_enq_refs(xa_be_leaf_iv_term_refs(tm), al_at_c<3>(fr), work, seen);
    if (al_eq(enq, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_sp_dfs(
        al_cons(xa_be_leaf_sp_fr_set(
          fr,
          al_head(enq),
          al_tail(enq),
          al_put(rblks, cb, al_sym("full")),
          sites,
          mr,
          nullptr,
          int64_t{0}
        ), rest),
        fm,
        rc,
        re,
        grey,
        black,
        sm,
        rm,
        bm_r,
        topo
      );
    }
  }
}

/// Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`).
[[nodiscard]] AlVal xa_be_leaf_sp_reach_counts(auto blks, auto b, auto nb, auto rblks, auto nb0, auto ni0) {
  if (b >= nb) {
    return al_cons(nb0, ni0);
  } else if (!(al_has(rblks, b))) {
    return xa_be_leaf_sp_reach_counts(blks, al_fx_add(b, int64_t{1}), nb, rblks, nb0, ni0);
  } else {
    const auto st = al_get(rblks, b);
    const auto cnt = al_if(al_eq(st, al_sym("full")), [&]() { return xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, b))); }, [&]() { return al_fx_add(al_tail(st), int64_t{1}); });
    return xa_be_leaf_sp_reach_counts(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      rblks,
      al_fx_add(nb0, int64_t{1}),
      al_fx_add(ni0, cnt)
    );
  }
}

/// Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
/// exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
/// stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
/// (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
[[nodiscard]] AlVal xa_be_leaf_sp_size_ok_p(auto topo, auto sm, auto rm, auto bm_r, auto fm) {
  return xa_be_leaf_sp_size_dp(topo, sm, rm, bm_r, fm, AlMap{}, AlMap{});
}

[[nodiscard]] AlVal xa_be_leaf_sp_size_dp(auto topo, auto sm, auto rm, auto bm_r, auto fm, auto bm, auto im) {
  if (al_is_null(topo)) {
    return true;
  } else {
    const auto nm = al_head(topo);
    const auto fn = al_get(fm, nm);
    const auto blks = xa_air_fn_blocks(fn);
    const auto rc = xa_be_leaf_sp_reach_counts(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      al_get(bm_r, nm),
      int64_t{0},
      int64_t{0}
    );
    const auto tot = xa_be_leaf_sp_sum_sites(al_get(sm, nm), bm, im, rm, al_head(rc), al_tail(rc));
    if ((al_head(tot) > xa_be_leaf_ub_pre_max_blks()) ||
      (al_tail(tot) > xa_be_leaf_ub_pre_max_insts())) {
      return nullptr;
    } else {
      return xa_be_leaf_sp_size_dp(
        al_tail(topo),
        sm,
        rm,
        bm_r,
        fm,
        al_put(bm, nm, al_head(tot)),
        al_put(im, nm, al_tail(tot))
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_sum_sites(auto ss, auto bm, auto im, auto rm, auto nb, auto ni) {
  if (al_is_null(ss)) {
    return al_cons(nb, ni);
  } else {
    const auto k = al_head(al_head(ss));
    const auto cn = al_tail(al_head(ss));
    const auto cb = al_get(bm, cn);
    const auto ci = al_get(im, cn);
    const auto chr = al_get(rm, cn);
    if (al_eq(k, al_sym("call"))) {
      return xa_be_leaf_sp_sum_sites(
        al_tail(ss),
        bm,
        im,
        rm,
        al_fx_add(nb, al_fx_add(cb, (al_truthy(chr) ? int64_t{1} : int64_t{0}))),
        al_fx_add(al_fx_sub(ni, int64_t{1}), ci)
      );
    } else {
      return xa_be_leaf_sp_sum_sites(al_tail(ss), bm, im, rm, al_fx_add(nb, cb), al_fx_add(ni, ci));
    }
  }
}

/// Collect all existing block names and SSA names across every function in topo.
[[nodiscard]] AlVal xa_be_leaf_sp_all_names(auto topo, auto fm, auto acc) {
  if (al_is_null(topo)) {
    return acc;
  } else {
    return xa_be_leaf_sp_all_names(
      al_tail(topo),
      fm,
      xa_be_leaf_sp_fn_names(al_get(fm, al_head(topo)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_fn_names(auto fn, auto acc) {
  const auto a1 = xa_rev_prepend(xa_be_x64_leaf_names(xa_air_fn_params(fn), nullptr), acc);
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_leaf_sp_blk_names(blks, int64_t{0}, xa_air_v_nblks(blks), a1);
}

[[nodiscard]] AlVal xa_be_leaf_sp_blk_names(auto blks, auto b, auto nb, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto a1 = al_cons(xa_air_blk_name(blk), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_blk_params(blk), nullptr), acc));
    const auto is = xa_air_blk_insts(blk);
    return xa_be_leaf_sp_blk_names(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_be_leaf_sp_inst_names(is, int64_t{0}, xa_air_v_ninsts(is), a1)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_inst_names(auto is, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_leaf_sp_inst_names(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      xa_rev_prepend(
        xa_be_x64_leaf_names(xa_air_inst_dsts(xa_air_v_inst_at(is, i)), nullptr),
        acc
      )
    );
  }
}

/// True when no name of names starts with prefix pfx.
[[nodiscard]] AlVal xa_be_leaf_sp_pfx_free_p(auto pfx, auto names) {
  if (al_is_null(names)) {
    return true;
  } else if (al_is_str(al_head(names)) &&
    (al_len(al_head(names)) >= al_len(pfx)) &&
    al_string_eq_at(al_head(names), int64_t{0}, pfx)) {
    return nullptr;
  } else {
    return xa_be_leaf_sp_pfx_free_p(pfx, al_tail(names));
  }
}

/// Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
/// counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
[[nodiscard]] AlVal xa_be_leaf_sp_next_pfx(auto k, auto used) {
  const auto pfx = al_cat("_li", al_str(k), "_");
  const auto jpfx = al_cat("_lj", al_str(k), "_");
  if (al_truthy(xa_be_leaf_sp_pfx_free_p(pfx, used)) &&
    al_truthy(xa_be_leaf_sp_pfx_free_p(jpfx, used))) {
    return al_list(pfx, al_cat(jpfx, "join"), al_fx_add(k, int64_t{1}));
  } else {
    return xa_be_leaf_sp_next_pfx(al_fx_add(k, int64_t{1}), used);
  }
}

/// Rename a `blk-ref` operand with prefix pfx.
[[nodiscard]] AlVal xa_be_leaf_sp_ren_bref(auto o, auto pfx) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("blk-ref"))) {
    return al_list(
      al_sym("blk-ref"),
      al_cat(pfx, al_nth(int64_t{1}, o)),
      xa_be_leaf_sp_ren_ops(al_nth(int64_t{2}, o), pfx, nullptr)
    );
  } else {
    return o;
  }
}

/// Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
/// immediates, symbols, types, facts, and data labels verbatim).
[[nodiscard]] AlVal xa_be_leaf_sp_ren_op(auto o, auto pfx) {
  if (!al_is_pair(o)) {
    return o;
  } else if (al_eq(al_head(o), al_sym("var"))) {
    return al_list(al_sym("var"), al_cat(pfx, al_nth(int64_t{1}, o)));
  } else if (al_eq(al_head(o), al_sym("blk-ref"))) {
    return xa_be_leaf_sp_ren_bref(o, pfx);
  } else if (al_eq(al_head(o), al_sym("sw-arm"))) {
    return al_list(
      al_sym("sw-arm"),
      al_nth(int64_t{1}, o),
      xa_be_leaf_sp_ren_bref(al_nth(int64_t{2}, o), pfx)
    );
  } else {
    return o;
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_ren_ops(auto os, auto pfx, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_sp_ren_ops(
      al_tail(os),
      pfx,
      al_cons(xa_be_leaf_sp_ren_op(al_head(os), pfx), acc)
    );
  }
}

/// Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts).
[[nodiscard]] AlVal xa_be_leaf_sp_ren_params(auto ps, auto pfx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_sp_ren_params(
      al_tail(ps),
      pfx,
      al_cons(al_list(
        al_cat(pfx, xa_air_v_param_name(al_head(ps))),
        xa_air_v_param_type(al_head(ps)),
        nullptr
      ), acc)
    );
  }
}

/// Rename instruction destinations with prefix pfx.
[[nodiscard]] AlVal xa_be_leaf_sp_ren_dsts(auto ds, auto pfx, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_sp_ren_dsts(
      al_tail(ds),
      pfx,
      al_cons(al_list(al_cat(pfx, xa_air_v_dst_name(al_head(ds))), xa_air_v_dst_type(al_head(ds))), acc)
    );
  }
}

/// Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs).
[[nodiscard]] AlVal xa_be_leaf_sp_ren_insts(auto is, auto i, auto n, auto pfx, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    return xa_be_leaf_sp_ren_insts(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      pfx,
      al_cons(xa_air_mk_inst(
        xa_be_leaf_sp_ren_dsts(xa_air_inst_dsts(ins), pfx, nullptr),
        xa_air_inst_op(ins),
        xa_be_leaf_sp_ren_ops(xa_air_inst_args(ins), pfx, nullptr),
        nullptr,
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      ), acc)
    );
  }
}

/// Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
/// `(jump join-blk (rename v))`.
[[nodiscard]] AlVal xa_be_leaf_sp_ren_term(auto tm, auto pfx, auto join_blk) {
  const auto op = al_str(xa_air_term_op(tm));
  const auto ta = xa_air_term_args(tm);
  if (al_is_str(join_blk) && al_equal(op, "ret")) {
    return xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), join_blk, xa_be_leaf_sp_ren_ops(ta, pfx, nullptr))),
      xa_air_term_src(tm),
      nullptr
    );
  } else {
    return xa_air_mk_term(
      xa_air_term_op(tm),
      xa_be_leaf_sp_ren_ops(ta, pfx, nullptr),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    );
  }
}

/// Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
/// tail splice, string for non-tail splice).
[[nodiscard]] AlVal xa_be_leaf_sp_clone_callee(auto callee, auto pfx, auto join_blk) {
  const auto blks = xa_air_fn_blocks(callee);
  return xa_be_leaf_sp_clone_blks(blks, int64_t{0}, xa_air_v_nblks(blks), pfx, join_blk, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_sp_clone_blks(auto blks, auto b, auto nb, auto pfx, auto join_blk, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto is = xa_air_blk_insts(blk);
    return xa_be_leaf_sp_clone_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      pfx,
      join_blk,
      al_cons(xa_be_leaf_rb_mk(
        al_cat(pfx, xa_air_blk_name(blk)),
        xa_be_leaf_sp_ren_params(xa_air_blk_params(blk), pfx, nullptr),
        xa_be_leaf_sp_ren_insts(is, int64_t{0}, xa_air_v_ninsts(is), pfx, nullptr),
        xa_be_leaf_sp_ren_term(xa_air_blk_term(blk), pfx, join_blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil.
[[nodiscard]] AlVal xa_be_leaf_sp_split_call(auto is, auto pre) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_sp_call_op_p(al_str(xa_air_inst_op(al_head(is)))))) {
    return al_list(al_reverse(pre), al_head(is), al_tail(is));
  } else {
    return xa_be_leaf_sp_split_call(al_tail(is), al_cons(al_head(is), pre));
  }
}

/// Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
/// truncating any block cut by a non-returning call right after that call instruction.
[[nodiscard]] AlVal xa_be_leaf_sp_reach_rbs_of(auto fn, auto rblks) {
  const auto blks = xa_air_fn_blocks(fn);
  return xa_be_leaf_sp_reach_rbs_loop(blks, int64_t{0}, xa_air_v_nblks(blks), rblks, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_sp_reach_rbs_loop(auto blks, auto b, auto nb, auto rblks, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else if (!(al_has(rblks, b))) {
    return xa_be_leaf_sp_reach_rbs_loop(blks, al_fx_add(b, int64_t{1}), nb, rblks, acc);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto st = al_get(rblks, b);
    const auto lim = al_if(al_eq(st, al_sym("full")), [&]() { return xa_air_v_ninsts(is); }, [&]() { return al_fx_add(al_tail(st), int64_t{1}); });
    return xa_be_leaf_sp_reach_rbs_loop(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      rblks,
      al_cons(xa_be_leaf_rb_mk(
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_be_leaf_rw_insts_list(is, int64_t{0}, lim, nullptr),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ), acc)
    );
  }
}

/// Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
/// `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
[[nodiscard]] AlVal xa_be_leaf_sp_inline_fn(auto caller, auto rblks, auto smap, auto used, auto k) {
  const auto res = xa_be_leaf_sp_scan_blks(
    xa_be_leaf_sp_reach_rbs_of(caller, rblks),
    smap,
    used,
    k,
    nullptr,
    nullptr
  );
  const auto f1 = xa_be_leaf_sp_build_fn(caller, al_nth(int64_t{0}, res));
  if (al_truthy(xa_be_leaf_sp_verify(caller, f1, al_nth(int64_t{2}, res)))) {
    return al_list(f1, al_nth(int64_t{1}, res), al_nth(int64_t{2}, res));
  } else {
    return al_sym("fail");
  }
}

/// Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
/// one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
[[nodiscard]] AlVal xa_be_leaf_sp_scan_blks(auto wl, auto smap, auto used, auto k, auto out, auto recs) {
  if (al_is_null(wl)) {
    return al_list(al_reverse(out), k, al_reverse(recs));
  } else {
    const auto b = al_head(wl);
    const auto rest = al_tail(wl);
    const auto sp = xa_be_leaf_sp_split_call(xa_be_leaf_rb_insts(b), nullptr);
    if (!al_is_null(sp)) {
      const auto ci = al_nth(int64_t{1}, sp);
      const auto as = xa_air_inst_args(ci);
      const auto ds = xa_air_inst_dsts(ci);
      const auto cn = xa_be_leaf_sp_callee_name(as);
      const auto cfn = al_get(smap, cn);
      const auto e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), int64_t{0}));
      const auto pk = xa_be_leaf_sp_next_pfx(k, used);
      const auto pfx = al_nth(int64_t{0}, pk);
      const auto k1 = al_nth(int64_t{2}, pk);
      const auto hr = xa_be_leaf_sp_has_ret_p(cfn);
      const auto jn = al_if(al_truthy(hr), [&]() { return al_nth(int64_t{1}, pk); }, [&]() { return nullptr; });
      const auto top = xa_be_leaf_rb_mk(
        xa_be_leaf_rb_name(b),
        xa_be_leaf_rb_params(b),
        al_nth(int64_t{0}, sp),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_cat(pfx, e0), al_tail(as))),
          xa_air_inst_src(ci),
          nullptr
        ),
        xa_be_leaf_rb_attrs(b)
      );
      const auto cln = xa_be_leaf_sp_clone_callee(cfn, pfx, jn);
      const auto jb = [&]() -> AlVal {
        if (al_truthy(hr)) {
          return xa_be_leaf_rb_mk(
            jn,
            xa_be_leaf_sp_dsts_params(ds, nullptr),
            al_nth(int64_t{2}, sp),
            xa_be_leaf_rb_term(b),
            al_if(al_truthy(xa_be_leaf_rw_cold_p(b)), [&]() { return al_list("cold"); }, [&]() { return nullptr; })
          );
        } else {
          return nullptr;
        }
      }();
      const auto rec = al_list(
        pfx,
        cfn,
        xa_be_leaf_rb_name(b),
        al_tail(as),
        al_if(al_truthy(hr), [&]() { return jn; }, [&]() { return al_sym("no-ret"); })
      );
      return xa_be_leaf_sp_scan_blks(
        al_if(al_truthy(hr), [&]() { return al_cons(jb, rest); }, [&]() { return rest; }),
        smap,
        used,
        k1,
        xa_rev_prepend(cln, al_cons(top, out)),
        al_cons(rec, recs)
      );
    } else if (al_truthy(xa_be_leaf_sp_tcall_op_p(xa_be_leaf_rw_top(b)))) {
      const auto tm = xa_be_leaf_rb_term(b);
      const auto as = xa_air_term_args(tm);
      const auto cn = xa_be_leaf_sp_callee_name(as);
      const auto cfn = al_get(smap, cn);
      const auto e0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(cfn), int64_t{0}));
      const auto pk = xa_be_leaf_sp_next_pfx(k, used);
      const auto pfx = al_nth(int64_t{0}, pk);
      const auto k1 = al_nth(int64_t{2}, pk);
      const auto top = xa_be_leaf_rb_mk(
        xa_be_leaf_rb_name(b),
        xa_be_leaf_rb_params(b),
        xa_be_leaf_rb_insts(b),
        xa_air_mk_term(
          "jump",
          al_list(al_list(al_sym("blk-ref"), al_cat(pfx, e0), al_tail(as))),
          xa_air_term_src(tm),
          nullptr
        ),
        xa_be_leaf_rb_attrs(b)
      );
      const auto cln = xa_be_leaf_sp_clone_callee(cfn, pfx, nullptr);
      const auto rec = al_list(pfx, cfn, xa_be_leaf_rb_name(b), al_tail(as), nullptr);
      return xa_be_leaf_sp_scan_blks(
        rest,
        smap,
        used,
        k1,
        xa_rev_prepend(cln, al_cons(top, out)),
        al_cons(rec, recs)
      );
    } else {
      return xa_be_leaf_sp_scan_blks(rest, smap, used, k, al_cons(b, out), recs);
    }
  }
}

/// Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim).
[[nodiscard]] AlVal xa_be_leaf_sp_build_fn(auto caller, auto rbs) {
  const auto bv = xa_air_list_to_vec(xa_be_leaf_sp_mk_blks(rbs, int64_t{0}, nullptr));
  const auto f0 = xa_air_mk_fn(
    xa_air_fn_name(caller),
    xa_air_fn_params(caller),
    xa_air_fn_rets(caller),
    xa_air_fn_effects(caller),
    xa_air_fn_caps(caller),
    bv,
    nullptr,
    nullptr,
    nullptr,
    xa_air_fn_attrs(caller)
  );
  return xa_air_opt_rebuild_fn(f0, bv);
}

[[nodiscard]] AlVal xa_be_leaf_sp_mk_blks(auto rbs, auto i, auto acc) {
  if (al_is_null(rbs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(rbs);
    return xa_be_leaf_sp_mk_blks(
      al_tail(rbs),
      al_fx_add(i, int64_t{1}),
      al_cons(xa_air_mk_blk(
        i,
        xa_be_leaf_rb_name(b),
        xa_be_leaf_rb_params(b),
        xa_air_list_to_vec(xa_be_leaf_rb_insts(b)),
        xa_be_leaf_rb_term(b),
        xa_be_leaf_rb_attrs(b)
      ), acc)
    );
  }
}

/// Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs).
[[nodiscard]] AlVal xa_be_leaf_sp_insts_eq_p(auto iv, auto es) {
  return xa_be_leaf_sp_insts_eq_loop(iv, int64_t{0}, xa_air_v_ninsts(iv), es);
}

[[nodiscard]] AlVal xa_be_leaf_sp_insts_eq_loop(auto iv, auto i, auto n, auto es) {
  if (i >= n) {
    return al_is_null(es);
  } else if (al_is_null(es)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(iv, i)), xa_be_leaf_ub_inst_key(al_head(es)))) {
    return xa_be_leaf_sp_insts_eq_loop(iv, al_fx_add(i, int64_t{1}), n, al_tail(es));
  } else {
    return nullptr;
  }
}

/// Exact equality of two raw AIR terminators (op, args, attrs).
[[nodiscard]] AlVal xa_be_leaf_sp_raw_term_eq_p(auto a, auto b) {
  return (al_equal(al_str(xa_air_term_op(a)), al_str(xa_air_term_op(b))) &&
    al_equal(xa_air_term_args(a), xa_air_term_args(b)) &&
    al_equal(xa_air_term_attrs(a), xa_air_term_attrs(b)));
}

/// Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
/// zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
/// correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
/// independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
/// blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
[[nodiscard]] AlVal xa_be_leaf_sp_verify(auto caller, auto f, auto recs) {
  const auto hdr_ok = al_and(
    al_equal(al_str(xa_air_fn_name(f)), al_str(xa_air_fn_name(caller))),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_fn_params(f), xa_air_fn_params(caller)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_fn_rets(f), xa_air_fn_rets(caller)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_fn_effects(f), xa_air_fn_effects(caller)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_fn_caps(f), xa_air_fn_caps(caller)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_fn_attrs(f), xa_air_fn_attrs(caller)),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_leaf_ub_pre_size_ok_p(f),
                            [&]() -> AlVal {
                              return (!al_truthy(xa_be_leaf_fn_has_calls_p(f)));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto cfg = al_if(al_truthy(hdr_ok), [&]() { return xa_be_leaf_iv_cfg(f); }, [&]() { return al_sym("fail"); });
  if (al_eq(cfg, al_sym("fail"))) {
    return nullptr;
  } else {
    const auto fblks = xa_air_fn_blocks(f);
    const auto nf = xa_air_v_nblks(fblks);
    const auto cblks = xa_air_fn_blocks(caller);
    const auto rpo = xa_be_leaf_iv_rpo(cfg);
    const auto pos = xa_be_leaf_iv_rpo_pos(rpo, int64_t{0}, AlMap{});
    const auto idom = xa_be_leaf_iv_idom(cfg, rpo, pos);
    const auto bm = xa_be_leaf_ub_blk_index(fblks, int64_t{0}, AlMap{});
    const auto rv = [&]() -> AlVal {
      if ((nf > int64_t{0}) &&
        (xa_air_v_nblks(cblks) > int64_t{0}) &&
        (xa_list_len(rpo) == nf) &&
        al_equal(xa_air_blk_name(xa_air_v_blk_at(fblks, int64_t{0})), xa_air_blk_name(xa_air_v_blk_at(cblks, int64_t{0}))) &&
        al_truthy(xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom))) {
        return xa_be_leaf_sp_verify_recs(recs, bm, AlMap{}, AlMap{}, AlMap{});
      } else {
        return al_sym("fail");
      }
    }();
    if (al_eq(rv, al_sym("fail"))) {
      return nullptr;
    } else {
      return xa_be_leaf_sp_verify_caller(
        caller,
        f,
        bm,
        al_nth(int64_t{0}, rv),
        al_nth(int64_t{1}, rv),
        nf
      );
    }
  }
}

/// Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
/// call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
/// MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
[[nodiscard]] AlVal xa_be_leaf_sp_verify_recs(auto recs, auto bm, auto rmap, auto pfxs, auto cseen) {
  if (al_is_null(recs)) {
    return al_list(rmap, cseen);
  } else {
    const auto rec = al_head(recs);
    const auto pfx = al_nth(int64_t{0}, rec);
    const auto callee = al_nth(int64_t{1}, rec);
    const auto cblk = al_nth(int64_t{2}, rec);
    const auto cargs = al_nth(int64_t{3}, rec);
    const auto cont = al_nth(int64_t{4}, rec);
    if ((!al_is_str(pfx)) ||
      (!al_is_str(cblk)) ||
      al_has(pfxs, pfx) ||
      al_has(rmap, cblk) ||
      (!(al_has(bm, cblk))) ||
      al_truthy(xa_be_leaf_fn_has_calls_p(callee))) {
      return al_sym("fail");
    } else {
      const auto ccfg = xa_be_leaf_iv_cfg(callee);
      const auto cblks = xa_air_fn_blocks(callee);
      const auto nc = xa_air_v_nblks(cblks);
      const auto hr = al_if(al_eq(ccfg, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_sp_has_ret_p(callee); });
      const auto cont_ok = [&]() -> AlVal {
        if (al_is_null(cont)) {
          return true;
        } else if (al_eq(cont, al_sym("no-ret"))) {
          return (!al_truthy(hr));
        } else if (al_is_str(cont)) {
          return al_and(hr, [&]() -> AlVal { return al_has(bm, cont); });
        } else {
          return nullptr;
        }
      }();
      const auto e0 = al_if((nc > int64_t{0}), [&]() { return xa_air_blk_name(xa_air_v_blk_at(cblks, int64_t{0})); }, [&]() { return nullptr; });
      const auto ctm = xa_air_blk_term(al_get(bm, cblk));
      const auto entry_ok = al_and(
        (!(al_eq(ccfg, al_sym("fail")))),
        [&]() -> AlVal {
          return al_and(
            (nc > int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (xa_list_len(xa_be_leaf_iv_rpo(ccfg)) == nc),
                [&]() -> AlVal {
                  return al_and(
                    cont_ok,
                    [&]() -> AlVal {
                      return (al_equal(al_str(xa_air_term_op(ctm)), "jump") &&
                        al_equal(xa_air_term_args(ctm), al_list(al_list(al_sym("blk-ref"), al_cat(pfx, e0), cargs))) &&
                        al_is_null(xa_air_term_attrs(ctm)));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto cseen1 = al_if(al_truthy(entry_ok), [&]() { return xa_be_leaf_sp_verify_cblks(cblks, int64_t{0}, nc, pfx, cont, bm, cseen); }, [&]() { return al_sym("fail"); });
      if (al_eq(cseen1, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_sp_verify_recs(
          al_tail(recs),
          bm,
          al_put(rmap, cblk, rec),
          al_put(pfxs, pfx, true),
          cseen1
        );
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_verify_cblks(auto cblks, auto b, auto nb, auto pfx, auto cont, auto bm, auto cseen) {
  if (b >= nb) {
    return cseen;
  } else {
    const auto ob = xa_air_v_blk_at(cblks, b);
    const auto sn = al_cat(pfx, xa_air_blk_name(ob));
    const auto ois = xa_air_blk_insts(ob);
    const auto sb = al_if((al_has(bm, sn) && (!(al_has(cseen, sn)))), [&]() { return al_get(bm, sn); }, [&]() { return nullptr; });
    if (al_truthy(sb) &&
      al_equal(xa_air_blk_params(sb), xa_be_leaf_sp_ren_params(xa_air_blk_params(ob), pfx, nullptr)) &&
      al_truthy(xa_be_leaf_sp_insts_eq_p(
        xa_air_blk_insts(sb),
        xa_be_leaf_sp_ren_insts(ois, int64_t{0}, xa_air_v_ninsts(ois), pfx, nullptr)
      )) &&
      al_truthy(xa_be_leaf_sp_term_eq_p(xa_air_blk_term(ob), xa_air_blk_term(sb), pfx, cont))) {
      return xa_be_leaf_sp_verify_cblks(
        cblks,
        al_fx_add(b, int64_t{1}),
        nb,
        pfx,
        cont,
        bm,
        al_put(cseen, sn, true)
      );
    } else {
      return al_sym("fail");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_term_eq_p(auto ot, auto st, auto pfx, auto cont) {
  const auto oop = al_str(xa_air_term_op(ot));
  const auto sop = al_str(xa_air_term_op(st));
  if (al_equal(oop, "ret")) {
    if (al_is_null(cont)) {
      return (al_equal(sop, "ret") &&
        al_equal(xa_air_term_args(st), xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, nullptr)) &&
        al_equal(xa_air_term_attrs(st), xa_air_term_attrs(ot)));
    } else if (al_is_str(cont)) {
      return (al_equal(sop, "jump") &&
        al_equal(xa_air_term_args(st), al_list(
          al_list(
            al_sym("blk-ref"),
            cont,
            xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, nullptr)
          )
        )) &&
        al_is_null(xa_air_term_attrs(st)));
    } else {
      return nullptr;
    }
  } else {
    return (al_equal(oop, sop) &&
      al_equal(xa_be_leaf_sp_ren_ops(xa_air_term_args(ot), pfx, nullptr), xa_air_term_args(st)) &&
      al_equal(xa_air_term_attrs(ot), xa_air_term_attrs(st)));
  }
}

/// Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
/// block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
/// must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
[[nodiscard]] AlVal xa_be_leaf_sp_verify_caller(auto caller, [[maybe_unused]] auto f, auto bm, auto rmap, auto cseen, auto nf) {
  const auto cblks = xa_air_fn_blocks(caller);
  const auto obm = xa_be_leaf_ub_blk_index(cblks, int64_t{0}, AlMap{});
  const auto e0 = xa_air_blk_name(xa_air_v_blk_at(cblks, int64_t{0}));
  return xa_be_leaf_sp_verify_cwalk(
    al_list(e0),
    al_put(AlMap{}, e0, true),
    obm,
    bm,
    rmap,
    cseen,
    cseen,
    AlMap{},
    nf
  );
}

[[nodiscard]] AlVal xa_be_leaf_sp_verify_cwalk(auto wl, auto vis, auto obm, auto bm, auto rmap, auto cseen, auto exp_, auto urecs, auto nf) {
  if (al_is_null(wl)) {
    return ((al_len(urecs) == al_len(rmap)) && (al_len(exp_) == nf));
  } else {
    const auto bn = al_head(wl);
    const auto rest = al_tail(wl);
    if ((!(al_has(obm, bn))) || (!(al_has(bm, bn))) || al_has(cseen, bn) || al_has(exp_, bn)) {
      return nullptr;
    } else {
      const auto ob = al_get(obm, bn);
      const auto sb = al_get(bm, bn);
      const auto ois = xa_air_blk_insts(ob);
      if (!(al_equal(xa_air_blk_params(sb), xa_air_blk_params(ob)))) {
        return nullptr;
      } else {
        const auto r = xa_be_leaf_sp_verify_blk_chain(
          bn,
          sb,
          xa_be_leaf_rw_insts_list(ois, int64_t{0}, xa_air_v_ninsts(ois), nullptr),
          xa_air_blk_term(ob),
          bm,
          rmap,
          al_put(exp_, bn, true),
          urecs
        );
        if (al_eq(r, al_sym("fail"))) {
          return nullptr;
        } else {
          const auto enq = xa_be_leaf_sp_enq_names(al_nth(int64_t{2}, r), rest, vis);
          return xa_be_leaf_sp_verify_cwalk(
            al_head(enq),
            al_tail(enq),
            obm,
            bm,
            rmap,
            cseen,
            al_nth(int64_t{0}, r),
            al_nth(int64_t{1}, r),
            nf
          );
        }
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_verify_blk_chain(auto cn, auto cb, auto ois, auto otm, auto bm, auto rmap, auto exp_, auto urecs) {
  const auto sp = xa_be_leaf_sp_split_call(ois, nullptr);
  if (!al_is_null(sp)) {
    const auto pre = al_nth(int64_t{0}, sp);
    const auto ci = al_nth(int64_t{1}, sp);
    const auto post = al_nth(int64_t{2}, sp);
    const auto as = xa_air_inst_args(ci);
    const auto ds = xa_air_inst_dsts(ci);
    const auto rec = al_if((al_has(rmap, cn) && (!(al_has(urecs, cn)))), [&]() { return al_get(rmap, cn); }, [&]() { return nullptr; });
    if (al_is_null(rec) ||
      (!(al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), pre)))) ||
      (!al_is_pair(ds)) ||
      (!(al_truthy(xa_be_leaf_sp_dsts_match_rets_p(ds, xa_air_fn_rets(al_nth(int64_t{1}, rec)))))) ||
      (!(al_equal(xa_be_leaf_sp_callee_name(as), al_str(xa_air_fn_name(al_nth(int64_t{1}, rec)))))) ||
      (!(al_equal(al_tail(as), al_nth(int64_t{3}, rec)))) ||
      al_is_null(al_nth(int64_t{4}, rec))) {
      return al_sym("fail");
    } else {
      const auto cont = al_nth(int64_t{4}, rec);
      const auto urecs1 = al_put(urecs, cn, true);
      if (al_eq(cont, al_sym("no-ret"))) {
        return al_list(exp_, urecs1, nullptr);
      } else if ((!al_is_str(cont)) || (!(al_has(bm, cont))) || al_has(exp_, cont)) {
        return al_sym("fail");
      } else {
        const auto jb = al_get(bm, cont);
        if (!(al_equal(xa_air_blk_params(jb), xa_be_leaf_sp_dsts_params(ds, nullptr)))) {
          return al_sym("fail");
        } else {
          return xa_be_leaf_sp_verify_blk_chain(
            cont,
            jb,
            post,
            otm,
            bm,
            rmap,
            al_put(exp_, cont, true),
            urecs1
          );
        }
      }
    }
  } else {
    const auto oop = al_str(xa_air_term_op(otm));
    if (!(al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(cb), ois)))) {
      return al_sym("fail");
    } else if (al_truthy(xa_be_leaf_sp_tcall_op_p(oop))) {
      const auto rec = al_if((al_has(rmap, cn) && (!(al_has(urecs, cn)))), [&]() { return al_get(rmap, cn); }, [&]() { return nullptr; });
      const auto as = xa_air_term_args(otm);
      if (al_truthy(rec) &&
        al_is_null(al_nth(int64_t{4}, rec)) &&
        al_equal(xa_be_leaf_sp_callee_name(as), al_str(xa_air_fn_name(al_nth(int64_t{1}, rec)))) &&
        al_equal(al_tail(as), al_nth(int64_t{3}, rec))) {
        return al_list(exp_, al_put(urecs, cn, true), nullptr);
      } else {
        return al_sym("fail");
      }
    } else if (al_has(rmap, cn) || (!(al_truthy(xa_be_leaf_sp_raw_term_eq_p(otm, xa_air_blk_term(cb)))))) {
      return al_sym("fail");
    } else {
      return al_list(exp_, urecs, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(otm), nullptr));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_sp_enq_names(auto ns, auto wl, auto vis) {
  if (al_is_null(ns)) {
    return al_cons(wl, vis);
  } else if (al_has(vis, al_head(ns))) {
    return xa_be_leaf_sp_enq_names(al_tail(ns), wl, vis);
  } else {
    return xa_be_leaf_sp_enq_names(
      al_tail(ns),
      al_cons(al_head(ns), wl),
      al_put(vis, al_head(ns), true)
    );
  }
}

/// Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
/// 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
/// decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
[[nodiscard]] AlVal xa_be_leaf_splice_helpers(auto fn, auto fn_map) {
  if (!al_truthy(xa_be_leaf_fn_has_calls_p(fn))) {
    return fn;
  } else if (al_is_null(fn_map)) {
    return nullptr;
  } else {
    const auto dag = xa_be_leaf_sp_dag(fn, fn_map);
    if (al_eq(dag, al_sym("fail"))) {
      return nullptr;
    } else {
      const auto topo = al_nth(int64_t{0}, dag);
      const auto sm = al_nth(int64_t{1}, dag);
      const auto rm = al_nth(int64_t{2}, dag);
      const auto bm_r = al_nth(int64_t{3}, dag);
      const auto fm = al_put(fn_map, al_str(xa_air_fn_name(fn)), fn);
      if (!(al_truthy(xa_be_leaf_sp_size_ok_p(topo, sm, rm, bm_r, fm)))) {
        return nullptr;
      } else {
        const auto smap = xa_be_leaf_sp_topo_loop(
          topo,
          sm,
          bm_r,
          fm,
          xa_be_leaf_sp_all_names(topo, fm, nullptr),
          int64_t{0},
          AlMap{}
        );
        if (al_eq(smap, al_sym("fail"))) {
          return nullptr;
        } else {
          return al_get(smap, al_str(xa_air_fn_name(fn)));
        }
      }
    }
  }
}

/// Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
/// (already call-free and reachable-pruned in `smap`), and verifying every step.
[[nodiscard]] AlVal xa_be_leaf_sp_topo_loop(auto topo, auto sm, auto bm_r, auto fm, auto used, auto k, auto smap) {
  if (al_is_null(topo)) {
    return smap;
  } else {
    const auto nm = al_head(topo);
    const auto f = al_get(fm, nm);
    const auto ss = al_get(sm, nm);
    const auto rblks = al_get(bm_r, nm);
    if (al_is_null(ss)) {
      if (al_len(rblks) < xa_air_v_nblks(xa_air_fn_blocks(f))) {
        const auto f1 = xa_be_leaf_sp_build_fn(f, xa_be_leaf_sp_reach_rbs_of(f, rblks));
        if (al_truthy(xa_be_leaf_sp_verify(f, f1, nullptr))) {
          return xa_be_leaf_sp_topo_loop(al_tail(topo), sm, bm_r, fm, used, k, al_put(smap, nm, f1));
        } else {
          return al_sym("fail");
        }
      } else {
        return xa_be_leaf_sp_topo_loop(al_tail(topo), sm, bm_r, fm, used, k, al_put(smap, nm, f));
      }
    } else {
      const auto r = xa_be_leaf_sp_inline_fn(f, rblks, smap, used, k);
      if (al_eq(r, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_sp_topo_loop(
          al_tail(topo),
          sm,
          bm_r,
          fm,
          used,
          al_nth(int64_t{1}, r),
          al_put(smap, nm, al_nth(int64_t{0}, r))
        );
      }
    }
  }
}

