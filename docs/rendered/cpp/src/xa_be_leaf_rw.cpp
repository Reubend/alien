// [Alien pure view (cpp) | 160 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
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

[[nodiscard]] AlVal xa_be_leaf_rw_idx_init(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_idx_blk_delta(auto ref, auto b, auto d);
[[nodiscard]] AlVal xa_be_leaf_rw_init_tags(auto fps, auto cps, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_mk_blks(auto ref, auto names, auto i, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_blk(auto ref, auto nm);
[[nodiscard]] AlVal xa_be_leaf_rw_seeds(auto ref, auto ps, auto m);
[[nodiscard]] AlVal xa_be_leaf_rw_sites_blks(auto ref, auto names, auto nm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_sites_insts(auto bn, auto is, auto nm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_ops_acc(auto os, auto nm, auto o, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_flat(auto os, auto nm, auto o, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_inst1(auto ins, auto nm, auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_term1(auto tm, auto nm, auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_blks(auto ref, auto names, auto nm, auto o);
[[nodiscard]] AlVal xa_be_leaf_rw_subst_is(auto is, auto nm, auto o, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rm_inst(auto is, auto ins, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_repl_is(auto is, auto old, auto new_, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_repl_is_many(auto is, auto old, auto news, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_refs_to_blks(auto ref, auto names, auto nm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_refs_to_in(auto ref, auto names, auto pm, auto nm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_refs_match(auto pb, auto rs, auto nm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_bref(auto r, auto tgt);
[[nodiscard]] AlVal xa_be_leaf_rw_retarget_sw(auto os, auto k, auto slot, auto tgt);
[[nodiscard]] AlVal xa_be_leaf_rw_retarget_sw_acc(auto os, auto k, auto slot, auto tgt, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_reach(auto ref, auto wl, auto seen);
[[nodiscard]] AlVal xa_be_leaf_rw_ref_names(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_unseen(auto names, auto seen, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rm_blks(auto ref, auto dead);
[[nodiscard]] AlVal xa_be_leaf_rw_del_blks(auto ref, auto dead);
[[nodiscard]] AlVal xa_be_leaf_rw_order_keep(auto ord, auto dm, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rm_blks_log(auto ref, auto dead);
[[nodiscard]] AlVal xa_be_leaf_rw_list_rm_acc(auto xs, auto x, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_ref_p(auto ref, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_p(auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_at_p(auto ref, auto an, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_wm_p(auto ref, auto an, auto wm, auto bn, auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_has_div_ns(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_has_div_is(auto is);
[[nodiscard]] AlVal xa_be_leaf_rw_touched_wl(auto ref, auto an, auto wm);
[[nodiscard]] AlVal xa_be_leaf_rw_touched_seed(auto ref, auto an, auto wm, auto ns, auto tm, auto wl);
[[nodiscard]] AlVal xa_be_leaf_rw_touched_bfs(auto ref, auto wl, auto tm);
[[nodiscard]] AlVal xa_be_leaf_rw_push_succs(auto rs, auto tm, auto wl);
[[nodiscard]] AlVal xa_be_leaf_rw_blk_dsts(auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_ps(auto ps, auto sfx);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_ps_acc(auto ps, auto sfx, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_is(auto is, auto sfx);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_is_acc(auto is, auto sfx, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_rename_uses(auto b, auto names, auto sfx);
[[nodiscard]] AlVal xa_be_leaf_rw_local_names_p(auto ref, auto bn, auto names);
[[nodiscard]] AlVal xa_be_leaf_rw_sites_all_in_p(auto ss, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_r0_copies(auto ref, auto b, auto rs, auto k, auto names);
[[nodiscard]] AlVal xa_be_leaf_rw_splice(auto order, auto bn, auto names);
[[nodiscard]] AlVal xa_be_leaf_rw_splice_acc(auto order, auto bn, auto names, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_match(auto ref, auto bigs, auto hn);
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_big_sym(auto ref, auto bigs, auto vn);
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_tag_chain(auto ref, auto c, auto kn);
[[nodiscard]] AlVal xa_be_leaf_rw_r1bt_match(auto ref, auto bigs, auto c);
[[nodiscard]] AlVal xa_be_leaf_rw_r1bt_word(auto ref, auto bigs, auto w);
[[nodiscard]] AlVal xa_be_leaf_rw_sb_operand(auto ref, auto ci);
[[nodiscard]] AlVal xa_be_leaf_rw_sb_load_p(auto ti);
[[nodiscard]] AlVal xa_be_leaf_rw_pure_p(auto ins);
[[nodiscard]] AlVal xa_be_leaf_rw_all_dead_p(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_r10s_subst(auto ref, auto ps, auto as);
[[nodiscard]] AlVal xa_be_leaf_rw_r10s_drop(auto ref, auto pbn, auto bn, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_drop_nth(auto xs, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_drop_nth_acc(auto xs, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_refs(auto ref, auto names, auto bn, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_ops(auto os, auto bn, auto j);
[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_acc(auto os, auto bn, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_rw_all_vars_p(auto os);
[[nodiscard]] AlVal xa_be_leaf_rw_r10m_subst(auto ref, auto tps, auto jargs);
[[nodiscard]] AlVal xa_be_leaf_rw_r8_scan(auto is, auto call_p, auto boxes, auto tags);
[[nodiscard]] AlVal xa_be_leaf_rw_names_any_p(auto os, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_r8_private_p(auto ref, auto bn, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_r8_sites_in_p(auto ss, auto bn);
[[nodiscard]] AlVal xa_be_leaf_rw_has_ret_ns(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_rw_any_irred_is(auto ref, auto is);

/// Block record of the replay state: `(name params insts term attrs)` with insts a list.
[[nodiscard]] AlVal xa_be_leaf_rb_mk(auto name, auto params, auto insts, auto term, auto attrs) {
  return al_list(name, params, insts, term, attrs);
}

[[nodiscard]] AlVal xa_be_leaf_rb_name(auto b) {
  return al_nth(int64_t{0}, b);
}

[[nodiscard]] AlVal xa_be_leaf_rb_params(auto b) {
  return al_nth(int64_t{1}, b);
}

[[nodiscard]] AlVal xa_be_leaf_rb_insts(auto b) {
  return al_nth(int64_t{2}, b);
}

[[nodiscard]] AlVal xa_be_leaf_rb_term(auto b) {
  return al_nth(int64_t{3}, b);
}

[[nodiscard]] AlVal xa_be_leaf_rb_attrs(auto b) {
  return al_nth(int64_t{3}, al_tail(b));
}

/// Convert an instruction vector or list to a list.
[[nodiscard]] AlVal xa_be_leaf_rw_insts_list(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_insts_list(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Collect the blocks of AIR function blocks into `(order . blkmap)`.
[[nodiscard]] AlVal xa_be_leaf_rw_blks_of(auto blks, auto b, auto nb, auto order, auto m) {
  if (b >= nb) {
    return al_cons(al_reverse(order), m);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto nm = xa_air_blk_name(blk);
    const auto is = xa_air_blk_insts(blk);
    return xa_be_leaf_rw_blks_of(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons(nm, order),
      al_put(m, nm, xa_be_leaf_rb_mk(
        nm,
        xa_air_blk_params(blk),
        xa_be_leaf_rw_insts_list(is, int64_t{0}, xa_air_v_ninsts(is), nullptr),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      ))
    );
  }
}

/// Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
/// immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
/// indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
[[nodiscard]] AlVal xa_be_leaf_rw_of_fn_ex(auto fn, auto cps, auto cret, auto bigs) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto ob = xa_be_leaf_rw_blks_of(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr, AlMap{});
  const auto r0 = xa_be_leaf_iv_puts(
    AlMap{},
    al_list(
      "name",
      xa_air_fn_name(fn),
      "params",
      xa_air_fn_params(fn),
      "rets",
      xa_air_fn_rets(fn),
      "eff",
      xa_air_fn_effects(fn),
      "caps",
      xa_air_fn_caps(fn),
      "attrs",
      xa_air_fn_attrs(fn),
      "order",
      al_head(ob),
      "blk",
      al_tail(ob),
      "tags",
      xa_be_leaf_rw_init_tags(xa_air_fn_params(fn), cps, AlMap{}),
      "rp",
      AlMap{},
      "nz",
      AlMap{},
      "bigs",
      al_if(al_is_map(bigs), [&]() { return bigs; }, [&]() { return AlMap{}; }),
      "defm",
      AlMap{},
      "uc",
      AlMap{},
      "useb",
      AlMap{},
      "pc",
      AlMap{},
      "preds",
      AlMap{},
      "tch",
      nullptr,
      "tch-stale",
      nullptr,
      "log",
      nullptr,
      "an",
      nullptr,
      "r6-an",
      nullptr,
      "r6-tch",
      nullptr,
      "dirty",
      true,
      "cps",
      cps,
      "cret",
      cret,
      "round",
      int64_t{0},
      "fresh",
      int64_t{0}
    )
  );
  return xa_be_leaf_rw_idx_init(r0, al_head(ob));
}

/// Populate incremental def/use/pred indexes across initial block list ns in O(N).
[[nodiscard]] AlVal xa_be_leaf_rw_idx_init(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return ref;
  } else {
    return xa_be_leaf_rw_idx_init(
      xa_be_leaf_rw_idx_blk_delta(ref, xa_be_leaf_rw_blk(ref, al_head(ns)), int64_t{1}),
      al_tail(ns)
    );
  }
}

/// Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`.
[[nodiscard]] AlVal xa_be_leaf_rw_idx_uop(auto st, auto bn, auto nm, auto d) {
  const auto uc = al_head(st);
  const auto ub = al_tail(st);
  const auto c = al_fx_add(al_if(al_has(uc, nm), [&]() { return al_get(uc, nm); }, [&]() { return int64_t{0}; }), d);
  const auto uc1 = al_if((c > int64_t{0}), [&]() { return al_put(uc, nm, c); }, [&]() { return al_del(uc, nm); });
  const auto bm = al_if(al_has(ub, nm), [&]() { return al_get(ub, nm); }, [&]() { return AlMap{}; });
  const auto bc = al_fx_add(al_if(al_has(bm, bn), [&]() { return al_get(bm, bn); }, [&]() { return int64_t{0}; }), d);
  const auto bm1 = al_if((bc > int64_t{0}), [&]() { return al_put(bm, bn, bc); }, [&]() { return al_del(bm, bn); });
  const auto ub1 = al_if((al_len(bm1) > int64_t{0}), [&]() { return al_put(ub, nm, bm1); }, [&]() { return al_del(ub, nm); });
  return al_cons(uc1, ub1);
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_ops(auto st, auto bn, auto os, auto d) {
  if (al_is_null(os)) {
    return st;
  } else if (!al_is_pair(al_head(os))) {
    return xa_be_leaf_rw_idx_ops(st, bn, al_tail(os), d);
  } else if (al_eq(al_head(al_head(os)), al_sym("var")) && al_is_str(al_nth(int64_t{1}, al_head(os)))) {
    return xa_be_leaf_rw_idx_ops(
      xa_be_leaf_rw_idx_uop(st, bn, al_nth(int64_t{1}, al_head(os)), d),
      bn,
      al_tail(os),
      d
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_rw_idx_ops(
      st,
      bn,
      xa_append_fast(al_nth(int64_t{2}, al_head(os)), al_tail(os)),
      d
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_rw_idx_ops(
      st,
      bn,
      xa_append_fast(al_tail(al_tail(al_head(os))), al_tail(os)),
      d
    );
  } else {
    return xa_be_leaf_rw_idx_ops(st, bn, al_tail(os), d);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_insts_u(auto st, auto bn, auto is, auto d) {
  if (al_is_null(is)) {
    return st;
  } else {
    return xa_be_leaf_rw_idx_insts_u(
      xa_be_leaf_rw_idx_ops(st, bn, xa_air_inst_args(al_head(is)), d),
      bn,
      al_tail(is),
      d
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_defs_ps(auto dm, auto bn, auto ps, auto add_p) {
  if (al_is_null(ps)) {
    return dm;
  } else {
    const auto nm = al_head(al_head(ps));
    return xa_be_leaf_rw_idx_defs_ps(
      al_if(al_truthy(add_p), [&]() { return al_put(dm, nm, al_cons(bn, al_sym("param"))); }, [&]() { return al_del(dm, nm); }),
      bn,
      al_tail(ps),
      add_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_defs_ds(auto dm, auto bn, auto ins, auto ds, auto add_p) {
  if (al_is_null(ds)) {
    return dm;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(ds));
    return xa_be_leaf_rw_idx_defs_ds(
      al_if(al_truthy(add_p), [&]() { return al_put(dm, nm, al_cons(bn, ins)); }, [&]() { return al_del(dm, nm); }),
      bn,
      ins,
      al_tail(ds),
      add_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_defs_is(auto dm, auto bn, auto is, auto add_p) {
  if (al_is_null(is)) {
    return dm;
  } else {
    return xa_be_leaf_rw_idx_defs_is(
      xa_be_leaf_rw_idx_defs_ds(dm, bn, al_head(is), xa_air_inst_dsts(al_head(is)), add_p),
      bn,
      al_tail(is),
      add_p
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_edges(auto st, auto bn, auto rs, auto d) {
  if (al_is_null(rs)) {
    return st;
  } else {
    const auto pc = al_head(st);
    const auto pr = al_tail(st);
    const auto tgt = al_nth(int64_t{1}, al_head(rs));
    const auto c = al_fx_add(al_if(al_has(pc, tgt), [&]() { return al_get(pc, tgt); }, [&]() { return int64_t{0}; }), d);
    const auto pc1 = al_if((c > int64_t{0}), [&]() { return al_put(pc, tgt, c); }, [&]() { return al_del(pc, tgt); });
    const auto pm = al_if(al_has(pr, tgt), [&]() { return al_get(pr, tgt); }, [&]() { return AlMap{}; });
    const auto ec = al_fx_add(al_if(al_has(pm, bn), [&]() { return al_get(pm, bn); }, [&]() { return int64_t{0}; }), d);
    const auto pm1 = al_if((ec > int64_t{0}), [&]() { return al_put(pm, bn, ec); }, [&]() { return al_del(pm, bn); });
    const auto pr1 = al_if((al_len(pm1) > int64_t{0}), [&]() { return al_put(pr, tgt, pm1); }, [&]() { return al_del(pr, tgt); });
    return xa_be_leaf_rw_idx_edges(al_cons(pc1, pr1), bn, al_tail(rs), d);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_idx_blk_delta(auto ref, auto b, auto d) {
  const auto bn = xa_be_leaf_rb_name(b);
  const auto add_p = (d > int64_t{0});
  const auto dm1 = xa_be_leaf_rw_idx_defs_is(
    xa_be_leaf_rw_idx_defs_ps(al_get(ref, "defm"), bn, xa_be_leaf_rb_params(b), add_p),
    bn,
    xa_be_leaf_rb_insts(b),
    add_p
  );
  const auto u0 = al_cons(al_get(ref, "uc"), al_get(ref, "useb"));
  const auto u1 = xa_be_leaf_rw_idx_ops(
    xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(b), d),
    bn,
    xa_air_term_args(xa_be_leaf_rb_term(b)),
    d
  );
  const auto e1 = xa_be_leaf_rw_idx_edges(
    al_cons(al_get(ref, "pc"), al_get(ref, "preds")),
    bn,
    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)),
    d
  );
  return xa_be_leaf_iv_puts(
    ref,
    al_list(
      "defm",
      dm1,
      "uc",
      al_head(u1),
      "useb",
      al_tail(u1),
      "pc",
      al_head(e1),
      "preds",
      al_tail(e1)
    )
  );
}

/// Legacy 3-arg wrapper without module BigInt map.
[[nodiscard]] AlVal xa_be_leaf_rw_of_fn(auto fn, auto cps, auto cret) {
  return xa_be_leaf_rw_of_fn_ex(fn, cps, cret, nullptr);
}

/// Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
/// `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
[[nodiscard]] AlVal xa_be_leaf_rw_init_tags(auto fps, auto cps, auto m) {
  if (al_is_null(fps) || al_is_null(cps)) {
    return m;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(cps));
    return xa_be_leaf_rw_init_tags(
      al_tail(fps),
      al_tail(cps),
      al_put(m, xa_air_v_param_name(al_head(fps)), [&]() -> AlVal {
        if (al_equal(fty, "i64") || al_equal(fty, "int")) {
          return "tagged-61-signed";
        } else if (al_equal(fty, "u64")) {
          return "tagged-60-unsigned";
        } else if (al_equal(fty, "c-ptr")) {
          return "tagged-56-ptr";
        } else if (al_equal(fty, "i32")) {
          return "raw-i32";
        } else if (al_equal(fty, "u32")) {
          return "raw-u32";
        } else if (al_equal(fty, "bool")) {
          return "val-bool-pending";
        } else if (al_equal(fty, "f64")) {
          return "f64-pending";
        } else {
          return "unsupported";
        }
      }())
    );
  }
}

/// Rebuild an AIR-L function from replay state ref (blocks numbered by position).
[[nodiscard]] AlVal xa_be_leaf_rw_to_fn(auto ref) {
  const auto bl = xa_be_leaf_rw_mk_blks(ref, al_get(ref, "order"), int64_t{0}, nullptr);
  const auto bv = xa_air_list_to_vec(bl);
  const auto f0 = xa_air_mk_fn(
    al_get(ref, "name"),
    al_get(ref, "params"),
    al_get(ref, "rets"),
    al_get(ref, "eff"),
    al_get(ref, "caps"),
    bv,
    nullptr,
    nullptr,
    nullptr,
    al_get(ref, "attrs")
  );
  return xa_air_opt_rebuild_fn(f0, bv);
}

[[nodiscard]] AlVal xa_be_leaf_rw_mk_blks(auto ref, auto names, auto i, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(names));
    return xa_be_leaf_rw_mk_blks(
      ref,
      al_tail(names),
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

/// Block record of name nm, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_blk(auto ref, auto nm) {
  const auto m = al_get(ref, "blk");
  if (al_has(m, nm)) {
    return al_get(m, nm);
  } else {
    return nullptr;
  }
}

/// Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only.
[[nodiscard]] AlVal xa_be_leaf_rw_put_blk(auto ref, auto b) {
  const auto bn = xa_be_leaf_rb_name(b);
  const auto old = xa_be_leaf_rw_blk(ref, bn);
  if (al_is_null(old)) {
    return al_put(xa_be_leaf_rw_idx_blk_delta(ref, b, int64_t{1}), "blk", al_put(al_get(ref, "blk"), bn, b));
  } else {
    const auto p_chg = (!(al_eq(xa_be_leaf_rb_params(old), xa_be_leaf_rb_params(b))));
    const auto i_chg = (!(al_eq(xa_be_leaf_rb_insts(old), xa_be_leaf_rb_insts(b))));
    const auto t_chg = (!(al_eq(xa_be_leaf_rb_term(old), xa_be_leaf_rb_term(b))));
    const auto dm0 = al_get(ref, "defm");
    const auto dm1 = al_if(al_truthy(p_chg), [&]() { return xa_be_leaf_rw_idx_defs_ps(dm0, bn, xa_be_leaf_rb_params(old), nullptr); }, [&]() { return dm0; });
    const auto dm2 = al_if(al_truthy(i_chg), [&]() { return xa_be_leaf_rw_idx_defs_is(dm1, bn, xa_be_leaf_rb_insts(old), nullptr); }, [&]() { return dm1; });
    const auto dm3 = al_if(al_truthy(p_chg), [&]() { return xa_be_leaf_rw_idx_defs_ps(dm2, bn, xa_be_leaf_rb_params(b), true); }, [&]() { return dm2; });
    const auto dm4 = al_if(al_truthy(i_chg), [&]() { return xa_be_leaf_rw_idx_defs_is(dm3, bn, xa_be_leaf_rb_insts(b), true); }, [&]() { return dm3; });
    const auto u0 = al_cons(al_get(ref, "uc"), al_get(ref, "useb"));
    const auto u1 = [&]() -> AlVal {
      if (al_truthy(i_chg)) {
        return xa_be_leaf_rw_idx_insts_u(
          xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(old), int64_t{-1}),
          bn,
          xa_be_leaf_rb_insts(b),
          int64_t{1}
        );
      } else {
        return u0;
      }
    }();
    const auto u2 = [&]() -> AlVal {
      if (al_truthy(t_chg)) {
        return xa_be_leaf_rw_idx_ops(
          xa_be_leaf_rw_idx_ops(u1, bn, xa_air_term_args(xa_be_leaf_rb_term(old)), int64_t{-1}),
          bn,
          xa_air_term_args(xa_be_leaf_rb_term(b)),
          int64_t{1}
        );
      } else {
        return u1;
      }
    }();
    const auto e0 = al_cons(al_get(ref, "pc"), al_get(ref, "preds"));
    const auto e1 = [&]() -> AlVal {
      if (al_truthy(t_chg)) {
        return xa_be_leaf_rw_idx_edges(
          xa_be_leaf_rw_idx_edges(
            e0,
            bn,
            xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(old)),
            int64_t{-1}
          ),
          bn,
          xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)),
          int64_t{1}
        );
      } else {
        return e0;
      }
    }();
    return xa_be_leaf_iv_puts(
      ref,
      al_list(
        "blk",
        al_put(al_get(ref, "blk"), bn, b),
        "defm",
        dm4,
        "uc",
        al_head(u2),
        "useb",
        al_tail(u2),
        "pc",
        al_head(e1),
        "preds",
        al_tail(e1)
      )
    );
  }
}

/// Remove block record named bn and subtract its defs/uses/edges from incremental indexes.
[[nodiscard]] AlVal xa_be_leaf_rw_del_blk(auto ref, auto bn) {
  const auto old = xa_be_leaf_rw_blk(ref, bn);
  if (al_is_null(old)) {
    return ref;
  } else {
    return al_put(xa_be_leaf_rw_idx_blk_delta(ref, old, int64_t{-1}), "blk", al_del(al_get(ref, "blk"), bn));
  }
}

/// Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof).
[[nodiscard]] AlVal xa_be_leaf_rw_dirty(auto ref) {
  return xa_be_leaf_iv_puts(
    ref,
    al_list(
      "dirty",
      true,
      "an",
      nullptr,
      "r6-an",
      nullptr,
      "r6-tch",
      nullptr,
      "tch",
      nullptr,
      "tch-stale",
      nullptr
    )
  );
}

/// Append a deletion/rewrite record to the accounting log.
[[nodiscard]] AlVal xa_be_leaf_rw_log(auto ref, auto e) {
  return al_put(ref, "log", al_cons(e, al_get(ref, "log")));
}

/// The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags.
[[nodiscard]] AlVal xa_be_leaf_rw_an(auto ref) {
  if ((!(al_truthy(al_get(ref, "dirty")))) && (!(al_is_null(al_get(ref, "an"))))) {
    return al_cons(ref, al_get(ref, "an"));
  } else {
    const auto an = xa_be_leaf_iv_analyze(
      xa_be_leaf_rw_to_fn(ref),
      xa_be_leaf_rw_seeds(ref, al_get(ref, "params"), AlMap{})
    );
    return al_cons(al_put(al_put(ref, "an", an), "dirty", nullptr), an);
  }
}

/// Analysis seeds of the function parameters from their current representation tags.
[[nodiscard]] AlVal xa_be_leaf_rw_seeds(auto ref, auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    const auto tg = al_get(al_get(ref, "tags"), pn);
    return xa_be_leaf_rw_seeds(ref, al_tail(ps), al_put(m, pn, xa_be_leaf_iv_seed(tg)));
  }
}

/// True when operand o is `(var nm)`.
[[nodiscard]] AlVal xa_be_leaf_rw_var_p(auto o, auto nm) {
  return (al_is_pair(o) && al_eq(al_head(o), al_sym("var")) && al_equal(al_nth(int64_t{1}, o), nm));
}

/// SSA name of `(var x)` operand o, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_vname(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var")) && al_is_str(al_nth(int64_t{1}, o))) {
    return al_nth(int64_t{1}, o);
  } else {
    return nullptr;
  }
}

/// Count reads of nm inside operand list os (block-ref and switch-arm arguments included).
[[nodiscard]] AlVal xa_be_leaf_rw_count_ops(auto os, auto nm, auto n) {
  if (al_is_null(os)) {
    return n;
  } else if (!al_is_pair(al_head(os))) {
    return xa_be_leaf_rw_count_ops(al_tail(os), nm, n);
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(os), nm))) {
    return xa_be_leaf_rw_count_ops(al_tail(os), nm, al_fx_add(n, int64_t{1}));
  } else if (al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_rw_count_ops(
      xa_append_fast(al_nth(int64_t{2}, al_head(os)), al_tail(os)),
      nm,
      n
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_rw_count_ops(
      xa_append_fast(al_tail(al_tail(al_head(os))), al_tail(os)),
      nm,
      n
    );
  } else {
    return xa_be_leaf_rw_count_ops(al_tail(os), nm, n);
  }
}

/// Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index).
[[nodiscard]] AlVal xa_be_leaf_rw_nuses(auto ref, auto nm) {
  const auto uc = al_get(ref, "uc");
  if (al_has(uc, nm)) {
    return al_get(uc, nm);
  } else {
    return int64_t{0};
  }
}

/// Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`.
[[nodiscard]] AlVal xa_be_leaf_rw_sites(auto ref, auto nm) {
  const auto ub = al_get(ref, "useb");
  const auto bm = al_if(al_has(ub, nm), [&]() { return al_get(ub, nm); }, [&]() { return nullptr; });
  if (al_is_null(bm)) {
    return nullptr;
  } else {
    return xa_be_leaf_rw_sites_blks(ref, al_map_keys(bm), nm, nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sites_blks(auto ref, auto names, auto nm, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(names));
    const auto a1 = xa_be_leaf_rw_sites_insts(al_head(names), xa_be_leaf_rb_insts(b), nm, acc);
    const auto a2 = al_if((xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(b)), nm, int64_t{0}) > int64_t{0}), [&]() { return al_cons(al_list(al_head(names), al_sym("term"), xa_be_leaf_rb_term(b)), a1); }, [&]() { return a1; });
    return xa_be_leaf_rw_sites_blks(ref, al_tail(names), nm, a2);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sites_insts(auto bn, auto is, auto nm, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (xa_be_leaf_rw_count_ops(xa_air_inst_args(al_head(is)), nm, int64_t{0}) > int64_t{0}) {
    return xa_be_leaf_rw_sites_insts(
      bn,
      al_tail(is),
      nm,
      al_cons(al_list(bn, al_sym("inst"), al_head(is)), acc)
    );
  } else {
    return xa_be_leaf_rw_sites_insts(bn, al_tail(is), nm, acc);
  }
}

/// Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`).
[[nodiscard]] AlVal xa_be_leaf_rw_def(auto ref, auto nm) {
  const auto dm = al_get(ref, "defm");
  if (al_truthy(nm) && al_has(dm, nm)) {
    return al_get(dm, nm);
  } else {
    return nullptr;
  }
}

/// Defining instruction of nm or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_dinst(auto ref, auto nm) {
  const auto d = xa_be_leaf_rw_def(ref, nm);
  if (al_is_pair(d) && (!(al_eq(al_tail(d), al_sym("param"))))) {
    return al_tail(d);
  } else {
    return nullptr;
  }
}

/// Opcode string of instruction ins.
[[nodiscard]] AlVal xa_be_leaf_rw_op(auto ins) {
  return al_str(xa_air_inst_op(ins));
}

/// First destination name of ins, or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_d0(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds)) {
    return xa_air_v_dst_name(al_head(ds));
  } else {
    return nullptr;
  }
}

/// First destination type string of ins, or "".
[[nodiscard]] AlVal xa_be_leaf_rw_dty(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds)) {
    return al_str(xa_air_v_dst_type(al_head(ds)));
  } else {
    return "";
  }
}

/// Substitute operand o for every read of nm inside operand list os.
[[nodiscard]] AlVal xa_be_leaf_rw_subst_ops(auto os, auto nm, auto o) {
  return xa_be_leaf_rw_subst_ops_acc(os, nm, o, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_subst_ops_acc(auto os, auto nm, auto o, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (!al_is_pair(al_head(os))) {
    return xa_be_leaf_rw_subst_ops_acc(al_tail(os), nm, o, al_cons(al_head(os), acc));
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(os), nm))) {
    return xa_be_leaf_rw_subst_ops_acc(al_tail(os), nm, o, al_cons(o, acc));
  } else if (al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_rw_subst_ops_acc(
      al_tail(os),
      nm,
      o,
      al_cons(al_list(
        al_sym("blk-ref"),
        al_nth(int64_t{1}, al_head(os)),
        xa_be_leaf_rw_subst_flat(al_nth(int64_t{2}, al_head(os)), nm, o, nullptr)
      ), acc)
    );
  } else if (al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_rw_subst_ops_acc(
      al_tail(os),
      nm,
      o,
      al_cons(al_cons(al_sym("sw-arm"), al_cons(al_nth(int64_t{1}, al_head(os)), xa_be_leaf_rw_subst_ops(al_tail(al_tail(al_head(os))), nm, o))), acc)
    );
  } else {
    return xa_be_leaf_rw_subst_ops_acc(al_tail(os), nm, o, al_cons(al_head(os), acc));
  }
}

/// Substitute o for `(var nm)` in a flat operand list (block-reference arguments).
[[nodiscard]] AlVal xa_be_leaf_rw_subst_flat(auto os, auto nm, auto o, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_rw_var_p(al_head(os), nm))) {
    return xa_be_leaf_rw_subst_flat(al_tail(os), nm, o, al_cons(o, acc));
  } else {
    return xa_be_leaf_rw_subst_flat(al_tail(os), nm, o, al_cons(al_head(os), acc));
  }
}

/// Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
/// it does not read nm, so instruction identity survives unrelated substitutions).
[[nodiscard]] AlVal xa_be_leaf_rw_subst_inst(auto ins, auto nm, auto o) {
  if (xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), nm, int64_t{0}) == int64_t{0}) {
    return ins;
  } else {
    return xa_be_leaf_rw_subst_inst1(ins, nm, o);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_subst_inst1(auto ins, auto nm, auto o) {
  return xa_air_mk_inst(
    xa_air_inst_dsts(ins),
    xa_air_inst_op(ins),
    xa_be_leaf_rw_subst_ops(xa_air_inst_args(ins), nm, o),
    xa_air_inst_facts(ins),
    xa_air_inst_src(ins),
    xa_air_inst_attrs(ins)
  );
}

/// Terminator tm with operands rewritten (identical when it does not read nm).
[[nodiscard]] AlVal xa_be_leaf_rw_subst_term(auto tm, auto nm, auto o) {
  if (xa_be_leaf_rw_count_ops(xa_air_term_args(tm), nm, int64_t{0}) == int64_t{0}) {
    return tm;
  } else {
    return xa_be_leaf_rw_subst_term1(tm, nm, o);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_subst_term1(auto tm, auto nm, auto o) {
  return xa_air_mk_term(
    xa_air_term_op(tm),
    xa_be_leaf_rw_subst_ops(xa_air_term_args(tm), nm, o),
    xa_air_term_src(tm),
    xa_air_term_attrs(tm)
  );
}

/// Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`.
[[nodiscard]] AlVal xa_be_leaf_rw_subst(auto ref, auto nm, auto o) {
  const auto ub = al_get(ref, "useb");
  const auto bm = al_if(al_has(ub, nm), [&]() { return al_get(ub, nm); }, [&]() { return nullptr; });
  if (al_is_null(bm)) {
    return ref;
  } else {
    return xa_be_leaf_rw_subst_blks(ref, al_map_keys(bm), nm, o);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_subst_blks(auto ref, auto names, auto nm, auto o) {
  if (al_is_null(names)) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(names));
    return xa_be_leaf_rw_subst_blks(
      xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(
          xa_be_leaf_rb_name(b),
          xa_be_leaf_rb_params(b),
          xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), nm, o, nullptr),
          xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), nm, o),
          xa_be_leaf_rb_attrs(b)
        )
      ),
      al_tail(names),
      nm,
      o
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_subst_is(auto is, auto nm, auto o, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_subst_is(
      al_tail(is),
      nm,
      o,
      al_cons(xa_be_leaf_rw_subst_inst(al_head(is), nm, o), acc)
    );
  }
}

/// Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
/// plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
[[nodiscard]] AlVal xa_be_leaf_rw_del_def(auto ref, auto nm, auto rule) {
  const auto d = xa_be_leaf_rw_def(ref, nm);
  if (al_is_null(d) || al_eq(al_tail(d), al_sym("param"))) {
    return ref;
  } else {
    const auto bn = al_head(d);
    const auto ins = al_tail(d);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto nb = xa_be_leaf_rb_mk(
      bn,
      xa_be_leaf_rb_params(b),
      xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), ins, nullptr),
      xa_be_leaf_rb_term(b),
      xa_be_leaf_rb_attrs(b)
    );
    const auto dm1 = xa_be_leaf_rw_idx_defs_ds(al_get(ref, "defm"), bn, ins, xa_air_inst_dsts(ins), nullptr);
    const auto u1 = xa_be_leaf_rw_idx_ops(
      al_cons(al_get(ref, "uc"), al_get(ref, "useb")),
      bn,
      xa_air_inst_args(ins),
      int64_t{-1}
    );
    return xa_be_leaf_rw_log(
      xa_be_leaf_iv_puts(
        ref,
        al_list(
          "blk",
          al_put(al_get(ref, "blk"), bn, nb),
          "defm",
          dm1,
          "uc",
          al_head(u1),
          "useb",
          al_tail(u1)
        )
      ),
      al_list(rule, bn, nm, xa_be_leaf_rw_op(ins))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rm_inst(auto is, auto ins, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(is), ins)) {
    return xa_append_fast(al_reverse(acc), al_tail(is));
  } else {
    return xa_be_leaf_rw_rm_inst(al_tail(is), ins, al_cons(al_head(is), acc));
  }
}

/// Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn.
[[nodiscard]] AlVal xa_be_leaf_rw_repl_inst(auto ref, auto bn, auto old, auto new_) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto nis = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(b), old, new_, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(nis)) {
    return ref;
  } else {
    const auto nb = xa_be_leaf_rb_mk(
      bn,
      xa_be_leaf_rb_params(b),
      nis,
      xa_be_leaf_rb_term(b),
      xa_be_leaf_rb_attrs(b)
    );
    const auto dm1 = xa_be_leaf_rw_idx_defs_ds(
      xa_be_leaf_rw_idx_defs_ds(al_get(ref, "defm"), bn, old, xa_air_inst_dsts(old), nullptr),
      bn,
      new_,
      xa_air_inst_dsts(new_),
      true
    );
    const auto u1 = xa_be_leaf_rw_idx_ops(
      xa_be_leaf_rw_idx_ops(
        al_cons(al_get(ref, "uc"), al_get(ref, "useb")),
        bn,
        xa_air_inst_args(old),
        int64_t{-1}
      ),
      bn,
      xa_air_inst_args(new_),
      int64_t{1}
    );
    return xa_be_leaf_iv_puts(
      ref,
      al_list(
        "blk",
        al_put(al_get(ref, "blk"), bn, nb),
        "defm",
        dm1,
        "uc",
        al_head(u1),
        "useb",
        al_tail(u1)
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_repl_is(auto is, auto old, auto new_, auto acc) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_eq(al_head(is), old)) {
    return xa_append_fast(al_reverse(al_cons(new_, acc)), al_tail(is));
  } else {
    return xa_be_leaf_rw_repl_is(al_tail(is), old, new_, al_cons(al_head(is), acc));
  }
}

/// Replace instruction old (by identity) with a list of instructions news in block bn of ref.
[[nodiscard]] AlVal xa_be_leaf_rw_repl_inst_many(auto ref, auto bn, auto old, auto news) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto nb = xa_be_leaf_rb_mk(
    bn,
    xa_be_leaf_rb_params(b),
    xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(b), old, news, nullptr),
    xa_be_leaf_rb_term(b),
    xa_be_leaf_rb_attrs(b)
  );
  const auto dm1 = xa_be_leaf_rw_idx_defs_is(
    xa_be_leaf_rw_idx_defs_ds(al_get(ref, "defm"), bn, old, xa_air_inst_dsts(old), nullptr),
    bn,
    news,
    true
  );
  const auto u1 = xa_be_leaf_rw_idx_insts_u(
    xa_be_leaf_rw_idx_ops(
      al_cons(al_get(ref, "uc"), al_get(ref, "useb")),
      bn,
      xa_air_inst_args(old),
      int64_t{-1}
    ),
    bn,
    news,
    int64_t{1}
  );
  return xa_be_leaf_iv_puts(
    ref,
    al_list(
      "blk",
      al_put(al_get(ref, "blk"), bn, nb),
      "defm",
      dm1,
      "uc",
      al_head(u1),
      "useb",
      al_tail(u1)
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_repl_is_many(auto is, auto old, auto news, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(is), old)) {
    return xa_rev_prepend(acc, xa_append_fast(news, al_tail(is)));
  } else {
    return xa_be_leaf_rw_repl_is_many(al_tail(is), old, news, al_cons(al_head(is), acc));
  }
}

/// Replace the terminator of block bn.
[[nodiscard]] AlVal xa_be_leaf_rw_set_term(auto ref, auto bn, auto tm) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return xa_be_leaf_rw_put_blk(
    ref,
    xa_be_leaf_rb_mk(
      bn,
      xa_be_leaf_rb_params(b),
      xa_be_leaf_rb_insts(b),
      tm,
      xa_be_leaf_rb_attrs(b)
    )
  );
}

/// Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
/// nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
/// work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
[[nodiscard]] AlVal xa_be_leaf_rw_refs_to(auto ref, auto nm) {
  const auto pr = al_get(ref, "preds");
  const auto pm = al_if(al_has(pr, nm), [&]() { return al_get(pr, nm); }, [&]() { return nullptr; });
  if (al_is_null(pm)) {
    return nullptr;
  } else if (al_len(pm) == int64_t{1}) {
    return xa_be_leaf_rw_refs_to_blks(ref, al_map_keys(pm), nm, nullptr);
  } else {
    return xa_be_leaf_rw_refs_to_in(ref, al_get(ref, "order"), pm, nm, nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_refs_to_blks(auto ref, auto names, auto nm, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_refs_to_blks(
      ref,
      al_tail(names),
      nm,
      xa_be_leaf_rw_refs_match(
        al_head(names),
        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(names)))),
        nm,
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_refs_to_in(auto ref, auto names, auto pm, auto nm, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_has(pm, al_head(names))) {
    return xa_be_leaf_rw_refs_to_in(
      ref,
      al_tail(names),
      pm,
      nm,
      xa_be_leaf_rw_refs_match(
        al_head(names),
        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(names)))),
        nm,
        acc
      )
    );
  } else {
    return xa_be_leaf_rw_refs_to_in(ref, al_tail(names), pm, nm, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_refs_match(auto pb, auto rs, auto nm, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else if (al_equal(al_nth(int64_t{1}, al_head(rs)), nm)) {
    return xa_be_leaf_rw_refs_match(
      pb,
      al_tail(rs),
      nm,
      al_cons(al_list(pb, al_nth(int64_t{0}, al_head(rs)), al_nth(int64_t{2}, al_head(rs))), acc)
    );
  } else {
    return xa_be_leaf_rw_refs_match(pb, al_tail(rs), nm, acc);
  }
}

/// True when block attrs carry `cold`.
[[nodiscard]] AlVal xa_be_leaf_rw_cold_p(auto b) {
  return xa_air_v_has_attr_p(xa_be_leaf_rb_attrs(b), "cold");
}

/// Terminator opcode string of block b.
[[nodiscard]] AlVal xa_be_leaf_rw_top(auto b) {
  return al_str(xa_air_term_op(xa_be_leaf_rb_term(b)));
}

/// Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`.
[[nodiscard]] AlVal xa_be_leaf_rw_fresh(auto ref, auto base) {
  const auto k = al_get(ref, "fresh");
  const auto nm = al_cat(base, "__lf", al_str(k));
  if (al_truthy(xa_be_leaf_rw_blk(ref, nm)) ||
    al_truthy(xa_be_leaf_rw_def(ref, nm)) ||
    (xa_be_leaf_rw_nuses(ref, nm) > int64_t{0})) {
    return xa_be_leaf_rw_fresh(al_put(ref, "fresh", al_fx_add(k, int64_t{1})), base);
  } else {
    return al_cons(nm, al_put(ref, "fresh", al_fx_add(k, int64_t{1})));
  }
}

/// Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments).
[[nodiscard]] AlVal xa_be_leaf_rw_retarget(auto ref, auto pb, auto slot, auto tgt) {
  const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, pb));
  const auto op = al_str(xa_air_term_op(tm));
  const auto ta = xa_air_term_args(tm);
  return xa_be_leaf_rw_set_term(
    ref,
    pb,
    xa_air_mk_term(
      xa_air_term_op(tm),
      [&]() -> AlVal {
        if (al_equal(op, "jump")) {
          return al_list(xa_be_leaf_rw_rename_bref(al_head(ta), tgt));
        } else if (al_equal(op, "br")) {
          return al_list(
            al_head(ta),
            al_if((slot == int64_t{1}), [&]() { return xa_be_leaf_rw_rename_bref(al_nth(int64_t{1}, ta), tgt); }, [&]() { return al_nth(int64_t{1}, ta); }),
            al_if((slot == int64_t{2}), [&]() { return xa_be_leaf_rw_rename_bref(al_nth(int64_t{2}, ta), tgt); }, [&]() { return al_nth(int64_t{2}, ta); })
          );
        } else {
          return al_cons(al_head(ta), xa_be_leaf_rw_retarget_sw(al_tail(ta), int64_t{3}, slot, tgt));
        }
      }(),
      xa_air_term_src(tm),
      xa_air_term_attrs(tm)
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_bref(auto r, auto tgt) {
  return al_list(al_sym("blk-ref"), tgt, al_nth(int64_t{2}, r));
}

[[nodiscard]] AlVal xa_be_leaf_rw_retarget_sw(auto os, auto k, auto slot, auto tgt) {
  return xa_be_leaf_rw_retarget_sw_acc(os, k, slot, tgt, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_retarget_sw_acc(auto os, auto k, auto slot, auto tgt, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("blk-ref"))) {
    return xa_be_leaf_rw_retarget_sw_acc(
      al_tail(os),
      al_fx_add(k, int64_t{1}),
      slot,
      tgt,
      al_cons(al_if((k == slot), [&]() { return xa_be_leaf_rw_rename_bref(al_head(os), tgt); }, [&]() { return al_head(os); }), acc)
    );
  } else if (al_is_pair(al_head(os)) && al_eq(al_head(al_head(os)), al_sym("sw-arm"))) {
    return xa_be_leaf_rw_retarget_sw_acc(
      al_tail(os),
      al_fx_add(k, int64_t{1}),
      slot,
      tgt,
      al_cons([&]() -> AlVal {
        if (k == slot) {
          return al_list(
            al_sym("sw-arm"),
            al_nth(int64_t{1}, al_head(os)),
            xa_be_leaf_rw_rename_bref(al_nth(int64_t{2}, al_head(os)), tgt)
          );
        } else {
          return al_head(os);
        }
      }(), acc)
    );
  } else {
    return xa_be_leaf_rw_retarget_sw_acc(al_tail(os), k, slot, tgt, al_cons(al_head(os), acc));
  }
}

/// Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`).
[[nodiscard]] AlVal xa_be_leaf_rw_prune(auto ref) {
  const auto seen = xa_be_leaf_rw_reach(ref, al_list(al_head(al_get(ref, "order"))), AlMap{});
  const auto dead = xa_be_leaf_rw_unseen(al_get(ref, "order"), seen, nullptr);
  return xa_be_leaf_rw_rm_blks(ref, dead);
}

[[nodiscard]] AlVal xa_be_leaf_rw_reach(auto ref, auto wl, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_leaf_rw_reach(ref, al_tail(wl), seen);
  } else {
    return xa_be_leaf_rw_reach(
      ref,
      xa_be_leaf_rw_ref_names(
        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(wl)))),
        al_tail(wl)
      ),
      al_put(seen, al_head(wl), true)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_ref_names(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_rw_ref_names(al_tail(rs), al_cons(al_nth(int64_t{1}, al_head(rs)), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_unseen(auto names, auto seen, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(names))) {
    return xa_be_leaf_rw_unseen(al_tail(names), seen, acc);
  } else {
    return xa_be_leaf_rw_unseen(al_tail(names), seen, al_cons(al_head(names), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rm_blks(auto ref, auto dead) {
  if (al_is_null(dead)) {
    return ref;
  } else {
    const auto dm = xa_be_leaf_rw_set_add(AlMap{}, dead);
    return xa_be_leaf_rw_rm_blks_log(
      al_put(xa_be_leaf_rw_del_blks(ref, dead), "order", xa_be_leaf_rw_order_keep(al_get(ref, "order"), dm, nullptr)),
      dead
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_del_blks(auto ref, auto dead) {
  if (al_is_null(dead)) {
    return ref;
  } else {
    return xa_be_leaf_rw_del_blks(xa_be_leaf_rw_del_blk(ref, al_head(dead)), al_tail(dead));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_order_keep(auto ord, auto dm, auto acc) {
  if (al_is_null(ord)) {
    return al_reverse(acc);
  } else if (al_has(dm, al_head(ord))) {
    return xa_be_leaf_rw_order_keep(al_tail(ord), dm, acc);
  } else {
    return xa_be_leaf_rw_order_keep(al_tail(ord), dm, al_cons(al_head(ord), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rm_blks_log(auto ref, auto dead) {
  if (al_is_null(dead)) {
    return ref;
  } else {
    return xa_be_leaf_rw_rm_blks_log(
      xa_be_leaf_rw_log(ref, al_list(al_sym("prune"), al_head(dead))),
      al_tail(dead)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_list_rm(auto xs, auto x) {
  return xa_be_leaf_rw_list_rm_acc(xs, x, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_list_rm_acc(auto xs, auto x, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), x)) {
    return xa_rev_prepend(acc, al_tail(xs));
  } else {
    return xa_be_leaf_rw_list_rm_acc(al_tail(xs), x, al_cons(al_head(xs), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_map_rm(auto m, auto k) {
  return al_del(m, k);
}

/// Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE.
[[nodiscard]] AlVal xa_be_leaf_rw_pre_op_p(auto op) {
  return xa_be_x64_leaf_in_p(
    op,
    sexp(
      "h.refine",
      "l.val.bits",
      "l.fix.word",
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.not",
      "l.neg",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.rotr32",
      "l.bswap",
      "l.clz",
      "l.ctz",
      "l.umulh",
      "l.mulh",
      "l.add.c",
      "l.sub.c",
      "l.add.ovf",
      "l.sub.ovf",
      "l.mul.ovf",
      "l.eq",
      "l.ne",
      "l.lt",
      "l.le",
      "l.gt",
      "l.ge",
      "l.ult",
      "l.ule",
      "l.ugt",
      "l.uge",
      "l.sext",
      "l.zext",
      "l.trunc",
      "l.select",
      "l.i64.to.ptr"
    )
  );
}

/// True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
/// (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
[[nodiscard]] AlVal xa_be_leaf_rw_pre_inst_p(auto ins) {
  const auto op = xa_be_leaf_rw_op(ins);
  const auto a = xa_air_inst_args(ins);
  if (al_equal(op, "h.const")) {
    return al_and(
      al_is_pair(a),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_head(a)),
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_eq(al_head(al_head(a)), al_sym("imm-i")),
                [&]() -> AlVal {
                  return xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, al_head(a)));
                }
              ),
              [&]() -> AlVal {
                return al_eq(al_head(al_head(a)), al_sym("imm-nil"));
              }
            );
          }
        );
      }
    );
  } else {
    return xa_be_leaf_rw_pre_op_p(op);
  }
}

/// True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`.
[[nodiscard]] AlVal xa_be_leaf_rw_pre_big_p(auto ref, auto ins) {
  const auto bigs = al_get(ref, "bigs");
  const auto a = xa_air_inst_args(ins);
  return (al_is_map(bigs) &&
    (al_len(bigs) > int64_t{0}) &&
    al_equal(xa_be_leaf_rw_op(ins), "h.const") &&
    al_is_pair(a) &&
    al_is_pair(al_head(a)) &&
    al_eq(al_head(al_head(a)), al_sym("imm-data")) &&
    al_has(bigs, al_str(al_nth(int64_t{1}, al_head(a)))));
}

/// True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
/// BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
[[nodiscard]] AlVal xa_be_leaf_rw_nonpre_blk_ref_p(auto ref, auto b) {
  return xa_be_leaf_rw_any_nonpre_ref_p(ref, xa_be_leaf_rb_insts(b));
}

[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_ref_p(auto ref, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_pre_inst_p(al_head(is))) ||
    al_truthy(xa_be_leaf_rw_pre_big_p(ref, al_head(is)))) {
    return xa_be_leaf_rw_any_nonpre_ref_p(ref, al_tail(is));
  } else {
    return true;
  }
}

/// True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here).
[[nodiscard]] AlVal xa_be_leaf_rw_nonpre_blk_p(auto b) {
  return xa_be_leaf_rw_any_nonpre_p(xa_be_leaf_rb_insts(b));
}

[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_p(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (!al_truthy(xa_be_leaf_rw_pre_inst_p(al_head(is)))) {
    return true;
  } else {
    return xa_be_leaf_rw_any_nonpre_p(al_tail(is));
  }
}

/// True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
/// `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
/// (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
[[nodiscard]] AlVal xa_be_leaf_rw_nonpre_blk_at_p(auto ref, auto an, auto bn, auto b) {
  return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, xa_be_leaf_rb_insts(b));
}

[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_at_p(auto ref, auto an, auto bn, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_pre_inst_p(al_head(is))) ||
    al_truthy(xa_be_leaf_rw_pre_big_p(ref, al_head(is)))) {
    return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, al_tail(is));
  } else if ((!(al_eq(an, al_sym("fail")))) &&
    (!(al_is_null(xa_be_leaf_rw_div_wit(ref, an, bn, al_head(is)))))) {
    return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, al_tail(is));
  } else {
    return true;
  }
}

/// Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div).
[[nodiscard]] AlVal xa_be_leaf_rw_nonpre_blk_wm_p(auto ref, auto an, auto wm, auto bn, auto b) {
  return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, xa_be_leaf_rb_insts(b));
}

[[nodiscard]] AlVal xa_be_leaf_rw_any_nonpre_wm_p(auto ref, auto an, auto wm, auto bn, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_pre_inst_p(al_head(is))) ||
    al_truthy(xa_be_leaf_rw_pre_big_p(ref, al_head(is)))) {
    return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, al_tail(is));
  } else if ((!(al_eq(an, al_sym("fail")))) &&
    (!(al_is_null(xa_be_leaf_rw_div_wit_wm(ref, an, wm, bn, al_head(is)))))) {
    return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, al_tail(is));
  } else {
    return true;
  }
}

/// True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`).
[[nodiscard]] AlVal xa_be_leaf_rw_has_div_p(auto ref) {
  return xa_be_leaf_rw_has_div_ns(ref, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_has_div_ns(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_has_div_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_rw_has_div_ns(ref, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_has_div_is(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    xa_be_leaf_rw_op(al_head(is)),
    sexp("l.sdiv", "l.srem", "l.udiv", "l.urem")
  ))) {
    return true;
  } else {
    return xa_be_leaf_rw_has_div_is(al_tail(is));
  }
}

/// Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup).
[[nodiscard]] AlVal xa_be_leaf_rw_use_counts(auto ref) {
  return al_get(ref, "uc");
}

/// Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup).
[[nodiscard]] AlVal xa_be_leaf_rw_pred_counts(auto ref) {
  return al_get(ref, "pc");
}

/// Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
/// entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
/// (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
/// chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
/// over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
/// subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
[[nodiscard]] AlVal xa_be_leaf_rw_touched_res(auto ref) {
  if (!(al_is_null(al_get(ref, "tch")))) {
    return al_cons(ref, al_get(ref, "tch"));
  } else {
    const auto div_p = xa_be_leaf_rw_has_div_p(ref);
    const auto ra = al_if(al_truthy(div_p), [&]() { return xa_be_leaf_rw_an(ref); }, [&]() { return al_cons(ref, nullptr); });
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto wm = al_if((al_truthy(div_p) && (!(al_eq(an, al_sym("fail"))))), [&]() { return xa_be_leaf_rw_w2_index(ref1, an); }, [&]() { return nullptr; });
    const auto tm = xa_be_leaf_rw_touched_wl(ref1, an, wm);
    return al_cons(al_put(al_put(ref1, "tch", tm), "tch-stale", nullptr), tm);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_touched(auto ref) {
  return al_tail(xa_be_leaf_rw_touched_res(ref));
}

[[nodiscard]] AlVal xa_be_leaf_rw_touched_wl(auto ref, auto an, auto wm) {
  const auto seed = xa_be_leaf_rw_touched_seed(ref, an, wm, al_get(ref, "order"), AlMap{}, nullptr);
  return xa_be_leaf_rw_touched_bfs(ref, al_tail(seed), al_head(seed));
}

[[nodiscard]] AlVal xa_be_leaf_rw_touched_seed(auto ref, auto an, auto wm, auto ns, auto tm, auto wl) {
  if (al_is_null(ns)) {
    return al_cons(tm, wl);
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto np = al_if(al_is_null(an), [&]() { return xa_be_leaf_rw_nonpre_blk_ref_p(ref, b); }, [&]() { return xa_be_leaf_rw_nonpre_blk_wm_p(ref, an, wm, bn, b); });
    if (al_truthy(np)) {
      const auto st = xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm, wl);
      return xa_be_leaf_rw_touched_seed(ref, an, wm, al_tail(ns), al_head(st), al_tail(st));
    } else {
      return xa_be_leaf_rw_touched_seed(ref, an, wm, al_tail(ns), tm, wl);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_touched_bfs(auto ref, auto wl, auto tm) {
  if (al_is_null(wl)) {
    return tm;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(wl));
    const auto st = [&]() -> AlVal {
      if (al_truthy(b)) {
        return xa_be_leaf_rw_push_succs(
          xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)),
          tm,
          al_tail(wl)
        );
      } else {
        return al_cons(tm, al_tail(wl));
      }
    }();
    return xa_be_leaf_rw_touched_bfs(ref, al_tail(st), al_head(st));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_push_succs(auto rs, auto tm, auto wl) {
  if (al_is_null(rs)) {
    return al_cons(tm, wl);
  } else {
    const auto t0 = al_nth(int64_t{1}, al_head(rs));
    if (al_has(tm, t0)) {
      return xa_be_leaf_rw_push_succs(al_tail(rs), tm, wl);
    } else {
      return xa_be_leaf_rw_push_succs(al_tail(rs), al_put(tm, t0, true), al_cons(t0, wl));
    }
  }
}

/// True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands).
[[nodiscard]] AlVal xa_be_leaf_rw_bail_term_p(auto tm) {
  return (al_equal(al_str(xa_air_term_op(tm)), "trap") &&
    al_equal(xa_air_v_trap_kind_norm(al_head(xa_air_term_args(tm))), "leaf_bail") &&
    al_is_null(al_tail(xa_air_term_args(tm))));
}

/// The canonical bailout terminator.
[[nodiscard]] AlVal xa_be_leaf_rw_bail_term() {
  return xa_air_mk_term(
    "trap",
    al_list(al_list(al_sym("imm-str"), "leaf_bail")),
    nullptr,
    nullptr
  );
}

/// Rename every destination and block parameter of block b with suffix sfx, returning the renamed block.
[[nodiscard]] AlVal xa_be_leaf_rw_rename_blk(auto b, auto sfx) {
  const auto names = xa_append_fast(
    xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), nullptr),
    xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), nullptr)
  );
  const auto b1 = xa_be_leaf_rb_mk(
    al_cat(xa_be_leaf_rb_name(b), sfx),
    xa_be_leaf_rw_rename_ps(xa_be_leaf_rb_params(b), sfx),
    xa_be_leaf_rw_rename_is(xa_be_leaf_rb_insts(b), sfx),
    xa_be_leaf_rb_term(b),
    xa_be_leaf_rb_attrs(b)
  );
  return xa_be_leaf_rw_rename_uses(b1, names, sfx);
}

[[nodiscard]] AlVal xa_be_leaf_rw_blk_dsts(auto is, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_blk_dsts(
      al_tail(is),
      xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(al_head(is)), nullptr), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_ps(auto ps, auto sfx) {
  return xa_be_leaf_rw_rename_ps_acc(ps, sfx, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_ps_acc(auto ps, auto sfx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_rename_ps_acc(
      al_tail(ps),
      sfx,
      al_cons(al_cons(al_cat(al_head(al_head(ps)), sfx), al_tail(al_head(ps))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_is(auto is, auto sfx) {
  return xa_be_leaf_rw_rename_is_acc(is, sfx, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_is_acc(auto is, auto sfx, auto acc) {
  if (al_is_null(is)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_rw_rename_is_acc(
      al_tail(is),
      sfx,
      al_cons(xa_air_mk_inst(
        xa_be_leaf_rw_rename_ps(xa_air_inst_dsts(al_head(is)), sfx),
        xa_air_inst_op(al_head(is)),
        xa_air_inst_args(al_head(is)),
        xa_air_inst_facts(al_head(is)),
        xa_air_inst_src(al_head(is)),
        xa_air_inst_attrs(al_head(is))
      ), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_rename_uses(auto b, auto names, auto sfx) {
  if (al_is_null(names)) {
    return b;
  } else {
    const auto o = al_list(al_sym("var"), al_cat(al_head(names), sfx));
    return xa_be_leaf_rw_rename_uses(
      xa_be_leaf_rb_mk(
        xa_be_leaf_rb_name(b),
        xa_be_leaf_rb_params(b),
        xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), al_head(names), o, nullptr),
        xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), al_head(names), o),
        xa_be_leaf_rb_attrs(b)
      ),
      al_tail(names),
      sfx
    );
  }
}

/// True when no value defined in block b (parameter or destination) is read outside b.
[[nodiscard]] AlVal xa_be_leaf_rw_local_defs_p(auto ref, auto b) {
  return xa_be_leaf_rw_local_names_p(
    ref,
    xa_be_leaf_rb_name(b),
    xa_append_fast(
      xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), nullptr),
      xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), nullptr)
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_local_names_p(auto ref, auto bn, auto names) {
  if (al_is_null(names)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_sites_all_in_p(xa_be_leaf_rw_sites(ref, al_head(names)), bn))) {
    return xa_be_leaf_rw_local_names_p(ref, bn, al_tail(names));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sites_all_in_p(auto ss, auto bn) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_equal(al_nth(int64_t{0}, al_head(ss)), bn)) {
    return xa_be_leaf_rw_sites_all_in_p(al_tail(ss), bn);
  } else {
    return nullptr;
  }
}

/// (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
/// each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
[[nodiscard]] AlVal xa_be_leaf_rw_r0(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto rs = al_if(al_truthy(b), [&]() { return xa_be_leaf_rw_refs_to(ref, bn); }, [&]() { return nullptr; });
  if (al_is_null(b) ||
    (!al_truthy(xa_be_leaf_rw_cold_p(b))) ||
    (xa_list_len(rs) < int64_t{2}) ||
    al_equal(bn, al_head(al_get(ref, "order"))) ||
    (!(al_truthy(xa_be_leaf_rw_local_defs_p(ref, b))))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_r0_copies(ref, b, rs, int64_t{0}, nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r0_copies(auto ref, auto b, auto rs, auto k, auto names) {
  if (al_is_null(rs)) {
    const auto ord = xa_be_leaf_rw_splice(al_get(ref, "order"), xa_be_leaf_rb_name(b), al_reverse(names));
    return xa_be_leaf_rw_dirty(
      xa_be_leaf_rw_log(
        al_put(xa_be_leaf_rw_del_blk(ref, xa_be_leaf_rb_name(b)), "order", ord),
        al_list(al_sym("r0"), xa_be_leaf_rb_name(b), al_reverse(names))
      )
    );
  } else {
    const auto sfx = al_cat("__e", al_str(k));
    const auto c = xa_be_leaf_rw_rename_blk(b, sfx);
    if (al_truthy(xa_be_leaf_rw_blk(ref, xa_be_leaf_rb_name(c)))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_rw_r0_copies(
        xa_be_leaf_rw_retarget(
          xa_be_leaf_rw_put_blk(ref, c),
          al_nth(int64_t{0}, al_head(rs)),
          al_nth(int64_t{1}, al_head(rs)),
          xa_be_leaf_rb_name(c)
        ),
        b,
        al_tail(rs),
        al_fx_add(k, int64_t{1}),
        al_cons(xa_be_leaf_rb_name(c), names)
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_splice(auto order, auto bn, auto names) {
  return xa_be_leaf_rw_splice_acc(order, bn, names, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_splice_acc(auto order, auto bn, auto names, auto acc) {
  if (al_is_null(order)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(order), bn)) {
    return xa_rev_prepend(acc, xa_append_fast(names, al_tail(order)));
  } else {
    return xa_be_leaf_rw_splice_acc(al_tail(order), bn, names, al_cons(al_head(order), acc));
  }
}

/// (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
/// prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
/// Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
/// newly-untouched blocks immediately.
[[nodiscard]] AlVal xa_be_leaf_rw_r1(auto ref, auto bn) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto b = xa_be_leaf_rw_blk(ref1, bn);
  const auto bi = al_if((al_eq(an, al_sym("fail")) || al_is_null(b)), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_bidx(an, bn); });
  const auto d = al_if((al_truthy(bi) && al_equal(xa_be_leaf_rw_top(b), "br")), [&]() { return xa_be_leaf_iv_decision(an, bi); }, [&]() { return nullptr; });
  if (al_is_null(d)) {
    return al_sym("fail");
  } else {
    const auto ta = xa_air_term_args(xa_be_leaf_rb_term(b));
    const auto keep = al_if(al_eq(d, al_sym("true")), [&]() { return al_nth(int64_t{1}, ta); }, [&]() { return al_nth(int64_t{2}, ta); });
    const auto tm = xa_air_mk_term(
      "jump",
      al_list(keep),
      xa_air_term_src(xa_be_leaf_rb_term(b)),
      xa_air_term_attrs(xa_be_leaf_rb_term(b))
    );
    return xa_be_leaf_iv_puts(
      xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(ref1, bn, tm), al_list(al_sym("r1"), bn, d))),
      al_list("tch", nullptr, "tch-stale", nullptr)
    );
  }
}

/// (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
/// before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
[[nodiscard]] AlVal xa_be_leaf_rw_r1b(auto ref, auto hn) {
  const auto bigs = al_get(ref, "bigs");
  const auto m = al_if((al_is_map(bigs) && (al_len(bigs) > int64_t{0})), [&]() { return xa_be_leaf_rw_r1b_match(ref, bigs, hn); }, [&]() { return nullptr; });
  if (al_is_null(m)) {
    return al_sym("fail");
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    const auto xn = al_nth(int64_t{3}, m);
    if (al_eq(an, al_sym("fail")) ||
      (!(al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, hn, al_list(al_sym("var"), xn))))))) {
      return al_sym("fail");
    } else {
      const auto keep = al_nth(int64_t{0}, m);
      const auto sw = al_nth(int64_t{1}, m);
      const auto sym = al_nth(int64_t{2}, m);
      const auto r1 = xa_be_leaf_rw_set_term(
        ref1,
        hn,
        xa_air_mk_term("jump", al_list(keep), nullptr, nullptr)
      );
      const auto r2 = xa_be_leaf_rw_prune(r1);
      const auto r3 = xa_be_leaf_rw_sweep(r2, sw);
      return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, al_list(al_sym("r1b"), hn, sym)));
    }
  }
}

/// True when every instruction in list is is pure.
[[nodiscard]] AlVal xa_be_leaf_rw_all_pure_p(auto is) {
  if (al_is_null(is)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_pure_p(al_head(is)))) {
    return xa_be_leaf_rw_all_pure_p(al_tail(is));
  } else {
    return nullptr;
  }
}

/// Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range.
[[nodiscard]] AlVal xa_be_leaf_rw_big_cmp_eval(auto rtsym, auto bval, auto swapped) {
  const auto bpos = (bval > int64_t{1152921504606846975LL});
  if (al_equal(rtsym, "rt_b_num_eq")) {
    return nullptr;
  } else if (al_equal(rtsym, "rt_b_lt") || al_equal(rtsym, "rt_b_le")) {
    if (al_truthy(swapped)) {
      return (!al_truthy(bpos));
    } else {
      return bpos;
    }
  } else if (al_equal(rtsym, "rt_b_gt") || al_equal(rtsym, "rt_b_ge")) {
    if (al_truthy(swapped)) {
      return bpos;
    } else {
      return (!al_truthy(bpos));
    }
  } else {
    return nullptr;
  }
}

/// Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_match(auto ref, auto bigs, auto hn) {
  const auto hb = xa_be_leaf_rw_blk(ref, hn);
  const auto ta = al_if((al_truthy(hb) && al_equal(xa_be_leaf_rw_top(hb), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(hb)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto fn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, ta)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{2}, ta)); }, [&]() { return nullptr; });
  const auto fb = al_if(al_truthy(fn), [&]() { return xa_be_leaf_rw_blk(ref, fn); }, [&]() { return nullptr; });
  const auto cb = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_blk(ref, cn); }, [&]() { return nullptr; });
  if (!(al_truthy(c) &&
    al_truthy(fb) &&
    al_truthy(cb) &&
    (!(al_equal(fn, cn))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
    al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta))) &&
    al_truthy(xa_be_leaf_rw_cold_p(cb)) &&
    (xa_list_len(xa_be_leaf_rb_insts(cb)) == int64_t{3}) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, int64_t{1})) &&
    al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, int64_t{2})) &&
    al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb))) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) &&
    al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)))) {
    return nullptr;
  } else {
    const auto cis = xa_be_leaf_rb_insts(cb);
    const auto ctm = xa_be_leaf_rb_term(cb);
    const auto cta = al_if(al_equal(xa_be_leaf_rw_top(cb), "br"), [&]() { return xa_air_term_args(ctm); }, [&]() { return nullptr; });
    const auto i0 = al_if(al_truthy(cta), [&]() { return al_nth(int64_t{0}, cis); }, [&]() { return nullptr; });
    const auto i1 = al_if(al_truthy(i0), [&]() { return al_nth(int64_t{1}, cis); }, [&]() { return nullptr; });
    const auto i2 = al_if(al_truthy(i0), [&]() { return al_nth(int64_t{2}, cis); }, [&]() { return nullptr; });
    const auto rts = al_if(al_truthy(i0), [&]() { return xa_be_leaf_rw_rt_sym(i0); }, [&]() { return ""; });
    const auto c_ok = al_and(
      i0,
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_leaf_in_p(
            rts,
            sexp("rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq")
          ),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(xa_air_inst_args(i0)) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_be_leaf_rw_op(i1), "l.val.bits"),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, int64_t{0}), xa_be_leaf_rw_d0(i0)),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(xa_be_leaf_rw_op(i2), "l.ne"),
                          [&]() -> AlVal {
                            return al_and(
                              al_or(
                                al_and(
                                  xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, int64_t{0}), xa_be_leaf_rw_d0(i1)),
                                  [&]() -> AlVal {
                                    return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, int64_t{1}), int64_t{7});
                                  }
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, int64_t{1}), xa_be_leaf_rw_d0(i1)),
                                    [&]() -> AlVal {
                                      return xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, int64_t{0}), int64_t{7});
                                    }
                                  );
                                }
                              ),
                              [&]() -> AlVal {
                                return xa_be_leaf_rw_var_p(al_head(cta), xa_be_leaf_rw_d0(i2));
                              }
                            );
                          }
                        );
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto a1 = al_if(al_truthy(c_ok), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{1})); }, [&]() { return nullptr; });
    const auto a2 = al_if(al_truthy(c_ok), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, int64_t{2})); }, [&]() { return nullptr; });
    const auto k1 = al_if(al_truthy(a1), [&]() { return xa_be_leaf_rw_r1b_big_sym(ref, bigs, a1); }, [&]() { return nullptr; });
    const auto k2 = al_if(al_truthy(a2), [&]() { return xa_be_leaf_rw_r1b_big_sym(ref, bigs, a2); }, [&]() { return nullptr; });
    const auto sw = al_and(k1, [&]() -> AlVal { return al_is_null(k2); });
    const auto kn = [&]() -> AlVal {
      if (al_truthy(k2) && al_is_null(k1)) {
        return a2;
      } else if (al_truthy(sw)) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    const auto sym = [&]() -> AlVal {
      if (al_truthy(k2) && al_is_null(k1)) {
        return k2;
      } else if (al_truthy(sw)) {
        return k1;
      } else {
        return nullptr;
      }
    }();
    const auto xn = [&]() -> AlVal {
      if (al_truthy(k2) && al_is_null(k1)) {
        return a1;
      } else if (al_truthy(sw)) {
        return a2;
      } else {
        return nullptr;
      }
    }();
    const auto swp = al_if((al_truthy(kn) && al_truthy(xn) && al_equal(xa_be_leaf_rw_ty(ref, xn), "val")), [&]() { return xa_be_leaf_rw_r1b_tag_chain(ref, c, kn); }, [&]() { return nullptr; });
    if (al_is_null(swp)) {
      return nullptr;
    } else {
      return al_list(
        al_if(al_truthy(xa_be_leaf_rw_big_cmp_eval(rts, al_get(bigs, sym), sw)), [&]() { return al_nth(int64_t{1}, cta); }, [&]() { return al_nth(int64_t{2}, cta); }),
        xa_append_fast(swp, al_list(kn)),
        sym,
        xn
      );
    }
  }
}

/// Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range.
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_big_sym(auto ref, auto bigs, auto vn) {
  const auto hi = xa_be_leaf_rw_dop(ref, vn, "h.const");
  const auto a0 = al_if((al_truthy(hi) && al_equal(xa_be_leaf_rw_dty(hi), "val")), [&]() { return xa_be_leaf_rw_arg(hi, int64_t{0}); }, [&]() { return nullptr; });
  const auto sym = al_if((al_is_pair(a0) && al_eq(al_head(a0), al_sym("imm-data"))), [&]() { return al_str(al_nth(int64_t{1}, a0)); }, [&]() { return nullptr; });
  const auto bv = al_if((al_truthy(sym) && al_has(bigs, sym)), [&]() { return al_get(bigs, sym); }, [&]() { return nullptr; });
  if (al_is_int(bv) && (!al_is_f64(bv)) && (!al_truthy(xa_be_leaf_iv_fix_p(bv)))) {
    return sym;
  } else {
    return nullptr;
  }
}

/// Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r1b_tag_chain(auto ref, auto c, auto kn) {
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tv = [&]() -> AlVal {
    if (al_is_null(ci)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{0}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tv, "l.and");
  const auto mv = [&]() -> AlVal {
    if (al_is_null(ti)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{0}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto oi = xa_be_leaf_rw_dop(ref, mv, "l.or");
  const auto wk = [&]() -> AlVal {
    if (al_truthy(mv) && al_truthy(xa_be_leaf_rw_word_of_p(ref, mv, kn))) {
      return mv;
    } else if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0})), kn))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0}));
    } else if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1})), kn))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(wk)) {
    return al_list(c, tv, mv, wk);
  } else {
    return nullptr;
  }
}

/// (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
/// `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
/// constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
[[nodiscard]] AlVal xa_be_leaf_rw_r1bt(auto ref, auto hn) {
  const auto bigs = al_get(ref, "bigs");
  const auto hb = al_if((al_is_map(bigs) && (al_len(bigs) > int64_t{0})), [&]() { return xa_be_leaf_rw_blk(ref, hn); }, [&]() { return nullptr; });
  const auto ta = al_if((al_truthy(hb) && al_equal(xa_be_leaf_rw_top(hb), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(hb)); }, [&]() { return nullptr; });
  const auto c = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto m = al_if(al_truthy(c), [&]() { return xa_be_leaf_rw_r1bt_match(ref, bigs, c); }, [&]() { return nullptr; });
  if (al_is_null(m)) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_set_term(
      ref,
      hn,
      xa_air_mk_term("jump", al_list(al_nth(int64_t{2}, ta)), nullptr, nullptr)
    );
    const auto r2 = xa_be_leaf_rw_prune(r1);
    const auto r3 = xa_be_leaf_rw_sweep(r2, al_tail(m));
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, al_list(al_sym("r1bt"), hn, al_head(m))));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r1bt_match(auto ref, auto bigs, auto c) {
  const auto ci = xa_be_leaf_rw_dop(ref, c, "l.eq");
  const auto tv = [&]() -> AlVal {
    if (al_is_null(ci)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{1}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, int64_t{0}), int64_t{0}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto ti = xa_be_leaf_rw_dop(ref, tv, "l.and");
  const auto mv = [&]() -> AlVal {
    if (al_is_null(ti)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{1}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{0}));
    } else if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, int64_t{0}), int64_t{7}))) {
      return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, int64_t{1}));
    } else {
      return nullptr;
    }
  }();
  const auto oi = xa_be_leaf_rw_dop(ref, mv, "l.or");
  const auto hit = [&]() -> AlVal {
    if (al_is_null(mv)) {
      return nullptr;
    } else if (al_truthy(xa_be_leaf_rw_r1bt_word(ref, bigs, mv))) {
      return al_cons(mv, xa_be_leaf_rw_r1bt_word(ref, bigs, mv));
    } else if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_r1bt_word(
        ref,
        bigs,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0}))
      ))) {
      return al_cons(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0})), xa_be_leaf_rw_r1bt_word(
        ref,
        bigs,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{0}))
      ));
    } else if (al_truthy(oi) &&
      al_truthy(xa_be_leaf_rw_r1bt_word(
        ref,
        bigs,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1}))
      ))) {
      return al_cons(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1})), xa_be_leaf_rw_r1bt_word(
        ref,
        bigs,
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, int64_t{1}))
      ));
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(hit)) {
    return al_cons(al_tail(al_tail(hit)), al_list(c, tv, mv, al_head(hit), al_head(al_tail(hit))));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r1bt_word(auto ref, auto bigs, auto w) {
  const auto wi = xa_be_leaf_rw_dop(ref, w, "l.val.bits");
  const auto kn = al_if(al_truthy(wi), [&]() { return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, int64_t{0})); }, [&]() { return nullptr; });
  const auto sym = al_if(al_truthy(kn), [&]() { return xa_be_leaf_rw_r1b_big_sym(ref, bigs, kn); }, [&]() { return nullptr; });
  if (al_truthy(sym)) {
    return al_cons(kn, sym);
  } else {
    return nullptr;
  }
}

