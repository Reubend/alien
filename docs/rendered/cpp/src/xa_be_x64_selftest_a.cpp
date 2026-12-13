// [Alien pure view (cpp) | 61 fns, 0 structs | 3 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_be_x64_ir_has_pushi_p(auto ir);
[[nodiscard]] AlVal xa_be_x64_simd_st_nonnil(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_x64_all_pairs_t(auto xs);
[[nodiscard]] AlVal xa_be_x64_steady_ovf_r11_ok_p();
[[nodiscard]] AlVal xa_be_x64_steady_selftest_fx(auto cmod0, auto gc_pro);
[[nodiscard]] AlVal xa_be_x64_selftest_c2(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c3(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c4(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c5(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c6(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c7(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c8(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c9(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c10(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c11(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c12(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c13(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c14(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c15(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c16(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c17(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c18(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_c19(auto s);
[[nodiscard]] AlVal xa_be_x64_selftest_air_src();

/// Re-run the post-emission IR checker across every compiled function in a selftest module.
[[nodiscard]] AlVal xa_be_x64_check_all_fns_ir(auto fn_irs, auto fns) {
  if (al_is_null(fn_irs)) {
    return true;
  } else {
    const auto f = al_head(fns);
    const auto counted = al_and((!al_is_null(xa_air_fn_attrs(f))), [&]() -> AlVal { return nullptr; });
    const auto noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "noguard");
    const auto ir = al_head(fn_irs);
    const auto has_push_i = xa_be_x64_ir_has_pushi_p(ir);
    const auto c = xa_be_x64_check_ir_opts(ir, has_push_i, int64_t{0}, noguard_p);
    if (al_truthy(al_head(c))) {
      return xa_be_x64_check_all_fns_ir(al_tail(fn_irs), al_tail(fns));
    } else {
      return nullptr;
    }
  }
}

/// Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20).
[[nodiscard]] AlVal xa_be_x64_ir_has_pushi_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == int64_t{20})) {
    return true;
  } else {
    return xa_be_x64_ir_has_pushi_p(al_tail(ir));
  }
}

/// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
[[nodiscard]] AlVal xa_be_x64_ir_has_op_p(auto ir, auto op) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == op)) {
    return true;
  } else {
    return xa_be_x64_ir_has_op_p(al_tail(ir), op);
  }
}

/// Selftest helper: check whether an IR list contains an instruction matching an exact tuple.
[[nodiscard]] AlVal xa_be_x64_ir_has_exact_op_p(auto ir, auto pat) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), pat)) {
    return true;
  } else {
    return xa_be_x64_ir_has_exact_op_p(al_tail(ir), pat);
  }
}

/// Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent.
[[nodiscard]] AlVal xa_be_x64_ir_index_exact(auto ir, auto pat, auto idx) {
  if (al_is_null(ir)) {
    return int64_t{-1};
  } else if (al_equal(al_head(ir), pat)) {
    return idx;
  } else {
    return xa_be_x64_ir_index_exact(al_tail(ir), pat, al_fx_add(idx, int64_t{1}));
  }
}

/// Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10).
[[nodiscard]] AlVal xa_be_x64_ir_has_r10_copy_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_head(ir);
      return (((al_head(ins) == int64_t{1}) && (al_nth(int64_t{2}, ins) == int64_t{10})) ||
        ((al_head(ins) == int64_t{3}) && (al_nth(int64_t{3}, ins) == int64_t{10})));
    }())) {
    return true;
  } else {
    return xa_be_x64_ir_has_r10_copy_p(al_tail(ir));
  }
}

/// Selftest helper: check whether an IR list references a given RIP-relative symbol label.
[[nodiscard]] AlVal xa_be_x64_ir_has_lbl_ref_p(auto ir, auto lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_head(ir);
      return ((((al_head(ins) == int64_t{16}) || (al_head(ins) == int64_t{15})) &&
          al_equal(al_nth(int64_t{2}, ins), lbl)) ||
        ((al_head(ins) == int64_t{17}) && al_equal(al_nth(int64_t{1}, ins), lbl)));
    }())) {
    return true;
  } else {
    return xa_be_x64_ir_has_lbl_ref_p(al_tail(ir), lbl);
  }
}

/// Selftest helper: check whether an IR list defines a given assembly label (opcode 0).
[[nodiscard]] AlVal xa_be_x64_ir_has_lbl_def_p(auto ir, auto lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    (al_head(al_head(ir)) == int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(ir)), lbl)) {
    return true;
  } else {
    return xa_be_x64_ir_has_lbl_def_p(al_tail(ir), lbl);
  }
}

/// Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
/// Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
[[nodiscard]] AlVal xa_be_x64_ir_has_mov_reg_p(auto ir, auto reg) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_head(ir);
      const auto op = al_head(ins);
      return (((op == int64_t{1}) &&
          ((al_nth(int64_t{1}, ins) == reg) || (al_nth(int64_t{2}, ins) == reg))) ||
        ((op == int64_t{2}) &&
          ((al_nth(int64_t{1}, ins) == reg) || (al_nth(int64_t{2}, ins) == reg))) ||
        ((op == int64_t{3}) && (al_nth(int64_t{3}, ins) == reg)) ||
        ((op == int64_t{14}) && (al_nth(int64_t{2}, ins) == reg)) ||
        ((op == int64_t{148}) &&
          ((al_nth(int64_t{2}, ins) == reg) || (al_nth(int64_t{3}, ins) == reg))) ||
        (((op == int64_t{23}) || (op == int64_t{24})) &&
          ((al_nth(int64_t{1}, ins) == reg) || (al_nth(int64_t{2}, ins) == reg))));
    }())) {
    return true;
  } else {
    return xa_be_x64_ir_has_mov_reg_p(al_tail(ir), reg);
  }
}

/// Selftest helper: check whether an IR list reads a specific GPR id as a move/store source.
[[nodiscard]] AlVal xa_be_x64_ir_has_src_reg_p(auto ir, auto reg) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    al_truthy([&]() -> AlVal {
      const auto ins = al_head(ir);
      const auto op = al_head(ins);
      return (((op == int64_t{1}) && (al_nth(int64_t{2}, ins) == reg)) ||
        ((op == int64_t{3}) && (al_nth(int64_t{3}, ins) == reg)));
    }())) {
    return true;
  } else {
    return xa_be_x64_ir_has_src_reg_p(al_tail(ir), reg);
  }
}

/// Selftest helper: count occurrences of a specific numeric opcode in an IR list.
[[nodiscard]] AlVal xa_be_x64_ir_count_op(auto ir, auto op, auto acc) {
  if (al_is_null(ir)) {
    return acc;
  } else if (al_is_pair(al_head(ir)) && (al_head(al_head(ir)) == op)) {
    return xa_be_x64_ir_count_op(al_tail(ir), op, al_fx_add(acc, int64_t{1}));
  } else {
    return xa_be_x64_ir_count_op(al_tail(ir), op, acc);
  }
}

/// Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64.
[[nodiscard]] AlVal xa_be_x64_tail_frame_test_loop(auto fns, auto target, auto a64_p, auto fast_p) {
  if (al_is_null(fns)) {
    return true;
  } else {
    const auto f = al_head(fns);
    const auto name = xa_air_fn_name(f);
    const auto retains = (al_equal(name, "closure_zero") ||
      al_equal(name, "variadic_zero") ||
      al_equal(name, "variadic_one"));
    const auto counted = al_or(retains, [&]() -> AlVal { return al_equal(name, "normal_call"); });
    const auto pr = al_if(al_truthy(a64_p), [&]() { return xa_be_a64_build_mir(f, target); }, [&]() { return xa_be_x64_build_mir(f, target); });
    const auto mfn = al_nth(int64_t{0}, pr);
    const auto minsts = xa_air_ra_mblk_minsts(al_at_c<0>(xa_air_ra_mfn_blks(mfn)));
    const auto flags = xa_air_ra_minst_flags(al_vec_ref(minsts, al_fx_sub(al_len(minsts), int64_t{1})));
    const auto ra = al_if(al_truthy(fast_p), [&]() { return xa_air_ra_allocate_fast(mfn, target); }, [&]() { return xa_air_ra_allocate(mfn, target); });
    const auto fr = al_if(al_truthy(a64_p), [&]() { return xa_be_a64_build_frame(f, mfn, ra, al_nth(int64_t{2}, pr)); }, [&]() { return xa_be_x64_build_frame(f, mfn, ra, al_nth(int64_t{2}, pr)); });
    const auto fr_counted = al_if(al_truthy(a64_p), [&]() { return xa_be_a64_fr_counted_p(fr); }, [&]() { return xa_be_x64_fr_counted_p(fr); });
    const auto stage = al_if(al_truthy(a64_p), [&]() { return xa_be_a64_fr_max_stage(fr); }, [&]() { return xa_be_x64_fr_max_stage(fr); });
    const auto raw_roots = al_if(al_truthy(a64_p), [&]() { return xa_be_a64_fr_saved_raw_offs(fr); }, [&]() { return xa_be_x64_fr_saved_raw_offs(fr); });
    if (al_equal((!al_is_null(xa_air_ra_mfn_has_safepoint(mfn))), counted) &&
      al_equal((!al_is_null(xa_air_ra_res_counted_p(ra))), counted) &&
      al_equal((!al_is_null(fr_counted)), counted) &&
      al_truthy((al_truthy(retains) ? ((flags & int64_t{3}) == int64_t{3}) : ((flags & int64_t{1}) == int64_t{0}))) &&
      (stage == (al_equal(name, "variadic_one") ? int64_t{1} : int64_t{0})) &&
      ((!al_truthy(counted)) || al_is_null(raw_roots)) &&
      al_truthy(al_head(xa_air_ra_check_result(mfn, target, ra)))) {
      return xa_be_x64_tail_frame_test_loop(al_tail(fns), target, a64_p, fast_p);
    } else {
      throw std::runtime_error(al_str(al_cat("tail frame layout mismatch in ", xa_air_ra_tgt_name(target), " ", name)));
    }
  }
}

/// Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1.
[[nodiscard]] AlVal xa_be_x64_jtbl_arms_text(auto k, auto hi, auto blk, auto acc) {
  if (k >= hi) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xa_be_x64_jtbl_arms_text(
      al_fx_add(k, int64_t{1}),
      hi,
      blk,
      al_cons(al_cat("(", al_cat(al_str(k), al_cat(" (", al_cat(blk, "))")))), acc)
    );
  }
}

/// Selftest helper: true when an IR list compares some register against immediate `imm` (op 10).
[[nodiscard]] AlVal xa_be_x64_ir_has_cmp_imm_p(auto ir, auto imm) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    (al_head(al_head(ir)) == int64_t{10}) &&
    al_equal(al_nth(int64_t{2}, al_head(ir)), imm)) {
    return true;
  } else {
    return xa_be_x64_ir_has_cmp_imm_p(al_tail(ir), imm);
  }
}

/// Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
/// evicted by another interval starting there (it would touch that source in the same register). Compiles the
/// triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_be_x64_adj_evict_selftest() {
  const auto src = "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))";
  return al_is_str(xa_dump_air_mir_sexp_core(xa_std_parse_lisp(src), nullptr, nullptr));
}

/// Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
/// result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
/// i64 index masked below the span drops it. Raises on failure.
[[nodiscard]] AlVal xa_be_x64_jtbl_mask_selftest() {
  const auto src = al_string_join(al_list(
    "(air-module jtbl_mask (func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
    "(= (x i8) (l.and a (i 128))) (switch x",
    xa_be_x64_jtbl_arms_text(int64_t{0}, int64_t{64}, "b0", nullptr),
    "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
    "(block bd () (ret (i 42)))) (func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
    "(= (x i64) (l.and a (i 7))) (switch x",
    xa_be_x64_jtbl_arms_text(int64_t{0}, int64_t{8}, "b0", nullptr),
    "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
  ), " ");
  const auto pr = xa_air_parse_str(src);
  const auto res = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), nullptr); }, [&]() { return xa_air_err("jtbl fixture parse"); });
  const auto irs = al_if(al_truthy(xa_air_err_p(res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(res)); });
  if (al_is_pair(irs) &&
    al_is_pair(al_tail(irs)) &&
    al_truthy(xa_be_x64_ir_has_op_p(al_head(irs), int64_t{60})) &&
    al_truthy(xa_be_x64_ir_has_cmp_imm_p(al_head(irs), int64_t{129})) &&
    al_truthy(xa_be_x64_ir_has_op_p(al_nth(int64_t{1}, irs), int64_t{60})) &&
    (!(al_truthy(xa_be_x64_ir_has_cmp_imm_p(al_nth(int64_t{1}, irs), int64_t{8}))))) {
    return true;
  } else {
    throw std::runtime_error(al_str("x64 selftest: jump-table mask bounds check regression"));
  }
}

/// Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64.
[[nodiscard]] AlVal xa_be_x64_tail_frame_selftest(auto a64_p) {
  const auto src = "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))";
  const auto parsed = xa_air_parse_str(src);
  const auto fns = [&]() -> AlVal {
    if (al_truthy(al_head(parsed))) {
      return xa_air_mod_funcs(al_tail(parsed));
    } else {
      throw std::runtime_error(al_str(al_cat("tail frame fixture: ", al_tail(parsed))));
    }
  }();
  const auto target = al_if(al_truthy(a64_p), [&]() { return xa_air_ra_target_a64(); }, [&]() { return xa_air_ra_target_x64(); });
  return al_and(
    xa_be_x64_tail_frame_test_loop(fns, target, a64_p, nullptr),
    [&]() -> AlVal {
      return xa_be_x64_tail_frame_test_loop(fns, target, a64_p, true);
    }
  );
}

/// Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order.
[[nodiscard]] AlVal xa_be_x64_norm_succs_loop(auto blks, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_be_x64_norm_succs_loop(
      blks,
      al_fx_sub(i, int64_t{1}),
      al_cons(xa_air_ra_mblk_norm_succs(al_vec_ref(blks, i)), acc)
    );
  }
}

/// Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
/// own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
/// the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
/// the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
[[nodiscard]] AlVal xa_be_x64_arena_edge_refusal(auto which) {
  const auto fast_p = ((al_len(which) > int64_t{5}) && al_string_eq_at(which, int64_t{0}, "fast-"));
  const auto n0 = al_if(al_truthy(fast_p), [&]() { return al_sub(which, int64_t{5}, al_len(which)); }, [&]() { return which; });
  const auto a64_p = ((al_len(n0) > int64_t{4}) && al_string_eq_at(n0, int64_t{0}, "a64-"));
  const auto x64_p = ((al_len(n0) > int64_t{4}) && al_string_eq_at(n0, int64_t{0}, "x64-"));
  [[maybe_unused]] const auto _pok = [&]() -> AlVal {
    if (al_truthy(a64_p) || al_truthy(x64_p)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("be-arena-edge: expected an x64- or a64- shape, got ", which)));
    }
  }();
  const auto tgt = al_if(al_truthy(a64_p), [&]() { return xa_air_ra_target_a64(); }, [&]() { return xa_air_ra_target_x64(); });
  const auto f = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(xa_air_ra_arena_edge_air(al_sub(n0, int64_t{4}, al_len(n0)))))));
  const auto mfn = al_head(al_if(al_truthy(a64_p), [&]() { return xa_be_a64_build_mir(f, tgt); }, [&]() { return xa_be_x64_build_mir(f, tgt); }));
  const auto blks = xa_air_ra_mfn_blks(mfn);
  const auto bblks = xa_air_ra_mfn_blks(xa_air_ra_from_air_fn(f, tgt));
  if (al_equal(xa_be_x64_norm_succs_loop(blks, al_fx_sub(al_len(blks), int64_t{1}), nullptr), xa_be_x64_norm_succs_loop(bblks, al_fx_sub(al_len(bblks), int64_t{1}), nullptr))) {
    return xa_air_ra_check_result(
      mfn,
      tgt,
      al_if(al_truthy(fast_p), [&]() { return xa_air_ra_allocate_fast(mfn, tgt); }, [&]() { return xa_air_ra_allocate(mfn, tgt); })
    );
  } else {
    throw std::runtime_error(al_str(al_cat("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for ", which)));
  }
}

/// Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`).
[[nodiscard]] AlVal xa_be_x64_ir_fuel_tick_tgts(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(int64_t{70}, int64_t{11}, int64_t{328})) &&
    al_equal(al_nth(int64_t{1}, ir), al_list(int64_t{12}, int64_t{11}, int64_t{1})) &&
    al_equal(al_nth(int64_t{2}, ir), al_list(int64_t{71}, int64_t{328}, int64_t{11})) &&
    al_is_pair(al_nth(int64_t{3}, ir)) &&
    (al_head(al_nth(int64_t{3}, ir)) == int64_t{5}) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{3}, ir)), "l")) {
    return xa_be_x64_ir_fuel_tick_tgts(
      al_tail(ir),
      al_cons(al_nth(int64_t{2}, al_nth(int64_t{3}, ir)), acc)
    );
  } else {
    return xa_be_x64_ir_fuel_tick_tgts(al_tail(ir), acc);
  }
}

/// Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`.
[[nodiscard]] AlVal xa_be_x64_ir_has_fuel_stub_p(auto ir, auto lbl) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(int64_t{0}, lbl)) &&
    al_equal(al_nth(int64_t{1}, ir), al_list(int64_t{9}, "rt_sandbox_fuel_err")) &&
    al_equal(al_nth(int64_t{2}, ir), al_list(int64_t{75}))) {
    return true;
  } else {
    return xa_be_x64_ir_has_fuel_stub_p(al_tail(ir), lbl);
  }
}

/// Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
/// whose cold stub CALLs it (`cold-p` t).
[[nodiscard]] AlVal xa_be_x64_fuel_loop_tgts_ok_p(auto ir, auto tgts, auto cold_p) {
  if (al_is_null(tgts)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    if (al_truthy(cold_p)) {
      return al_and(
        al_is_int(al_head(tgts)),
        [&]() -> AlVal {
          return xa_be_x64_ir_has_fuel_stub_p(ir, al_head(tgts));
        }
      );
    } else {
      return al_equal(al_head(tgts), "rt_sandbox_fuel_err");
    }
  }())) {
    return xa_be_x64_fuel_loop_tgts_ok_p(ir, al_tail(tgts), cold_p);
  } else {
    return nullptr;
  }
}

/// Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
/// of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
[[nodiscard]] AlVal xa_be_x64_fuel_ticks_ok_p(auto ir, auto n_loop, auto cold_p) {
  const auto tgts = xa_be_x64_ir_fuel_tick_tgts(ir, nullptr);
  return al_and(
    (xa_list_len(tgts) == al_fx_add(int64_t{1}, n_loop)),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(tgts), "rt_sandbox_fuel_err"),
        [&]() -> AlVal {
          return xa_be_x64_fuel_loop_tgts_ok_p(ir, al_tail(tgts), cold_p);
        }
      );
    }
  );
}

/// Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code).
[[nodiscard]] AlVal xa_be_x64_ir_refs_fuel_p(auto ir) {
  return al_or(
    xa_be_x64_ir_has_exact_op_p(ir, al_list(int64_t{5}, "l", "rt_sandbox_fuel_err")),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_ir_has_exact_op_p(ir, al_list(int64_t{9}, "rt_sandbox_fuel_err")),
        [&]() -> AlVal {
          return (!(al_is_null(xa_be_x64_ir_fuel_tick_tgts(ir, nullptr))));
        }
      );
    }
  );
}

/// Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
/// cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
/// external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
[[nodiscard]] AlVal xa_be_x64_jit_selftest(auto cmod0) {
  const auto pr = xa_air_parse_str("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))");
  const auto amod = al_if(al_truthy(al_head(pr)), [&]() { return al_tail(pr); }, [&]() { return nullptr; });
  const auto sb_cmod = xa_be_x64_cmod_set_pure_o2(
    cmod0,
    al_list(nullptr, nullptr, nullptr, al_list(nullptr, nullptr, true))
  );
  const auto fa_res = al_if(al_is_null(amod), [&]() { return xa_air_err("jit parse"); }, [&]() { return xa_be_x64_compile_mod(amod, AlMap{}, sb_cmod, true); });
  const auto fu_res = al_if(al_is_null(amod), [&]() { return xa_air_err("jit parse"); }, [&]() { return xa_be_x64_compile_mod(amod, AlMap{}, sb_cmod, nullptr); });
  const auto pl_res = al_if(al_is_null(amod), [&]() { return xa_air_err("jit parse"); }, [&]() { return xa_be_x64_compile_mod(amod, AlMap{}, cmod0, nullptr); });
  const auto fa_irs = al_if(al_truthy(xa_air_err_p(fa_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(fa_res)); });
  const auto fu_irs = al_if(al_truthy(xa_air_err_p(fu_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(fu_res)); });
  const auto pl_irs = al_if(al_truthy(xa_air_err_p(pl_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(pl_res)); });
  const auto fr_ir = al_nth(int64_t{0}, fa_irs);
  const auto lf_ir = al_nth(int64_t{1}, fu_irs);
  const auto fuel_ok = al_and(
    (!al_truthy(xa_air_err_p(fa_res))),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_err_p(fu_res))),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_air_err_p(pl_res))),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_exact_op_p(fr_ir, al_list(int64_t{18}, int64_t{5})),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_fuel_ticks_ok_p(fr_ir, int64_t{1}, true),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(fr_ir, sb_cmod), int64_t{1}, true),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(fr_ir), int64_t{1}, true),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(lf_ir, al_list(int64_t{18}, int64_t{5}))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_fuel_ticks_ok_p(lf_ir, int64_t{1}, nullptr),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(lf_ir, sb_cmod), int64_t{1}, nullptr),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(lf_ir), int64_t{1}, nullptr),
                                            [&]() -> AlVal {
                                              return ((!(al_truthy(xa_be_x64_ir_has_exact_op_p(lf_ir, al_list(int64_t{9}, "rt_sandbox_fuel_err"))))) &&
                                                (!(al_truthy(xa_be_x64_ir_refs_fuel_p(al_nth(int64_t{0}, pl_irs))))) &&
                                                (!(al_truthy(xa_be_x64_ir_refs_fuel_p(al_nth(int64_t{1}, pl_irs))))));
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto ext = xa_be_x64_jit_ext_tbl(
    al_list(
      al_cons("rt_alloc", int64_t{4200000}),
      al_cons("rt_val_t", int64_t{4204096}),
      al_cons("rt_clo_x", int64_t{4208192})
    ),
    AlMap{}
  );
  const auto lcl = al_put(AlMap{}, "xfn_f", true);
  const auto src = al_list(
    al_list(int64_t{0}, "xfn_f"),
    al_list(int64_t{9}, "rt_alloc"),
    al_list(int64_t{6}, "e", "rt_alloc"),
    al_list(int64_t{8}, "rt_alloc"),
    al_list(int64_t{16}, int64_t{0}, "rt_val_t"),
    al_list(int64_t{15}, int64_t{1}, "rt_clo_x"),
    al_list(int64_t{17}, "rt_val_t", int64_t{2}),
    al_list(int64_t{9}, "xfn_f"),
    al_list(int64_t{21})
  );
  const auto far = xa_be_x64_jit_rw_loop(
    src,
    al_list(lcl, ext, int64_t{139637976727552LL}),
    int64_t{0},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto near = xa_be_x64_jit_rw_loop(
    src,
    al_list(lcl, ext, int64_t{134217728}),
    int64_t{0},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto rw_ok = al_and(
    al_equal(al_nth(int64_t{0}, far), al_list(
      al_list(int64_t{0}, "xfn_f"),
      al_list(int64_t{9}, ".Ljit_ven_0"),
      al_list(int64_t{5}, "e", ".Ljit_ven_0"),
      al_list(int64_t{7}, ".Ljit_ven_0"),
      al_list(int64_t{4}, int64_t{0}, int64_t{4204096}),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{4208192}),
      al_list(int64_t{4}, int64_t{11}, int64_t{4204096}),
      al_list(int64_t{3}, int64_t{11}, int64_t{0}, int64_t{2}),
      al_list(int64_t{9}, "xfn_f"),
      al_list(int64_t{21})
    )),
    [&]() -> AlVal {
      return al_and(
        (al_nth(int64_t{1}, far) == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_reverse(al_nth(int64_t{3}, far)), al_list(
              al_list(int64_t{0}, ".Ljit_ven_0"),
              al_list(int64_t{46}, int64_t{796855659068007935LL}),
              al_list(int64_t{46}, int64_t{4200000})
            )),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{0}, near), al_list(
                  al_list(int64_t{0}, "xfn_f"),
                  al_list(int64_t{9}, "rt_alloc"),
                  al_list(int64_t{5}, "e", "rt_alloc"),
                  al_list(int64_t{7}, "rt_alloc"),
                  al_list(int64_t{16}, int64_t{0}, "rt_val_t"),
                  al_list(int64_t{15}, int64_t{1}, "rt_clo_x"),
                  al_list(int64_t{17}, "rt_val_t", int64_t{2}),
                  al_list(int64_t{9}, "xfn_f"),
                  al_list(int64_t{21})
                )),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_nth(int64_t{3}, near)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_be_x64_jit_rewrite_data(
                          al_list(
                            al_list(int64_t{47}, "rt_clo_x"),
                            al_list(int64_t{47}, "xfn_f"),
                            al_list(int64_t{46}, int64_t{5})
                          ),
                          lcl,
                          ext,
                          nullptr
                        ), al_list(
                          al_list(int64_t{46}, int64_t{4208192}),
                          al_list(int64_t{47}, "xfn_f"),
                          al_list(int64_t{46}, int64_t{5})
                        )),
                        [&]() -> AlVal {
                          return al_and(
                            [&]() -> AlVal {
                              const auto seed = xa_be_x64_jit_seed_tbl(
                                al_list(al_cons("xfn_f", int64_t{1}), al_cons("rt_alloc", int64_t{4200000})),
                                lcl,
                                nullptr
                              );
                              return (al_equal(al_get(seed, "rt_alloc"), int64_t{4200000}) && (!(al_has(seed, "xfn_f"))));
                            }(),
                            [&]() -> AlVal {
                              return al_and(
                                [&]() -> AlVal {
                                  const auto cv = xa_be_x64_jit_rw_loop(
                                    al_list(al_list(int64_t{9}, "rt_alloc"), al_list(int64_t{9}, ".Ljit_ven_0")),
                                    al_list(al_put(lcl, ".Ljit_ven_0", true), ext, int64_t{139637976727552LL}),
                                    int64_t{0},
                                    AlMap{},
                                    nullptr,
                                    nullptr
                                  );
                                  return (al_equal(al_nth(int64_t{0}, cv), al_list(al_list(int64_t{9}, ".Ljit_ven_1"), al_list(int64_t{9}, ".Ljit_ven_0"))) &&
                                    (al_nth(int64_t{1}, cv) == int64_t{2}) &&
                                    al_equal(al_reverse(al_nth(int64_t{3}, cv)), al_list(
                                      al_list(int64_t{0}, ".Ljit_ven_1"),
                                      al_list(int64_t{46}, int64_t{796855659068007935LL}),
                                      al_list(int64_t{46}, int64_t{4200000})
                                    )));
                                }(),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_jit_rel32_safe_p(
                                      (int64_t{134217728} + int64_t{2147483647}),
                                      int64_t{134217728}
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_be_x64_jit_rel32_safe_p(
                                          (int64_t{134217728} + int64_t{2147483648LL}),
                                          int64_t{134217728}
                                        )))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_jit_rel32_safe_p(
                                              ((int64_t{134217728} + int64_t{33619968}) - int64_t{2147483648LL}),
                                              int64_t{134217728}
                                            ),
                                            [&]() -> AlVal {
                                              return (!(al_truthy(xa_be_x64_jit_rel32_safe_p(
                                                ((int64_t{134217728} + int64_t{33619968}) - int64_t{2147483649LL}),
                                                int64_t{134217728}
                                              ))));
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(fuel_ok) && al_truthy(rw_ok)) {
    return true;
  } else {
    return al_list(
      al_sym("fuel"),
      fuel_ok,
      al_sym("errs"),
      al_list(
        al_if(al_truthy(xa_air_err_p(fa_res)), [&]() { return al_tail(fa_res); }, [&]() { return true; }),
        al_if(al_truthy(xa_air_err_p(fu_res)), [&]() { return al_tail(fu_res); }, [&]() { return true; }),
        al_if(al_truthy(xa_air_err_p(pl_res)), [&]() { return al_tail(pl_res); }, [&]() { return true; })
      ),
      al_sym("framed"),
      xa_be_x64_ir_fuel_tick_tgts(fr_ir, nullptr),
      al_sym("leaf"),
      al_list(
        xa_be_x64_ir_has_exact_op_p(lf_ir, al_list(int64_t{18}, int64_t{5})),
        xa_be_x64_ir_fuel_tick_tgts(lf_ir, nullptr)
      ),
      al_sym("rw"),
      rw_ok,
      al_sym("far"),
      al_nth(int64_t{0}, far)
    );
  }
}

/// Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
/// the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
/// lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
[[nodiscard]] AlVal xa_be_x64_simd_selftest() {
  const auto pos_src = "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))";
  const auto neg_src = "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))";
  const auto pos_pr = xa_air_parse_str(pos_src);
  const auto neg_pr = xa_air_parse_str(neg_src);
  const auto pos_res = [&]() -> AlVal {
    if (al_truthy(al_head(pos_pr))) {
      return xa_be_x64_compile_mod_full_opts(
        al_tail(pos_pr),
        AlMap{},
        xa_cmod_new(),
        nullptr,
        true,
        true,
        true
      );
    } else {
      return xa_air_err(al_cat("parse: ", al_str(al_tail(pos_pr))));
    }
  }();
  const auto neg_res = [&]() -> AlVal {
    if (al_truthy(al_head(neg_pr))) {
      return xa_be_x64_compile_mod_full_opts(
        al_tail(neg_pr),
        AlMap{},
        xa_cmod_new(),
        nullptr,
        true,
        true,
        true
      );
    } else {
      return xa_air_err(al_cat("parse: ", al_str(al_tail(neg_pr))));
    }
  }();
  const auto neg_msg = al_if(al_truthy(xa_air_err_p(neg_res)), [&]() { return al_str(al_tail(neg_res)); }, [&]() { return ""; });
  const auto v4 = al_list(al_sym("vec"), "f64", int64_t{4});
  const auto v2 = al_list(al_sym("vec"), "f64", int64_t{2});
  const auto vt = al_put(al_put(AlMap{}, "n", al_list("n", v2)), "w", al_list("w", v4));
  const auto red_wide = xa_be_x64_v_wide_inst_p(
    "v.reduce",
    al_list(al_list(al_sym("imm-sym"), "add"), al_list(al_sym("var"), "w")),
    "f64",
    vt
  );
  const auto red_narrow = xa_be_x64_v_wide_inst_p(
    "v.reduce",
    al_list(al_list(al_sym("imm-sym"), "add"), al_list(al_sym("var"), "n")),
    "f64",
    vt
  );
  const auto lg_ir = al_reverse(al_nth(int64_t{0}, xa_be_x64_load_gpr(
    al_cons(al_sym("mem-ymm"), int64_t{-64}),
    int64_t{0},
    al_list(nullptr, nullptr, xa_cmod_new())
  )));
  const auto sg_ir = al_reverse(al_nth(int64_t{0}, xa_be_x64_store_gpr(
    al_cons(al_sym("mem-simd"), int64_t{-48}),
    int64_t{2},
    al_list(nullptr, nullptr, xa_cmod_new())
  )));
  const auto fails = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_if(al_truthy(xa_air_err_p(pos_res)), [&]() { return al_list(al_sym("pos"), al_tail(pos_res)); }, [&]() { return nullptr; }), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons([&]() -> AlVal {
      if (al_truthy(xa_air_err_p(neg_res)) &&
        al_truthy(al_string_find(neg_msg, "crosses a function boundary", int64_t{0}))) {
        return nullptr;
      } else {
        return al_list(al_sym("neg-abi"), neg_msg);
      }
    }(), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_if((al_truthy(red_wide) && (!al_truthy(red_narrow))), [&]() { return nullptr; }, [&]() { return al_list(al_sym("wide-reduce"), red_wide, red_narrow); }), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_if((al_truthy(xa_be_a64_v_wide_ty_p(v4)) && (!al_truthy(xa_be_a64_v_wide_ty_p(v2)))), [&]() { return nullptr; }, [&]() { return al_list(al_sym("a64-wide")); }), _x_th_4);
    return al_cons([&]() -> AlVal {
      if (al_equal(lg_ir, al_list(al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-64}))) &&
        al_equal(sg_ir, al_list(al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{2})))) {
        return nullptr;
      } else {
        return al_list(al_sym("gpr-slot-moves"), lg_ir, sg_ir);
      }
    }(), _x_th_5);
  }();
  const auto bad = xa_be_x64_simd_st_nonnil(al_append(fails, xa_be_x64_avx2_dual_selftest()), nullptr);
  if (al_is_null(bad)) {
    return true;
  } else {
    return bad;
  }
}