/// (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
/// `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
/// compare, the then-dead `l.tc.load`.
[[nodiscard]] AlVal xa_be_leaf_rw_r2(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto cn = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_vname(al_head(ta)); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_dinst(ref, cn); }, [&]() { return nullptr; });
  const auto cop = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_op(ci); }, [&]() { return ""; });
  const auto tn = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_sb_operand(ref, ci); }, [&]() { return nullptr; });
  if (al_is_null(tn) ||
    (!(al_equal(cop, "l.eq") || al_equal(cop, "l.ne"))) ||
    (!(xa_be_leaf_rw_nuses(ref, cn) == int64_t{1}))) {
    return al_sym("fail");
  } else {
    const auto keep = al_if(al_equal(cop, "l.eq"), [&]() { return al_nth(int64_t{2}, ta); }, [&]() { return al_nth(int64_t{1}, ta); });
    const auto r1 = xa_be_leaf_rw_set_term(
      ref,
      bn,
      xa_air_mk_term("jump", al_list(keep), xa_air_term_src(xa_be_leaf_rb_term(b)), nullptr)
    );
    const auto r2 = xa_be_leaf_rw_del_def(r1, cn, al_sym("r2"));
    const auto r3 = al_if((xa_be_leaf_rw_nuses(r2, tn) == int64_t{0}), [&]() { return xa_be_leaf_rw_del_def(r2, tn, al_sym("r2")); }, [&]() { return r2; });
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_prune(xa_be_leaf_rw_log(r3, al_list(al_sym("r2"), bn))));
  }
}

/// (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
/// (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
[[nodiscard]] AlVal xa_be_leaf_rw_r2z(auto ref, auto zn) {
  const auto zi = xa_be_leaf_rw_dop(ref, zn, "l.zext");
  const auto zas = al_if(al_truthy(zi), [&]() { return xa_air_inst_args(zi); }, [&]() { return nullptr; });
  const auto cn = [&]() -> AlVal {
    if (al_truthy(zi) &&
      al_equal(xa_be_leaf_rw_dty(zi), "i64") &&
      (xa_list_len(zas) == int64_t{2}) &&
      al_is_pair(al_head(zas)) &&
      al_eq(al_head(al_head(zas)), al_sym("imm-type")) &&
      al_equal(al_str(al_nth(int64_t{1}, al_head(zas))), "i64")) {
      return xa_be_leaf_rw_vname(al_nth(int64_t{1}, zas));
    } else {
      return nullptr;
    }
  }();
  const auto ci = al_if(al_truthy(cn), [&]() { return xa_be_leaf_rw_dinst(ref, cn); }, [&]() { return nullptr; });
  const auto cop = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_op(ci); }, [&]() { return ""; });
  const auto tn = al_if(al_truthy(ci), [&]() { return xa_be_leaf_rw_sb_operand(ref, ci); }, [&]() { return nullptr; });
  if (al_is_null(tn) ||
    (!(al_equal(cop, "l.eq") || al_equal(cop, "l.ne"))) ||
    (!(xa_be_leaf_rw_nuses(ref, cn) == int64_t{1}))) {
    return al_sym("fail");
  } else {
    const auto imm = al_list(al_sym("imm-i"), (al_equal(cop, "l.eq") ? int64_t{0} : int64_t{1}));
    const auto r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, zn, imm), zn, al_sym("r2"));
    const auto r2 = xa_be_leaf_rw_del_def(r1, cn, al_sym("r2"));
    const auto r3 = al_if((xa_be_leaf_rw_nuses(r2, tn) == int64_t{0}), [&]() { return xa_be_leaf_rw_del_def(r2, tn, al_sym("r2")); }, [&]() { return r2; });
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, al_list(al_sym("r2z"), zn)));
  }
}

/// Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil.
[[nodiscard]] AlVal xa_be_leaf_rw_sb_operand(auto ref, auto ci) {
  const auto as = xa_air_inst_args(ci);
  const auto a = al_if(al_is_pair(as), [&]() { return al_head(as); }, [&]() { return nullptr; });
  const auto b = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return nullptr; });
  const auto vn = [&]() -> AlVal {
    if (al_truthy(xa_be_leaf_rw_vname(a)) && al_equal(b, sexp(al_sym("imm-i"), int64_t{2}))) {
      return xa_be_leaf_rw_vname(a);
    } else if (al_truthy(xa_be_leaf_rw_vname(b)) && al_equal(a, sexp(al_sym("imm-i"), int64_t{2}))) {
      return xa_be_leaf_rw_vname(b);
    } else {
      return nullptr;
    }
  }();
  const auto ti = al_if(al_truthy(vn), [&]() { return xa_be_leaf_rw_dinst(ref, vn); }, [&]() { return nullptr; });
  if (al_truthy(ti) &&
    al_equal(xa_be_leaf_rw_op(ti), "l.tc.load") &&
    al_truthy(xa_be_leaf_rw_sb_load_p(ti))) {
    return vn;
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_sb_load_p(auto ti) {
  const auto as = xa_air_inst_args(ti);
  return (al_equal(xa_be_leaf_rw_dty(ti), "i64") &&
    (xa_list_len(as) == int64_t{2}) &&
    al_is_pair(al_head(as)) &&
    al_eq(al_head(al_head(as)), al_sym("imm-type")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(as))), "i64") &&
    al_is_pair(al_nth(int64_t{1}, as)) &&
    al_eq(al_head(al_nth(int64_t{1}, as)), al_sym("imm-sym")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, as))), "sandbox"));
}

/// Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
/// only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
/// table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
/// divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
/// is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
[[nodiscard]] AlVal xa_be_leaf_rw_pure_op_p(auto op) {
  return al_and(
    xa_be_x64_leaf_in_p(
      op,
      sexp(
        "h.const",
        "h.refine",
        "l.val.bits",
        "l.fix.word",
        "l.tag",
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.not",
        "l.neg",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.rotr32",
        "l.bswap",
        "l.clz",
        "l.ctz",
        "l.popcnt",
        "l.umulh",
        "l.mulh",
        "l.add.c",
        "l.sub.c",
        "l.add.ovf",
        "l.sub.ovf",
        "l.mul.ovf",
        "l.eq",
        "l.ne",
        "l.lt",
        "l.le",
        "l.gt",
        "l.ge",
        "l.ult",
        "l.ule",
        "l.ugt",
        "l.uge",
        "l.sext",
        "l.zext",
        "l.trunc",
        "l.select",
        "l.i64.to.ptr"
      )
    ),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto oi = xa_air_op_info(op);
        return (al_is_pair(oi) && al_equal(al_nth(int64_t{4}, oi), int64_t{0}));
      }();
    }
  );
}

/// Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
/// the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
[[nodiscard]] AlVal xa_be_leaf_rw_effect_op_p(auto op) {
  return (!al_truthy(xa_be_leaf_rw_pure_op_p(op)));
}