/// Collects the non-nil entries of a failure list.
[[nodiscard]] AlVal xa_be_x64_simd_st_nonnil(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xa_be_x64_simd_st_nonnil(al_tail(xs), acc);
  } else {
    return xa_be_x64_simd_st_nonnil(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
/// recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
[[nodiscard]] AlVal xa_be_x64_r2_selftest() {
  const auto fr0 = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto fr_cs = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    al_list(al_cons("rbx", int64_t{-16})),
    AlMap{},
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{32},
    int64_t{32},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto rev1_mov = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_rev1m"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{23}, int64_t{1}, int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto rev1_lea = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_rev1l"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{23}, int64_t{1}, int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto rev2_jmps = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_rev2"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{8}, int64_t{10}),
      al_list(int64_t{0}, int64_t{11}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{10}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{11}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto w2_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_w2"),
      al_list(int64_t{77}, int64_t{0}, int64_t{7}, int64_t{5}),
      al_list(int64_t{1}, int64_t{2}, int64_t{6}),
      al_list(int64_t{34}, int64_t{2}, int64_t{1}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{30}),
      al_list(int64_t{22}, int64_t{0}, int64_t{2}),
      al_list(int64_t{140}, "l", int64_t{8}),
      al_list(int64_t{141}, int64_t{8}),
      al_list(int64_t{28}, int64_t{8}, int64_t{8}),
      al_list(int64_t{76}, "ne", int64_t{0}, int64_t{2}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto w3_ir = xa_be_x64_remap_callee_saved(
    al_list(
      al_list(int64_t{0}, "xfn_w3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{7}),
      al_list(int64_t{11}, int64_t{3}, int64_t{1}),
      al_list(int64_t{1}, int64_t{0}, int64_t{3}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    fr_cs,
    nullptr,
    nullptr,
    nullptr
  );
  const auto checks = al_list(
    al_cons(al_sym("rev1m-1"), (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      rev1_mov,
      al_list(int64_t{148}, int64_t{1}, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{0})
    ))))),
    al_cons(al_sym("rev1m-2"), (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      rev1_mov,
      al_list(int64_t{148}, int64_t{0}, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{0})
    ))))),
    al_cons(al_sym("rev1l-1"), (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      rev1_lea,
      al_list(int64_t{148}, int64_t{1}, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{8})
    ))))),
    al_cons(al_sym("rev1l-2"), (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      rev1_lea,
      al_list(int64_t{148}, int64_t{0}, int64_t{0}, int64_t{7}, int64_t{0}, int64_t{8})
    ))))),
    al_cons(al_sym("rev2-jmps"), xa_be_x64_ir_has_exact_op_p(rev2_jmps, al_list(int64_t{10}, int64_t{7}, int64_t{7}))),
    al_cons(al_sym("w2-mul5"), xa_be_x64_ir_has_exact_op_p(
      w2_ir,
      al_list(int64_t{148}, int64_t{0}, int64_t{7}, int64_t{7}, int64_t{2}, int64_t{0})
    )),
    al_cons(al_sym("w2-shl1"), xa_be_x64_ir_has_exact_op_p(
      w2_ir,
      al_list(int64_t{148}, int64_t{2}, int64_t{6}, int64_t{6}, int64_t{0}, int64_t{0})
    )),
    al_cons(al_sym("w2-test"), xa_be_x64_ir_has_exact_op_p(w2_ir, al_list(int64_t{13}, int64_t{0}, int64_t{7}))),
    al_cons(al_sym("w2-no-setcc"), (!(al_truthy(xa_be_x64_ir_has_op_p(w2_ir, int64_t{140}))))),
    al_cons(al_sym("w2-cmov"), xa_be_x64_ir_has_exact_op_p(w2_ir, al_list(int64_t{76}, "l", int64_t{0}, int64_t{2}))),
    al_cons(al_sym("w3-no-push"), (!(al_truthy(xa_be_x64_ir_has_op_p(w3_ir, int64_t{18}))))),
    al_cons(al_sym("w3-no-pop"), (!(al_truthy(xa_be_x64_ir_has_op_p(w3_ir, int64_t{19})))))
  );
  if (al_truthy(xa_be_x64_all_pairs_t(checks))) {
    return true;
  } else {
    return checks;
  }
}

/// Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`.
[[nodiscard]] AlVal xa_be_x64_ir_has_op_at_p(auto ir, auto op, auto idx, auto val) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) &&
    (al_head(al_head(ir)) == op) &&
    al_equal(al_nth(idx, al_head(ir)), val)) {
    return true;
  } else {
    return xa_be_x64_ir_has_op_at_p(al_tail(ir), op, idx, val);
  }
}

/// Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
/// loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
/// that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
[[nodiscard]] AlVal xa_be_x64_cg3_selftest() {
  const auto fr0 = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto cmod0 = xa_cmod_new();
  const auto src = "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))";
  const auto pr = xa_air_parse_str(src);
  const auto md = al_if(al_truthy(al_head(pr)), [&]() { return al_tail(pr); }, [&]() { return nullptr; });
  const auto res = al_if(al_is_null(md), [&]() { return xa_air_err("cg3 parse"); }, [&]() { return xa_be_x64_compile_mod(md, AlMap{}, cmod0, nullptr); });
  const auto irs = al_if(al_truthy(xa_air_err_p(res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(res)); });
  const auto tag_ir = al_if(al_is_null(irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, irs); });
  const auto tag2_ir = al_if(al_is_null(irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, irs); });
  const auto ctz_ir = al_if(al_is_null(irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, irs); });
  const auto rot_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_cg3r"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{10}),
      al_list(int64_t{51}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{22}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ge", int64_t{30}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{11}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto inv_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_cg3i"),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{10}, int64_t{0}, int64_t{100}),
      al_list(int64_t{5}, "ge", int64_t{30}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{11}, int64_t{0}, int64_t{1}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto call_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_cg3c"),
      al_list(int64_t{4}, int64_t{3}, int64_t{0}),
      al_list(int64_t{51}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{10}, int64_t{3}, int64_t{100}),
      al_list(int64_t{5}, "ge", int64_t{30}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{9}, "rt_cg3_probe"),
      al_list(int64_t{11}, int64_t{3}, int64_t{1}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{0}, int64_t{3}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto lea_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_cg3l"),
      al_list(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{-1}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{30}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{-1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{16}),
      al_list(int64_t{23}, int64_t{1}, int64_t{0}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    fr0,
    nullptr,
    nullptr
  );
  const auto checks = al_list(
    al_cons(al_sym("parse"), (!al_is_null(md))),
    al_cons(al_sym("compile"), (!al_truthy(xa_air_err_p(res)))),
    al_cons(al_sym("ir-check"), al_and(
      (!al_is_null(irs)),
      [&]() -> AlVal {
        return xa_be_x64_check_all_fns_ir(irs, xa_air_mod_funcs(md));
      }
    )),
    al_cons(al_sym("tag-test"), xa_be_x64_ir_has_op_at_p(tag_ir, int64_t{13}, int64_t{2}, int64_t{7})),
    al_cons(al_sym("tag-lea"), xa_be_x64_ir_has_op_at_p(tag_ir, int64_t{14}, int64_t{3}, int64_t{-1})),
    al_cons(al_sym("tag-no-and"), (!(al_truthy(xa_be_x64_ir_has_op_p(tag_ir, int64_t{31}))))),
    al_cons(al_sym("tag-no-cmp1"), (!(al_truthy(xa_be_x64_ir_has_cmp_imm_p(tag_ir, int64_t{1}))))),
    al_cons(al_sym("tag2-keeps-and"), xa_be_x64_ir_has_op_p(tag2_ir, int64_t{31})),
    al_cons(al_sym("ctz-bsf"), xa_be_x64_ir_has_op_p(ctz_ir, int64_t{78})),
    al_cons(al_sym("clz-bsr"), xa_be_x64_ir_has_op_p(ctz_ir, int64_t{139})),
    al_cons(al_sym("ctz-cmov"), (xa_be_x64_ir_count_op(ctz_ir, int64_t{76}, int64_t{0}) >= int64_t{2})),
    al_cons(al_sym("rot-inv"), xa_be_x64_ir_has_exact_op_p(rot_ir, al_list(int64_t{5}, "l", int64_t{21}))),
    al_cons(al_sym("rot-no-exit"), (!(al_truthy(xa_be_x64_ir_has_exact_op_p(rot_ir, al_list(int64_t{5}, "ge", int64_t{30})))))),
    al_cons(al_sym("rot-entry"), xa_be_x64_ir_has_exact_op_p(rot_ir, al_list(int64_t{7}, int64_t{20}))),
    al_cons(al_sym("rot-align"), xa_be_x64_ir_has_op_p(rot_ir, int64_t{51})),
    al_cons(al_sym("rot-order"), (xa_be_x64_ir_index_exact(rot_ir, al_list(int64_t{0}, int64_t{21}), int64_t{0}) < xa_be_x64_ir_index_exact(rot_ir, al_list(int64_t{0}, int64_t{20}), int64_t{0}))),
    al_cons(al_sym("inv-copy"), xa_be_x64_ir_has_exact_op_p(inv_ir, al_list(int64_t{5}, "l", int64_t{21}))),
    al_cons(al_sym("inv-ret-dup"), (xa_be_x64_ir_count_op(inv_ir, int64_t{21}, int64_t{0}) == int64_t{2})),
    al_cons(al_sym("call-no-align"), (!(al_truthy(xa_be_x64_ir_has_op_p(call_ir, int64_t{51}))))),
    al_cons(al_sym("lea-cse"), (xa_be_x64_ir_count_op(lea_ir, int64_t{14}, int64_t{0}) == int64_t{1}))
  );
  if (al_truthy(xa_be_x64_all_pairs_t(checks))) {
    return true;
  } else {
    return checks;
  }
}

/// Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`.
[[nodiscard]] AlVal xa_be_x64_all_pairs_t(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_truthy(al_tail(al_head(xs)))) {
    return nullptr;
  } else {
    return xa_be_x64_all_pairs_t(al_tail(xs));
  }
}

/// Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
/// destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
/// stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
/// name of the failing check.
[[nodiscard]] AlVal xa_be_x64_steady_selftest(auto cmod0) {
  const auto pro = al_list(
    sexp(int64_t{0}, "xfn_sst"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{16})
  );
  const auto hoist_in = xa_append_fast(
    pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{10}, int64_t{0}, int64_t{7}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{1}, int64_t{5}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{1}, int64_t{0}, int64_t{1}),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto hoist_out = xa_be_x64_stub_hoist(hoist_in, nullptr, nullptr, int64_t{-1000000000});
  const auto hoist_ok = al_and(
    (xa_be_x64_ir_index_exact(
      hoist_out,
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      int64_t{0}
    ) == int64_t{6}),
    [&]() -> AlVal {
      return xa_be_x64_ir_has_exact_op_p(hoist_out, sexp(int64_t{5}, "ne", ".Lt"));
    }
  );
  const auto spin_in = xa_append_fast(
    pro,
    al_list(
      sexp(int64_t{4}, int64_t{0}, int64_t{0}),
      sexp(int64_t{4}, int64_t{1}, int64_t{0}),
      sexp(int64_t{0}, ".Lloop"),
      sexp(int64_t{16}, int64_t{2}, "xd_spin_flag"),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{75}),
      sexp(int64_t{11}, int64_t{1}, int64_t{1}),
      sexp(int64_t{10}, int64_t{1}, int64_t{256}),
      sexp(int64_t{5}, "l", ".Lloop"),
      sexp(int64_t{7}, ".Lexit"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{4}, int64_t{0}, int64_t{1}),
      sexp(int64_t{7}, ".Lexit"),
      sexp(int64_t{0}, ".Lexit"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto spin_out = xa_be_x64_stub_hoist(spin_in, nullptr, nullptr, int64_t{-1000000000});
  const auto spin_ok = al_equal(spin_out, spin_in);
  const auto jrf_out = xa_be_x64_join_reload_fwd(
    xa_append_fast(
      pro,
      al_list(
        sexp(int64_t{0}, ".L1"),
        sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
        sexp(int64_t{10}, int64_t{2}, int64_t{32}),
        sexp(int64_t{5}, "g", ".Lj"),
        sexp(int64_t{11}, int64_t{6}, int64_t{8}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
        sexp(int64_t{0}, ".Lj"),
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
        sexp(int64_t{1}, int64_t{4}, int64_t{5}),
        sexp(int64_t{19}, int64_t{5}),
        sexp(int64_t{21})
      )
    )
  );
  const auto jrf_ok = al_and(
    xa_be_x64_ir_has_exact_op_p(jrf_out, sexp(int64_t{1}, int64_t{0}, int64_t{6})),
    [&]() -> AlVal {
      return (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
        jrf_out,
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24})
      ))));
    }
  );
  const auto rtc_in = al_list(
    sexp(int64_t{0}, "xfn_rtc"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{18}, int64_t{3}),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto rtc_out = xa_be_x64_rt_tailcall(rtc_in, nullptr);
  const auto rtc_ok = (al_equal(al_head(al_reverse(rtc_out)), sexp(int64_t{7}, "rt_b_cons")) &&
    (!(al_truthy(xa_be_x64_ir_has_op_p(rtc_out, int64_t{9})))) &&
    al_equal(xa_be_x64_rt_tailcall(
      al_list(
        sexp(int64_t{9}, "rt_b_vec_ref"),
        sexp(int64_t{1}, int64_t{4}, int64_t{5}),
        sexp(int64_t{19}, int64_t{5}),
        sexp(int64_t{21})
      ),
      nullptr
    ), al_list(
      sexp(int64_t{9}, "rt_b_vec_ref"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )) &&
    al_equal(xa_be_x64_rt_tailcall(
      al_list(
        sexp(int64_t{9}, "rt_b_custom_unknown"),
        sexp(int64_t{1}, int64_t{4}, int64_t{5}),
        sexp(int64_t{19}, int64_t{5}),
        sexp(int64_t{21})
      ),
      nullptr
    ), al_list(
      sexp(int64_t{9}, "rt_b_custom_unknown"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )) &&
    ((xa_be_x64_steady_prescan(rtc_in, nullptr, nullptr, nullptr, int64_t{0}) & int64_t{10}) == int64_t{2}) &&
    ((xa_be_x64_steady_prescan(
      al_cons(sexp(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-40}), rtc_in),
      nullptr,
      nullptr,
      nullptr,
      int64_t{0}
    ) & int64_t{8}) == int64_t{8}));
  const auto gs_in = al_list(
    sexp(int64_t{0}, "xfn_gs"),
    sexp(int64_t{70}, int64_t{11}, int64_t{504}),
    sexp(int64_t{22}, int64_t{4}, int64_t{11}),
    sexp(int64_t{5}, "be", "rt_sb_stack_err"),
    sexp(int64_t{28}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Ltrap"),
    sexp(int64_t{1}, int64_t{0}, int64_t{7}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Ltrap"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{9}, "rt_err_type"),
    sexp(int64_t{75})
  );
  const auto gs_out = xa_be_x64_guard_sink(gs_in, cmod0);
  const auto gs_ok = ((xa_be_x64_ir_index_exact(
      gs_out,
      sexp(int64_t{70}, int64_t{11}, int64_t{504}),
      int64_t{0}
    ) == int64_t{6}) &&
    al_equal(al_nth(int64_t{9}, gs_out), sexp(int64_t{18}, int64_t{5})));
  const auto gs_call_in = al_list(
    sexp(int64_t{0}, "xfn_gs2"),
    sexp(int64_t{70}, int64_t{11}, int64_t{504}),
    sexp(int64_t{22}, int64_t{4}, int64_t{11}),
    sexp(int64_t{5}, "be", "rt_sb_stack_err"),
    sexp(int64_t{28}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Ltrap"),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Ltrap"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{9}, "rt_err_type"),
    sexp(int64_t{75})
  );
  const auto gs_call_ok = al_equal(xa_be_x64_guard_sink(gs_call_in, cmod0), gs_call_in);
  const auto gc_pro = al_list(
    sexp(int64_t{0}, "xfn_gc_hoist2"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{2}),
    sexp(int64_t{12}, int64_t{4}, int64_t{32})
  );
  const auto gc_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{10}, int64_t{0}, int64_t{7}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{9}, "rt_alloc"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto gc_ok = al_equal(xa_be_x64_stub_hoist(gc_in, nullptr, nullptr, int64_t{-1000000000}), gc_in);
  const auto raw_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{10}, int64_t{0}, int64_t{7}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{9}, "rt_alloc"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto raw_ok = xa_be_x64_ir_has_exact_op_p(
    xa_be_x64_stub_hoist(raw_in, nullptr, nullptr, int64_t{-1000000000}),
    sexp(int64_t{5}, "ne", ".Lt")
  );
  const auto sib_ok = (al_eq(xa_be_x64_sh_slot_touch(
      sexp(int64_t{44}, int64_t{0}, int64_t{7}, int64_t{5}),
      int64_t{-16},
      nullptr
    ), al_sym("use")) &&
    al_eq(xa_be_x64_sh_slot_touch(
      sexp(int64_t{45}, int64_t{7}, int64_t{5}, int64_t{0}),
      int64_t{-16},
      nullptr
    ), al_sym("use")) &&
    al_eq(xa_be_x64_sh_slot_touch(sexp(int64_t{1}, int64_t{4}, int64_t{5}), int64_t{-16}, nullptr), al_sym("kill")) &&
    al_eq(xa_be_x64_sh_slot_touch(sexp(int64_t{9}, "rt_alloc"), int64_t{-16}, true), al_sym("use")) &&
    al_is_null(xa_be_x64_sh_slot_touch(sexp(int64_t{9}, "rt_alloc"), int64_t{-40}, nullptr)));
  const auto grow_ok = al_and(
    xa_be_x64_gs_grow_p(sexp(int64_t{11}, int64_t{4}, int64_t{-8})),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_gs_grow_p(sexp(int64_t{24}, int64_t{4}, int64_t{0})),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_gs_grow_p(sexp(int64_t{14}, int64_t{4}, int64_t{4}, int64_t{-64})),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_gs_grow_p(sexp(int64_t{72}, int64_t{5}, int64_t{-16}, int64_t{4})),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_gs_grow_p(sexp(int64_t{73}, int64_t{5}, int64_t{-16}, int64_t{4})),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_gs_grow_p(sexp(int64_t{177}, int64_t{4})),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_sh_rbp_escape_p(sexp(int64_t{71}, int64_t{70056}, int64_t{5})),
                            [&]() -> AlVal {
                              return (!(al_truthy(xa_be_x64_gs_grow_p(sexp(int64_t{11}, int64_t{4}, int64_t{8})))));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto nl_slot_in = al_list(
    sexp(int64_t{0}, "xfn_nl_slot"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{48}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{7}),
    sexp(int64_t{0}, ".L1"),
    sexp(int64_t{10}, int64_t{6}, int64_t{0}),
    sexp(int64_t{5}, "ne", ".Ls"),
    sexp(int64_t{10}, int64_t{2}, int64_t{10}),
    sexp(int64_t{5}, "ae", "xjtd_0"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
    sexp(int64_t{15}, int64_t{11}, "xjtbl_0"),
    sexp(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{2}),
    sexp(int64_t{60}, int64_t{11}),
    sexp(int64_t{0}, ".Ls"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{8}),
    sexp(int64_t{7}, ".Lt"),
    sexp(int64_t{0}, "xjtd_0"),
    sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lt"),
    sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto nl_slot_ok = al_equal(xa_be_x64_stub_hoist(nl_slot_in, nullptr, nullptr, int64_t{-1000000000}), nl_slot_in);
  const auto nl_r11_in = al_list(
    sexp(int64_t{0}, "xfn_nl_r11"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{16}),
    sexp(int64_t{0}, ".L1"),
    sexp(int64_t{10}, int64_t{6}, int64_t{0}),
    sexp(int64_t{5}, "ne", ".Ls"),
    sexp(int64_t{7}, "xjtd_0"),
    sexp(int64_t{0}, ".Ls"),
    sexp(int64_t{4}, int64_t{11}, int64_t{999}),
    sexp(int64_t{7}, ".Lt"),
    sexp(int64_t{0}, "xjtd_0"),
    sexp(int64_t{1}, int64_t{0}, int64_t{11}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lt"),
    sexp(int64_t{1}, int64_t{0}, int64_t{11}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto nl_r11_ok = al_equal(xa_be_x64_stub_hoist(nl_r11_in, nullptr, nullptr, int64_t{-1000000000}), nl_r11_in);
  const auto nl_gs_call_in = al_list(
    sexp(int64_t{0}, "xfn_nl_gsc"),
    sexp(int64_t{70}, int64_t{11}, int64_t{504}),
    sexp(int64_t{22}, int64_t{4}, int64_t{11}),
    sexp(int64_t{5}, "be", "rt_sb_stack_err"),
    sexp(int64_t{10}, int64_t{2}, int64_t{10}),
    sexp(int64_t{5}, "ae", "xjtd_0"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{12}, int64_t{4}, int64_t{16}),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, "xjtd_0"),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{21})
  );
  const auto nl_gs_call_ok = al_equal(xa_be_x64_guard_sink(nl_gs_call_in, cmod0), nl_gs_call_in);
  const auto nl_gs_fl_in = al_list(
    sexp(int64_t{0}, "xfn_nl_gsf"),
    sexp(int64_t{70}, int64_t{11}, int64_t{504}),
    sexp(int64_t{22}, int64_t{4}, int64_t{11}),
    sexp(int64_t{5}, "be", "rt_sb_stack_err"),
    sexp(int64_t{10}, int64_t{7}, int64_t{0}),
    sexp(int64_t{5}, "e", ".Lret"),
    sexp(int64_t{10}, int64_t{6}, int64_t{5}),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{0}),
    sexp(int64_t{7}, "xjtd_0"),
    sexp(int64_t{0}, "xjtd_0"),
    sexp(int64_t{76}, "g", int64_t{0}, int64_t{7}),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lret"),
    sexp(int64_t{4}, int64_t{0}, int64_t{0}),
    sexp(int64_t{21})
  );
  const auto nl_gs_fl_ok = al_equal(xa_be_x64_guard_sink(nl_gs_fl_in, cmod0), nl_gs_fl_in);
  const auto fx_oks = xa_be_x64_steady_selftest_fx(cmod0, gc_pro);
  const auto fx_guard_ok = al_nth(int64_t{0}, fx_oks);
  const auto fx_sete_ok = al_nth(int64_t{1}, fx_oks);
  const auto xt_ok = al_nth(int64_t{2}, fx_oks);
  const auto fx_groot_in = nullptr;
  if (!al_truthy(hoist_ok)) {
    return al_sym("stub-hoist");
  } else if (!al_truthy(spin_ok)) {
    return al_sym("stub-hoist-spin-pause");
  } else if (!al_truthy(jrf_ok)) {
    return al_sym("join-reload-fwd");
  } else if (!al_truthy(rtc_ok)) {
    return al_sym("rt-tailcall");
  } else if (!al_truthy(gs_ok)) {
    return al_sym("guard-sink");
  } else if (!al_truthy(gs_call_ok)) {
    return al_sym("guard-sink-call-reach");
  } else if (!al_truthy(gc_ok)) {
    return al_sym("stub-hoist-gc-root-slot");
  } else if (!al_truthy(raw_ok)) {
    return al_sym("stub-hoist-raw-slot");
  } else if (!al_truthy(sib_ok)) {
    return al_sym("slot-touch-sib-rbp");
  } else if (!al_truthy(grow_ok)) {
    return al_sym("guard-sink-rsp-write");
  } else if (!al_truthy(nl_slot_ok)) {
    return al_sym("stub-hoist-nonlocal-slot");
  } else if (!al_truthy(nl_r11_ok)) {
    return al_sym("stub-hoist-nonlocal-r11");
  } else if (!al_truthy(nl_gs_call_ok)) {
    return al_sym("guard-sink-nonlocal-call");
  } else if (!al_truthy(nl_gs_fl_ok)) {
    return al_sym("guard-sink-nonlocal-flags");
  } else if (!al_truthy(fx_guard_ok)) {
    return al_sym("stub-hoist-fx-guard-r1");
  } else if (!al_truthy(fx_sete_ok)) {
    return al_sym("stub-hoist-sete-narrow");
  } else if (!al_truthy(xt_ok)) {
    return al_sym("fix-ext-jcc-stripped-frame");
  } else if (!al_truthy(xa_be_x64_steady_ovf_r11_ok_p())) {
    return al_sym("tc-ovf-r11-dead-cfg");
  } else {
    return true;
  }
}

/// Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
/// and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
// local
[[nodiscard]] AlVal xa_be_x64_steady_ovf_r11_ok_p() {
  const auto ir_dead = al_list(
    sexp(int64_t{0}, "xfn_d"),
    sexp(int64_t{70}, int64_t{11}, int64_t{600}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{11}),
    sexp(int64_t{150}, int64_t{200}, int64_t{0}),
    sexp(int64_t{29}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "ne", ".Lt"),
    sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-96}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lt"),
    sexp(int64_t{1}, int64_t{6}, int64_t{7}),
    sexp(int64_t{9}, "rt_err_i64_val")
  );
  const auto out_dead = xa_be_x64_tc_ovf_leaf_fwd(ir_dead);
  const auto ir_live = al_list(
    sexp(int64_t{0}, "xfn_l"),
    sexp(int64_t{70}, int64_t{11}, int64_t{600}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{11}),
    sexp(int64_t{150}, int64_t{200}, int64_t{0}),
    sexp(int64_t{29}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "ne", ".Lt"),
    sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-96}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Lt"),
    sexp(int64_t{1}, int64_t{0}, int64_t{11}),
    sexp(int64_t{21})
  );
  const auto out_live = xa_be_x64_tc_ovf_leaf_fwd(ir_live);
  const auto ir_bsr = al_list(
    sexp(int64_t{0}, "xfn_b"),
    sexp(int64_t{70}, int64_t{11}, int64_t{600}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{11}),
    sexp(int64_t{78}, int64_t{11}, int64_t{7}),
    sexp(int64_t{1}, int64_t{0}, int64_t{11}),
    sexp(int64_t{21})
  );
  const auto out_bsr = xa_be_x64_tc_ovf_leaf_fwd(ir_bsr);
  return al_and(
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(out_dead, sexp(int64_t{70}, int64_t{11}, int64_t{600}))))),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_exact_op_p(out_dead, sexp(int64_t{70}, int64_t{0}, int64_t{600})),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(out_live, sexp(int64_t{70}, int64_t{11}, int64_t{600})),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_exact_op_p(out_live, sexp(int64_t{70}, int64_t{0}, int64_t{600})),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_exact_op_p(out_bsr, sexp(int64_t{70}, int64_t{11}, int64_t{600})),
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_x64_r11_dead_cfg_p(
                        al_list(sexp(int64_t{1}, int64_t{0}, int64_t{7})),
                        AlMap{},
                        nullptr
                      ))));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
/// `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
[[nodiscard]] AlVal xa_be_x64_steady_selftest_fx(auto cmod0, auto gc_pro) {
  const auto fx_groot_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{4}, int64_t{11}, int64_t{3}),
      sexp(int64_t{37}, int64_t{0}, int64_t{11}),
      sexp(int64_t{13}, int64_t{0}, int64_t{7}),
      sexp(int64_t{5}, "e", ".Ls"),
      sexp(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_or_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{25}, int64_t{0}, int64_t{6}),
      sexp(int64_t{13}, int64_t{0}, int64_t{7}),
      sexp(int64_t{5}, "e", ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{7}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{16}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_and_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{31}, int64_t{0}, int64_t{7}),
      sexp(int64_t{28}, int64_t{0}, int64_t{0}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{7}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{16}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_rld_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
      sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
      sexp(int64_t{13}, int64_t{1}, int64_t{7}),
      sexp(int64_t{5}, "e", ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{7}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{16}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_impl_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{3}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_impl2_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{6}, int64_t{7}),
      sexp(int64_t{4}, int64_t{11}, int64_t{3}),
      sexp(int64_t{37}, int64_t{6}, int64_t{11}),
      sexp(int64_t{1}, int64_t{1}, int64_t{6}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{7}, ".L2"),
      sexp(int64_t{0}, ".L2"),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{8}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{8}, int64_t{6}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{8}),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_rawslot_in = al_list(
    sexp(int64_t{0}, "xfn_p"),
    sexp(int64_t{18}, int64_t{5}),
    sexp(int64_t{1}, int64_t{5}, int64_t{4}),
    sexp(int64_t{20}, int64_t{4}),
    sexp(int64_t{20}, int64_t{7}),
    sexp(int64_t{20}, int64_t{7}),
    sexp(int64_t{20}, int64_t{7}),
    sexp(int64_t{20}, int64_t{7}),
    sexp(int64_t{12}, int64_t{4}, int64_t{16}),
    sexp(int64_t{0}, ".L1"),
    sexp(int64_t{1}, int64_t{0}, int64_t{7}),
    sexp(int64_t{4}, int64_t{11}, int64_t{3}),
    sexp(int64_t{37}, int64_t{0}, int64_t{11}),
    sexp(int64_t{13}, int64_t{0}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Ls"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{6}),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{7}, ".Lend"),
    sexp(int64_t{0}, ".Ls"),
    sexp(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{0}),
    sexp(int64_t{7}, ".Lt"),
    sexp(int64_t{0}, ".Lt"),
    sexp(int64_t{4}, int64_t{2}, int64_t{8}),
    sexp(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
    sexp(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
    sexp(int64_t{9}, "rt_b_cons"),
    sexp(int64_t{0}, ".Lend"),
    sexp(int64_t{1}, int64_t{4}, int64_t{5}),
    sexp(int64_t{19}, int64_t{5}),
    sexp(int64_t{21})
  );
  const auto fx_guard_ok = (al_equal(xa_be_x64_stub_hoist(fx_groot_in, nullptr, nullptr, int64_t{-1000000000}), fx_groot_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_or_in, nullptr, nullptr, int64_t{-1000000000}), fx_or_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_and_in, nullptr, nullptr, int64_t{-1000000000}), fx_and_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_rld_in, nullptr, nullptr, int64_t{-1000000000}), fx_rld_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_impl_in, nullptr, nullptr, int64_t{-1000000000}), fx_impl_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_impl2_in, nullptr, nullptr, int64_t{-1000000000}), fx_impl2_in) &&
    al_equal(xa_be_x64_stub_hoist(fx_rawslot_in, nullptr, nullptr, int64_t{-1000000000}), fx_rawslot_in));
  const auto fx_sete_g_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "g", ".Ls"),
      sexp(int64_t{4}, int64_t{3}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_sete_ld_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{3}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-24}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_sete_cmov_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{7}, ".L2"),
      sexp(int64_t{0}, ".L2"),
      sexp(int64_t{76}, "ne", int64_t{2}, int64_t{6}),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{3}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_sete_wk_in = xa_append_fast(
    gc_pro,
    al_list(
      sexp(int64_t{0}, ".L1"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{1}, int64_t{0}),
      sexp(int64_t{31}, int64_t{1}, int64_t{7}),
      sexp(int64_t{140}, "e", int64_t{2}),
      sexp(int64_t{141}, int64_t{2}),
      sexp(int64_t{7}, ".L2"),
      sexp(int64_t{0}, ".L2"),
      sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
      sexp(int64_t{28}, int64_t{2}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Ls"),
      sexp(int64_t{4}, int64_t{3}, int64_t{7}),
      sexp(int64_t{7}, ".Lend"),
      sexp(int64_t{0}, ".Ls"),
      sexp(int64_t{1}, int64_t{3}, int64_t{0}),
      sexp(int64_t{7}, ".Lt"),
      sexp(int64_t{0}, ".Lt"),
      sexp(int64_t{9}, "rt_b_cons"),
      sexp(int64_t{0}, ".Lend"),
      sexp(int64_t{1}, int64_t{4}, int64_t{5}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto fx_sete_ok = al_and(
    xa_be_x64_ir_has_exact_op_p(
      xa_be_x64_stub_hoist(fx_sete_g_in, nullptr, nullptr, int64_t{-1000000000}),
      sexp(int64_t{5}, "g", ".Lt")
    ),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_exact_op_p(
          xa_be_x64_stub_hoist(fx_sete_ld_in, nullptr, nullptr, int64_t{-1000000000}),
          sexp(int64_t{5}, "ne", ".Lt")
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(
              xa_be_x64_stub_hoist(fx_sete_cmov_in, nullptr, nullptr, int64_t{-1000000000}),
              sexp(int64_t{5}, "ne", ".Lt")
            ),
            [&]() -> AlVal {
              return xa_be_x64_ir_has_exact_op_p(
                xa_be_x64_stub_hoist(fx_sete_wk_in, nullptr, nullptr, int64_t{-1000000000}),
                sexp(int64_t{5}, "ne", ".Lt")
              );
            }
          );
        }
      );
    }
  );
  const auto xt_in = al_list(
    sexp(int64_t{0}, "xfn_xt"),
    sexp(int64_t{28}, int64_t{7}, int64_t{7}),
    sexp(int64_t{5}, "e", ".Ltail"),
    sexp(int64_t{4}, int64_t{0}, int64_t{7}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, ".Ltail"),
    sexp(int64_t{7}, "rt_b_map_get")
  );
  const auto xt_fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto xt_ok = (al_equal(al_head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, nullptr)), xt_in) &&
    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
      al_head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, true)),
      sexp(int64_t{5}, "e", ".Ltail")
    )))));
  return al_list(fx_guard_ok, fx_sete_ok, xt_ok);
}

/// Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
/// and strict guard-checker enforcement of minimum frame size and skip-target matching.
[[nodiscard]] AlVal xa_be_x64_guard_selftest(auto cmod0) {
  const auto pr = xa_air_parse_str("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))");
  const auto m = al_if(al_truthy(al_head(pr)), [&]() { return al_tail(pr); }, [&]() { return nullptr; });
  const auto fmap = al_put(al_put(AlMap{}, "bigf_alloca", al_list("xfn_bigf_alloca", "xclo_bigf_alloca", int64_t{1})), "smallf_alloca", al_list("xfn_smallf_alloca", "xclo_smallf_alloca", int64_t{1}));
  const auto cr = al_if(al_is_null(m), [&]() { return xa_air_err("parse"); }, [&]() { return xa_be_x64_compile_mod_opts(m, fmap, cmod0, nullptr, true); });
  const auto irs = al_if(al_truthy(xa_air_err_p(cr)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(cr)); });
  const auto big_ir = al_if(al_is_pair(irs), [&]() { return al_nth(int64_t{0}, irs); }, [&]() { return nullptr; });
  const auto sml_ir = al_if((al_is_pair(irs) && al_is_pair(al_tail(irs))), [&]() { return al_nth(int64_t{1}, irs); }, [&]() { return nullptr; });
  const auto bad_fast = xa_be_x64_check_ir_full(
    al_list(
      al_list(int64_t{0}, "xfn_bf"),
      al_list(int64_t{70}, int64_t{11}, int64_t{504}),
      al_list(int64_t{22}, int64_t{4}, int64_t{11}),
      al_list(int64_t{5}, "be", "rt_sb_stack_err"),
      al_list(int64_t{21})
    ),
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{8208}
  );
  const auto bad_small = xa_be_x64_check_ir_full(
    al_list(
      al_list(int64_t{0}, "xfn_bs"),
      al_list(int64_t{70}, int64_t{11}, int64_t{504}),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "e", ".Lsg_0"),
      al_list(int64_t{11}, int64_t{11}, int64_t{4112}),
      al_list(int64_t{5}, "b", "rt_sb_stack_err"),
      al_list(int64_t{22}, int64_t{4}, int64_t{11}),
      al_list(int64_t{5}, "be", "rt_sb_stack_err"),
      al_list(int64_t{0}, ".Lsg_0"),
      al_list(int64_t{21})
    ),
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{8208}
  );
  const auto bad_skip = xa_be_x64_check_ir_full(
    al_list(
      al_list(int64_t{0}, "xfn_bk"),
      al_list(int64_t{70}, int64_t{11}, int64_t{504}),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "e", ".Lwrong"),
      al_list(int64_t{11}, int64_t{11}, int64_t{8208}),
      al_list(int64_t{5}, "b", "rt_sb_stack_err"),
      al_list(int64_t{22}, int64_t{4}, int64_t{11}),
      al_list(int64_t{5}, "be", "rt_sb_stack_err"),
      al_list(int64_t{0}, ".Lsg_0"),
      al_list(int64_t{21})
    ),
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{8208}
  );
  const auto ok_big = xa_be_x64_check_ir_full(
    al_list(
      al_list(int64_t{0}, "xfn_ok"),
      al_list(int64_t{70}, int64_t{11}, int64_t{504}),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "e", ".Lsg_0"),
      al_list(int64_t{11}, int64_t{11}, int64_t{8208}),
      al_list(int64_t{5}, "b", "rt_sb_stack_err"),
      al_list(int64_t{22}, int64_t{4}, int64_t{11}),
      al_list(int64_t{5}, "be", "rt_sb_stack_err"),
      al_list(int64_t{0}, ".Lsg_0"),
      al_list(int64_t{21})
    ),
    nullptr,
    int64_t{0},
    nullptr,
    int64_t{8208}
  );
  const auto ok_al16 = xa_be_x64_check_ir_full(
    al_list(al_list(int64_t{51}), al_list(int64_t{0}, "rt_al16"), al_list(int64_t{21})),
    nullptr,
    int64_t{0},
    true,
    int64_t{0}
  );
  const auto ok_al32 = xa_be_x64_check_ir_full(
    al_list(al_list(int64_t{191}), al_list(int64_t{0}, "rt_al32"), al_list(int64_t{21})),
    nullptr,
    int64_t{0},
    true,
    int64_t{0}
  );
  const auto bad_al = xa_be_x64_check_ir_full(
    al_list(al_list(int64_t{51}), al_list(int64_t{21})),
    nullptr,
    int64_t{0},
    true,
    int64_t{0}
  );
  const auto ok = al_and(
    (!al_truthy(xa_air_err_p(cr))),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(big_ir),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_chk_guard_at_p(al_tail(big_ir), int64_t{8208}),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_exact_op_p(big_ir, al_list(int64_t{28}, int64_t{11}, int64_t{11})),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_exact_op_p(big_ir, al_list(int64_t{5}, "b", "rt_sb_stack_err")),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(sml_ir),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_chk_guard_at_p(al_tail(sml_ir), int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(sml_ir, al_list(int64_t{28}, int64_t{11}, int64_t{11}))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(sml_ir, al_list(int64_t{5}, "b", "rt_sb_stack_err"))))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(al_head(bad_fast)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_null(al_head(bad_small)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_null(al_head(bad_skip)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_head(ok_big),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_head(ok_al16),
                                                        [&]() -> AlVal {
                                                          return al_and(al_head(ok_al32), [&]() -> AlVal { return al_is_null(al_head(bad_al)); });
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(ok)) {
    return true;
  } else {
    return al_list(
      al_sym("cr"),
      (!al_truthy(xa_air_err_p(cr))),
      al_sym("big"),
      al_and(
        al_is_pair(big_ir),
        [&]() -> AlVal {
          return xa_be_x64_chk_guard_at_p(al_tail(big_ir), int64_t{8208});
        }
      ),
      al_sym("sml"),
      al_and(
        al_is_pair(sml_ir),
        [&]() -> AlVal {
          return xa_be_x64_chk_guard_at_p(al_tail(sml_ir), int64_t{0});
        }
      ),
      al_sym("bf"),
      al_head(bad_fast),
      al_sym("bs"),
      al_head(bad_small),
      al_sym("bk"),
      al_head(bad_skip),
      al_sym("ok"),
      al_head(ok_big)
    );
  }
}

/// Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label.
// local
[[nodiscard]] AlVal xa_be_x64_count_body_nil_scrubs(auto xs, auto seen_lbl, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto sl = al_or(
      seen_lbl,
      [&]() -> AlVal {
        return al_and(
          (op == int64_t{0}),
          [&]() -> AlVal {
            return xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins));
          }
        );
      }
    );
    const auto hit = al_and(
      sl,
      [&]() -> AlVal {
        return ((op == int64_t{142}) &&
          (al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (al_nth(int64_t{2}, ins) < int64_t{-8}) &&
          al_equal(al_nth(int64_t{3}, ins), int64_t{7}));
      }
    );
    return xa_be_x64_count_body_nil_scrubs(
      al_tail(xs),
      sl,
      al_if(al_truthy(hit), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
/// while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
[[nodiscard]] AlVal xa_be_x64_backedge_scrub_selftest() {
  const auto src = "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))";
  const auto pr = xa_air_parse_str(src);
  const auto r_full = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), nullptr); }, [&]() { return xa_air_err("bs parse"); });
  const auto r_fast = al_if(al_truthy(al_head(pr)), [&]() { return xa_be_x64_compile_mod(al_tail(pr), AlMap{}, xa_cmod_new(), true); }, [&]() { return xa_air_err("bs parse"); });
  const auto irs_full = al_if(al_truthy(xa_air_err_p(r_full)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r_full)); });
  const auto irs_fast = al_if(al_truthy(xa_air_err_p(r_fast)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r_fast)); });
  if (al_is_pair(irs_full) &&
    al_is_pair(irs_fast) &&
    (xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{0}, irs_full), nullptr, int64_t{0}) == int64_t{0}) &&
    (xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{1}, irs_fast), nullptr, int64_t{0}) == int64_t{0}) &&
    (xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{2}, irs_full), nullptr, int64_t{0}) > int64_t{0})) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("x64 selftest: backedge scrub: ", al_str(al_list(
  al_if(al_truthy(xa_air_err_p(r_full)), [&]() { return r_full; }, [&]() { return al_sym("ok"); }),
  al_if(al_truthy(xa_air_err_p(r_fast)), [&]() { return r_fast; }, [&]() { return al_sym("ok"); }),
  al_if(al_is_pair(irs_full), [&]() { return xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{0}, irs_full), nullptr, int64_t{0}); }, [&]() { return int64_t{-1}; }),
  al_if(al_is_pair(irs_fast), [&]() { return xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{1}, irs_fast), nullptr, int64_t{0}); }, [&]() { return int64_t{-1}; }),
  al_if(al_is_pair(irs_full), [&]() { return xa_be_x64_count_body_nil_scrubs(al_nth(int64_t{2}, irs_full), nullptr, int64_t{0}); }, [&]() { return int64_t{-1}; })
)))));
  }
}

/// Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
/// arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
/// Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
[[nodiscard]] AlVal xa_be_x64_selftest() {
  [[maybe_unused]] const auto _jtbl_mask_check = xa_be_x64_jtbl_mask_selftest();
  [[maybe_unused]] const auto _bs_scrub_check = xa_be_x64_backedge_scrub_selftest();
  [[maybe_unused]] const auto _peep_sext_check = xa_be_x64_peep_sext_selftest();
  [[maybe_unused]] const auto _peep_ctz_check = xa_be_x64_peep_ctz_selftest();
  [[maybe_unused]] const auto _rotate_check = xa_be_x64_rotate_selftest();
  [[maybe_unused]] const auto _mmio_check = xa_be_x64_mmio_selftest();
  [[maybe_unused]] const auto _crf_demote_check = xa_be_x64_crf_demote_selftest();
  [[maybe_unused]] const auto _nhr_harden_check = xa_be_x64_nhr_harden_selftest();
  [[maybe_unused]] const auto _dss_nhr_check = xa_be_x64_dss_nhr_selftest();
  [[maybe_unused]] const auto _vsib_check = xa_be_x64_vsib_selftest();
  [[maybe_unused]] const auto _raw_mv_peep_check = xa_be_x64_raw_mv_peep_selftest();
  [[maybe_unused]] const auto _noop_tmpsave_check = xa_be_x64_noop_tmpsave_selftest();
  [[maybe_unused]] const auto _word_abi_check = xa_word_abi_selftest();
  const auto abi_vec = xa_be_x64_rt_abi("rt_b_vec");
  const auto abi_cons = xa_be_x64_rt_abi("rt_b_cons");
  const auto abi_fxadd = xa_be_x64_rt_abi("rt_b_fx_add");
  const auto abi_vsum = xa_be_x64_rt_abi("rt_b_i64_vec_sum");
  const auto abi_auw = xa_be_x64_rt_abi("rt_arena_unwind_to");
  const auto abi_self = xa_be_x64_rt_abi("rt_b_self");
  const auto abi_unk = xa_be_x64_rt_abi("rt_b_custom_unknown");
  const auto abi_schk = xa_be_x64_rt_abi("rt_slice_chk");
  const auto abi_srstr = xa_be_x64_rt_abi("rt_str_range_to_str");
  const auto abi_srsym = xa_be_x64_rt_abi("rt_str_range_to_sym");
  const auto abi_mgsr = xa_be_x64_rt_abi("rt_map_get_str_range");
  const auto abi_sreq = xa_be_x64_rt_abi("rt_str_range_eq");
  const auto abi_nump = xa_be_x64_rt_abi("rt_b_numberp");
  const auto abi_v2i = xa_be_x64_rt_abi("rt_val_to_i64");
  const auto abi_i2v = xa_be_x64_rt_abi("rt_i64_to_val");
  const auto abi_fbox = xa_be_x64_rt_abi("rt_f64_box_slow");
  const auto abi_rst = xa_be_x64_rt_abi("rt_b_recv_stash_take");
  const auto abi_rsp = xa_be_x64_rt_abi("rt_b_recv_stash_put");
  const auto abi_rdl = xa_be_x64_rt_abi("rt_b_recv_deadline");
  const auto abi_rmb = xa_be_x64_rt_abi("rt_b_recv_mbox_raw");
  const auto abi_par = xa_be_x64_rt_abi("rt_b_par_run");
  const auto abi_fut = xa_be_x64_rt_abi("rt_b_future");
  const auto abi_frc = xa_be_x64_rt_abi("rt_b_force");
  const auto abi_spw = xa_be_x64_rt_abi("rt_b_spawn");
  const auto abi_snd = xa_be_x64_rt_abi("rt_b_send");
  const auto abi_rcv = xa_be_x64_rt_abi("rt_b_recv");
  const auto abi_rtm = xa_be_x64_rt_abi("rt_b_recv_timeout");
  const auto abi_mon = xa_be_x64_rt_abi("rt_b_monitor");
  const auto abi_pmp = xa_be_x64_rt_abi("rt_b_pmap");
  const auto abi_pmv = xa_be_x64_rt_abi("rt_b_pmap_vec");
  const auto abi_pfd = xa_be_x64_rt_abi("rt_b_pfold");
  const auto abi_hmc = xa_be_x64_rt_abi("rt_b_hmac_sha256");
  const auto hijack_fm = al_put(al_put(AlMap{}, "__xa_b_bogus", al_list("xfn_evil2", "xclo_evil2", int64_t{1})), "__xa_b_car", al_list("xfn_evil", "xclo_evil", int64_t{1}));
  return xa_be_x64_selftest_c2(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
    }
  );
}

/// Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c2(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = (al_equal(al_nth(int64_t{2}, abi_vec), true) &&
    al_eq(al_nth(int64_t{5}, abi_vec), al_sym("variadic")) &&
    al_equal(al_nth(int64_t{3}, abi_vec), true) &&
    al_is_null(al_nth(int64_t{2}, abi_cons)) &&
    al_eq(al_nth(int64_t{5}, abi_cons), al_sym("fixed")) &&
    al_equal(al_nth(int64_t{1}, abi_cons), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_fxadd)) &&
    al_is_null(al_nth(int64_t{3}, abi_fxadd)) &&
    al_equal(al_nth(int64_t{3}, abi_vsum), true) &&
    al_equal(al_nth(int64_t{3}, abi_self), true) &&
    al_is_null(al_nth(int64_t{3}, abi_auw)) &&
    al_is_null(al_nth(int64_t{2}, abi_unk)) &&
    al_equal(al_nth(int64_t{3}, abi_unk), true) &&
    (xa_list_len(al_nth(int64_t{4}, abi_unk)) == int64_t{25}) &&
    al_equal(al_nth(int64_t{1}, abi_schk), int64_t{3}) &&
    al_is_null(al_nth(int64_t{2}, abi_schk)) &&
    al_is_null(al_nth(int64_t{3}, abi_schk)) &&
    al_equal(al_nth(int64_t{1}, abi_srstr), int64_t{3}) &&
    al_is_null(al_nth(int64_t{2}, abi_srstr)) &&
    al_equal(al_nth(int64_t{3}, abi_srstr), true) &&
    al_equal(al_nth(int64_t{1}, abi_srsym), int64_t{3}) &&
    al_is_null(al_nth(int64_t{2}, abi_srsym)) &&
    al_equal(al_nth(int64_t{3}, abi_srsym), true) &&
    al_equal(al_nth(int64_t{1}, abi_mgsr), int64_t{4}) &&
    al_is_null(al_nth(int64_t{2}, abi_mgsr)) &&
    al_is_null(al_nth(int64_t{3}, abi_mgsr)) &&
    al_equal(al_nth(int64_t{1}, abi_sreq), int64_t{4}) &&
    al_is_null(al_nth(int64_t{2}, abi_sreq)) &&
    al_is_null(al_nth(int64_t{3}, abi_sreq)) &&
    al_equal(al_nth(int64_t{1}, abi_nump), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_nump)) &&
    al_is_null(al_nth(int64_t{3}, abi_nump)) &&
    al_equal(al_nth(int64_t{1}, abi_v2i), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_v2i)) &&
    al_is_null(al_nth(int64_t{3}, abi_v2i)) &&
    al_equal(al_nth(int64_t{1}, abi_i2v), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_i2v)) &&
    al_equal(al_nth(int64_t{3}, abi_i2v), true) &&
    al_equal(al_nth(int64_t{1}, abi_fbox), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_fbox)) &&
    al_equal(al_nth(int64_t{3}, abi_fbox), true) &&
    al_equal(al_nth(int64_t{1}, abi_rst), int64_t{0}) &&
    al_is_null(al_nth(int64_t{2}, abi_rst)) &&
    al_is_null(al_nth(int64_t{3}, abi_rst)) &&
    al_equal(al_nth(int64_t{1}, abi_rsp), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_rsp)) &&
    al_is_null(al_nth(int64_t{3}, abi_rsp)) &&
    al_equal(al_nth(int64_t{1}, abi_rdl), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_rdl)) &&
    al_is_null(al_nth(int64_t{3}, abi_rdl)) &&
    al_equal(al_nth(int64_t{1}, abi_rmb), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_rmb)) &&
    al_equal(al_nth(int64_t{3}, abi_rmb), true) &&
    al_equal(al_nth(int64_t{1}, abi_par), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_par)) &&
    al_equal(al_nth(int64_t{3}, abi_par), true) &&
    al_equal(al_nth(int64_t{1}, abi_fut), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_fut)) &&
    al_equal(al_nth(int64_t{3}, abi_fut), true) &&
    al_equal(al_nth(int64_t{1}, abi_frc), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_frc)) &&
    al_equal(al_nth(int64_t{3}, abi_frc), true) &&
    al_equal(al_nth(int64_t{1}, abi_spw), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_spw)) &&
    al_equal(al_nth(int64_t{3}, abi_spw), true) &&
    al_equal(al_nth(int64_t{1}, abi_snd), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_snd)) &&
    al_equal(al_nth(int64_t{3}, abi_snd), true) &&
    al_equal(al_nth(int64_t{1}, abi_rcv), int64_t{0}) &&
    al_is_null(al_nth(int64_t{2}, abi_rcv)) &&
    al_equal(al_nth(int64_t{3}, abi_rcv), true) &&
    al_equal(al_nth(int64_t{1}, abi_rtm), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_rtm)) &&
    al_equal(al_nth(int64_t{3}, abi_rtm), true) &&
    al_equal(al_nth(int64_t{1}, abi_mon), int64_t{1}) &&
    al_is_null(al_nth(int64_t{2}, abi_mon)) &&
    al_equal(al_nth(int64_t{3}, abi_mon), true) &&
    al_equal(al_nth(int64_t{1}, abi_pmp), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_pmp)) &&
    al_equal(al_nth(int64_t{3}, abi_pmp), true) &&
    al_equal(al_nth(int64_t{1}, abi_pmv), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_pmv)) &&
    al_equal(al_nth(int64_t{3}, abi_pmv), true) &&
    al_equal(al_nth(int64_t{1}, abi_pfd), int64_t{4}) &&
    al_is_null(al_nth(int64_t{2}, abi_pfd)) &&
    al_equal(al_nth(int64_t{3}, abi_pfd), true) &&
    al_equal(al_nth(int64_t{1}, abi_hmc), int64_t{2}) &&
    al_is_null(al_nth(int64_t{2}, abi_hmc)) &&
    al_equal(al_nth(int64_t{3}, abi_hmc), true) &&
    al_equal(xa_be_x64_clo_lbl("__xa_b_car", hijack_fm), "rt_clo_car") &&
    al_is_null(xa_be_x64_clo_lbl("__xa_b_bogus", hijack_fm)));
  const auto air_src = xa_be_x64_selftest_air_src();
  const auto pr = xa_air_parse_str(air_src);
  const auto parsed_ok = al_head(pr);
  const auto mod_ir = al_if(al_truthy(parsed_ok), [&]() { return al_tail(pr); }, [&]() { return nullptr; });
  const auto fn_lbl_map = [&]() -> AlVal {
    const auto m = AlMap{};
    const auto m_2 = al_put(m, "helper", al_list("xfn_helper", "xclo_helper", int64_t{7}));
    const auto m_3 = al_put(m_2, "arith_ops", al_list("xfn_arith_ops", "xclo_arith_ops", int64_t{4}));
    const auto m_4 = al_put(m_3, "fp10_mix", al_list("xfn_fp10_mix", "xclo_fp10_mix", int64_t{11}));
    const auto m_5 = al_put(m_4, "simd_mem", al_list("xfn_simd_mem", "xclo_simd_mem", int64_t{2}));
    const auto m_6 = al_put(m_5, "arena_catch_mv", al_list("xfn_arena_catch_mv", "xclo_arena_catch_mv", int64_t{2}));
    const auto m_7 = al_put(m_6, "tc_catch", al_list("xfn_tc_catch", "xclo_tc_catch", int64_t{3}));
    const auto m_8 = al_put(m_7, "tail_fp_target", al_list("xfn_tail_fp_target", "xclo_tail_fp_target", int64_t{2}));
    const auto m_9 = al_put(m_8, "tail_fp_swap", al_list("xfn_tail_fp_swap", "xclo_tail_fp_swap", int64_t{2}));
    const auto m_10 = al_put(m_9, "tail_leaf", al_list("xfn_tail_leaf", "xclo_tail_leaf", int64_t{2}));
    const auto m_11 = al_put(m_10, "self_gc", al_list("xfn_self_gc", "xclo_self_gc", int64_t{1}));
    const auto m_12 = al_put(m_11, "m3_features", al_list("xfn_m3_features", "xclo_m3_features", int64_t{4}));
    return m_12;
  }();
  const auto cmod0 = xa_cmod_new();
  const auto res_full = al_if(al_truthy(parsed_ok), [&]() { return xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, nullptr); }, [&]() { return xa_air_err("parse failed"); });
  const auto res_fast = al_if(al_truthy(parsed_ok), [&]() { return xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, true); }, [&]() { return xa_air_err("parse failed"); });
  const auto full_ok = al_and(
    (!al_truthy(xa_air_err_p(res_full))),
    [&]() -> AlVal {
      return xa_be_x64_check_all_fns_ir(
        al_nth(int64_t{0}, al_tail(res_full)),
        xa_air_mod_funcs(mod_ir)
      );
    }
  );
  const auto fast_ok = al_and(
    (!al_truthy(xa_air_err_p(res_fast))),
    [&]() -> AlVal {
      return xa_be_x64_check_all_fns_ir(
        al_nth(int64_t{0}, al_tail(res_fast)),
        xa_air_mod_funcs(mod_ir)
      );
    }
  );
  const auto m3_ir = al_if(al_truthy(full_ok), [&]() { return al_head(al_reverse(al_nth(int64_t{0}, al_tail(res_full)))); }, [&]() { return nullptr; });
  const auto arith_ir = al_if(al_truthy(full_ok), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{0}, al_tail(res_full))); }, [&]() { return nullptr; });
  const auto simd_ir = al_if(al_truthy(full_ok), [&]() { return al_nth(int64_t{3}, al_nth(int64_t{0}, al_tail(res_full))); }, [&]() { return nullptr; });
  const auto leaf_ir = al_if(al_truthy(full_ok), [&]() { return al_nth(int64_t{8}, al_nth(int64_t{0}, al_tail(res_full))); }, [&]() { return nullptr; });
  const auto self_gc_ir = al_if(al_truthy(full_ok), [&]() { return al_nth(int64_t{9}, al_nth(int64_t{0}, al_tail(res_full))); }, [&]() { return nullptr; });
  return xa_be_x64_selftest_c3(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
    }
  );
}

/// Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c3(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_and(
    full_ok,
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_op_p(arith_ir, int64_t{161}),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_op_p(arith_ir, int64_t{162}),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_x64_ir_has_op_p(arith_ir, int64_t{105})))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_op_p(simd_ir, int64_t{110}),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_be_x64_ir_has_op_p(simd_ir, int64_t{105})))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_x64_ir_has_op_p(leaf_ir, int64_t{76})))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_x64_ir_has_op_p(leaf_ir, int64_t{28})))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_op_p(m3_ir, int64_t{44}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_op_p(m3_ir, int64_t{60}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_op_p(m3_ir, int64_t{68}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_c"),
                                                [&]() -> AlVal {
                                                  return xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_t");
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto peep_ok = [&]() -> AlVal {
    if (al_truthy(full_ok)) {
      const auto p0 = xa_peephole_for_mod(
        al_head(al_nth(int64_t{0}, al_tail(res_full))),
        al_nth(int64_t{1}, al_tail(res_full))
      );
      return (al_is_pair(p0) && al_equal(al_head(p0), al_list(int64_t{0}, "xfn_helper")));
    } else {
      return nullptr;
    }
  }();
  const auto vb_src = "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))";
  const auto vb_pr = xa_air_parse_str(vb_src);
  const auto vb_res = [&]() -> AlVal {
    if (al_truthy(al_head(vb_pr))) {
      return xa_be_x64_compile_fn(
        al_head(xa_air_mod_funcs(al_tail(vb_pr))),
        fn_lbl_map,
        AlMap{},
        cmod0,
        nullptr
      );
    } else {
      return xa_air_err("vb parse failed");
    }
  }();
  const auto vb_ok = al_and(
    (!al_truthy(xa_air_err_p(vb_res))),
    [&]() -> AlVal {
      return al_and(
        al_head(xa_be_x64_check_ir(al_nth(int64_t{0}, al_tail(vb_res)), nullptr, int64_t{0})),
        [&]() -> AlVal {
          return (!(al_truthy(xa_be_x64_ir_has_op_p(al_nth(int64_t{0}, al_tail(vb_res)), int64_t{31}))));
        }
      );
    }
  );
  const auto cs_src = "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))";
  const auto cs_pr = xa_air_parse_str(cs_src);
  const auto cs_fn0 = al_if(al_truthy(al_head(cs_pr)), [&]() { return al_head(xa_air_mod_funcs(al_tail(cs_pr))); }, [&]() { return nullptr; });
  const auto cs_blk0 = al_if(al_is_null(cs_fn0), [&]() { return nullptr; }, [&]() { return xa_air_v_blk_at(xa_air_fn_blocks(cs_fn0), int64_t{0}); });
  const auto cs_insts = [&]() -> AlVal {
    if (al_is_null(cs_blk0)) {
      return nullptr;
    } else {
      return xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list("me", "val")),
            "l.clo.self",
            nullptr,
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), int64_t{1}),
          xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), int64_t{2})
        )
      );
    }
  }();
  const auto cs_fn1 = [&]() -> AlVal {
    if (al_is_null(cs_fn0)) {
      return nullptr;
    } else {
      return xa_air_mk_fn(
        xa_air_fn_name(cs_fn0),
        xa_air_fn_params(cs_fn0),
        xa_air_fn_rets(cs_fn0),
        xa_air_fn_effects(cs_fn0),
        xa_air_fn_caps(cs_fn0),
        xa_air_list_to_vec(
          al_list(
            xa_air_mk_blk(
              int64_t{0},
              "entry",
              xa_air_blk_params(cs_blk0),
              cs_insts,
              xa_air_blk_term(cs_blk0),
              xa_air_blk_attrs(cs_blk0)
            )
          )
        ),
        xa_air_fn_valtbl(cs_fn0),
        xa_air_fn_valord(cs_fn0),
        xa_air_fn_blkidx(cs_fn0),
        xa_air_fn_attrs(cs_fn0)
      );
    }
  }();
  const auto cs_res_full = al_if(al_is_null(cs_fn1), [&]() { return xa_air_err("cs parse"); }, [&]() { return xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, AlMap{}, cmod0, nullptr); });
  const auto cs_res_fast = al_if(al_is_null(cs_fn1), [&]() { return xa_air_err("cs parse"); }, [&]() { return xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, AlMap{}, cmod0, true); });
  return xa_be_x64_selftest_c4(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
    }
  );
}

/// Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c4(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_and(
    (!al_truthy(xa_air_err_p(cs_res_full))),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_err_p(cs_res_fast))),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_pushi_p(al_nth(int64_t{0}, al_tail(cs_res_full))),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_pushi_p(al_nth(int64_t{0}, al_tail(cs_res_fast))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_r10_copy_p(al_nth(int64_t{0}, al_tail(cs_res_full))),
                    [&]() -> AlVal {
                      return xa_be_x64_ir_has_r10_copy_p(al_nth(int64_t{0}, al_tail(cs_res_fast)));
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto par_cmod = make_xa_cmod(
    xa_cmod_xcmcode(cmod0),
    xa_cmod_xcmcold(cmod0),
    xa_cmod_xcmid(cmod0),
    xa_cmod_xcmfuns(cmod0),
    xa_cmod_xcmfunord(cmod0),
    xa_cmod_xcmglobs(cmod0),
    xa_cmod_xcmglobord(cmod0),
    xa_cmod_xcmtops(cmod0),
    xa_cmod_xcmlams(cmod0),
    xa_cmod_xcmsyms(cmod0),
    xa_cmod_xcmsymord(cmod0),
    xa_cmod_xcmstrs(cmod0),
    xa_cmod_xcmstrord(cmod0),
    xa_cmod_xcmbigs(cmod0),
    xa_cmod_xcmbigord(cmod0),
    xa_cmod_xcmquos(cmod0),
    xa_cmod_xcmdata(cmod0),
    xa_cmod_xcminline(cmod0),
    xa_cmod_xcmlocals(cmod0),
    xa_cmod_xcmexports(cmod0),
    xa_cmod_xcmfixparams(cmod0),
    xa_cmod_xcmprof(cmod0),
    "_p2_",
    xa_cmod_xcmpure(cmod0),
    xa_cmod_xcmo2(cmod0),
    xa_cmod_xcmqlbls(cmod0),
    nullptr
  );
  const auto par_lbl_ok = al_equal(al_head(xa_be_x64_new_data_lbl("xjtbl_", al_list(nullptr, nullptr, par_cmod))), "_p2_xjtbl_1");
  const auto neg_chk = xa_be_x64_check_ir(
    al_list(al_list(int64_t{0}, "xfn_bad"), al_list(int64_t{21})),
    true,
    int64_t{2}
  );
  const auto neg_ok = al_is_null(al_head(neg_chk));
  const auto h2_src = "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))";
  const auto h2_pr = xa_air_parse_str(h2_src);
  const auto h2_opt = al_if(al_truthy(al_head(h2_pr)), [&]() { return xa_air_opt_l_fn(al_head(xa_air_mod_funcs(al_tail(h2_pr)))); }, [&]() { return nullptr; });
  const auto h2_res = al_if(al_is_null(h2_opt), [&]() { return xa_air_err("h2 parse failed"); }, [&]() { return xa_be_x64_compile_fn(h2_opt, fn_lbl_map, AlMap{}, cmod0, nullptr); });
  const auto h2_ok = al_and(
    (!al_truthy(xa_air_err_p(h2_res))),
    [&]() -> AlVal {
      return al_head(xa_be_x64_check_ir(al_nth(int64_t{0}, al_tail(h2_res)), nullptr, int64_t{0}));
    }
  );
  const auto self_counted_ok = al_and(full_ok, [&]() -> AlVal { return xa_be_x64_ir_has_pushi_p(self_gc_ir); });
  const auto priv_src = "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))";
  const auto priv_pr = xa_air_parse_str(priv_src);
  const auto priv_mod = al_if(al_truthy(al_head(priv_pr)), [&]() { return al_tail(priv_pr); }, [&]() { return nullptr; });
  const auto priv_nopriv_err = al_if(al_is_null(priv_mod), [&]() { return nullptr; }, [&]() { return xa_air_err_p(xa_be_x64_compile_mod(priv_mod, fn_lbl_map, cmod0, nullptr)); });
  const auto priv_res_full = al_if(al_is_null(priv_mod), [&]() { return xa_air_err("priv parse"); }, [&]() { return xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, nullptr, true); });
  return xa_be_x64_selftest_c5(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
    }
  );
}

/// Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c5(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_if(al_is_null(priv_mod), [&]() { return xa_air_err("priv parse"); }, [&]() { return xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, true, true); });
  const auto priv_ir_full = al_if(al_truthy(xa_air_err_p(priv_res_full)), [&]() { return nullptr; }, [&]() { return al_head(al_nth(int64_t{0}, al_tail(priv_res_full))); });
  const auto priv_ir_fast = al_if(al_truthy(xa_air_err_p(priv_res_fast)), [&]() { return nullptr; }, [&]() { return al_head(al_nth(int64_t{0}, al_tail(priv_res_fast))); });
  const auto priv_ok = al_and(
    (!al_is_null(priv_mod)),
    [&]() -> AlVal {
      return al_and(
        priv_nopriv_err,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_air_err_p(priv_res_full))),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(xa_air_err_p(priv_res_fast))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "xfn_rt_priv_test"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "rt_alias_test"),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "xfn_rt_priv_test"),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "rt_alias_test"),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{70})))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{70})))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_lbl_ref_p(priv_ir_full, "rt_val_t"),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_lbl_ref_p(priv_ir_fast, "rt_val_t"),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_or(
                                                      xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{11}),
                                                      [&]() -> AlVal {
                                                        return al_or(
                                                          xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{14}),
                                                          [&]() -> AlVal {
                                                            return xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{148});
                                                          }
                                                        );
                                                      }
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_or(
                                                          xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{11}),
                                                          [&]() -> AlVal {
                                                            return al_or(
                                                              xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{14}),
                                                              [&]() -> AlVal {
                                                                return xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{148});
                                                              }
                                                            );
                                                          }
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_or(
                                                              xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{23}),
                                                              [&]() -> AlVal {
                                                                return xa_be_x64_ir_has_op_p(priv_ir_full, int64_t{148});
                                                              }
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_or(
                                                                  xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{23}),
                                                                  [&]() -> AlVal {
                                                                    return xa_be_x64_ir_has_op_p(priv_ir_fast, int64_t{148});
                                                                  }
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_x64_ir_has_mov_reg_p(priv_ir_full, int64_t{12}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, int64_t{12}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_x64_ir_has_mov_reg_p(priv_ir_full, int64_t{13}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, int64_t{13}),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_x64_ir_has_src_reg_p(priv_ir_full, int64_t{5}),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_x64_ir_has_src_reg_p(priv_ir_fast, int64_t{5}),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_head(xa_be_x64_check_ir_opts(priv_ir_full, nullptr, int64_t{0}, true)),
                                                                                            [&]() -> AlVal {
                                                                                              return al_head(xa_be_x64_check_ir_opts(priv_ir_fast, nullptr, int64_t{0}, true));
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto m4b_sys_ok = (al_equal(xa_be_x64_sys_num("fchmod"), int64_t{91}) &&
    al_equal(xa_be_x64_sys_num("prctl"), int64_t{157}) &&
    al_equal(xa_be_x64_sys_num("accept4"), int64_t{288}) &&
    al_equal(xa_be_x64_sys_num("prlimit64"), int64_t{302}) &&
    al_equal(xa_be_x64_sys_num("seccomp"), int64_t{317}) &&
    al_equal(xa_be_x64_sys_num("statx"), int64_t{332}) &&
    al_equal(xa_be_x64_sys_num("close_range"), int64_t{436}));
  const auto m4b_src = "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))";
  return xa_be_x64_selftest_c6(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
    }
  );
}

/// Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c6(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = xa_air_parse_str(m4b_src);
  const auto m4b_mod = al_if(al_truthy(al_head(m4b_pr)), [&]() { return al_tail(m4b_pr); }, [&]() { return nullptr; });
  const auto m4b_res = al_if(al_is_null(m4b_mod), [&]() { return xa_air_err("m4b parse"); }, [&]() { return xa_be_x64_compile_mod_opts(m4b_mod, fn_lbl_map, cmod0, nullptr, true); });
  const auto m4b_irs = al_if(al_truthy(xa_air_err_p(m4b_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(m4b_res)); });
  const auto m4b_al_ir = al_if(al_is_null(m4b_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, m4b_irs); });
  const auto m4b_fl_ir = al_if(al_is_null(m4b_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, m4b_irs); });
  const auto m4b_sy_ir = al_if(al_is_null(m4b_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, m4b_irs); });
  const auto m4b_ok = al_and(
    m4b_sys_ok,
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(m4b_mod)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_air_err_p(m4b_res))),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_ir_has_op_p(m4b_al_ir, int64_t{18}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_op_p(m4b_al_ir, int64_t{14}),
                    [&]() -> AlVal {
                      return al_and(
                        al_head(xa_be_x64_check_ir_opts(m4b_al_ir, nullptr, int64_t{0}, true)),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_x64_ir_has_op_p(m4b_fl_ir, int64_t{18})))),
                            [&]() -> AlVal {
                              return al_and(
                                al_head(xa_be_x64_check_ir_opts(m4b_fl_ir, nullptr, int64_t{0}, true)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_op_p(m4b_sy_ir, int64_t{53}),
                                    [&]() -> AlVal {
                                      return al_head(xa_be_x64_check_ir_opts(m4b_sy_ir, nullptr, int64_t{0}, true));
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto sh_fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    AlMap{},
    int64_t{-16},
    int64_t{-24},
    int64_t{-32},
    int64_t{-40},
    int64_t{48},
    int64_t{48},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto sh_vm = al_put(al_put(AlMap{}, "b", int64_t{1}), "a", int64_t{0});
  const auto sh_lm = al_put(al_put(AlMap{}, int64_t{1}, "rax"), int64_t{0}, "rcx");
  const auto sh_ir = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_shift(
    int64_t{57},
    int64_t{57},
    "shl",
    "i64",
    al_cons(al_sym("gpr"), int64_t{0}),
    al_list(al_sym("var"), "a"),
    al_list(al_sym("var"), "b"),
    sh_lm,
    sh_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sh_ok = al_and(
    xa_be_x64_ir_has_exact_op_p(sh_ir, al_list(int64_t{1}, int64_t{11}, int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_exact_op_p(sh_ir, al_list(int64_t{1}, int64_t{0}, int64_t{1})),
        [&]() -> AlVal {
          return xa_be_x64_ir_has_exact_op_p(sh_ir, al_list(int64_t{1}, int64_t{1}, int64_t{11}));
        }
      );
    }
  );
  const auto lim_ok = al_and(
    xa_be_x64_mv_off_ok_p(int64_t{7}),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_be_x64_mv_off_ok_p(int64_t{8}))),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_fp_ret_count_ok_p(int64_t{8}),
            [&]() -> AlVal {
              return al_and(
                (!al_truthy(xa_be_x64_fp_ret_count_ok_p(int64_t{9}))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_extra_arg_slot_ok_p(int64_t{1023}, al_sym("gpr")),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_be_x64_extra_arg_slot_ok_p(int64_t{1024}, al_sym("gpr"))))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_extra_arg_slot_ok_p(int64_t{1022}, al_sym("simd")),
                            [&]() -> AlVal {
                              return (!(al_truthy(xa_be_x64_extra_arg_slot_ok_p(int64_t{1023}, al_sym("simd")))));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto sx_vm = al_put(al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, "r12", int64_t{6}), "sp", int64_t{5}), "r13", int64_t{4}), "bp", int64_t{3}), "v", int64_t{2}), "i", int64_t{1}), "b", int64_t{0});
  const auto sx_lm = al_put(al_put(al_put(al_put(al_put(al_put(al_put(AlMap{}, int64_t{6}, "r12"), int64_t{5}, "rsp"), int64_t{4}, "r13"), int64_t{3}, "rbp"), int64_t{2}, "rdx"), int64_t{1}, "rcx"), int64_t{0}, "rax");
  const auto sx_l64 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_l32 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{4}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i32",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_l8 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i8",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_s64 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_storex(
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0}),
      al_list(al_sym("var"), "v")
    ),
    AlMap{},
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_s32 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_storex(
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{4}),
      al_list(al_sym("imm-i"), int64_t{0}),
      al_list(al_sym("var"), "v")
    ),
    AlMap{},
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_s8 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_storex(
    al_list(
      al_list(al_sym("imm-type"), "i8"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), int64_t{0}),
      al_list(al_sym("var"), "v")
    ),
    AlMap{},
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_rbp = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "bp"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_r13 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "r13"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_rsp = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "sp"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_r12 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "r12"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{0})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_d16 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{16})
    ),
    "i64",
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_sd16 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_storex(
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{16}),
      al_list(al_sym("var"), "v")
    ),
    AlMap{},
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  return xa_be_x64_selftest_c7(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
    }
  );
}

/// Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c7(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_and(
    xa_be_x64_ir_has_exact_op_p(
      sx_l64,
      al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{1})
    ),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(sx_l64) == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(
              sx_l32,
              al_list(int64_t{120}, int64_t{2}, int64_t{0}, int64_t{1})
            ),
            [&]() -> AlVal {
              return al_and(
                (xa_be_x64_ir_count_op(sx_l32, int64_t{34}, int64_t{0}) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    (xa_be_x64_ir_count_op(sx_l32, int64_t{36}, int64_t{0}) == int64_t{0}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_exact_op_p(
                          sx_l8,
                          al_list(int64_t{40}, int64_t{2}, int64_t{0}, int64_t{1})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_ir_has_exact_op_p(
                              sx_s64,
                              al_list(int64_t{45}, int64_t{0}, int64_t{1}, int64_t{2})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                (xa_list_len(sx_s64) == int64_t{1}),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_exact_op_p(
                                      sx_s32,
                                      al_list(int64_t{43}, int64_t{0}, int64_t{1}, int64_t{2})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (xa_list_len(sx_s32) == int64_t{1}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_exact_op_p(
                                              sx_s8,
                                              al_list(int64_t{41}, int64_t{0}, int64_t{1}, int64_t{2})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (xa_list_len(sx_s8) == int64_t{1}),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ir_has_exact_op_p(
                                                      sx_rbp,
                                                      al_list(int64_t{44}, int64_t{2}, int64_t{5}, int64_t{1})
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_ir_has_exact_op_p(
                                                          sx_r13,
                                                          al_list(int64_t{44}, int64_t{2}, int64_t{13}, int64_t{1})
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(sx_rsp, int64_t{44})))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_x64_ir_has_exact_op_p(
                                                                  sx_rsp,
                                                                  al_list(int64_t{148}, int64_t{11}, int64_t{0}, int64_t{11}, int64_t{3}, int64_t{0})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_head(xa_be_x64_check_ir_opts(
                                                                      al_cons(al_list(int64_t{0}, "xfn_sx"), xa_append_fast(sx_rsp, al_list(al_list(int64_t{21})))),
                                                                      nullptr,
                                                                      int64_t{0},
                                                                      true
                                                                    )),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_ir_has_exact_op_p(
                                                                          sx_r12,
                                                                          al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{12})
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (xa_list_len(sx_r12) == int64_t{1}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                  sx_d16,
                                                                                  al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{1}, int64_t{16})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                      sx_sd16,
                                                                                      al_list(int64_t{45}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{16})
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        al_head(xa_be_x64_check_ir_opts(
                                                                                          al_cons(al_list(int64_t{0}, "xfn_sx"), xa_append_fast(sx_rbp, al_list(al_list(int64_t{21})))),
                                                                                          nullptr,
                                                                                          int64_t{0},
                                                                                          true
                                                                                        )),
                                                                                        [&]() -> AlVal {
                                                                                          return al_head(xa_be_x64_check_ir_opts(
                                                                                            al_cons(al_list(int64_t{0}, "xfn_sx"), xa_append_fast(sx_r13, al_list(al_list(int64_t{21})))),
                                                                                            nullptr,
                                                                                            int64_t{0},
                                                                                            true
                                                                                          ));
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto r3_nogc_ok = (al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_lt"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_gt"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_le"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_ge"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_num_eq"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_nth"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_f64_both"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_big_cmp_abs"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_el_core"))) &&
    al_is_null(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_ryu_ent_mv"))) &&
    al_equal(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_int")), true) &&
    al_equal(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_f64_to_int")), true) &&
    al_equal(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_string_to_number")), true) &&
    al_equal(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_string_ref")), true) &&
    al_equal(al_nth(int64_t{3}, xa_be_x64_rt_abi("rt_b_elt")), true));
  const auto r3_src = "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))";
  const auto r3_pr = xa_air_parse_str(r3_src);
  return xa_be_x64_selftest_c8(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
    }
  );
}

/// Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c8(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_if(al_truthy(al_head(r3_pr)), [&]() { return al_tail(r3_pr); }, [&]() { return nullptr; });
  const auto r3_fn_map = [&]() -> AlVal {
    const auto m = AlMap{};
    const auto m_2 = al_put(m, "r3_clz_leaf", al_list("xfn_r3_clz", "xclo_r3_clz", int64_t{1}));
    const auto m_3 = al_put(m_2, "r3_sel_leaf", al_list("xfn_r3_sel", "xclo_r3_sel", int64_t{3}));
    const auto m_4 = al_put(m_3, "r3_load_leaf", al_list("xfn_r3_load", "xclo_r3_load", int64_t{1}));
    const auto m_5 = al_put(m_4, "r3_bswap_fallback", al_list("xfn_r3_bswap", "xclo_r3_bswap", int64_t{1}));
    const auto m_6 = al_put(m_5, "r3_mem_ops", al_list("xfn_r3_mem", "xclo_r3_mem", int64_t{3}));
    return m_6;
  }();
  const auto r3_res = al_if(al_is_null(r3_mod), [&]() { return xa_air_err("r3 parse"); }, [&]() { return xa_be_x64_compile_mod(r3_mod, r3_fn_map, cmod0, nullptr); });
  const auto r3_irs = al_if(al_truthy(xa_air_err_p(r3_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r3_res)); });
  const auto r3_clz_ir = al_if(al_is_null(r3_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, r3_irs); });
  const auto r3_sel_ir = al_if(al_is_null(r3_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, r3_irs); });
  const auto r3_load_ir = al_if(al_is_null(r3_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, r3_irs); });
  const auto r3_bsw_ir = al_if(al_is_null(r3_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, r3_irs); });
  const auto r3_mem_ir = al_if(al_is_null(r3_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{4}, r3_irs); });
  const auto sel_vm = al_put(al_put(al_put(AlMap{}, "f", int64_t{2}), "t", int64_t{1}), "c", int64_t{0});
  const auto sel_lm_c = al_put(al_put(al_put(AlMap{}, int64_t{2}, "rdx"), int64_t{1}, "rcx"), int64_t{0}, "rax");
  const auto sel_c_alias = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_select(
    al_cons(al_sym("gpr"), int64_t{0}),
    al_list(al_sym("var"), "c"),
    al_list(al_sym("var"), "t"),
    al_list(al_sym("imm-i"), int64_t{9}),
    sel_lm_c,
    sel_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sel_t_alias = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_select(
    al_cons(al_sym("gpr"), int64_t{1}),
    al_list(al_sym("var"), "c"),
    al_list(al_sym("var"), "t"),
    al_list(al_sym("imm-i"), int64_t{9}),
    sel_lm_c,
    sel_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sel_f_alias = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_select(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(al_sym("var"), "c"),
    al_list(al_sym("imm-i"), int64_t{4}),
    al_list(al_sym("var"), "f"),
    sel_lm_c,
    sel_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sel_str_c = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_select(
    al_cons(al_sym("gpr"), int64_t{0}),
    al_list(al_sym("var"), "c"),
    al_list(al_sym("imm-str"), "hi"),
    al_list(al_sym("imm-nil")),
    sel_lm_c,
    sel_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto clz_alias = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_clz_clean(
    al_cons(al_sym("gpr"), int64_t{0}),
    al_list(al_sym("var"), "c"),
    sel_lm_c,
    sel_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto r3_ok = al_and(
    r3_nogc_ok,
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(r3_mod)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(xa_air_err_p(r3_res))),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_op_p(r3_clz_ir, int64_t{139}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_op_p(r3_clz_ir, int64_t{33}),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, int64_t{18})))),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_exact_op_p(clz_alias, al_list(int64_t{1}, int64_t{11}, int64_t{0})),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_exact_op_p(clz_alias, al_list(int64_t{4}, int64_t{0}, int64_t{127})),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_exact_op_p(clz_alias, al_list(int64_t{139}, int64_t{11}, int64_t{11})),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_exact_op_p(
                                              clz_alias,
                                              al_list(int64_t{76}, "ne", int64_t{0}, int64_t{11})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_exact_op_p(
                                                  r3_mem_ir,
                                                  al_list(int64_t{4}, int64_t{0}, int64_t{72340172838076673LL})
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{37}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_ir_has_exact_op_p(
                                                          r3_mem_ir,
                                                          al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{0})
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{39}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{55}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{54}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{76}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (xa_be_x64_ir_count_op(r3_sel_ir, int64_t{5}, int64_t{0}) == int64_t{1}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                (!(al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{7})))),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    (!(al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{18})))),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_x64_ir_has_exact_op_p(sel_c_alias, al_list(int64_t{28}, int64_t{0}, int64_t{0})),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_x64_ir_has_exact_op_p(
                                                                                              sel_c_alias,
                                                                                              al_list(int64_t{76}, "ne", int64_t{0}, int64_t{1})
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                                  sel_t_alias,
                                                                                                  al_list(int64_t{76}, "e", int64_t{1}, int64_t{11})
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                                      sel_f_alias,
                                                                                                      al_list(int64_t{76}, "ne", int64_t{2}, int64_t{11})
                                                                                                    ),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        xa_be_x64_ir_has_op_p(sel_str_c, int64_t{5}),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(r3_load_ir, int64_t{18})))),
                                                                                                            [&]() -> AlVal {
                                                                                                              return xa_be_x64_ir_has_op_p(r3_bsw_ir, int64_t{18});
                                                                                                            }
                                                                                                          );
                                                                                                        }
                                                                                                      );
                                                                                                    }
                                                                                                  );
                                                                                                }
                                                                                              );
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto r4e_src = "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))";
  return xa_be_x64_selftest_c9(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
    }
  );
}

/// Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c9(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = xa_air_parse_str(r4e_src);
  const auto r4e_mod = al_if(al_truthy(al_head(r4e_pr)), [&]() { return al_tail(r4e_pr); }, [&]() { return nullptr; });
  const auto r4e_res = al_if(al_is_null(r4e_mod), [&]() { return xa_air_err("r4e parse"); }, [&]() { return xa_be_x64_compile_mod(r4e_mod, AlMap{}, cmod0, nullptr); });
  const auto r4e_irs = al_if(al_truthy(xa_air_err_p(r4e_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r4e_res)); });
  const auto r4e_mcp_ir = al_if(al_is_null(r4e_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, r4e_irs); });
  const auto r4e_clo_ir = al_if(al_is_null(r4e_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, r4e_irs); });
  const auto r4e_ok = al_and(
    (!al_is_null(r4e_mod)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_err_p(r4e_res))),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_check_all_fns_ir(r4e_irs, xa_air_mod_funcs(r4e_mod)),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_x64_ir_has_op_p(r4e_mcp_ir, int64_t{55})))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_be_x64_ir_has_op_p(r4e_mcp_ir, int64_t{54})))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_exact_op_p(
                          r4e_mcp_ir,
                          al_list(int64_t{2}, int64_t{11}, int64_t{6}, int64_t{0})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_ir_has_exact_op_p(
                              r4e_mcp_ir,
                              al_list(int64_t{2}, int64_t{1}, int64_t{6}, int64_t{7})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_exact_op_p(
                                  r4e_mcp_ir,
                                  al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{11})
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_x64_ir_has_exact_op_p(
                                      r4e_mcp_ir,
                                      al_list(int64_t{3}, int64_t{7}, int64_t{7}, int64_t{1})
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_cmp_imm_p(r3_mem_ir, int64_t{64}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{38}),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, al_list(int64_t{59}, int64_t{11})),
                                                [&]() -> AlVal {
                                                  return xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, al_list(int64_t{9}, "rt_call_clo"));
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto abi_f64str = xa_be_x64_rt_abi("rt_f64_to_str_raw");
  const auto r5_src = "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))";
  const auto r5_pr = xa_air_parse_str(r5_src);
  const auto r5_mod = al_if(al_truthy(al_head(r5_pr)), [&]() { return al_tail(r5_pr); }, [&]() { return nullptr; });
  const auto r5_res = al_if(al_is_null(r5_mod), [&]() { return xa_air_err("r5 parse"); }, [&]() { return xa_be_x64_compile_mod(r5_mod, AlMap{}, cmod0, nullptr); });
  const auto r5_irs = al_if(al_truthy(xa_air_err_p(r5_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(r5_res)); });
  const auto r5_ops_ir = al_if(al_is_null(r5_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, r5_irs); });
  const auto r5_f64_ir = al_if(al_is_null(r5_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, r5_irs); });
  const auto r5_cr_ir = al_if(al_is_null(r5_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, r5_irs); });
  const auto tc_auw_idx = xa_be_x64_ir_index_exact(
    r5_cr_ir,
    al_list(int64_t{9}, "rt_arena_unwind_to"),
    int64_t{0}
  );
  const auto tc_mvc_idx = xa_be_x64_ir_index_exact(
    r5_cr_ir,
    al_list(int64_t{71}, int64_t{216}, int64_t{11}),
    int64_t{0}
  );
  const auto tc_mvm_idx = xa_be_x64_ir_index_exact(
    r5_cr_ir,
    al_list(int64_t{71}, int64_t{224}, int64_t{10}),
    int64_t{0}
  );
  return xa_be_x64_selftest_c10(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
    }
  );
}

/// Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c10(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = xa_air_parse_str("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))");
  const auto wb_only_refs = al_if(al_truthy(al_head(wb_only_pr)), [&]() { return xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(al_tail(wb_only_pr)), nullptr); }, [&]() { return nullptr; });
  const auto r5_cmp0 = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_cmp_b1(
    "l",
    al_cons(al_sym("gpr"), int64_t{0}),
    al_list(al_sym("var"), "b"),
    al_list(al_sym("imm-i"), int64_t{0}),
    sx_lm,
    sx_vm,
    sh_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto r5_ok = al_and(
    al_equal(al_nth(int64_t{1}, abi_f64str), int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_nth(int64_t{2}, abi_f64str)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{3}, abi_f64str), true),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(r5_mod)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_truthy(xa_air_err_p(r5_res))),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_check_all_fns_ir(r5_irs, xa_air_mod_funcs(r5_mod)),
                        [&]() -> AlVal {
                          return al_and(
                            (tc_auw_idx >= int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                (tc_auw_idx < tc_mvc_idx),
                                [&]() -> AlVal {
                                  return al_and(
                                    (tc_auw_idx < tc_mvm_idx),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_air_rt_in_list_p("rt_rem_slot", wb_only_refs),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_x64_ir_has_exact_op_p(r5_cmp0, al_list(int64_t{28}, int64_t{0}, int64_t{0})),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_exact_op_p(r5_cmp0, al_list(int64_t{140}, "s", int64_t{0})),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ir_has_exact_op_p(r5_cmp0, al_list(int64_t{141}, int64_t{0})),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{140}),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{141}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (!(al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{31})))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{142}),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{143}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{144}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{145}),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{148}),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_x64_ir_has_exact_op_p(r5_ops_ir, al_list(int64_t{150}, int64_t{224}, int64_t{0})),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_x64_ir_has_op_p(r5_ops_ir, int64_t{51}),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xa_be_x64_ir_has_exact_op_p(r5_f64_ir, al_list(int64_t{9}, "rt_f64_to_str_raw")),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    (!(al_truthy(xa_be_x64_ir_has_op_p(r5_f64_ir, int64_t{80})))),
                                                                                                    [&]() -> AlVal {
                                                                                                      return xa_be_x64_ir_has_exact_op_p(r5_f64_ir, al_list(int64_t{150}, int64_t{224}, int64_t{0}));
                                                                                                    }
                                                                                                  );
                                                                                                }
                                                                                              );
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto bj_pr = xa_air_parse_str("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))");
  const auto bj_mod = [&]() -> AlVal {
    if (al_truthy(al_head(bj_pr))) {
      return al_tail(bj_pr);
    } else {
      throw std::runtime_error(al_str(al_cat("bj parse: ", al_tail(bj_pr))));
    }
  }();
  const auto bj_fmap = al_put(AlMap{}, "bj_bug", al_list("xfn_bj_bug", "xclo_bj_bug", int64_t{2}));
  const auto bj_res = xa_be_x64_compile_mod_opts(bj_mod, bj_fmap, cmod0, nullptr, true);
  const auto bj_ir = al_if(al_truthy(xa_air_err_p(bj_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_nth(int64_t{0}, al_tail(bj_res))); });
  const auto bi_and_ok = al_is_null(xa_be_x64_and_test_info(
    xa_air_mk_inst(
      al_list(al_list("t", "i64")),
      "l.and",
      al_list(al_list(al_sym("var"), "x"), al_list(al_sym("imm-i"), int64_t{7})),
      nullptr,
      nullptr,
      nullptr
    ),
    xa_air_mk_inst(
      al_list(al_list("c", "b1")),
      "l.eq",
      al_list(
        al_list(al_sym("var"), "t"),
        al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})
      ),
      nullptr,
      nullptr,
      nullptr
    ),
    al_put(AlMap{}, "t", int64_t{1}),
    AlMap{},
    AlMap{},
    nullptr
  ));
  return xa_be_x64_selftest_c11(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
    }
  );
}

/// Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c11(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_is_null(xa_be_x64_bool_join_info(
    al_list(
      al_sym("air-blk"),
      int64_t{1},
      "j",
      al_list(al_list("p", "i64", nullptr)),
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list("q", "b1")),
            "l.eq",
            al_list(
              al_list(al_sym("var"), "p"),
              al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})
            ),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        al_sym("br"),
        al_list(
          al_list(al_sym("var"), "q"),
          al_list(al_sym("blk-ref"), "t", nullptr),
          al_list(al_sym("blk-ref"), "f", nullptr)
        ),
        nullptr,
        nullptr
      ),
      nullptr
    ),
    int64_t{1},
    al_put(al_put(AlMap{}, "q", int64_t{1}), "p", int64_t{1})
  ));
  const auto fl_peep = xa_be_x64_peep_run(
    sexp(
      sexp(int64_t{23}, int64_t{0}, int64_t{1}),
      sexp(int64_t{28}, int64_t{0}, int64_t{0}),
      sexp(int64_t{5}, "e", int64_t{10}),
      sexp(int64_t{10}, int64_t{3}, int64_t{0}),
      sexp(int64_t{0}, int64_t{10}),
      sexp(int64_t{76}, "o", int64_t{2}, int64_t{1})
    ),
    al_cons(al_put(AlMap{}, int64_t{10}, true), AlMap{}),
    int64_t{-1000000000},
    true,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto live_flags = sexp(
    sexp(int64_t{22}, int64_t{2}, int64_t{3}),
    sexp(int64_t{4}, int64_t{8}, int64_t{0}),
    sexp(int64_t{7}, int64_t{10}),
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{10}),
    sexp(int64_t{76}, "b", int64_t{8}, int64_t{9})
  );
  const auto zero_live = xa_be_x64_peep_run(
    live_flags,
    xa_be_x64_peep_label_info(live_flags, AlMap{}, AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto jump_dead = sexp(
    sexp(int64_t{4}, int64_t{8}, int64_t{0}),
    sexp(int64_t{7}, int64_t{10}),
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{10}),
    sexp(int64_t{22}, int64_t{2}, int64_t{3}),
    sexp(int64_t{21})
  );
  const auto zero_jump = xa_be_x64_peep_run(
    jump_dead,
    xa_be_x64_peep_label_info(jump_dead, AlMap{}, AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto zero_dead = xa_be_x64_peep_run(
    sexp(
      sexp(int64_t{4}, int64_t{8}, int64_t{0}),
      sexp(int64_t{1}, int64_t{3}, int64_t{2}),
      sexp(int64_t{28}, int64_t{8}, int64_t{8}),
      sexp(int64_t{21})
    ),
    al_cons(AlMap{}, AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto removed_sink = sexp(
    sexp(int64_t{10}, int64_t{7}, int64_t{0}),
    sexp(int64_t{4}, int64_t{11}, int64_t{0}),
    sexp(int64_t{1}, int64_t{8}, int64_t{9}),
    sexp(int64_t{1}, int64_t{10}, int64_t{12}),
    sexp(int64_t{32}, int64_t{6}, int64_t{0}),
    sexp(int64_t{5}, "e", int64_t{9}),
    sexp(int64_t{4}, int64_t{0}, int64_t{7}),
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{21})
  );
  const auto zero_through_o2 = xa_peephole_o2(
    xa_be_x64_peep_run(
      removed_sink,
      xa_be_x64_peep_label_info(removed_sink, AlMap{}, AlMap{}),
      int64_t{-1000000000},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto test_after_nop = sexp(
    sexp(int64_t{32}, int64_t{6}, int64_t{0}),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{5}, "e", int64_t{9}),
    sexp(int64_t{4}, int64_t{0}, int64_t{1}),
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{21})
  );
  const auto test_through_o2 = xa_peephole_o2(
    xa_be_x64_peep_run(
      test_after_nop,
      al_cons(AlMap{}, AlMap{}),
      int64_t{-1000000000},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    )
  );
  const auto test_o2_tail = sexp(
    sexp(int64_t{5}, "e", int64_t{9}),
    sexp(int64_t{4}, int64_t{0}, int64_t{1}),
    sexp(int64_t{0}, int64_t{9}),
    sexp(int64_t{21})
  );
  const auto lea_copy = xa_be_x64_peep_run(
    sexp(
      sexp(int64_t{14}, int64_t{11}, int64_t{2}, int64_t{8}),
      sexp(int64_t{1}, int64_t{2}, int64_t{11}),
      sexp(int64_t{14}, int64_t{11}, int64_t{2}, int64_t{8}),
      sexp(int64_t{21})
    ),
    al_cons(AlMap{}, AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto lea_live = sexp(
    sexp(int64_t{14}, int64_t{11}, int64_t{2}, int64_t{8}),
    sexp(int64_t{1}, int64_t{2}, int64_t{11}),
    sexp(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{8}),
    sexp(int64_t{21})
  );
  const auto p_inv = xa_be_x64_peep_run(
    al_list(
      al_list(int64_t{5}, "e", int64_t{10}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{51}),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{7}, int64_t{11}),
      al_list(int64_t{0}, int64_t{11}),
      al_list(int64_t{0}, int64_t{20})
    ),
    al_cons(al_put(al_put(al_put(AlMap{}, int64_t{20}, true), int64_t{11}, true), int64_t{10}, true), AlMap{}),
    int64_t{-1000000000},
    true,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto p_dmv = xa_be_x64_peep_run(
    al_list(
      al_list(int64_t{1}, int64_t{3}, int64_t{11}),
      al_list(int64_t{1}, int64_t{3}, int64_t{10}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{51}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{14}, int64_t{2}, int64_t{3}, int64_t{8}),
      al_list(int64_t{22}, int64_t{2}, int64_t{1})
    ),
    al_cons(al_put(AlMap{}, int64_t{10}, true), AlMap{}),
    int64_t{-1000000000},
    true,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto p_add = xa_be_x64_peep_run(
    al_list(
      al_list(int64_t{11}, int64_t{0}, int64_t{16}),
      al_list(int64_t{11}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{1}, int64_t{3}),
      al_list(int64_t{12}, int64_t{1}, int64_t{5}),
      al_list(int64_t{2}, int64_t{1}, int64_t{1}, int64_t{16}),
      al_list(int64_t{21})
    ),
    al_cons(AlMap{}, AlMap{}),
    int64_t{-1000000000},
    true,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto sx_sp_vm = al_put(al_put(al_put(AlMap{}, "v", int64_t{2}), "i", int64_t{1}), "b", int64_t{0});
  const auto sx_sp_lm = al_put(al_put(al_put(AlMap{}, int64_t{2}, "rdx"), int64_t{1}, al_list(al_sym("raw-slot"), int64_t{0})), int64_t{0}, "rax");
  const auto sx_sp_fr = std::vector<AlVal>{
    al_sym("x64-frame"),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    al_put(AlMap{}, int64_t{0}, int64_t{-16}),
    int64_t{-32},
    int64_t{-48},
    int64_t{-64},
    int64_t{-80},
    int64_t{96},
    int64_t{96},
    AlMap{},
    nullptr,
    AlMap{},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    int64_t{0},
    int64_t{0},
    AlMap{},
  };
  const auto sx_sp_st = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_storex(
    al_list(
      al_list(al_sym("imm-type"), "i32"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{4}),
      al_list(al_sym("imm-i"), int64_t{16}),
      al_list(al_sym("var"), "v")
    ),
    AlMap{},
    sx_sp_lm,
    sx_sp_vm,
    sx_sp_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  const auto sx_sp_ld = al_reverse(al_nth(int64_t{0}, xa_be_x64_emit_loadx(
    al_cons(al_sym("gpr"), int64_t{2}),
    al_list(
      al_list(al_sym("imm-type"), "i64"),
      al_list(al_sym("var"), "b"),
      al_list(al_sym("var"), "i"),
      al_list(al_sym("imm-i"), int64_t{8}),
      al_list(al_sym("imm-i"), int64_t{16})
    ),
    "i64",
    sx_sp_lm,
    sx_sp_vm,
    sx_sp_fr,
    AlMap{},
    al_list(nullptr, nullptr, cmod0)
  )));
  return xa_be_x64_selftest_c12(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
    }
  );
}

/// Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c12(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_and(
    (!al_truthy(xa_air_err_p(bj_res))),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_ir_has_op_p(bj_ir, int64_t{140}),
        [&]() -> AlVal {
          return al_and(
            bi_and_ok,
            [&]() -> AlVal {
              return al_and(
                bi_bj_ok,
                [&]() -> AlVal {
                  return al_and(
                    al_equal(zero_live, live_flags),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(zero_jump, al_cons(sexp(int64_t{163}, int64_t{8}, int64_t{8}), al_tail(jump_dead))),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(zero_dead, sexp(
                              sexp(int64_t{163}, int64_t{8}, int64_t{8}),
                              sexp(int64_t{1}, int64_t{3}, int64_t{2}),
                              sexp(int64_t{28}, int64_t{8}, int64_t{8}),
                              sexp(int64_t{21})
                            )),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_x64_ir_has_exact_op_p(zero_through_o2, sexp(int64_t{32}, int64_t{6}, int64_t{0})),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_or(
                                      xa_be_x64_ir_has_exact_op_p(zero_through_o2, sexp(int64_t{4}, int64_t{11}, int64_t{0})),
                                      [&]() -> AlVal {
                                        return xa_be_x64_ir_has_exact_op_p(
                                          zero_through_o2,
                                          sexp(int64_t{163}, int64_t{11}, int64_t{11})
                                        );
                                      }
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_equal(test_through_o2, al_cons(sexp(int64_t{32}, int64_t{6}, int64_t{0}), test_o2_tail)) ||
                                          al_equal(test_through_o2, al_cons(sexp(int64_t{28}, int64_t{6}, int64_t{6}), test_o2_tail)) ||
                                          al_equal(test_through_o2, al_cons(sexp(int64_t{32}, int64_t{6}, int64_t{0}), al_cons(sexp(int64_t{28}, int64_t{6}, int64_t{6}), test_o2_tail)))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(lea_copy, sexp(
                                              sexp(int64_t{14}, int64_t{2}, int64_t{2}, int64_t{8}),
                                              sexp(int64_t{14}, int64_t{11}, int64_t{2}, int64_t{8}),
                                              sexp(int64_t{21})
                                            )),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(lea_live, xa_be_x64_peep_run(
                                                  lea_live,
                                                  al_cons(AlMap{}, AlMap{}),
                                                  int64_t{-1000000000},
                                                  nullptr,
                                                  nullptr,
                                                  nullptr,
                                                  nullptr,
                                                  nullptr,
                                                  nullptr
                                                )),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ir_has_exact_op_p(fl_peep, al_list(int64_t{28}, int64_t{0}, int64_t{0})),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_ir_has_exact_op_p(p_inv, al_list(int64_t{5}, "ne", int64_t{20})),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(p_inv, int64_t{7})))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p_dmv, al_list(int64_t{1}, int64_t{3}, int64_t{11}))))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_x64_ir_has_exact_op_p(p_dmv, al_list(int64_t{163}, int64_t{1}, int64_t{1})),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_ir_has_exact_op_p(p_add, al_list(int64_t{11}, int64_t{0}, int64_t{23})),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_x64_ir_has_exact_op_p(
                                                                              p_add,
                                                                              al_list(int64_t{2}, int64_t{1}, int64_t{3}, int64_t{11})
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                  sx_sp_st,
                                                                                  al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                      sx_sp_st,
                                                                                      al_list(int64_t{43}, int64_t{0}, int64_t{11}, int64_t{2}, int64_t{16})
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        (xa_list_len(sx_sp_st) == int64_t{2}),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_x64_ir_has_exact_op_p(
                                                                                              sx_sp_ld,
                                                                                              al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16})
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                                  sx_sp_ld,
                                                                                                  al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{11}, int64_t{16})
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return (xa_list_len(sx_sp_ld) == int64_t{2});
                                                                                                }
                                                                                              );
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto p2_src = "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))";
  const auto p2_pr = xa_air_parse_str(p2_src);
  const auto p2_mod = al_if(al_truthy(al_head(p2_pr)), [&]() { return al_tail(p2_pr); }, [&]() { return nullptr; });
  const auto p2_res = al_if(al_is_null(p2_mod), [&]() { return xa_air_err("p2 parse"); }, [&]() { return xa_be_x64_compile_mod_opts(p2_mod, AlMap{}, cmod0, nullptr, true); });
  const auto p2_irs = al_if(al_truthy(xa_air_err_p(p2_res)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_tail(p2_res)); });
  const auto p2_cs = al_if(al_is_null(p2_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, p2_irs); });
  const auto p2_sl = al_if(al_is_null(p2_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, p2_irs); });
  const auto p2_ng = al_if(al_is_null(p2_irs), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, p2_irs); });
  const auto p2_dup_cmp = xa_be_x64_peep_run(
    al_list(
      al_list(int64_t{10}, int64_t{0}, int64_t{10}),
      al_list(int64_t{5}, "g", int64_t{1}),
      al_list(int64_t{10}, int64_t{0}, int64_t{10}),
      al_list(int64_t{5}, "e", int64_t{2}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{2}),
      al_list(int64_t{21})
    ),
    al_cons(al_put(al_put(AlMap{}, int64_t{1}, true), int64_t{2}, true), AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto p2_lr = xa_be_x64_peep_run(
    al_list(
      al_list(int64_t{15}, int64_t{0}, "g_sym"),
      al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{148}, int64_t{1}, int64_t{2}, int64_t{3}, int64_t{3}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{1}, int64_t{8}),
      al_list(int64_t{21})
    ),
    al_cons(AlMap{}, AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  return xa_be_x64_selftest_c13(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
    }
  );
}

/// Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c13(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{0}, "xfn_lv"),
      al_list(int64_t{1}, int64_t{8}, int64_t{7}),
      al_list(int64_t{10}, int64_t{7}, int64_t{4}),
      al_list(int64_t{140}, "b", int64_t{9}),
      al_list(int64_t{141}, int64_t{9}),
      al_list(int64_t{28}, int64_t{9}, int64_t{9}),
      al_list(int64_t{5}, "ne", int64_t{1}),
      al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{8}),
      al_list(int64_t{1}, int64_t{0}, int64_t{10}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{21})
    )
  );
  const auto p2_fwd_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_fwd"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{10}),
      al_list(int64_t{10}, int64_t{6}, int64_t{1}),
      al_list(int64_t{5}, "e", int64_t{10}),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{10}, int64_t{1}, int64_t{7}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_loop_ir = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_lp"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{10}, int64_t{1}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{21}),
      al_list(int64_t{12}, int64_t{1}, int64_t{1}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_dbl_mov = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_dm"),
      al_list(int64_t{1}, int64_t{8}, int64_t{9}),
      al_list(int64_t{3}, int64_t{6}, int64_t{0}, int64_t{8}),
      al_list(int64_t{1}, int64_t{8}, int64_t{7}),
      al_list(int64_t{23}, int64_t{8}, int64_t{8}),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_dbl_lea = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_dl"),
      al_list(int64_t{1}, int64_t{8}, int64_t{9}),
      al_list(int64_t{3}, int64_t{6}, int64_t{0}, int64_t{8}),
      al_list(int64_t{14}, int64_t{8}, int64_t{7}, int64_t{5}),
      al_list(int64_t{23}, int64_t{8}, int64_t{8}),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_boom5 = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_b5"),
      al_list(int64_t{1}, int64_t{8}, int64_t{7}),
      al_list(int64_t{3}, int64_t{6}, int64_t{0}, int64_t{8}),
      al_list(int64_t{11}, int64_t{8}, int64_t{5}),
      al_list(int64_t{23}, int64_t{8}, int64_t{8}),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_jmps = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_js"),
      al_list(int64_t{1}, int64_t{1}, int64_t{7}),
      al_list(int64_t{10}, int64_t{6}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{30}),
      al_list(int64_t{1}, int64_t{1}, int64_t{2}),
      al_list(int64_t{8}, int64_t{30}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  return xa_be_x64_selftest_c14(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
    }
  );
}

/// Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c14(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{0}, "xfn_ripr_r11"),
      al_list(int64_t{4}, int64_t{11}, int64_t{99}),
      al_list(int64_t{15}, int64_t{8}, "ext_g"),
      al_list(int64_t{3}, int64_t{8}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{0}, int64_t{11}),
      al_list(int64_t{21})
    )
  );
  const auto p2_ripr_mv11 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{0}, "xfn_ripr_mv11"),
      al_list(int64_t{4}, int64_t{11}, int64_t{42}),
      al_list(int64_t{1}, int64_t{8}, int64_t{11}),
      al_list(int64_t{17}, "ext_g", int64_t{8}),
      al_list(int64_t{21})
    )
  );
  const auto p2_ripr_chain11 = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{0}, "xfn_ripr_chain11"),
      al_list(int64_t{4}, int64_t{11}, int64_t{42}),
      al_list(int64_t{1}, int64_t{9}, int64_t{11}),
      al_list(int64_t{15}, int64_t{10}, "ext_g"),
      al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{9}),
      al_list(int64_t{21})
    )
  );
  const auto p2_ripr_jc = al_list(
    al_put(al_put(AlMap{}, "xfn_ripr_mv11", true), "xfn_ripr_chain11", true),
    al_put(AlMap{}, "ext_g", int64_t{140737488355328LL}),
    int64_t{4194304}
  );
  const auto p2_ripr_jit_mv = xa_be_x64_jit_rw_loop(p2_ripr_mv11, p2_ripr_jc, int64_t{0}, AlMap{}, nullptr, nullptr);
  const auto p2_ripr_jit_ch = xa_be_x64_jit_rw_loop(
    p2_ripr_chain11,
    p2_ripr_jc,
    int64_t{0},
    AlMap{},
    nullptr,
    nullptr
  );
  const auto p2_setcc_live = xa_be_x64_liveness_opt(
    al_list(
      al_list(int64_t{0}, "xfn_setcc_live"),
      al_list(int64_t{22}, int64_t{7}, int64_t{6}),
      al_list(int64_t{140}, "l", int64_t{8}),
      al_list(int64_t{141}, int64_t{8}),
      al_list(int64_t{10}, int64_t{8}, int64_t{0}),
      al_list(int64_t{6}, "e", int64_t{10}),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{14}, int64_t{0}, int64_t{8}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
  const auto p2_sib_st = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_sib_st"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{45}, int64_t{5}, int64_t{8}, int64_t{6}, int64_t{-16}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_ovl_st = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_ovl_st"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-20}, int64_t{6}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  return xa_be_x64_selftest_c15(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
      p2_ripr_r11,
      p2_ripr_mv11,
      p2_ripr_chain11,
      p2_ripr_jc,
      p2_ripr_jit_mv,
      p2_ripr_jit_ch,
      p2_setcc_live,
      p2_sib_st,
      p2_ovl_st,
    }
  );
}

/// Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c15(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = al_vec_ref(s, int64_t{205});
  const auto p2_ripr_mv11 = al_vec_ref(s, int64_t{206});
  const auto p2_ripr_chain11 = al_vec_ref(s, int64_t{207});
  const auto p2_ripr_jc = al_vec_ref(s, int64_t{208});
  const auto p2_ripr_jit_mv = al_vec_ref(s, int64_t{209});
  const auto p2_ripr_jit_ch = al_vec_ref(s, int64_t{210});
  const auto p2_setcc_live = al_vec_ref(s, int64_t{211});
  const auto p2_sib_st = al_vec_ref(s, int64_t{212});
  const auto p2_ovl_st = al_vec_ref(s, int64_t{213});
  const auto p2_sib_esc = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_sib_esc"),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{148}, int64_t{8}, int64_t{5}, int64_t{9}, int64_t{0}, int64_t{-16}),
      al_list(int64_t{3}, int64_t{8}, int64_t{0}, int64_t{6}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_mv_tcst = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_mv_tcst"),
      al_list(int64_t{9}, "rt_add2"),
      al_list(int64_t{70}, int64_t{10}, int64_t{0}),
      al_list(int64_t{3}, int64_t{10}, int64_t{224}, int64_t{7}),
      al_list(int64_t{150}, int64_t{224}, int64_t{0}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_sw_drop_et = xa_be_x64_sw_build_stub(
    al_cons(al_sym("direct"), al_cons(al_list(al_list(int64_t{1}, int64_t{7}, int64_t{3})), al_list(int64_t{7}, "fn_other"))),
    al_put(AlMap{}, int64_t{3}, int64_t{7}),
    int64_t{61496},
    nullptr,
    nullptr
  );
  const auto p2_ripr_peep11 = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_ripr_peep11"),
      al_list(int64_t{1}, int64_t{11}, int64_t{7}),
      al_list(int64_t{17}, "ext_g", int64_t{6}),
      al_list(int64_t{1}, int64_t{0}, int64_t{11}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_drop_inv = xa_be_x64_peephole(
    al_list(
      al_list(int64_t{0}, "xfn_drop_inv"),
      al_list(int64_t{10}, int64_t{7}, int64_t{0}),
      al_list(int64_t{5}, "e", int64_t{10}),
      al_list(int64_t{7}, int64_t{10}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{21})
    ),
    sx_sp_fr,
    nullptr,
    nullptr
  );
  const auto p2_sv_only_m = al_put(AlMap{}, "xfn_sv", true);
  const auto p2_ddb_res = xa_be_x64_drop_dead_blks(
    al_list(
      al_list(int64_t{0}, "xfn_ddb"),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{99}),
      al_list(int64_t{7}, "xfn_98")
    ),
    nullptr
  );
  const auto p2_ddb_addr = sexp(
    sexp(int64_t{0}, "xfn_ddb_addr"),
    sexp(int64_t{5}, "e", int64_t{99}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{99}),
    sexp(int64_t{7}, int64_t{100}),
    sexp(int64_t{0}, int64_t{100}),
    sexp(int64_t{15}, int64_t{0}, int64_t{99}),
    sexp(int64_t{21})
  );
  const auto p2_ddb_rip17 = sexp(
    sexp(int64_t{0}, "xfn_ddb_r17"),
    sexp(int64_t{5}, "e", int64_t{99}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{99}),
    sexp(int64_t{7}, int64_t{100}),
    sexp(int64_t{0}, int64_t{100}),
    sexp(int64_t{17}, int64_t{99}, int64_t{0}),
    sexp(int64_t{21})
  );
  const auto p2_ddb_quad47 = sexp(
    sexp(int64_t{0}, "xfn_ddb_q47"),
    sexp(int64_t{5}, "e", int64_t{99}),
    sexp(int64_t{21}),
    sexp(int64_t{0}, int64_t{99}),
    sexp(int64_t{7}, int64_t{100}),
    sexp(int64_t{0}, int64_t{100}),
    sexp(int64_t{47}, int64_t{99}),
    sexp(int64_t{21})
  );
  const auto p2_ddb_cyc3 = xa_be_x64_drop_dead_blks(
    sexp(
      sexp(int64_t{0}, "xfn_ddb_c3"),
      sexp(int64_t{5}, "e", int64_t{10}),
      sexp(int64_t{21}),
      sexp(int64_t{0}, int64_t{10}),
      sexp(int64_t{7}, int64_t{20}),
      sexp(int64_t{0}, int64_t{20}),
      sexp(int64_t{7}, int64_t{30}),
      sexp(int64_t{0}, int64_t{30}),
      sexp(int64_t{7}, int64_t{10})
    ),
    nullptr
  );
  const auto p2_ddb_align = xa_be_x64_drop_dead_blks(
    sexp(
      sexp(int64_t{0}, "xfn_ddb_al"),
      sexp(int64_t{7}, int64_t{10}),
      sexp(int64_t{0}, int64_t{99}),
      sexp(int64_t{4}, int64_t{0}, int64_t{1}),
      sexp(int64_t{21}),
      sexp(int64_t{51}),
      sexp(int64_t{0}, int64_t{10}),
      sexp(int64_t{4}, int64_t{0}, int64_t{2}),
      sexp(int64_t{21})
    ),
    nullptr
  );
  return xa_be_x64_selftest_c16(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
      p2_ripr_r11,
      p2_ripr_mv11,
      p2_ripr_chain11,
      p2_ripr_jc,
      p2_ripr_jit_mv,
      p2_ripr_jit_ch,
      p2_setcc_live,
      p2_sib_st,
      p2_ovl_st,
      p2_sib_esc,
      p2_mv_tcst,
      p2_sw_drop_et,
      p2_ripr_peep11,
      p2_drop_inv,
      p2_sv_only_m,
      p2_ddb_res,
      p2_ddb_addr,
      p2_ddb_rip17,
      p2_ddb_quad47,
      p2_ddb_cyc3,
      p2_ddb_align,
    }
  );
}

/// Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c16(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = al_vec_ref(s, int64_t{205});
  const auto p2_ripr_mv11 = al_vec_ref(s, int64_t{206});
  const auto p2_ripr_chain11 = al_vec_ref(s, int64_t{207});
  const auto p2_ripr_jc = al_vec_ref(s, int64_t{208});
  const auto p2_ripr_jit_mv = al_vec_ref(s, int64_t{209});
  const auto p2_ripr_jit_ch = al_vec_ref(s, int64_t{210});
  const auto p2_setcc_live = al_vec_ref(s, int64_t{211});
  const auto p2_sib_st = al_vec_ref(s, int64_t{212});
  const auto p2_ovl_st = al_vec_ref(s, int64_t{213});
  const auto p2_sib_esc = al_vec_ref(s, int64_t{214});
  const auto p2_mv_tcst = al_vec_ref(s, int64_t{215});
  const auto p2_sw_drop_et = al_vec_ref(s, int64_t{216});
  const auto p2_ripr_peep11 = al_vec_ref(s, int64_t{217});
  const auto p2_drop_inv = al_vec_ref(s, int64_t{218});
  const auto p2_sv_only_m = al_vec_ref(s, int64_t{219});
  const auto p2_ddb_res = al_vec_ref(s, int64_t{220});
  const auto p2_ddb_addr = al_vec_ref(s, int64_t{221});
  const auto p2_ddb_rip17 = al_vec_ref(s, int64_t{222});
  const auto p2_ddb_quad47 = al_vec_ref(s, int64_t{223});
  const auto p2_ddb_cyc3 = al_vec_ref(s, int64_t{224});
  const auto p2_ddb_align = al_vec_ref(s, int64_t{225});
  const auto p2_jtbl_nostatic = xa_be_x64_peep_run_ex(
    al_list(
      al_list(int64_t{0}, "xfn_jtbl_ns"),
      al_list(int64_t{4}, int64_t{7}, int64_t{0}),
      al_list(int64_t{10}, int64_t{7}, int64_t{1}),
      al_list(int64_t{5}, "e", int64_t{10}),
      al_list(int64_t{4}, int64_t{0}, int64_t{42}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{4}, int64_t{0}, int64_t{99}),
      al_list(int64_t{21})
    ),
    al_cons(al_put(AlMap{}, int64_t{10}, true), AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{AlMap{}, AlMap{}, al_put(AlMap{}, "xjta_0", true), nullptr, true},
    AlMap{},
    nullptr
  );
  const auto p2_ccw_rax = xa_be_x64_ccw_scan_hot(
    al_list(
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_list(al_cons(int64_t{3}, int64_t{-16})),
    int64_t{-16},
    AlMap{},
    AlMap{},
    int64_t{0},
    AlMap{},
    AlMap{}
  );
  const auto p2_ext_tg = xa_be_x64_ext_tail_lbls(
    al_list(
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{7}, "rt_tail_guard"),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{7}, "xfn_other")
    ),
    AlMap{}
  );
  const auto p2_fxguard_const = xa_be_x64_peep_run_ex(
    al_list(
      al_list(int64_t{0}, "xfn_fxg_c"),
      al_list(int64_t{10}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{10}),
      al_list(int64_t{1}, int64_t{1}, int64_t{2}),
      al_list(int64_t{25}, int64_t{1}, int64_t{0}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{20}),
      al_list(int64_t{148}, int64_t{6}, int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
      al_list(int64_t{0}, int64_t{10}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{75})
    ),
    al_cons(al_put(al_put(AlMap{}, int64_t{10}, true), int64_t{20}, true), AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    AlMap{},
    nullptr
  );
  const auto p2_pred_copy_const = xa_be_x64_peep_run_ex(
    al_list(
      al_list(int64_t{0}, "xfn_pcc"),
      al_list(int64_t{10}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{30}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{15}, int64_t{0}),
      al_list(int64_t{7}, int64_t{20}),
      al_list(int64_t{0}, int64_t{11}),
      al_list(int64_t{10}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{30}),
      al_list(int64_t{1}, int64_t{14}, int64_t{0}),
      al_list(int64_t{8}, int64_t{21}),
      al_list(int64_t{0}, int64_t{12}),
      al_list(int64_t{1}, int64_t{0}, int64_t{3}),
      al_list(int64_t{10}, int64_t{3}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{30}),
      al_list(int64_t{1}, int64_t{15}, int64_t{0}),
      al_list(int64_t{51}),
      al_list(int64_t{0}, int64_t{20}),
      al_list(int64_t{1}, int64_t{0}, int64_t{15}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{30}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{21}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, int64_t{30}),
      al_list(int64_t{75})
    ),
    al_cons(al_put(al_put(al_put(al_put(al_put(AlMap{}, int64_t{11}, true), int64_t{12}, true), int64_t{20}, true), int64_t{21}, true), int64_t{30}, true), AlMap{}),
    int64_t{-1000000000},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    std::vector<AlVal>{
      al_put(al_put(AlMap{}, int64_t{20}, true), int64_t{21}, true),
      al_put(al_put(AlMap{}, int64_t{20}, al_cons(al_sym("copy"), al_cons(int64_t{15}, int64_t{0}))), int64_t{21}, al_cons(al_sym("copy"), al_cons(int64_t{14}, int64_t{0}))),
      AlMap{},
      nullptr,
      nullptr,
    },
    AlMap{},
    nullptr
  );
  return xa_be_x64_selftest_c17(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
      p2_ripr_r11,
      p2_ripr_mv11,
      p2_ripr_chain11,
      p2_ripr_jc,
      p2_ripr_jit_mv,
      p2_ripr_jit_ch,
      p2_setcc_live,
      p2_sib_st,
      p2_ovl_st,
      p2_sib_esc,
      p2_mv_tcst,
      p2_sw_drop_et,
      p2_ripr_peep11,
      p2_drop_inv,
      p2_sv_only_m,
      p2_ddb_res,
      p2_ddb_addr,
      p2_ddb_rip17,
      p2_ddb_quad47,
      p2_ddb_cyc3,
      p2_ddb_align,
      p2_jtbl_nostatic,
      p2_ccw_rax,
      p2_ext_tg,
      p2_fxguard_const,
      p2_pred_copy_const,
    }
  );
}

/// Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c17(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = al_vec_ref(s, int64_t{205});
  const auto p2_ripr_mv11 = al_vec_ref(s, int64_t{206});
  const auto p2_ripr_chain11 = al_vec_ref(s, int64_t{207});
  const auto p2_ripr_jc = al_vec_ref(s, int64_t{208});
  const auto p2_ripr_jit_mv = al_vec_ref(s, int64_t{209});
  const auto p2_ripr_jit_ch = al_vec_ref(s, int64_t{210});
  const auto p2_setcc_live = al_vec_ref(s, int64_t{211});
  const auto p2_sib_st = al_vec_ref(s, int64_t{212});
  const auto p2_ovl_st = al_vec_ref(s, int64_t{213});
  const auto p2_sib_esc = al_vec_ref(s, int64_t{214});
  const auto p2_mv_tcst = al_vec_ref(s, int64_t{215});
  const auto p2_sw_drop_et = al_vec_ref(s, int64_t{216});
  const auto p2_ripr_peep11 = al_vec_ref(s, int64_t{217});
  const auto p2_drop_inv = al_vec_ref(s, int64_t{218});
  const auto p2_sv_only_m = al_vec_ref(s, int64_t{219});
  const auto p2_ddb_res = al_vec_ref(s, int64_t{220});
  const auto p2_ddb_addr = al_vec_ref(s, int64_t{221});
  const auto p2_ddb_rip17 = al_vec_ref(s, int64_t{222});
  const auto p2_ddb_quad47 = al_vec_ref(s, int64_t{223});
  const auto p2_ddb_cyc3 = al_vec_ref(s, int64_t{224});
  const auto p2_ddb_align = al_vec_ref(s, int64_t{225});
  const auto p2_jtbl_nostatic = al_vec_ref(s, int64_t{226});
  const auto p2_ccw_rax = al_vec_ref(s, int64_t{227});
  const auto p2_ext_tg = al_vec_ref(s, int64_t{228});
  const auto p2_fxguard_const = al_vec_ref(s, int64_t{229});
  const auto p2_pred_copy_const = al_vec_ref(s, int64_t{230});
  const auto peep2_ok = al_and(
    (!al_is_null(p2_mod)),
    [&]() -> AlVal {
      return al_and(
        (!al_truthy(xa_air_err_p(p2_res))),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_ir_has_exact_op_p(
              p2_fxguard_const,
              al_list(int64_t{1}, int64_t{1}, int64_t{2})
            ),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
                  p2_fxguard_const,
                  al_list(int64_t{4}, int64_t{1}, int64_t{7})
                )))),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_ir_has_exact_op_p(
                      p2_pred_copy_const,
                      al_list(int64_t{1}, int64_t{15}, int64_t{0})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_x64_ir_has_exact_op_p(
                          p2_pred_copy_const,
                          al_list(int64_t{1}, int64_t{14}, int64_t{0})
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_x64_ir_has_exact_op_p(
                              p2_pred_copy_const,
                              al_list(int64_t{1}, int64_t{15}, int64_t{3})
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
                                  p2_pred_copy_const,
                                  al_list(int64_t{4}, int64_t{15}, int64_t{7})
                                )))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(
                                      p2_pred_copy_const,
                                      al_list(int64_t{4}, int64_t{14}, int64_t{7})
                                    )))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_x64_ir_has_exact_op_p(p2_mv_tcst, al_list(int64_t{150}, int64_t{224}, int64_t{0})),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_null(p2_sw_drop_et),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_ir_has_exact_op_p(
                                                  p2_ripr_peep11,
                                                  al_list(int64_t{1}, int64_t{0}, int64_t{11})
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_ir_has_exact_op_p(p2_drop_inv, al_list(int64_t{1}, int64_t{0}, int64_t{7})),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, al_list(int64_t{4}, int64_t{0}, int64_t{0}))))),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, al_list(int64_t{163}, int64_t{0}, int64_t{0}))))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_x64_sw_fc_callee_ok_p("xfn_sv", p2_sv_only_m, nullptr),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    (!(al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, nullptr)))),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, true),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (!(al_truthy(xa_be_x64_sw_fc_callee_ok_p("rt_cmp", p2_sv_only_m, true)))),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_sw_fc_callee_ok_p("rt_b_vec_ref", p2_sv_only_m, nullptr),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_res, al_list(int64_t{0}, int64_t{99}))))),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        al_equal(xa_be_x64_drop_dead_blks(p2_ddb_addr, nullptr), p2_ddb_addr),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_equal(xa_be_x64_drop_dead_blks(p2_ddb_rip17, nullptr), p2_ddb_rip17),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                al_equal(xa_be_x64_drop_dead_blks(p2_ddb_quad47, nullptr), p2_ddb_quad47),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, al_list(int64_t{0}, int64_t{10}))))),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, al_list(int64_t{0}, int64_t{20}))))),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, al_list(int64_t{0}, int64_t{30})),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, al_list(int64_t{7}, int64_t{30})),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, al_list(int64_t{0}, int64_t{99}))))),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        xa_be_x64_ir_has_exact_op_p(p2_ddb_align, al_list(int64_t{51})),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_and(
                                                                                                                            xa_be_x64_ir_has_exact_op_p(p2_ddb_align, al_list(int64_t{0}, int64_t{10})),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_and(
                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_jtbl_nostatic, al_list(int64_t{5}, "e", int64_t{10})),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_and(
                                                                                                                                    (!al_is_null(p2_ccw_rax)),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_and(
                                                                                                                                        (!((al_nth(int64_t{0}, p2_ccw_rax) & int64_t{1}) == int64_t{0})),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_and(
                                                                                                                                            (!(al_has(p2_ext_tg, int64_t{10}))),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_and(
                                                                                                                                                al_has(p2_ext_tg, int64_t{20}),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return al_and(
                                                                                                                                                    xa_be_x64_ir_has_op_p(p2_cs, int64_t{76}),
                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                      return al_and(
                                                                                                                                                        (!(al_truthy(xa_be_x64_ir_has_op_p(p2_cs, int64_t{140})))),
                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                          return al_and(
                                                                                                                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(p2_cs, int64_t{141})))),
                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                              return al_and(
                                                                                                                                                                xa_be_x64_ir_has_op_p(p2_sl, int64_t{44}),
                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                  return al_and(
                                                                                                                                                                    (!(al_truthy(xa_be_x64_ir_has_op_p(p2_sl, int64_t{34})))),
                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                      return al_and(
                                                                                                                                                                        xa_be_x64_ir_has_op_p(p2_ng, int64_t{61}),
                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                          return al_and(
                                                                                                                                                                            (xa_be_x64_ir_count_op(p2_dup_cmp, int64_t{10}, int64_t{0}) == int64_t{1}),
                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                              return al_and(
                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_lr, al_list(int64_t{16}, int64_t{0}, "g_sym")),
                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                  return al_and(
                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                      p2_lr,
                                                                                                                                                                                      al_list(int64_t{44}, int64_t{1}, int64_t{2}, int64_t{3}, int64_t{8})
                                                                                                                                                                                    ),
                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                      return al_and(
                                                                                                                                                                                        (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lv, al_list(int64_t{1}, int64_t{8}, int64_t{7}))))),
                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                          return al_and(
                                                                                                                                                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(p2_lv, int64_t{140})))),
                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_lv, al_list(int64_t{5}, "b", int64_t{1})),
                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                      p2_lv,
                                                                                                                                                                                                      al_list(int64_t{14}, int64_t{0}, int64_t{7}, int64_t{8})
                                                                                                                                                                                                    ),
                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(p2_lv, al_list(int64_t{163}, int64_t{0}, int64_t{0})),
                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, al_list(int64_t{10}, int64_t{7}, int64_t{7})),
                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, al_list(int64_t{1}, int64_t{1}, int64_t{7}))))),
                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(p2_loop_ir, al_list(int64_t{10}, int64_t{1}, int64_t{0})),
                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(p2_loop_ir, al_list(int64_t{1}, int64_t{1}, int64_t{7})),
                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                              p2_dbl_mov,
                                                                                                                                                                                                                              al_list(int64_t{148}, int64_t{0}, int64_t{7}, int64_t{7}, int64_t{0}, int64_t{0})
                                                                                                                                                                                                                            ),
                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                                  p2_dbl_lea,
                                                                                                                                                                                                                                  al_list(int64_t{148}, int64_t{0}, int64_t{8}, int64_t{8}, int64_t{0}, int64_t{0})
                                                                                                                                                                                                                                ),
                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                                      p2_boom5,
                                                                                                                                                                                                                                      al_list(int64_t{148}, int64_t{0}, int64_t{8}, int64_t{8}, int64_t{0}, int64_t{0})
                                                                                                                                                                                                                                    ),
                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(p2_jmps, al_list(int64_t{1}, int64_t{0}, int64_t{1})),
                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                            (!(al_truthy(xa_be_x64_ir_has_op_p(p2_ripr_r11, int64_t{17})))),
                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ripr_mv11, al_list(int64_t{17}, "ext_g", int64_t{11}))))),
                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                    (!(al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ripr_chain11, al_list(int64_t{17}, "ext_g", int64_t{11}))))),
                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                                                        al_is_pair(al_nth(int64_t{0}, p2_ripr_jit_mv)),
                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                                            al_is_pair(al_nth(int64_t{0}, p2_ripr_jit_ch)),
                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                                (!(al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, int64_t{140})))),
                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                                    (!(al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, int64_t{141})))),
                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(p2_setcc_live, al_list(int64_t{5}, "ge", int64_t{10})),
                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(p2_setcc_live, al_list(int64_t{4}, int64_t{8}, int64_t{1})),
                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_setcc_live, al_list(int64_t{4}, int64_t{8}, int64_t{0})),
                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                                                    (!(al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, int64_t{10})))),
                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                                          const auto mp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                            al_list(
                                                                                                                                                                                                                                                                                              al_list(int64_t{0}, "xfn_setcc_mp"),
                                                                                                                                                                                                                                                                                              al_list(int64_t{22}, int64_t{7}, int64_t{6}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{140}, "l", int64_t{8}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{141}, int64_t{8}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{10}, int64_t{8}, int64_t{0}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{6}, "e", int64_t{10}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{1}, int64_t{0}, int64_t{8}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{21}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{0}, int64_t{11}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{4}, int64_t{8}, int64_t{3}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{7}, int64_t{10}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{0}, int64_t{10}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{14}, int64_t{0}, int64_t{8}, int64_t{5}),
                                                                                                                                                                                                                                                                                              al_list(int64_t{21})
                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(mp, al_list(int64_t{140}, "l", int64_t{8})),
                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(mp, al_list(int64_t{141}, int64_t{8})),
                                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(mp, al_list(int64_t{6}, "ge", int64_t{10})),
                                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                      return (!(al_truthy(xa_be_x64_ir_has_op_p(mp, int64_t{10}))));
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                        }(),
                                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                              const auto p2_setcc_mp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                al_list(
                                                                                                                                                                                                                                                                                                  al_list(int64_t{0}, "xfn_setcc_mp2"),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{10}, int64_t{9}, int64_t{0}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{5}, "e", int64_t{10}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{22}, int64_t{7}, int64_t{6}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{140}, "l", int64_t{8}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{141}, int64_t{8}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{10}, int64_t{8}, int64_t{0}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{6}, "e", int64_t{10}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{1}, int64_t{0}, int64_t{8}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{21}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{0}, int64_t{10}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{14}, int64_t{0}, int64_t{8}, int64_t{5}),
                                                                                                                                                                                                                                                                                                  al_list(int64_t{21})
                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, al_list(int64_t{140}, "l", int64_t{8})),
                                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, al_list(int64_t{141}, int64_t{8})),
                                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                      return xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, al_list(int64_t{6}, "ge", int64_t{10}));
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                            }(),
                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                              return al_and(
                                                                                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                                                                                                  p2_sib_st,
                                                                                                                                                                                                                                                                                                  al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16})
                                                                                                                                                                                                                                                                                                ),
                                                                                                                                                                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                  return al_and(
                                                                                                                                                                                                                                                                                                    xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                                                                                                      p2_ovl_st,
                                                                                                                                                                                                                                                                                                      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16})
                                                                                                                                                                                                                                                                                                    ),
                                                                                                                                                                                                                                                                                                    [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                      return al_and(
                                                                                                                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(
                                                                                                                                                                                                                                                                                                          p2_sib_esc,
                                                                                                                                                                                                                                                                                                          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16})
                                                                                                                                                                                                                                                                                                        ),
                                                                                                                                                                                                                                                                                                        [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                          return al_and(
                                                                                                                                                                                                                                                                                                            al_is_null(xa_be_x64_peep_fold_lea_load(
                                                                                                                                                                                                                                                                                                              al_list(int64_t{14}, int64_t{8}, int64_t{5}, int64_t{-16}),
                                                                                                                                                                                                                                                                                                              al_list(int64_t{148}, int64_t{8}, int64_t{7}, int64_t{8}, int64_t{0}, int64_t{0})
                                                                                                                                                                                                                                                                                                            )),
                                                                                                                                                                                                                                                                                                            [&]() -> AlVal {
                                                                                                                                                                                                                                                                                                              return xa_be_x64_ins_rbp_below_p(
                                                                                                                                                                                                                                                                                                                al_list(int64_t{148}, int64_t{8}, int64_t{7}, int64_t{5}, int64_t{0}, int64_t{-16}),
                                                                                                                                                                                                                                                                                                                int64_t{-8}
                                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                      );
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                      );
                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                      );
                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                      );
                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                              );
                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                          );
                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                      );
                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                  );
                                                                                                                                                                                                                                }
                                                                                                                                                                                                                              );
                                                                                                                                                                                                                            }
                                                                                                                                                                                                                          );
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                      );
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                  );
                                                                                                                                                                                                                }
                                                                                                                                                                                                              );
                                                                                                                                                                                                            }
                                                                                                                                                                                                          );
                                                                                                                                                                                                        }
                                                                                                                                                                                                      );
                                                                                                                                                                                                    }
                                                                                                                                                                                                  );
                                                                                                                                                                                                }
                                                                                                                                                                                              );
                                                                                                                                                                                            }
                                                                                                                                                                                          );
                                                                                                                                                                                        }
                                                                                                                                                                                      );
                                                                                                                                                                                    }
                                                                                                                                                                                  );
                                                                                                                                                                                }
                                                                                                                                                                              );
                                                                                                                                                                            }
                                                                                                                                                                          );
                                                                                                                                                                        }
                                                                                                                                                                      );
                                                                                                                                                                    }
                                                                                                                                                                  );
                                                                                                                                                                }
                                                                                                                                                              );
                                                                                                                                                            }
                                                                                                                                                          );
                                                                                                                                                        }
                                                                                                                                                      );
                                                                                                                                                    }
                                                                                                                                                  );
                                                                                                                                                }
                                                                                                                                              );
                                                                                                                                            }
                                                                                                                                          );
                                                                                                                                        }
                                                                                                                                      );
                                                                                                                                    }
                                                                                                                                  );
                                                                                                                                }
                                                                                                                              );
                                                                                                                            }
                                                                                                                          );
                                                                                                                        }
                                                                                                                      );
                                                                                                                    }
                                                                                                                  );
                                                                                                                }
                                                                                                              );
                                                                                                            }
                                                                                                          );
                                                                                                        }
                                                                                                      );
                                                                                                    }
                                                                                                  );
                                                                                                }
                                                                                              );
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  return xa_be_x64_selftest_c18(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
      p2_ripr_r11,
      p2_ripr_mv11,
      p2_ripr_chain11,
      p2_ripr_jc,
      p2_ripr_jit_mv,
      p2_ripr_jit_ch,
      p2_setcc_live,
      p2_sib_st,
      p2_ovl_st,
      p2_sib_esc,
      p2_mv_tcst,
      p2_sw_drop_et,
      p2_ripr_peep11,
      p2_drop_inv,
      p2_sv_only_m,
      p2_ddb_res,
      p2_ddb_addr,
      p2_ddb_rip17,
      p2_ddb_quad47,
      p2_ddb_cyc3,
      p2_ddb_align,
      p2_jtbl_nostatic,
      p2_ccw_rax,
      p2_ext_tg,
      p2_fxguard_const,
      peep2_ok,
    }
  );
}

/// Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
[[nodiscard]] AlVal xa_be_x64_selftest_c18(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = al_vec_ref(s, int64_t{205});
  const auto p2_ripr_mv11 = al_vec_ref(s, int64_t{206});
  const auto p2_ripr_chain11 = al_vec_ref(s, int64_t{207});
  const auto p2_ripr_jc = al_vec_ref(s, int64_t{208});
  const auto p2_ripr_jit_mv = al_vec_ref(s, int64_t{209});
  const auto p2_ripr_jit_ch = al_vec_ref(s, int64_t{210});
  const auto p2_setcc_live = al_vec_ref(s, int64_t{211});
  const auto p2_sib_st = al_vec_ref(s, int64_t{212});
  const auto p2_ovl_st = al_vec_ref(s, int64_t{213});
  const auto p2_sib_esc = al_vec_ref(s, int64_t{214});
  const auto p2_mv_tcst = al_vec_ref(s, int64_t{215});
  const auto p2_sw_drop_et = al_vec_ref(s, int64_t{216});
  const auto p2_ripr_peep11 = al_vec_ref(s, int64_t{217});
  const auto p2_drop_inv = al_vec_ref(s, int64_t{218});
  const auto p2_sv_only_m = al_vec_ref(s, int64_t{219});
  const auto p2_ddb_res = al_vec_ref(s, int64_t{220});
  const auto p2_ddb_addr = al_vec_ref(s, int64_t{221});
  const auto p2_ddb_rip17 = al_vec_ref(s, int64_t{222});
  const auto p2_ddb_quad47 = al_vec_ref(s, int64_t{223});
  const auto p2_ddb_cyc3 = al_vec_ref(s, int64_t{224});
  const auto p2_ddb_align = al_vec_ref(s, int64_t{225});
  const auto p2_jtbl_nostatic = al_vec_ref(s, int64_t{226});
  const auto p2_ccw_rax = al_vec_ref(s, int64_t{227});
  const auto p2_ext_tg = al_vec_ref(s, int64_t{228});
  const auto p2_fxguard_const = al_vec_ref(s, int64_t{229});
  const auto peep2_ok = al_vec_ref(s, int64_t{230});
  const auto r2_st = xa_be_x64_r2_selftest();
  const auto r2_ok = al_eq(r2_st, true);
  const auto cg3_st = xa_be_x64_cg3_selftest();
  const auto cg3_ok = al_eq(cg3_st, true);
  const auto lep_st = xa_be_x64_load_extra_params(true, nullptr, sx_sp_fr, al_list(nullptr, nullptr, cmod0));
  const auto lep_ok = xa_be_x64_ir_has_exact_op_p(
    al_nth(int64_t{0}, lep_st),
    al_list(int64_t{150}, int64_t{200}, int64_t{0})
  );
  const auto raw_ok = al_and(
    lep_ok,
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_raw_str_align_ok_p(int64_t{24}),
        [&]() -> AlVal {
          return xa_be_x64_bclo_align_ok_p();
        }
      );
    }
  );
  const auto jit_res = xa_be_x64_jit_selftest(cmod0);
  const auto jit_ok = al_eq(jit_res, true);
  const auto simd_st = xa_be_x64_simd_selftest();
  const auto simd_ok = al_eq(simd_st, true);
  const auto sg_st = xa_be_x64_guard_selftest(cmod0);
  const auto sg_ok = al_eq(sg_st, true);
  const auto ss_st = xa_be_x64_steady_selftest(cmod0);
  const auto ss_ok = al_eq(ss_st, true);
  const auto all_ok = al_and(
    abi_ok,
    [&]() -> AlVal {
      return al_and(
        parsed_ok,
        [&]() -> AlVal {
          return al_and(
            full_ok,
            [&]() -> AlVal {
              return al_and(
                fast_ok,
                [&]() -> AlVal {
                  return al_and(
                    m3_checks,
                    [&]() -> AlVal {
                      return al_and(
                        peep_ok,
                        [&]() -> AlVal {
                          return al_and(
                            vb_ok,
                            [&]() -> AlVal {
                              return al_and(
                                cs_ok,
                                [&]() -> AlVal {
                                  return al_and(
                                    par_lbl_ok,
                                    [&]() -> AlVal {
                                      return al_and(
                                        neg_ok,
                                        [&]() -> AlVal {
                                          return al_and(
                                            h2_ok,
                                            [&]() -> AlVal {
                                              return al_and(
                                                self_counted_ok,
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    priv_ok,
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        m4b_ok,
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            sh_ok,
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                lim_ok,
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    sx_ok,
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        r3_ok,
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            r4e_ok,
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                r5_ok,
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    adv_ok,
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        peep2_ok,
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            r2_ok,
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                cg3_ok,
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    raw_ok,
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        jit_ok,
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(simd_ok, [&]() -> AlVal { return al_and(sg_ok, [&]() -> AlVal { return ss_ok; }); });
                                                                                                        }
                                                                                                      );
                                                                                                    }
                                                                                                  );
                                                                                                }
                                                                                              );
                                                                                            }
                                                                                          );
                                                                                        }
                                                                                      );
                                                                                    }
                                                                                  );
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  return xa_be_x64_selftest_c19(
    std::vector<AlVal>{
      _jtbl_mask_check,
      abi_vec,
      abi_cons,
      abi_fxadd,
      abi_vsum,
      abi_auw,
      abi_self,
      abi_unk,
      abi_schk,
      abi_srstr,
      abi_srsym,
      abi_mgsr,
      abi_sreq,
      abi_nump,
      abi_v2i,
      abi_i2v,
      abi_fbox,
      abi_rst,
      abi_rsp,
      abi_rdl,
      abi_rmb,
      abi_par,
      abi_fut,
      abi_frc,
      abi_spw,
      abi_snd,
      abi_rcv,
      abi_rtm,
      abi_mon,
      abi_pmp,
      abi_pmv,
      abi_pfd,
      abi_hmc,
      hijack_fm,
      abi_ok,
      air_src,
      pr,
      parsed_ok,
      mod_ir,
      fn_lbl_map,
      cmod0,
      res_full,
      res_fast,
      full_ok,
      fast_ok,
      m3_ir,
      arith_ir,
      simd_ir,
      leaf_ir,
      self_gc_ir,
      m3_checks,
      peep_ok,
      vb_src,
      vb_pr,
      vb_res,
      vb_ok,
      cs_src,
      cs_pr,
      cs_fn0,
      cs_blk0,
      cs_insts,
      cs_fn1,
      cs_res_full,
      cs_res_fast,
      cs_ok,
      par_cmod,
      par_lbl_ok,
      neg_chk,
      neg_ok,
      h2_src,
      h2_pr,
      h2_opt,
      h2_res,
      h2_ok,
      self_counted_ok,
      priv_src,
      priv_pr,
      priv_mod,
      priv_nopriv_err,
      priv_res_full,
      priv_res_fast,
      priv_ir_full,
      priv_ir_fast,
      priv_ok,
      m4b_sys_ok,
      m4b_src,
      m4b_pr,
      m4b_mod,
      m4b_res,
      m4b_irs,
      m4b_al_ir,
      m4b_fl_ir,
      m4b_sy_ir,
      m4b_ok,
      sh_fr,
      sh_vm,
      sh_lm,
      sh_ir,
      sh_ok,
      lim_ok,
      sx_vm,
      sx_lm,
      sx_l64,
      sx_l32,
      sx_l8,
      sx_s64,
      sx_s32,
      sx_s8,
      sx_rbp,
      sx_r13,
      sx_rsp,
      sx_r12,
      sx_d16,
      sx_sd16,
      sx_ok,
      r3_nogc_ok,
      r3_src,
      r3_pr,
      r3_mod,
      r3_fn_map,
      r3_res,
      r3_irs,
      r3_clz_ir,
      r3_sel_ir,
      r3_load_ir,
      r3_bsw_ir,
      r3_mem_ir,
      sel_vm,
      sel_lm_c,
      sel_c_alias,
      sel_t_alias,
      sel_f_alias,
      sel_str_c,
      clz_alias,
      r3_ok,
      r4e_src,
      r4e_pr,
      r4e_mod,
      r4e_res,
      r4e_irs,
      r4e_mcp_ir,
      r4e_clo_ir,
      r4e_ok,
      abi_f64str,
      r5_src,
      r5_pr,
      r5_mod,
      r5_res,
      r5_irs,
      r5_ops_ir,
      r5_f64_ir,
      r5_cr_ir,
      tc_auw_idx,
      tc_mvc_idx,
      tc_mvm_idx,
      wb_only_pr,
      wb_only_refs,
      r5_cmp0,
      r5_ok,
      bj_pr,
      bj_mod,
      bj_fmap,
      bj_res,
      bj_ir,
      bi_and_ok,
      bi_bj_ok,
      fl_peep,
      live_flags,
      zero_live,
      jump_dead,
      zero_jump,
      zero_dead,
      removed_sink,
      zero_through_o2,
      test_after_nop,
      test_through_o2,
      test_o2_tail,
      lea_copy,
      lea_live,
      p_inv,
      p_dmv,
      p_add,
      sx_sp_vm,
      sx_sp_lm,
      sx_sp_fr,
      sx_sp_st,
      sx_sp_ld,
      adv_ok,
      p2_src,
      p2_pr,
      p2_mod,
      p2_res,
      p2_irs,
      p2_cs,
      p2_sl,
      p2_ng,
      p2_dup_cmp,
      p2_lr,
      p2_lv,
      p2_fwd_ir,
      p2_loop_ir,
      p2_dbl_mov,
      p2_dbl_lea,
      p2_boom5,
      p2_jmps,
      p2_ripr_r11,
      p2_ripr_mv11,
      p2_ripr_chain11,
      p2_ripr_jc,
      p2_ripr_jit_mv,
      p2_ripr_jit_ch,
      p2_setcc_live,
      p2_sib_st,
      p2_ovl_st,
      p2_sib_esc,
      p2_mv_tcst,
      p2_sw_drop_et,
      p2_ripr_peep11,
      p2_drop_inv,
      p2_sv_only_m,
      p2_ddb_res,
      p2_ddb_addr,
      p2_ddb_rip17,
      p2_ddb_quad47,
      p2_ddb_cyc3,
      p2_ddb_align,
      p2_jtbl_nostatic,
      p2_ccw_rax,
      p2_ext_tg,
      p2_fxguard_const,
      peep2_ok,
      r2_st,
      r2_ok,
      cg3_st,
      cg3_ok,
      lep_st,
      lep_ok,
      raw_ok,
      jit_res,
      jit_ok,
      simd_st,
      simd_ok,
      sg_st,
      sg_ok,
      ss_st,
      ss_ok,
      all_ok,
    }
  );
}

/// Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report.
[[nodiscard]] AlVal xa_be_x64_selftest_c19(auto s) {
  [[maybe_unused]] const auto _jtbl_mask_check = al_at_c<0>(s);
  const auto abi_vec = al_at_c<1>(s);
  const auto abi_cons = al_at_c<2>(s);
  const auto abi_fxadd = al_at_c<3>(s);
  const auto abi_vsum = al_at_c<4>(s);
  const auto abi_auw = al_at_c<5>(s);
  const auto abi_self = al_at_c<6>(s);
  const auto abi_unk = al_at_c<7>(s);
  const auto abi_schk = al_at_c<8>(s);
  const auto abi_srstr = al_at_c<9>(s);
  const auto abi_srsym = al_at_c<10>(s);
  const auto abi_mgsr = al_at_c<11>(s);
  const auto abi_sreq = al_at_c<12>(s);
  const auto abi_nump = al_at_c<13>(s);
  const auto abi_v2i = al_at_c<14>(s);
  const auto abi_i2v = al_at_c<15>(s);
  const auto abi_fbox = al_at_c<16>(s);
  const auto abi_rst = al_at_c<17>(s);
  const auto abi_rsp = al_at_c<18>(s);
  const auto abi_rdl = al_at_c<19>(s);
  const auto abi_rmb = al_at_c<20>(s);
  const auto abi_par = al_at_c<21>(s);
  const auto abi_fut = al_at_c<22>(s);
  const auto abi_frc = al_at_c<23>(s);
  const auto abi_spw = al_at_c<24>(s);
  const auto abi_snd = al_at_c<25>(s);
  const auto abi_rcv = al_at_c<26>(s);
  const auto abi_rtm = al_at_c<27>(s);
  const auto abi_mon = al_at_c<28>(s);
  const auto abi_pmp = al_at_c<29>(s);
  const auto abi_pmv = al_at_c<30>(s);
  const auto abi_pfd = al_at_c<31>(s);
  const auto abi_hmc = al_at_c<32>(s);
  const auto hijack_fm = al_at_c<33>(s);
  const auto abi_ok = al_at_c<34>(s);
  const auto air_src = al_at_c<35>(s);
  const auto pr = al_at_c<36>(s);
  const auto parsed_ok = al_at_c<37>(s);
  const auto mod_ir = al_at_c<38>(s);
  const auto fn_lbl_map = al_at_c<39>(s);
  const auto cmod0 = al_at_c<40>(s);
  const auto res_full = al_at_c<41>(s);
  const auto res_fast = al_at_c<42>(s);
  const auto full_ok = al_at_c<43>(s);
  const auto fast_ok = al_at_c<44>(s);
  const auto m3_ir = al_at_c<45>(s);
  const auto arith_ir = al_at_c<46>(s);
  const auto simd_ir = al_at_c<47>(s);
  const auto leaf_ir = al_at_c<48>(s);
  const auto self_gc_ir = al_at_c<49>(s);
  const auto m3_checks = al_at_c<50>(s);
  const auto peep_ok = al_at_c<51>(s);
  const auto vb_src = al_at_c<52>(s);
  const auto vb_pr = al_at_c<53>(s);
  const auto vb_res = al_at_c<54>(s);
  const auto vb_ok = al_at_c<55>(s);
  const auto cs_src = al_at_c<56>(s);
  const auto cs_pr = al_at_c<57>(s);
  const auto cs_fn0 = al_at_c<58>(s);
  const auto cs_blk0 = al_at_c<59>(s);
  const auto cs_insts = al_at_c<60>(s);
  const auto cs_fn1 = al_at_c<61>(s);
  const auto cs_res_full = al_at_c<62>(s);
  const auto cs_res_fast = al_at_c<63>(s);
  const auto cs_ok = al_at_c<64>(s);
  const auto par_cmod = al_vec_ref(s, int64_t{65});
  const auto par_lbl_ok = al_vec_ref(s, int64_t{66});
  const auto neg_chk = al_vec_ref(s, int64_t{67});
  const auto neg_ok = al_vec_ref(s, int64_t{68});
  const auto h2_src = al_vec_ref(s, int64_t{69});
  const auto h2_pr = al_vec_ref(s, int64_t{70});
  const auto h2_opt = al_vec_ref(s, int64_t{71});
  const auto h2_res = al_vec_ref(s, int64_t{72});
  const auto h2_ok = al_vec_ref(s, int64_t{73});
  const auto self_counted_ok = al_vec_ref(s, int64_t{74});
  const auto priv_src = al_vec_ref(s, int64_t{75});
  const auto priv_pr = al_vec_ref(s, int64_t{76});
  const auto priv_mod = al_vec_ref(s, int64_t{77});
  const auto priv_nopriv_err = al_vec_ref(s, int64_t{78});
  const auto priv_res_full = al_vec_ref(s, int64_t{79});
  const auto priv_res_fast = al_vec_ref(s, int64_t{80});
  const auto priv_ir_full = al_vec_ref(s, int64_t{81});
  const auto priv_ir_fast = al_vec_ref(s, int64_t{82});
  const auto priv_ok = al_vec_ref(s, int64_t{83});
  const auto m4b_sys_ok = al_vec_ref(s, int64_t{84});
  const auto m4b_src = al_vec_ref(s, int64_t{85});
  const auto m4b_pr = al_vec_ref(s, int64_t{86});
  const auto m4b_mod = al_vec_ref(s, int64_t{87});
  const auto m4b_res = al_vec_ref(s, int64_t{88});
  const auto m4b_irs = al_vec_ref(s, int64_t{89});
  const auto m4b_al_ir = al_vec_ref(s, int64_t{90});
  const auto m4b_fl_ir = al_vec_ref(s, int64_t{91});
  const auto m4b_sy_ir = al_vec_ref(s, int64_t{92});
  const auto m4b_ok = al_vec_ref(s, int64_t{93});
  const auto sh_fr = al_vec_ref(s, int64_t{94});
  const auto sh_vm = al_vec_ref(s, int64_t{95});
  const auto sh_lm = al_vec_ref(s, int64_t{96});
  const auto sh_ir = al_vec_ref(s, int64_t{97});
  const auto sh_ok = al_vec_ref(s, int64_t{98});
  const auto lim_ok = al_vec_ref(s, int64_t{99});
  const auto sx_vm = al_vec_ref(s, int64_t{100});
  const auto sx_lm = al_vec_ref(s, int64_t{101});
  const auto sx_l64 = al_vec_ref(s, int64_t{102});
  const auto sx_l32 = al_vec_ref(s, int64_t{103});
  const auto sx_l8 = al_vec_ref(s, int64_t{104});
  const auto sx_s64 = al_vec_ref(s, int64_t{105});
  const auto sx_s32 = al_vec_ref(s, int64_t{106});
  const auto sx_s8 = al_vec_ref(s, int64_t{107});
  const auto sx_rbp = al_vec_ref(s, int64_t{108});
  const auto sx_r13 = al_vec_ref(s, int64_t{109});
  const auto sx_rsp = al_vec_ref(s, int64_t{110});
  const auto sx_r12 = al_vec_ref(s, int64_t{111});
  const auto sx_d16 = al_vec_ref(s, int64_t{112});
  const auto sx_sd16 = al_vec_ref(s, int64_t{113});
  const auto sx_ok = al_vec_ref(s, int64_t{114});
  const auto r3_nogc_ok = al_vec_ref(s, int64_t{115});
  const auto r3_src = al_vec_ref(s, int64_t{116});
  const auto r3_pr = al_vec_ref(s, int64_t{117});
  const auto r3_mod = al_vec_ref(s, int64_t{118});
  const auto r3_fn_map = al_vec_ref(s, int64_t{119});
  const auto r3_res = al_vec_ref(s, int64_t{120});
  const auto r3_irs = al_vec_ref(s, int64_t{121});
  const auto r3_clz_ir = al_vec_ref(s, int64_t{122});
  const auto r3_sel_ir = al_vec_ref(s, int64_t{123});
  const auto r3_load_ir = al_vec_ref(s, int64_t{124});
  const auto r3_bsw_ir = al_vec_ref(s, int64_t{125});
  const auto r3_mem_ir = al_vec_ref(s, int64_t{126});
  const auto sel_vm = al_vec_ref(s, int64_t{127});
  const auto sel_lm_c = al_vec_ref(s, int64_t{128});
  const auto sel_c_alias = al_vec_ref(s, int64_t{129});
  const auto sel_t_alias = al_vec_ref(s, int64_t{130});
  const auto sel_f_alias = al_vec_ref(s, int64_t{131});
  const auto sel_str_c = al_vec_ref(s, int64_t{132});
  const auto clz_alias = al_vec_ref(s, int64_t{133});
  const auto r3_ok = al_vec_ref(s, int64_t{134});
  const auto r4e_src = al_vec_ref(s, int64_t{135});
  const auto r4e_pr = al_vec_ref(s, int64_t{136});
  const auto r4e_mod = al_vec_ref(s, int64_t{137});
  const auto r4e_res = al_vec_ref(s, int64_t{138});
  const auto r4e_irs = al_vec_ref(s, int64_t{139});
  const auto r4e_mcp_ir = al_vec_ref(s, int64_t{140});
  const auto r4e_clo_ir = al_vec_ref(s, int64_t{141});
  const auto r4e_ok = al_vec_ref(s, int64_t{142});
  const auto abi_f64str = al_vec_ref(s, int64_t{143});
  const auto r5_src = al_vec_ref(s, int64_t{144});
  const auto r5_pr = al_vec_ref(s, int64_t{145});
  const auto r5_mod = al_vec_ref(s, int64_t{146});
  const auto r5_res = al_vec_ref(s, int64_t{147});
  const auto r5_irs = al_vec_ref(s, int64_t{148});
  const auto r5_ops_ir = al_vec_ref(s, int64_t{149});
  const auto r5_f64_ir = al_vec_ref(s, int64_t{150});
  const auto r5_cr_ir = al_vec_ref(s, int64_t{151});
  const auto tc_auw_idx = al_vec_ref(s, int64_t{152});
  const auto tc_mvc_idx = al_vec_ref(s, int64_t{153});
  const auto tc_mvm_idx = al_vec_ref(s, int64_t{154});
  const auto wb_only_pr = al_vec_ref(s, int64_t{155});
  const auto wb_only_refs = al_vec_ref(s, int64_t{156});
  const auto r5_cmp0 = al_vec_ref(s, int64_t{157});
  const auto r5_ok = al_vec_ref(s, int64_t{158});
  const auto bj_pr = al_vec_ref(s, int64_t{159});
  const auto bj_mod = al_vec_ref(s, int64_t{160});
  const auto bj_fmap = al_vec_ref(s, int64_t{161});
  const auto bj_res = al_vec_ref(s, int64_t{162});
  const auto bj_ir = al_vec_ref(s, int64_t{163});
  const auto bi_and_ok = al_vec_ref(s, int64_t{164});
  const auto bi_bj_ok = al_vec_ref(s, int64_t{165});
  const auto fl_peep = al_vec_ref(s, int64_t{166});
  const auto live_flags = al_vec_ref(s, int64_t{167});
  const auto zero_live = al_vec_ref(s, int64_t{168});
  const auto jump_dead = al_vec_ref(s, int64_t{169});
  const auto zero_jump = al_vec_ref(s, int64_t{170});
  const auto zero_dead = al_vec_ref(s, int64_t{171});
  const auto removed_sink = al_vec_ref(s, int64_t{172});
  const auto zero_through_o2 = al_vec_ref(s, int64_t{173});
  const auto test_after_nop = al_vec_ref(s, int64_t{174});
  const auto test_through_o2 = al_vec_ref(s, int64_t{175});
  const auto test_o2_tail = al_vec_ref(s, int64_t{176});
  const auto lea_copy = al_vec_ref(s, int64_t{177});
  const auto lea_live = al_vec_ref(s, int64_t{178});
  const auto p_inv = al_vec_ref(s, int64_t{179});
  const auto p_dmv = al_vec_ref(s, int64_t{180});
  const auto p_add = al_vec_ref(s, int64_t{181});
  const auto sx_sp_vm = al_vec_ref(s, int64_t{182});
  const auto sx_sp_lm = al_vec_ref(s, int64_t{183});
  const auto sx_sp_fr = al_vec_ref(s, int64_t{184});
  const auto sx_sp_st = al_vec_ref(s, int64_t{185});
  const auto sx_sp_ld = al_vec_ref(s, int64_t{186});
  const auto adv_ok = al_vec_ref(s, int64_t{187});
  const auto p2_src = al_vec_ref(s, int64_t{188});
  const auto p2_pr = al_vec_ref(s, int64_t{189});
  const auto p2_mod = al_vec_ref(s, int64_t{190});
  const auto p2_res = al_vec_ref(s, int64_t{191});
  const auto p2_irs = al_vec_ref(s, int64_t{192});
  const auto p2_cs = al_vec_ref(s, int64_t{193});
  const auto p2_sl = al_vec_ref(s, int64_t{194});
  const auto p2_ng = al_vec_ref(s, int64_t{195});
  const auto p2_dup_cmp = al_vec_ref(s, int64_t{196});
  const auto p2_lr = al_vec_ref(s, int64_t{197});
  const auto p2_lv = al_vec_ref(s, int64_t{198});
  const auto p2_fwd_ir = al_vec_ref(s, int64_t{199});
  const auto p2_loop_ir = al_vec_ref(s, int64_t{200});
  const auto p2_dbl_mov = al_vec_ref(s, int64_t{201});
  const auto p2_dbl_lea = al_vec_ref(s, int64_t{202});
  const auto p2_boom5 = al_vec_ref(s, int64_t{203});
  const auto p2_jmps = al_vec_ref(s, int64_t{204});
  const auto p2_ripr_r11 = al_vec_ref(s, int64_t{205});
  const auto p2_ripr_mv11 = al_vec_ref(s, int64_t{206});
  const auto p2_ripr_chain11 = al_vec_ref(s, int64_t{207});
  const auto p2_ripr_jc = al_vec_ref(s, int64_t{208});
  const auto p2_ripr_jit_mv = al_vec_ref(s, int64_t{209});
  const auto p2_ripr_jit_ch = al_vec_ref(s, int64_t{210});
  const auto p2_setcc_live = al_vec_ref(s, int64_t{211});
  const auto p2_sib_st = al_vec_ref(s, int64_t{212});
  const auto p2_ovl_st = al_vec_ref(s, int64_t{213});
  const auto p2_sib_esc = al_vec_ref(s, int64_t{214});
  const auto p2_mv_tcst = al_vec_ref(s, int64_t{215});
  const auto p2_sw_drop_et = al_vec_ref(s, int64_t{216});
  const auto p2_ripr_peep11 = al_vec_ref(s, int64_t{217});
  const auto p2_drop_inv = al_vec_ref(s, int64_t{218});
  const auto p2_sv_only_m = al_vec_ref(s, int64_t{219});
  const auto p2_ddb_res = al_vec_ref(s, int64_t{220});
  const auto p2_ddb_addr = al_vec_ref(s, int64_t{221});
  const auto p2_ddb_rip17 = al_vec_ref(s, int64_t{222});
  const auto p2_ddb_quad47 = al_vec_ref(s, int64_t{223});
  const auto p2_ddb_cyc3 = al_vec_ref(s, int64_t{224});
  const auto p2_ddb_align = al_vec_ref(s, int64_t{225});
  const auto p2_jtbl_nostatic = al_vec_ref(s, int64_t{226});
  const auto p2_ccw_rax = al_vec_ref(s, int64_t{227});
  const auto p2_ext_tg = al_vec_ref(s, int64_t{228});
  const auto p2_fxguard_const = al_vec_ref(s, int64_t{229});
  const auto peep2_ok = al_vec_ref(s, int64_t{230});
  const auto r2_st = al_vec_ref(s, int64_t{231});
  const auto r2_ok = al_vec_ref(s, int64_t{232});
  const auto cg3_st = al_vec_ref(s, int64_t{233});
  const auto cg3_ok = al_vec_ref(s, int64_t{234});
  const auto lep_st = al_vec_ref(s, int64_t{235});
  const auto lep_ok = al_vec_ref(s, int64_t{236});
  const auto raw_ok = al_vec_ref(s, int64_t{237});
  const auto jit_res = al_vec_ref(s, int64_t{238});
  const auto jit_ok = al_vec_ref(s, int64_t{239});
  const auto simd_st = al_vec_ref(s, int64_t{240});
  const auto simd_ok = al_vec_ref(s, int64_t{241});
  const auto sg_st = al_vec_ref(s, int64_t{242});
  const auto sg_ok = al_vec_ref(s, int64_t{243});
  const auto ss_st = al_vec_ref(s, int64_t{244});
  const auto ss_ok = al_vec_ref(s, int64_t{245});
  const auto all_ok = al_vec_ref(s, int64_t{246});
  if (al_truthy(all_ok)) {
    return xa_air_ok(
      al_list(
        al_sym("abi"),
        abi_ok,
        al_sym("full"),
        full_ok,
        al_sym("fast"),
        fast_ok,
        al_sym("m3"),
        m3_checks,
        al_sym("peephole"),
        peep_ok,
        al_sym("val-bits"),
        vb_ok,
        al_sym("clo-self"),
        cs_ok,
        al_sym("par-lbl"),
        par_lbl_ok,
        al_sym("neg-caught"),
        neg_ok,
        al_sym("h2-big-shift"),
        h2_ok,
        al_sym("priv"),
        priv_ok,
        al_sym("m4b"),
        m4b_ok,
        al_sym("shift-clobber"),
        sh_ok,
        al_sym("limits"),
        lim_ok,
        al_sym("sib-loadx-storex"),
        sx_ok,
        al_sym("r3"),
        r3_ok,
        al_sym("r4e"),
        r4e_ok,
        al_sym("r5"),
        r5_ok,
        al_sym("peep2"),
        peep2_ok,
        al_sym("r2"),
        r2_ok,
        al_sym("cg3"),
        cg3_ok,
        al_sym("raw-data"),
        raw_ok,
        al_sym("jit"),
        jit_ok,
        al_sym("simd"),
        simd_ok,
        al_sym("stack-guard"),
        sg_ok,
        al_sym("steady"),
        ss_ok,
        al_sym("n-funcs"),
        al_if(al_truthy(full_ok), [&]() { return xa_list_len(al_nth(int64_t{0}, al_tail(res_full))); }, [&]() { return int64_t{0}; })
      )
    );
  } else {
    return xa_air_err(
      al_list(
        al_sym("abi"),
        abi_ok,
        al_sym("parsed"),
        al_if(al_truthy(parsed_ok), [&]() { return true; }, [&]() { return al_tail(pr); }),
        al_sym("full"),
        al_if(al_truthy(xa_air_err_p(res_full)), [&]() { return al_tail(res_full); }, [&]() { return full_ok; }),
        al_sym("fast"),
        al_if(al_truthy(xa_air_err_p(res_fast)), [&]() { return al_tail(res_fast); }, [&]() { return fast_ok; }),
        al_sym("m3"),
        m3_checks,
        al_sym("peephole"),
        peep_ok,
        al_sym("val-bits"),
        al_if(al_truthy(xa_air_err_p(vb_res)), [&]() { return al_tail(vb_res); }, [&]() { return vb_ok; }),
        al_sym("clo-self"),
        al_if(al_truthy(xa_air_err_p(cs_res_full)), [&]() { return al_tail(cs_res_full); }, [&]() { return cs_ok; }),
        al_sym("par-lbl"),
        par_lbl_ok,
        al_sym("neg-caught"),
        neg_ok,
        al_sym("h2-big-shift"),
        al_if(al_truthy(xa_air_err_p(h2_res)), [&]() { return al_tail(h2_res); }, [&]() { return h2_ok; }),
        al_sym("priv"),
        al_if(al_truthy(xa_air_err_p(priv_res_full)), [&]() { return al_tail(priv_res_full); }, [&]() { return priv_ok; }),
        al_sym("m4b"),
        [&]() -> AlVal {
          if (al_truthy(xa_air_err_p(m4b_res))) {
            return al_tail(m4b_res);
          } else if (al_truthy(m4b_ok)) {
            return true;
          } else {
            return al_list(
              al_sym("sys"),
              m4b_sys_ok,
              al_sym("al18"),
              xa_be_x64_ir_has_op_p(m4b_al_ir, int64_t{18}),
              al_sym("al14"),
              xa_be_x64_ir_has_op_p(m4b_al_ir, int64_t{14}),
              al_sym("alchk"),
              xa_be_x64_check_ir_opts(m4b_al_ir, nullptr, int64_t{0}, true),
              al_sym("fl18"),
              xa_be_x64_ir_has_op_p(m4b_fl_ir, int64_t{18}),
              al_sym("flchk"),
              xa_be_x64_check_ir_opts(m4b_fl_ir, nullptr, int64_t{0}, true),
              al_sym("sy53"),
              xa_be_x64_ir_has_op_p(m4b_sy_ir, int64_t{53}),
              al_sym("sychk"),
              xa_be_x64_check_ir_opts(m4b_sy_ir, nullptr, int64_t{0}, true)
            );
          }
        }(),
        al_sym("shift-clobber"),
        sh_ok,
        al_sym("limits"),
        lim_ok,
        al_sym("sib-loadx-storex"),
        al_list(
          al_sym("l64"),
          xa_be_x64_ir_has_exact_op_p(
            sx_l64,
            al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{1})
          ),
          al_sym("l64len"),
          xa_list_len(sx_l64),
          al_sym("l32"),
          xa_be_x64_ir_has_exact_op_p(
            sx_l32,
            al_list(int64_t{120}, int64_t{2}, int64_t{0}, int64_t{1})
          ),
          al_sym("l32sh"),
          xa_be_x64_ir_count_op(sx_l32, int64_t{34}, int64_t{0}),
          al_sym("l32sa"),
          xa_be_x64_ir_count_op(sx_l32, int64_t{36}, int64_t{0}),
          al_sym("l8"),
          xa_be_x64_ir_has_exact_op_p(
            sx_l8,
            al_list(int64_t{40}, int64_t{2}, int64_t{0}, int64_t{1})
          ),
          al_sym("s64"),
          xa_be_x64_ir_has_exact_op_p(
            sx_s64,
            al_list(int64_t{45}, int64_t{0}, int64_t{1}, int64_t{2})
          ),
          al_sym("s32"),
          xa_be_x64_ir_has_exact_op_p(
            sx_s32,
            al_list(int64_t{43}, int64_t{0}, int64_t{1}, int64_t{2})
          ),
          al_sym("s8"),
          xa_be_x64_ir_has_exact_op_p(
            sx_s8,
            al_list(int64_t{41}, int64_t{0}, int64_t{1}, int64_t{2})
          ),
          al_sym("rbp"),
          xa_be_x64_ir_has_exact_op_p(
            sx_rbp,
            al_list(int64_t{44}, int64_t{2}, int64_t{5}, int64_t{1})
          ),
          al_sym("r13"),
          xa_be_x64_ir_has_exact_op_p(
            sx_r13,
            al_list(int64_t{44}, int64_t{2}, int64_t{13}, int64_t{1})
          ),
          al_sym("rsp"),
          al_list(
            (!(al_truthy(xa_be_x64_ir_has_op_p(sx_rsp, int64_t{44})))),
            xa_be_x64_ir_has_exact_op_p(
              sx_rsp,
              al_list(int64_t{148}, int64_t{11}, int64_t{0}, int64_t{11}, int64_t{3}, int64_t{0})
            )
          ),
          al_sym("r12"),
          al_list(
            xa_be_x64_ir_has_exact_op_p(
              sx_r12,
              al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{12})
            ),
            xa_list_len(sx_r12)
          ),
          al_sym("d16"),
          xa_be_x64_ir_has_exact_op_p(
            sx_d16,
            al_list(int64_t{44}, int64_t{2}, int64_t{0}, int64_t{1}, int64_t{16})
          ),
          al_sym("sd16"),
          xa_be_x64_ir_has_exact_op_p(
            sx_sd16,
            al_list(int64_t{45}, int64_t{0}, int64_t{1}, int64_t{2}, int64_t{16})
          ),
          al_sym("chk1"),
          xa_be_x64_check_ir_opts(
            al_cons(al_list(int64_t{0}, "xfn_sx"), xa_append_fast(sx_rbp, al_list(al_list(int64_t{21})))),
            nullptr,
            int64_t{0},
            true
          ),
          al_sym("chk2"),
          xa_be_x64_check_ir_opts(
            al_cons(al_list(int64_t{0}, "xfn_sx"), xa_append_fast(sx_r13, al_list(al_list(int64_t{21})))),
            nullptr,
            int64_t{0},
            true
          )
        ),
        al_sym("r3"),
        [&]() -> AlVal {
          if (al_truthy(xa_air_err_p(r3_res))) {
            return al_tail(r3_res);
          } else if (al_truthy(r3_ok)) {
            return true;
          } else {
            return al_list(
              al_sym("nogc"),
              r3_nogc_ok,
              al_sym("chk"),
              xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)),
              al_sym("clz"),
              al_list(
                xa_be_x64_ir_has_op_p(r3_clz_ir, int64_t{139}),
                (!(al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, int64_t{18}))))
              ),
              al_sym("mem"),
              al_list(
                xa_be_x64_ir_has_exact_op_p(
                  r3_mem_ir,
                  al_list(int64_t{4}, int64_t{0}, int64_t{72340172838076673LL})
                ),
                xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{37}),
                xa_be_x64_ir_has_exact_op_p(
                  r3_mem_ir,
                  al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{0})
                ),
                xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{39}),
                xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{55}),
                xa_be_x64_ir_has_op_p(r3_mem_ir, int64_t{54})
              ),
              al_sym("sel"),
              al_list(
                xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{76}),
                xa_be_x64_ir_count_op(r3_sel_ir, int64_t{5}, int64_t{0}),
                (!(al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{7})))),
                (!(al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, int64_t{18})))),
                xa_be_x64_ir_has_exact_op_p(sel_c_alias, al_list(int64_t{28}, int64_t{0}, int64_t{0})),
                xa_be_x64_ir_has_exact_op_p(
                  sel_c_alias,
                  al_list(int64_t{76}, "ne", int64_t{0}, int64_t{1})
                ),
                xa_be_x64_ir_has_exact_op_p(
                  sel_t_alias,
                  al_list(int64_t{76}, "e", int64_t{1}, int64_t{11})
                ),
                xa_be_x64_ir_has_exact_op_p(
                  sel_f_alias,
                  al_list(int64_t{76}, "ne", int64_t{2}, int64_t{11})
                ),
                xa_be_x64_ir_has_op_p(sel_str_c, int64_t{5})
              ),
              al_sym("frameless"),
              al_list(
                (!(al_truthy(xa_be_x64_ir_has_op_p(r3_load_ir, int64_t{18})))),
                xa_be_x64_ir_has_op_p(r3_bsw_ir, int64_t{18})
              )
            );
          }
        }(),
        al_sym("r4e"),
        al_if(al_truthy(xa_air_err_p(r4e_res)), [&]() { return al_tail(r4e_res); }, [&]() { return r4e_ok; }),
        al_sym("r5"),
        al_if(al_truthy(xa_air_err_p(r5_res)), [&]() { return al_tail(r5_res); }, [&]() { return r5_ok; }),
        al_sym("adv"),
        adv_ok,
        al_sym("self-counted"),
        self_counted_ok,
        al_sym("peep2"),
        al_if(al_truthy(xa_air_err_p(p2_res)), [&]() { return al_tail(p2_res); }, [&]() { return peep2_ok; }),
        al_sym("r2"),
        r2_st,
        al_sym("cg3"),
        cg3_st,
        al_sym("raw-data"),
        raw_ok,
        al_sym("jit"),
        jit_res,
        al_sym("simd"),
        simd_st,
        al_sym("stack-guard"),
        sg_st,
        al_sym("steady"),
        ss_st
      )
    );
  }
}

/// Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`.
[[nodiscard]] AlVal xa_be_x64_selftest_air_src_a() {
  return "(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n";
}

/// Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`.
[[nodiscard]] AlVal xa_be_x64_selftest_air_src_b() {
  return "                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))";
}

/// Concatenated AIR-L test source used by `xa-be-x64-selftest`.
[[nodiscard]] AlVal xa_be_x64_selftest_air_src() {
  return al_cat(xa_be_x64_selftest_air_src_a(), xa_be_x64_selftest_air_src_b());
}

/// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
/// whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
// effects: (!io !fs-rw)
[[nodiscard]] AlVal xa_be_x64_air_elf_cli() {
  const auto args = xa_obj_cli_after_dd(al_sys_argv());
  const auto in_path = al_nth(int64_t{0}, args);
  const auto out_path = al_nth(int64_t{1}, args);
  const auto pr = xa_air_parse_str(al_read_file(in_path));
  const auto m = [&]() -> AlVal {
    if (al_truthy(al_head(pr))) {
      return al_tail(pr);
    } else {
      throw std::runtime_error(al_str(al_cat("x64 AIR-L parse failed: ", al_str(al_tail(pr)))));
    }
  }();
  const auto res = xa_be_x64_compile_mod_opts(m, AlMap{}, xa_cmod_new(), nullptr, true);
  const auto irs = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_str(al_tail(res))));
    } else {
      return al_nth(int64_t{1}, res);
    }
  }();
  const auto fn_ir = xa_obj_flatten_irs_rev(irs, nullptr);
  const auto cmod_out = al_nth(int64_t{2}, res);
  const auto start_ir = sexp(
    sexp(int64_t{0}, "_start"),
    sexp(int64_t{4}, int64_t{0}, int64_t{158}),
    sexp(int64_t{4}, int64_t{7}, int64_t{4097}),
    sexp(int64_t{15}, int64_t{6}, "tc_stub"),
    sexp(int64_t{53}),
    sexp(int64_t{9}, "xfn_main"),
    sexp(int64_t{1}, int64_t{7}, int64_t{0}),
    sexp(int64_t{4}, int64_t{0}, int64_t{231}),
    sexp(int64_t{53})
  );
  const auto sst = xa_stream_add_ir(
    xa_append_fast(start_ir, fn_ir),
    int64_t{4194304},
    xa_stream_new(xa_elf_code_off(), nullptr)
  );
  const auto udata = xa_append_fast(
    al_reverse(xa_cmod_xcmdata(cmod_out)),
    sexp(sexp(int64_t{50}), sexp(int64_t{0}, "tc_stub"), sexp(int64_t{49}, int64_t{4096}))
  );
  const auto elf = xa_stream_finish_elf_opts(sst, nullptr, udata, int64_t{0}, nullptr);
  (void)(xa_obj_write_file(out_path, xa_chunks_to_bytes(al_tail(elf))));
  return int64_t{0};
}

/// Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
/// for standalone `alien-ir-verify --air-file` regression checks.
// effects: (!io !fs-rw)
[[nodiscard]] AlVal xa_be_x64_airl_mir_dump_cli() {
  const auto args = xa_obj_cli_after_dd(al_sys_argv());
  const auto in_path = al_nth(int64_t{0}, args);
  const auto out_path = al_nth(int64_t{1}, args);
  const auto pr = xa_air_parse_str(al_read_file(in_path));
  const auto m = [&]() -> AlVal {
    if (al_truthy(al_head(pr))) {
      return al_tail(pr);
    } else {
      throw std::runtime_error(al_str(al_cat("x64 AIR-L parse failed: ", al_str(al_tail(pr)))));
    }
  }();
  const auto vr = xa_air_verify_mod_opts(m, true);
  (void)([&]() -> AlVal {
    if (al_truthy(al_head(vr))) {
      return true;
    } else {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr), "")));
    }
  }());
  const auto funcs = xa_air_mod_funcs(m);
  const auto dm = xa_air_build_data_map_loop(xa_air_mod_data(m), AlMap{});
  const auto sl = xa_air_print_mod(m);
  const auto smir = xa_dump_air_mir_fns_loop(
    funcs,
    AlMap{},
    dm,
    xa_cmod_new(),
    nullptr,
    nullptr,
    al_cons("(\n", nullptr)
  );
  (void)(xa_dump_air_a64_write(
    out_path,
    al_list(
      xa_cat3("(", xa_be_x64_mir_dump_root(), " \"air\"\nnil\n"),
      sl,
      "\n",
      smir,
      ")\n"
    )
  ));
  return int64_t{0};
}