/// True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap).
[[nodiscard]] AlVal xa_be_leaf_rw_pure_p(auto ins) {
  return xa_be_leaf_rw_pure_op_p(xa_be_leaf_rw_op(ins));
}

/// (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
/// lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
/// (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
/// leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
[[nodiscard]] AlVal xa_be_leaf_rw_r10(auto ref, auto nm) {
  const auto ins = xa_be_leaf_rw_dinst(ref, nm);
  if (al_is_null(ins) ||
    (!al_truthy(xa_be_leaf_rw_pure_p(ins))) ||
    (!(al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(ins), nullptr)))))) {
    return al_sym("fail");
  } else {
    return xa_be_leaf_rw_del_def(ref, nm, al_sym("r10"));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_all_dead_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (xa_be_leaf_rw_nuses(ref, al_head(ns)) == int64_t{0}) {
    return xa_be_leaf_rw_all_dead_p(ref, al_tail(ns));
  } else {
    return nullptr;
  }
}

/// (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
/// reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
/// inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
/// live values, CFG edges, dominance, and conservative `an`/`tch`.
/// (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
/// `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
[[nodiscard]] AlVal xa_be_leaf_rw_r10s(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ps = al_if(al_truthy(b), [&]() { return xa_be_leaf_rb_params(b); }, [&]() { return nullptr; });
  const auto rs = al_if((al_truthy(ps) && (!(al_equal(bn, al_head(al_get(ref, "order")))))), [&]() { return xa_be_leaf_rw_refs_to(ref, bn); }, [&]() { return nullptr; });
  if (!(al_is_pair(rs) &&
    al_is_null(al_tail(rs)) &&
    (!(al_equal(al_nth(int64_t{0}, al_head(rs)), bn))) &&
    (xa_list_len(al_nth(int64_t{2}, al_head(rs))) == xa_list_len(ps)))) {
    return al_sym("fail");
  } else {
    const auto pbn = al_nth(int64_t{0}, al_head(rs));
    const auto as = al_nth(int64_t{2}, al_head(rs));
    const auto r1 = xa_be_leaf_rw_r10s_subst(ref, ps, as);
    const auto r2 = xa_be_leaf_rw_r10s_drop(r1, pbn, bn, al_fx_sub(xa_list_len(ps), int64_t{1}));
    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, al_list(al_sym("r10s"), bn)));
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r10s_subst(auto ref, auto ps, auto as) {
  if (al_is_null(ps) || al_is_null(as)) {
    return ref;
  } else {
    return xa_be_leaf_rw_r10s_subst(
      xa_be_leaf_rw_subst(ref, xa_air_v_param_name(al_head(ps)), al_head(as)),
      al_tail(ps),
      al_tail(as)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r10s_drop(auto ref, auto pbn, auto bn, auto j) {
  if (j < int64_t{0}) {
    return ref;
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    return xa_be_leaf_rw_r10s_drop(
      xa_be_leaf_rw_drop_arg_refs(
        xa_be_leaf_rw_put_blk(
          ref,
          xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rw_drop_nth(xa_be_leaf_rb_params(b), j),
            xa_be_leaf_rb_insts(b),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
          )
        ),
        al_list(pbn),
        bn,
        j
      ),
      pbn,
      bn,
      al_fx_sub(j, int64_t{1})
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r10p(auto ref, auto bn, auto j) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ps = al_if(al_truthy(b), [&]() { return xa_be_leaf_rb_params(b); }, [&]() { return nullptr; });
  const auto pn = al_if((al_truthy(ps) && (j < xa_list_len(ps))), [&]() { return xa_air_v_param_name(al_nth(j, ps)); }, [&]() { return nullptr; });
  if (al_is_null(pn) ||
    al_equal(bn, al_head(al_get(ref, "order"))) ||
    (!(xa_be_leaf_rw_nuses(ref, pn) == int64_t{0}))) {
    return al_sym("fail");
  } else {
    const auto pr = al_get(ref, "preds");
    const auto pns = al_if(al_has(pr, bn), [&]() { return al_map_keys(al_get(pr, bn)); }, [&]() { return nullptr; });
    return xa_be_leaf_rw_log(
      xa_be_leaf_rw_drop_arg_refs(
        xa_be_leaf_rw_put_blk(
          ref,
          xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rw_drop_nth(ps, j),
            xa_be_leaf_rb_insts(b),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
          )
        ),
        pns,
        bn,
        j
      ),
      al_list(al_sym("r10p"), bn, pn)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_drop_nth(auto xs, auto j) {
  return xa_be_leaf_rw_drop_nth_acc(xs, j, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_drop_nth_acc(auto xs, auto j, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (j == int64_t{0}) {
    return xa_rev_prepend(acc, al_tail(xs));
  } else {
    return xa_be_leaf_rw_drop_nth_acc(
      al_tail(xs),
      al_fx_sub(j, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_refs(auto ref, auto names, auto bn, auto j) {
  if (al_is_null(names)) {
    return ref;
  } else {
    const auto tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(names)));
    return xa_be_leaf_rw_drop_arg_refs(
      xa_be_leaf_rw_set_term(
        ref,
        al_head(names),
        xa_air_mk_term(
          xa_air_term_op(tm),
          xa_be_leaf_rw_drop_arg_ops(xa_air_term_args(tm), bn, j),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        )
      ),
      al_tail(names),
      bn,
      j
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_ops(auto os, auto bn, auto j) {
  return xa_be_leaf_rw_drop_arg_acc(os, bn, j, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_rw_drop_arg_acc(auto os, auto bn, auto j, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("blk-ref")) &&
    al_equal(al_nth(int64_t{1}, al_head(os)), bn)) {
    return xa_be_leaf_rw_drop_arg_acc(
      al_tail(os),
      bn,
      j,
      al_cons(al_list(
        al_sym("blk-ref"),
        bn,
        xa_be_leaf_rw_drop_nth(al_nth(int64_t{2}, al_head(os)), j)
      ), acc)
    );
  } else if (al_is_pair(al_head(os)) &&
    al_eq(al_head(al_head(os)), al_sym("sw-arm")) &&
    al_is_pair(al_nth(int64_t{2}, al_head(os))) &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, al_head(os))), bn)) {
    return xa_be_leaf_rw_drop_arg_acc(
      al_tail(os),
      bn,
      j,
      al_cons(al_list(
        al_sym("sw-arm"),
        al_nth(int64_t{1}, al_head(os)),
        al_list(
          al_sym("blk-ref"),
          bn,
          xa_be_leaf_rw_drop_nth(al_nth(int64_t{2}, al_nth(int64_t{2}, al_head(os))), j)
        )
      ), acc)
    );
  } else {
    return xa_be_leaf_rw_drop_arg_acc(al_tail(os), bn, j, al_cons(al_head(os), acc));
  }
}

/// (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
/// `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
/// `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
/// trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
[[nodiscard]] AlVal xa_be_leaf_rw_r10m(auto ref, auto pn) {
  const auto pb = xa_be_leaf_rw_blk(ref, pn);
  const auto ta = [&]() -> AlVal {
    if (al_truthy(pb) &&
      (!al_truthy(xa_be_leaf_rw_cold_p(pb))) &&
      al_equal(xa_be_leaf_rw_top(pb), "jump")) {
      return xa_air_term_args(xa_be_leaf_rb_term(pb));
    } else {
      return nullptr;
    }
  }();
  const auto bref = [&]() -> AlVal {
    if (al_is_pair(ta) &&
      al_is_pair(al_head(ta)) &&
      al_eq(al_head(al_head(ta)), al_sym("blk-ref"))) {
      return al_head(ta);
    } else {
      return nullptr;
    }
  }();
  const auto tgt = al_if(al_truthy(bref), [&]() { return al_nth(int64_t{1}, bref); }, [&]() { return nullptr; });
  const auto jargs = al_if(al_truthy(bref), [&]() { return al_nth(int64_t{2}, bref); }, [&]() { return nullptr; });
  const auto tb = [&]() -> AlVal {
    if (al_truthy(tgt) &&
      (!(al_equal(tgt, pn))) &&
      (!(al_equal(tgt, al_head(al_get(ref, "order")))))) {
      return xa_be_leaf_rw_blk(ref, tgt);
    } else {
      return nullptr;
    }
  }();
  const auto rs = al_if(al_truthy(tb), [&]() { return xa_be_leaf_rw_refs_to(ref, tgt); }, [&]() { return nullptr; });
  const auto tps = al_if(al_truthy(tb), [&]() { return xa_be_leaf_rb_params(tb); }, [&]() { return nullptr; });
  const auto cv = al_get(ref, "conv");
  if (!(al_truthy(tb) &&
    (!al_truthy(xa_be_leaf_rw_cold_p(tb))) &&
    (!(al_equal(xa_be_leaf_rw_top(tb), "trap"))) &&
    (!(al_is_map(cv) && (al_has(cv, pn) || al_has(cv, tgt)))) &&
    al_is_pair(rs) &&
    al_is_null(al_tail(rs)) &&
    al_equal(al_nth(int64_t{0}, al_head(rs)), pn) &&
    (al_nth(int64_t{1}, al_head(rs)) == int64_t{0}) &&
    (xa_list_len(tps) == xa_list_len(jargs)) &&
    al_truthy(xa_be_leaf_rw_all_vars_p(jargs)) &&
    (!(al_truthy(xa_be_leaf_rw_names_any_p(jargs, xa_be_x64_leaf_names(tps, nullptr))))))) {
    return al_sym("fail");
  } else {
    const auto r1 = xa_be_leaf_rw_r10m_subst(ref, tps, jargs);
    if (al_eq(r1, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto pb1 = xa_be_leaf_rw_blk(r1, pn);
      const auto tb1 = xa_be_leaf_rw_blk(r1, tgt);
      const auto mb = xa_be_leaf_rb_mk(
        pn,
        xa_be_leaf_rb_params(pb1),
        xa_append_fast(xa_be_leaf_rb_insts(pb1), xa_be_leaf_rb_insts(tb1)),
        xa_be_leaf_rb_term(tb1),
        xa_be_leaf_rb_attrs(pb1)
      );
      const auto r2 = al_put(xa_be_leaf_rw_put_blk(xa_be_leaf_rw_del_blk(r1, tgt), mb), "order", xa_be_leaf_rw_list_rm(al_get(r1, "order"), tgt));
      return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, al_list(al_sym("r10m"), pn, tgt)));
    }
  }
}

/// True when every operand in os is a `(var nm)`.
[[nodiscard]] AlVal xa_be_leaf_rw_all_vars_p(auto os) {
  if (al_is_null(os)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_vname(al_head(os)))) {
    return xa_be_leaf_rw_all_vars_p(al_tail(os));
  } else {
    return nullptr;
  }
}

/// Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`.
[[nodiscard]] AlVal xa_be_leaf_rw_r10m_subst(auto ref, auto tps, auto jargs) {
  if (al_is_null(tps)) {
    return ref;
  } else {
    const auto pnm = al_head(al_head(tps));
    const auto anm = xa_be_leaf_rw_vname(al_head(jargs));
    const auto rp = al_get(ref, "rp");
    const auto vb = al_if(al_is_null(al_get(ref, "vb")), [&]() { return AlMap{}; }, [&]() { return al_get(ref, "vb"); });
    const auto prp = al_if((al_truthy(rp) && al_has(rp, pnm)), [&]() { return al_get(rp, pnm); }, [&]() { return nullptr; });
    const auto arp = al_if((al_truthy(rp) && al_has(rp, anm)), [&]() { return al_get(rp, anm); }, [&]() { return nullptr; });
    if (al_truthy(prp) && al_truthy(arp) && (!(al_eq(prp, arp)))) {
      return al_sym("fail");
    } else {
      const auto r1 = xa_be_leaf_rw_subst(ref, pnm, al_head(jargs));
      const auto r2 = al_if((al_truthy(prp) && al_is_null(arp)), [&]() { return al_put(r1, "rp", al_put(al_get(r1, "rp"), anm, prp)); }, [&]() { return r1; });
      const auto r3 = al_if(al_has(vb, pnm), [&]() { return al_put(r2, "vb", al_put(vb, anm, true)); }, [&]() { return r2; });
      return xa_be_leaf_rw_r10m_subst(r3, al_tail(tps), al_tail(jargs));
    }
  }
}

/// R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
/// only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
/// whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
/// be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
/// not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
/// private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
/// by a terminator or another block. Returns t or nil.
[[nodiscard]] AlVal xa_be_leaf_rw_r8_body_ok_p(auto ref, auto b) {
  const auto r = xa_be_leaf_rw_r8_scan(xa_be_leaf_rb_insts(b), nullptr, nullptr, nullptr);
  return al_and(
    (!(al_eq(r, al_sym("fail")))),
    [&]() -> AlVal {
      return al_and(
        al_if(al_truthy(al_nth(int64_t{0}, r)), [&]() { return xa_be_x64_leaf_in_p(xa_be_leaf_rw_top(b), sexp("ret", "jump", "br", "trap")); }, [&]() { return al_equal(xa_be_leaf_rw_top(b), "trap"); }),
        [&]() -> AlVal {
          return xa_be_leaf_rw_r8_private_p(
            ref,
            xa_be_leaf_rb_name(b),
            xa_append_fast(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r))
          );
        }
      );
    }
  );
}

/// Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call).
[[nodiscard]] AlVal xa_be_leaf_rw_r8_scan(auto is, auto call_p, auto boxes, auto tags) {
  if (al_is_null(is)) {
    return al_list(call_p, boxes, tags);
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    const auto as = xa_air_inst_args(i);
    const auto bt = xa_append_fast(boxes, tags);
    if (al_truthy(call_p)) {
      return al_sym("fail");
    } else if (al_equal(op, "call.rt")) {
      return xa_be_leaf_rw_r8_scan(al_tail(is), true, boxes, tags);
    } else if (al_truthy(xa_be_leaf_rw_pre_inst_p(i))) {
      if (al_truthy(xa_be_leaf_rw_names_any_p(as, bt))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_rw_r8_scan(al_tail(is), nullptr, boxes, tags);
      }
    } else if (al_equal(op, "l.alloc") &&
      (!(al_truthy(xa_be_leaf_rw_names_any_p(as, bt)))) &&
      al_truthy(xa_be_leaf_rw_d0(i))) {
      return xa_be_leaf_rw_r8_scan(al_tail(is), nullptr, al_cons(xa_be_leaf_rw_d0(i), boxes), tags);
    } else if (al_equal(op, "l.store") &&
      (xa_list_len(as) == int64_t{4}) &&
      al_truthy(xa_be_leaf_rw_vname(al_nth(int64_t{1}, as))) &&
      al_truthy(al_member(xa_be_leaf_rw_vname(al_nth(int64_t{1}, as)), boxes)) &&
      (!(al_truthy(xa_be_leaf_rw_names_any_p(
        al_list(al_nth(int64_t{0}, as), al_nth(int64_t{2}, as), al_nth(int64_t{3}, as)),
        bt
      ))))) {
      return xa_be_leaf_rw_r8_scan(al_tail(is), nullptr, boxes, tags);
    } else if (al_equal(op, "l.tag") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_truthy(xa_be_leaf_rw_vname(al_head(as))) &&
      al_truthy(al_member(xa_be_leaf_rw_vname(al_head(as)), boxes)) &&
      (!(al_truthy(xa_be_leaf_rw_names_any_p(al_tail(as), bt)))) &&
      al_truthy(xa_be_leaf_rw_d0(i))) {
      return xa_be_leaf_rw_r8_scan(al_tail(is), nullptr, boxes, al_cons(xa_be_leaf_rw_d0(i), tags));
    } else {
      return al_sym("fail");
    }
  }
}

/// True when some operand of os reads a name of ns.
[[nodiscard]] AlVal xa_be_leaf_rw_names_any_p(auto os, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (xa_be_leaf_rw_count_ops(os, al_head(ns), int64_t{0}) > int64_t{0}) {
    return true;
  } else {
    return xa_be_leaf_rw_names_any_p(os, al_tail(ns));
  }
}

/// True when every read of every name of ns is an instruction of block bn (no terminator, no other block).
[[nodiscard]] AlVal xa_be_leaf_rw_r8_private_p(auto ref, auto bn, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_rw_r8_sites_in_p(xa_be_leaf_rw_sites(ref, al_head(ns)), bn))) {
    return xa_be_leaf_rw_r8_private_p(ref, bn, al_tail(ns));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_rw_r8_sites_in_p(auto ss, auto bn) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_equal(al_nth(int64_t{0}, al_head(ss)), bn) &&
    al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst"))) {
    return xa_be_leaf_rw_r8_sites_in_p(al_tail(ss), bn);
  } else {
    return nullptr;
  }
}

/// (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
/// from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
/// a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
/// keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
/// same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
[[nodiscard]] AlVal xa_be_leaf_rw_r8(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  if (al_is_null(b) ||
    al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))) ||
    (!(al_truthy(xa_be_leaf_rw_cold_p(b)) || al_equal(xa_be_leaf_rw_top(b), "trap"))) ||
    (!(al_truthy(xa_be_leaf_rw_r8_body_ok_p(ref, b))))) {
    return al_sym("fail");
  } else {
    const auto rt0 = xa_be_leaf_rw_touched_res(ref);
    const auto rt = al_if((al_has(al_tail(rt0), bn) && al_truthy(al_get(al_head(rt0), "tch-stale"))), [&]() { return xa_be_leaf_rw_touched_res(al_put(al_put(al_head(rt0), "tch", nullptr), "tch-stale", nullptr)); }, [&]() { return rt0; });
    const auto ref1 = al_head(rt);
    const auto tch = al_tail(rt);
    if (al_has(tch, bn)) {
      return al_sym("fail");
    } else {
      const auto had_out = al_is_pair(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)));
      const auto r2 = xa_be_leaf_rw_prune(
        xa_be_leaf_rw_log(
          xa_be_leaf_rw_put_blk(
            ref1,
            xa_be_leaf_rb_mk(
              bn,
              xa_be_leaf_rb_params(b),
              nullptr,
              xa_be_leaf_rw_bail_term(),
              xa_be_leaf_rb_attrs(b)
            )
          ),
          al_list(al_sym("r8"), bn)
        )
      );
      if (al_truthy(had_out)) {
        return al_put(r2, "tch-stale", true);
      } else {
        return r2;
      }
    }
  }
}

/// True when ref has at least one reachable block ending in `ret`.
[[nodiscard]] AlVal xa_be_leaf_rw_has_ret_p(auto ref) {
  return xa_be_leaf_rw_has_ret_ns(ref, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_rw_has_ret_ns(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, al_head(ns))), "ret")) {
    return true;
  } else {
    return xa_be_leaf_rw_has_ret_ns(ref, al_tail(ns));
  }
}

/// True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap.
[[nodiscard]] AlVal xa_be_leaf_rw_has_irred_p(auto ref, auto b) {
  return al_or(
    (al_equal(xa_be_leaf_rw_top(b), "trap") &&
      (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))),
    [&]() -> AlVal {
      return xa_be_leaf_rw_any_irred_is(ref, xa_be_leaf_rb_insts(b));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_rw_any_irred_is(auto ref, auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_head(is);
    const auto a0 = al_if(al_equal(xa_be_leaf_rw_op(i), "h.const"), [&]() { return xa_be_leaf_rw_arg(i, int64_t{0}); }, [&]() { return nullptr; });
    return ((!(al_truthy(xa_be_leaf_ub_inst_ok_p(ref, i)))) &&
      (!(al_is_pair(a0) &&
        (al_eq(al_head(a0), al_sym("imm-nil")) || al_eq(al_head(a0), al_sym("imm-t"))))));
  }())) {
    return true;
  } else {
    return xa_be_leaf_rw_any_irred_is(ref, al_tail(is));
  }
}

/// (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
/// replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
/// unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
[[nodiscard]] AlVal xa_be_leaf_rw_r8nc(auto ref, auto bn) {
  const auto ord = al_get(ref, "order");
  const auto b = al_if((al_is_pair(ord) && (!(al_equal(bn, al_head(ord))))), [&]() { return xa_be_leaf_rw_blk(ref, bn); }, [&]() { return nullptr; });
  if (al_is_null(b) || al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))) {
    return al_sym("fail");
  } else {
    const auto rt0 = xa_be_leaf_rw_touched_res(ref);
    const auto rt = al_if((al_has(al_tail(rt0), bn) && al_truthy(al_get(al_head(rt0), "tch-stale"))), [&]() { return xa_be_leaf_rw_touched_res(al_put(al_put(al_head(rt0), "tch", nullptr), "tch-stale", nullptr)); }, [&]() { return rt0; });
    const auto ref1 = al_head(rt);
    const auto tch = al_tail(rt);
    if (al_has(tch, bn)) {
      return al_sym("fail");
    } else {
      const auto had_out = al_is_pair(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)));
      const auto r2 = xa_be_leaf_rw_prune(
        xa_be_leaf_rw_log(
          xa_be_leaf_rw_put_blk(
            ref1,
            xa_be_leaf_rb_mk(
              bn,
              xa_be_leaf_rb_params(b),
              nullptr,
              xa_be_leaf_rw_bail_term(),
              xa_be_leaf_rb_attrs(b)
            )
          ),
          al_list(al_sym("r8"), bn)
        )
      );
      if (!al_truthy(xa_be_leaf_rw_has_ret_p(r2))) {
        return al_sym("fail");
      } else if (al_truthy(had_out)) {
        return al_put(r2, "tch-stale", true);
      } else {
        return r2;
      }
    }
  }
}

