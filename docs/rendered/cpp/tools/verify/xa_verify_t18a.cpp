// [Alien pure view (cpp) | 146 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xan_t18a_dx_list(auto xs, int64_t d, auto acc);
[[nodiscard]] AlVal xan_t18a_dx(auto e, int64_t d);
[[nodiscard]] AlVal xan_t18a_dx_case(auto cls, int64_t d, auto acc);
[[nodiscard]] AlVal xan_t18a_bad_step(auto steps);
[[nodiscard]] AlVal xan_t18a_zip_binds(auto bs, auto gs, auto acc);
[[nodiscard]] AlVal xan_t18a_gens(int64_t n, int64_t d, int64_t i, auto acc);
[[nodiscard]] AlVal xan_t18a_inits_full(auto bs, auto gs, auto pbs, auto acc);
[[nodiscard]] AlVal xan_t18a_taken(auto xs, int64_t n);
[[nodiscard]] AlVal xan_t18a_lower_bform(auto e, int64_t d);
[[nodiscard]] AlVal xan_t18a_rw_pat(auto p, bool inor, auto ds);
[[nodiscard]] AlVal xan_t18a_rw_pat_list(auto ps, bool inor, auto ds, auto acc);
[[nodiscard]] AlVal xan_t18a_pat_syms_list(auto ps, auto acc);
[[nodiscard]] AlVal xan_t18a_arm_out(auto pat, auto ds, auto sr, int64_t d);
[[nodiscard]] AlVal xan_t18a_dx_match(auto e, int64_t d);
[[nodiscard]] AlVal xan_t18a_variants(auto forms, auto acc);
[[nodiscard]] AlVal xan_t18a_put_variants(auto vs, auto dn, auto acc);
[[nodiscard]] AlVal xan_t18a_adt_pass(auto e, auto vars);
[[nodiscard]] AlVal xan_t18a_wrap_variant(auto cl, auto vars);
[[nodiscard]] AlVal xan_t18a_map(auto f, auto xs);
[[nodiscard]] AlVal xan_t18a_lower_top(auto cl);
[[nodiscard]] AlVal xan_t18a_cannot(auto ty);
[[nodiscard]] AlVal xan_t18a_ty_class_sym(auto ty, auto genv);
[[nodiscard]] AlVal xan_t18a_ty_class_named(auto ty, auto genv);
[[nodiscard]] AlVal xan_t18a_alias_class(auto ty, auto ex, auto genv);
[[nodiscard]] AlVal xan_t18a_ty_class_form(auto ty, auto genv);
[[nodiscard]] AlVal xan_t18a_ty_class_list(auto tys, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18a_cm_leaf(auto c, auto m);
[[nodiscard]] bool xan_t18a_rec_kind_p(auto m);
[[nodiscard]] AlVal xan_t18a_cm_form(auto c, auto m);
[[nodiscard]] AlVal xan_t18a_cm_or2(auto a, auto b);
[[nodiscard]] AlVal xan_t18a_cm_or(auto cs, auto m, auto acc);
[[nodiscard]] AlVal xan_t18a_cls_split(auto c, auto ty, auto sv, auto k, auto st);
[[nodiscard]] bool xan_t18a_nominal_members_p(auto ms, auto vs);
[[nodiscard]] AlVal xan_t18a_member_split(auto sv, auto ms, auto vs, auto st);
[[nodiscard]] AlVal xan_t18a_member_states(auto sv, int64_t mid, auto ms, auto vs, int64_t i, auto st, auto macc, auto facc);
[[nodiscard]] AlVal xan_t18a_ty_split_pred(auto op, bool pol, auto sv, auto base, auto nk, auto st);
[[nodiscard]] AlVal xan_t18a_cm_or_yes(auto op, bool pol, auto m);
[[nodiscard]] AlVal xan_t18a_no_tags(auto ms, auto vs, auto acc);
[[nodiscard]] AlVal xan_t18a_tag_split(auto sv, auto sts, auto tags, auto acc);
[[nodiscard]] AlVal xan_t18a_ty_split_cls(auto c, auto ty, auto sv, auto base, auto st);
[[nodiscard]] AlVal xan_t18a_same_int(auto sv, auto base, auto brs, auto acc);
[[nodiscard]] AlVal xan_t18a_filter(auto pred, auto xs);
[[nodiscard]] bool xan_t18a_opaque_p(auto m);
[[nodiscard]] AlVal xan_t18a_field_sub(auto mode, auto sub, auto vid, auto uk, auto env, int64_t cnt, auto ps, auto as, auto genv);
[[nodiscard]] AlVal xan_t18a_known_loop(auto mid, auto terms, auto tnes, auto acc);
[[nodiscard]] bool xan_t18a_lit_sym_term_p(auto tid, auto terms);
[[nodiscard]] AlVal xan_t18a_ty_split_sts(auto c, auto ty, auto sv, auto sk0, auto sts, auto macc, auto facc);
[[nodiscard]] AlVal xan_t18a_bool_cases(auto sv, auto sk0, auto st);
[[nodiscard]] AlVal xan_t18a_bool_is(auto sv, auto root, int64_t b, int64_t tag, auto st);
[[nodiscard]] AlVal xan_t18a_bool_ne(auto sv, auto root, auto st);
[[nodiscard]] AlVal xan_t18a_ty_subs(auto p, auto brs, auto env, auto genv, auto trust_inv, auto macc, auto facc);
[[nodiscard]] AlVal xan_t18a_run_dflts(auto ests, auto ds, auto env, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18a_run_pend(auto pend, auto ds, auto env, auto ests, auto genv);
[[nodiscard]] AlVal xan_t18a_eval_dflt(auto b, auto d, auto env, auto ests, auto genv, auto acc);
[[nodiscard]] bool xan_t18a_typed_cls_p(auto cls);
[[nodiscard]] AlVal xan_t18a_t15_pat(auto p, std::string sname, auto rc);
[[nodiscard]] AlVal xan_t18a_t15_unlisted(auto ri, auto fs, auto listed, auto acc);
[[nodiscard]] AlVal xan_t18a_t15_field(auto f, auto ri, auto rc);
[[nodiscard]] AlVal xan_t18a_t15_field_of(auto fs, std::string k);
[[nodiscard]] AlVal xan_t18a_sfield_slot(auto spec, auto sub, auto sv, auto sk, auto env, auto st, auto genv);
[[nodiscard]] AlVal xan_t18a_views_all(auto brs, auto genv, auto acc);
[[nodiscard]] AlVal xan_t18a_sfield_present(auto spec, auto sub, auto sv, auto sk, auto env, auto sts, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_sfield_brs(auto mode, auto sub, auto env, auto brs, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_nonnull_views(auto b, auto genv);
[[nodiscard]] AlVal xan_t18a_sfield_views(auto mode, auto sub, auto env, auto vs, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_sfield_absent_all(auto spec, auto sub, auto env, auto sts, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_sfield_absent(auto spec, auto sub, auto env, auto st, auto genv);
[[nodiscard]] AlVal xan_t18a_slot_rows(auto kacc, auto sv, auto sk, auto rows, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_flag_rows(auto hacc, auto sv, auto sk, auto rows, auto genv, auto racc, auto facc);
[[nodiscard]] AlVal xan_t18a_vc_srec(auto pat, auto sv, auto sk0, auto env, auto st, auto genv);
[[nodiscard]] AlVal xan_t18a_sfields(auto fs, auto sv, auto sk, bool rclosed, auto rows, auto genv, auto facc);

/// Lowercased name of a non-nil symbol, or "" for anything else.
// local
[[nodiscard]] std::string xan_t18a_nm(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return "";
  }
}

/// True for one of the four reserved optional-binding form names.
[[nodiscard]] bool xan_t18a_bform_p(auto x) {
  const auto s = xan_t18a_nm(x);
  return (al_equal(s, "if-some") ||
    al_equal(s, "when-some") ||
    al_equal(s, "if-match") ||
    al_equal(s, "when-match"));
}

/// A bindable variable of a binding form: a name symbol that is not a keyword.
// local
[[nodiscard]] bool xan_t18a_var_p(auto x) {
  return (al_truthy(xan_name_sym_p(x)) && (!al_truthy(xan_t15_kw_p(x))));
}

/// Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
// local
[[nodiscard]] AlVal xan_t18a_find_res(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xan_t18a_find_res(al_tail(stk));
    } else {
      return xan_t18a_find_res(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
    }
  } else if (al_truthy(xan_str_contains_p(xan_t18a_nm(al_head(stk)), "__xt18a_"))) {
    return al_head(stk);
  } else {
    return xan_t18a_find_res(al_tail(stk));
  }
}

/// Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
// local
[[nodiscard]] bool xan_t18a_present_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xan_t18a_present_p(al_tail(stk));
    } else {
      return xan_t18a_present_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto s = xan_t18a_nm(al_head(stk));
    return (al_equal(s, "record") || al_equal(s, ":") || xan_t18a_bform_p(al_head(stk)));
  }())) {
    return true;
  } else {
    return xan_t18a_present_p(al_tail(stk));
  }
}

/// Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
[[nodiscard]] AlVal xan_t18a_desugar(auto forms) {
  const auto rs = xan_t18a_find_res(al_list(forms));
  if (!al_is_null(rs)) {
    return al_cons(nullptr, al_cat("Reserved verifier name is not allowed in source: ", al_str(rs)));
  } else if (!xan_t18a_present_p(al_list(forms))) {
    return al_cons(true, xan_t18a_adt_pass(forms, xan_t18a_variants(forms, AlMap{})));
  } else {
    return xan_let_ok(
      (fs(xan_t18a_dx_list(forms, int64_t{0}, nullptr)))(),
      al_cons(true, xan_t18a_adt_pass(fs, xan_t18a_variants(fs, AlMap{})))
    );
  }
}

/// Rewrite every element of a list at gensym depth `d`.
// local
[[nodiscard]] AlVal xan_t18a_dx_list(auto xs, int64_t d, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(true, xan_append_fast(al_reverse(acc), xs));
  } else {
    return xan_let_ok(
      (e(xan_t18a_dx(al_head(xs), d)))(),
      xan_t18a_dx_list(al_tail(xs), d, al_cons(e, acc))
    );
  }
}

/// Name a definition form binds, or nil.
// local
[[nodiscard]] AlVal xan_t18a_def_name(auto e) {
  if (!al_is_pair(al_tail(e))) {
    return nullptr;
  } else if (al_is_pair(al_head(al_tail(e)))) {
    return al_head(al_head(al_tail(e)));
  } else {
    return al_head(al_tail(e));
  }
}

/// Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
// local
[[nodiscard]] AlVal xan_t18a_dx(auto e, int64_t d) {
  if (!(al_is_pair(e) && al_truthy(xan_proper_list_p(e)))) {
    return al_cons(true, e);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return al_cons(true, e);
  } else if (xan_t18a_bform_p(al_head(e))) {
    return xan_let_ok(
      (lo(xan_t18a_lower_bform(e, d)))(),
      xan_t18a_dx(lo, al_fx_add(d, int64_t{1}))
    );
  } else if ((al_truthy(xan_def_head_p(al_head(e))) || al_eq(al_head(e), al_sym("defmacro"))) &&
    xan_t18a_bform_p(xan_t18a_def_name(e))) {
    return al_cons(nullptr, al_cat("Cannot redefine builtin/special op '", xan_t18a_nm(xan_t18a_def_name(e)), "'"));
  } else if (al_eq(al_head(e), al_sym("match"))) {
    return xan_t18a_dx_match(e, d);
  } else if (al_eq(al_head(e), al_sym("case")) && al_is_pair(al_tail(e))) {
    return xan_let_ok(
      (k(xan_t18a_dx(al_head(al_tail(e)), d)))(cls(xan_t18a_dx_case(al_tail(al_tail(e)), d, nullptr))),
      al_cons(true, al_cons(al_sym("case"), al_cons(k, cls)))
    );
  } else if (al_eq(al_head(e), al_sym("->>"))) {
    const auto bad = xan_t18a_bad_step(al_tail(e));
    if (al_is_null(bad)) {
      return xan_t18a_dx_list(e, d, nullptr);
    } else {
      return al_cons(nullptr, al_cat("Invalid ->> step: ", al_format_sexp(bad)));
    }
  } else {
    return xan_t18a_dx_list(e, d, nullptr);
  }
}

/// `case` clauses: datums verbatim, bodies rewritten.
// local
[[nodiscard]] AlVal xan_t18a_dx_case(auto cls, int64_t d, auto acc) {
  if (!al_is_pair(cls)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xan_proper_list_p(al_head(cls))))) {
    return xan_t18a_dx_case(al_tail(cls), d, al_cons(al_head(cls), acc));
  } else {
    return xan_let_ok(
      (b(xan_t18a_dx_list(al_tail(al_head(cls)), d, nullptr)))(),
      xan_t18a_dx_case(al_tail(cls), d, al_cons(al_cons(al_head(al_head(cls)), b), acc))
    );
  }
}

/// First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
// local
[[nodiscard]] AlVal xan_t18a_bad_step(auto steps) {
  if (!al_is_pair(steps)) {
    return nullptr;
  } else if (xan_t18a_bform_p(al_head(steps)) ||
    (al_is_pair(al_head(steps)) && xan_t18a_bform_p(al_head(al_head(steps))))) {
    return al_head(steps);
  } else {
    return xan_t18a_bad_step(al_tail(steps));
  }
}

/// Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
// local
[[nodiscard]] AlVal xan_t18a_gs(int64_t d, int64_t i) {
  return al_sym(al_cat("__xt18a_g", al_str(d), "_", al_str(i)));
}

/// Validate one binding-list entry `(x e)` or `((x T) e)`.
// local
[[nodiscard]] bool xan_t18a_bind_ok_p(auto b) {
  return (al_is_pair(b) &&
    al_truthy(xan_proper_list_p(b)) &&
    (xan_proper_list_len(b) == int64_t{2}) &&
    (xan_t18a_var_p(al_head(b)) ||
      (al_is_pair(al_head(b)) &&
        al_truthy(xan_proper_list_p(al_head(b))) &&
        (xan_proper_list_len(al_head(b)) == int64_t{2}) &&
        xan_t18a_var_p(al_head(al_head(b))))));
}

/// Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
// local
[[nodiscard]] AlVal xan_t18a_parse_binds(auto b, std::string who) {
  const auto msg = al_cat(who, ": expected (var expr) or ((var expr) ...) with valid variable symbols");
  if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)))) {
    return al_cons(nullptr, msg);
  } else if (al_is_sym(al_head(b))) {
    if (xan_t18a_bind_ok_p(b)) {
      return al_cons(true, al_list(b));
    } else {
      return al_cons(nullptr, msg);
    }
  } else if (al_truthy(xan_list_all_p(
    [=](auto x) -> AlVal {
      return xan_t18a_bind_ok_p(x);
    },
    b
  ))) {
    return al_cons(true, b);
  } else {
    return al_cons(nullptr, msg);
  }
}

/// `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
// local
[[nodiscard]] AlVal xan_t18a_nest(auto gs, auto dflt, auto inner) {
  if (al_is_null(gs)) {
    return inner;
  } else {
    return al_list(
      al_sym("if"),
      al_list(al_sym("null"), al_head(gs)),
      dflt,
      xan_t18a_nest(al_tail(gs), dflt, inner)
    );
  }
}

/// `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`.
// local
[[nodiscard]] AlVal xan_t18a_user_let(auto bs, auto gs, auto body) {
  return al_list(al_sym("let*"), xan_t18a_zip_binds(bs, gs, nullptr), body);
}

/// Pair binders with gensyms: `((lhs1 g1) ...)`.
// local
[[nodiscard]] AlVal xan_t18a_zip_binds(auto bs, auto gs, auto acc) {
  if (al_is_null(bs) || al_is_null(gs)) {
    return al_reverse(acc);
  } else {
    return xan_t18a_zip_binds(
      al_tail(bs),
      al_tail(gs),
      al_cons(al_list(al_head(al_head(bs)), al_head(gs)), acc)
    );
  }
}

/// Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
/// gensym is non-nil only when every earlier one was).
// local
[[nodiscard]] AlVal xan_t18a_lower_some(auto bs, auto then, auto els, int64_t d) {
  const auto gs = xan_t18a_gens(xan_proper_list_len(bs), d, int64_t{0}, nullptr);
  const auto inits = xan_t18a_inits_full(bs, gs, nullptr, nullptr);
  const auto last_g = al_head(al_reverse(gs));
  const auto body = xan_t18a_nest(al_reverse(al_tail(al_reverse(gs))), els, xan_t18a_user_let(bs, gs, then));
  return al_list(
    al_sym("let*"),
    inits,
    al_list(al_sym("if"), al_list(al_sym("null"), last_g), els, body)
  );
}

/// Gensyms g0 .. g(n-1) at depth `d`.
// local
[[nodiscard]] AlVal xan_t18a_gens(int64_t n, int64_t d, int64_t i, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xan_t18a_gens(n, d, al_fx_add(i, int64_t{1}), al_cons(xan_t18a_gs(d, i), acc));
  }
}

/// Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
// local
[[nodiscard]] AlVal xan_t18a_inits_full(auto bs, auto gs, auto pbs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto pgs = xan_t18a_taken(gs, xan_proper_list_len(pbs));
    const auto e = al_head(al_tail(al_head(bs)));
    const auto init = al_if(al_is_null(pbs), [&]() { return e; }, [&]() { return xan_t18a_nest(pgs, nullptr, xan_t18a_user_let(al_reverse(pbs), pgs, e)); });
    return xan_t18a_inits_full(
      al_tail(bs),
      gs,
      al_cons(al_head(bs), pbs),
      al_cons(al_list(al_nth(xan_proper_list_len(pbs), gs), init), acc)
    );
  }
}

/// First `n` elements of a list.
// local
[[nodiscard]] AlVal xan_t18a_taken(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xan_t18a_taken(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// `(progn body ...)` or nil for an empty body.
// local
[[nodiscard]] AlVal xan_t18a_progn(auto body) {
  if (al_is_null(body)) {
    return nullptr;
  } else {
    return al_cons(al_sym("progn"), body);
  }
}

/// Lower one binding form (contract section 5), with the expander's diagnostics.
// local
[[nodiscard]] AlVal xan_t18a_lower_bform(auto e, int64_t d) {
  const auto s = xan_t18a_nm(al_head(e));
  const auto n = xan_proper_list_len(e);
  if (al_equal(s, "if-some")) {
    if (n < int64_t{3}) {
      return al_cons(nullptr, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else if (n > int64_t{4}) {
      return al_cons(nullptr, "if-some: expected at most 1 else expression");
    } else {
      return xan_let_ok(
        (bs(xan_t18a_parse_binds(al_nth(int64_t{1}, e), "if-some")))(),
        al_cons(true, xan_t18a_lower_some(
          bs,
          al_nth(int64_t{2}, e),
          al_if((n == int64_t{4}), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; }),
          d
        ))
      );
    }
  } else if (al_equal(s, "when-some")) {
    if (n < int64_t{2}) {
      return al_cons(nullptr, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else {
      return xan_let_ok(
        (bs(xan_t18a_parse_binds(al_nth(int64_t{1}, e), "when-some")))(),
        al_cons(true, xan_t18a_lower_some(bs, xan_t18a_progn(al_tail(al_tail(e))), nullptr, d))
      );
    }
  } else if (al_equal(s, "if-match")) {
    if ((n < int64_t{4}) || (n > int64_t{5})) {
      return al_cons(nullptr, "if-match: expected (if-match pattern expr then [else])");
    } else {
      return al_cons(true, al_list(
        al_sym("match"),
        al_nth(int64_t{2}, e),
        al_list(al_nth(int64_t{1}, e), al_nth(int64_t{3}, e)),
        al_list(
          al_sym("_"),
          al_if((n == int64_t{5}), [&]() { return al_nth(int64_t{4}, e); }, [&]() { return nullptr; })
        )
      ));
    }
  } else {
    if (n < int64_t{3}) {
      return al_cons(nullptr, "when-match: expected (when-match pattern expr body ...)");
    } else {
      return al_cons(true, al_list(
        al_sym("match"),
        al_nth(int64_t{2}, e),
        al_list(al_nth(int64_t{1}, e), xan_t18a_progn(al_tail(al_tail(al_tail(e))))),
        al_list(al_sym("_"), nullptr)
      ));
    }
  }
}

/// Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
// local
[[nodiscard]] AlVal xan_t18a_pr(auto p, auto ds) {
  return std::vector<AlVal>{true, p, ds};
}

/// Failure result of the pattern rewrite.
// local
[[nodiscard]] AlVal xan_t18a_pbad(std::string msg) {
  return std::vector<AlVal>{nullptr, msg, nullptr};
}

/// The malformed-field diagnostic.
// local
[[nodiscard]] AlVal xan_t18a_bad_field(auto it) {
  return xan_t18a_pbad(al_cat("Match error: malformed record field pattern ", al_format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/// The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
// local
[[nodiscard]] AlVal xan_t18a_tnil_err(auto it, std::string k, std::string nm) {
  return xan_t18a_pbad(al_cat("Match error: record pattern pun ", al_format_sexp(it), " cannot bind ", nm, "; write (", k, " name)"));
}

/// `t` or `nil` (also spelled as symbols), the literals that may never bind.
// local
[[nodiscard]] bool xan_t18a_tnil_p(auto x) {
  return (al_is_null(x) ||
    al_eq(x, true) ||
    al_equal(xan_t18a_nm(x), "t") ||
    al_equal(xan_t18a_nm(x), "nil"));
}

/// Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
// local
[[nodiscard]] AlVal xan_t18a_rec_items(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), nullptr);
  } else if (al_equal(xan_t18a_nm(al_head(xs)), "&open")) {
    if (al_is_null(al_tail(xs))) {
      return al_cons(al_reverse(acc), true);
    } else {
      return nullptr;
    }
  } else {
    return xan_t18a_rec_items(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
// local
[[nodiscard]] AlVal xan_t18a_parse_field(auto it) {
  if (!(al_is_pair(it) && al_truthy(xan_proper_list_p(it)))) {
    return xan_t18a_bad_field(it);
  } else {
    const auto k = al_head(it);
    const auto ks = xan_t18a_nm(k);
    const auto n = xan_proper_list_len(it);
    const auto opt2 = ((n >= int64_t{2}) && al_equal(xan_t18a_nm(al_nth(int64_t{1}, it)), ":opt"));
    if (!al_truthy(xan_t15_kw_p(k))) {
      return xan_t18a_pbad(al_cat("Match error: record pattern key must be a keyword symbol, got ", al_format_sexp(k)));
    } else if (n == int64_t{1}) {
      const auto nm = al_sub(ks, int64_t{1}, al_len(ks));
      if (al_equal(nm, "t") || al_equal(nm, "nil")) {
        return xan_t18a_tnil_err(it, ks, nm);
      } else {
        return std::vector<AlVal>{true, al_list(ks, al_sym("req"), al_sym(nm), nullptr), nullptr};
      }
    } else if ((n == int64_t{2}) && (!al_truthy(opt2))) {
      return std::vector<AlVal>{
        true,
        al_list(ks, al_sym("req"), al_nth(int64_t{1}, it), nullptr),
        nullptr,
      };
    } else if ((n == int64_t{3}) && al_truthy(opt2)) {
      return std::vector<AlVal>{
        true,
        al_list(ks, al_sym("opt"), al_nth(int64_t{2}, it), nullptr),
        nullptr,
      };
    } else if ((n == int64_t{4}) && al_truthy(opt2)) {
      const auto x = al_nth(int64_t{2}, it);
      if (xan_t18a_tnil_p(x)) {
        return xan_t18a_tnil_err(it, ks, (al_is_null(x) ? al_str("nil") : al_str(xan_t18a_nm(x))));
      } else if (al_is_sym(x)) {
        return std::vector<AlVal>{
          true,
          al_list(ks, al_sym("dflt"), x, al_nth(int64_t{3}, it)),
          nullptr,
        };
      } else {
        return xan_t18a_pbad(al_cat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"));
      }
    } else {
      return xan_t18a_bad_field(it);
    }
  }
}

/// A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
/// so the model never compares an unvalidated map value against a literal directly.
// local
[[nodiscard]] AlVal xan_t18a_lit_lower(auto p) {
  if (al_is_str(p)) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), al_sym("str")), p);
  } else if (al_is_int(p)) {
    return al_list(
      al_sym("__xt18a_ty"),
      al_list(
        al_sym("quote"),
        (((p >= xan_fx_min()) && (p <= xan_fx_max())) ? al_sym("i64") : al_sym("int"))
      ),
      p
    );
  } else if (al_is_null(p)) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), nullptr), al_sym("_"));
  } else if (al_eq(p, true)) {
    return al_list(
      al_sym("__xt18a_ty"),
      al_list(al_sym("quote"), al_list(al_sym("quote"), true)),
      al_sym("_")
    );
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym("quote"))) {
    return al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), p), al_sym("_"));
  } else {
    return p;
  }
}

/// Rewrite the fields of one record pattern in written order, threading the arm's default list.
// local
[[nodiscard]] AlVal xan_t18a_rw_fields(auto its, bool inor, auto seen, auto ds, auto acc) {
  if (al_is_null(its)) {
    return std::vector<AlVal>{true, al_reverse(acc), ds};
  } else {
    const auto fr = xan_t18a_parse_field(al_head(its));
    if (al_is_null(al_at_c<0>(fr))) {
      return fr;
    } else {
      const auto f = al_at_c<1>(fr);
      const auto k = al_nth(int64_t{0}, f);
      const auto mode = al_nth(int64_t{1}, f);
      if (al_has(seen, k)) {
        return xan_t18a_pbad(al_cat("Match error: duplicate record pattern key ", k));
      } else if (inor && al_eq(mode, al_sym("dflt"))) {
        return xan_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern");
      } else if (al_eq(mode, al_sym("dflt"))) {
        const auto enc = al_list(
          al_sym("__xt18a_f"),
          al_list(al_sym("quote"), al_list(al_sym(k), al_sym("dflt"), xan_proper_list_len(ds))),
          al_nth(int64_t{2}, f)
        );
        return xan_t18a_rw_fields(
          al_tail(its),
          inor,
          al_put(seen, k, true),
          xan_append_fast(ds, al_list(al_nth(int64_t{3}, f))),
          al_cons(enc, acc)
        );
      } else {
        const auto sr = xan_t18a_rw_pat(al_nth(int64_t{2}, f), inor, ds);
        if (al_is_null(al_at_c<0>(sr))) {
          return sr;
        } else {
          return xan_t18a_rw_fields(
            al_tail(its),
            inor,
            al_put(seen, k, true),
            al_at_c<2>(sr),
            al_cons(al_list(
              al_sym("__xt18a_f"),
              al_list(al_sym("quote"), al_list(al_sym(k), mode, int64_t{0})),
              xan_t18a_lit_lower(al_at_c<1>(sr))
            ), acc)
          );
        }
      }
    }
  }
}

/// Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
/// is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
// local
[[nodiscard]] AlVal xan_t18a_rw_pat(auto p, bool inor, auto ds) {
  const auto hn = al_if((al_is_pair(p) && al_truthy(xan_proper_list_p(p))), [&]() { return xan_t18a_nm(al_head(p)); }, [&]() { return ""; });
  if (al_equal(hn, "")) {
    return xan_t18a_pr(p, ds);
  } else if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "__xan_float")) {
    return xan_t18a_pr(p, ds);
  } else if (al_equal(hn, "record")) {
    const auto ir = xan_t18a_rec_items(al_tail(p), nullptr);
    if (al_is_null(ir)) {
      return xan_t18a_pbad("Match error: &open must end a record pattern");
    } else {
      const auto fr = xan_t18a_rw_fields(al_head(ir), inor, AlMap{}, ds, nullptr);
      if (al_is_null(al_at_c<0>(fr))) {
        return fr;
      } else {
        return xan_t18a_pr(
          al_cons(al_sym("__xt18a_rec"), al_cons(al_list(
            al_sym("quote"),
            al_list((al_truthy(al_tail(ir)) ? al_sym("open") : al_sym("closed")))
          ), al_at_c<1>(fr))),
          al_at_c<2>(fr)
        );
      }
    }
  } else if (al_equal(hn, ":")) {
    if (!(xan_proper_list_len(p) == int64_t{3})) {
      return xan_t18a_pbad(al_cat("Match error: type pattern expects (: pattern type), got ", al_format_sexp(p)));
    } else {
      const auto sr = xan_t18a_rw_pat(al_nth(int64_t{1}, p), inor, ds);
      if (al_is_null(al_at_c<0>(sr))) {
        return sr;
      } else {
        return xan_t18a_pr(
          al_list(
            al_sym("__xt18a_ty"),
            al_list(al_sym("quote"), al_nth(int64_t{2}, p)),
            al_at_c<1>(sr)
          ),
          al_at_c<2>(sr)
        );
      }
    }
  } else {
    const auto ar = xan_t18a_rw_pat_list(al_tail(p), (inor || al_equal(hn, "or")), ds, nullptr);
    if (al_is_null(al_at_c<0>(ar))) {
      return ar;
    } else {
      return xan_t18a_pr(al_cons(al_head(p), al_at_c<1>(ar)), al_at_c<2>(ar));
    }
  }
}

/// Rewrite a list of sub-patterns left to right.
// local
[[nodiscard]] AlVal xan_t18a_rw_pat_list(auto ps, bool inor, auto ds, auto acc) {
  if (al_is_null(ps)) {
    return std::vector<AlVal>{true, al_reverse(acc), ds};
  } else {
    const auto r = xan_t18a_rw_pat(al_head(ps), inor, ds);
    if (al_is_null(al_at_c<0>(r))) {
      return r;
    } else {
      return xan_t18a_rw_pat_list(al_tail(ps), inor, al_at_c<2>(r), al_cons(al_at_c<1>(r), acc));
    }
  }
}

/// Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
// local
[[nodiscard]] AlVal xan_t18a_pat_syms(auto p, auto acc) {
  if (al_is_sym(p) && (!al_is_null(p))) {
    return al_cons(p, acc);
  } else if (!(al_is_pair(p) && al_truthy(xan_proper_list_p(p)))) {
    return acc;
  } else if (al_eq(al_head(p), al_sym("quote"))) {
    return acc;
  } else {
    return xan_t18a_pat_syms_list(al_tail(p), acc);
  }
}

/// xan-t18a-pat-syms over a list.
// local
[[nodiscard]] AlVal xan_t18a_pat_syms_list(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xan_t18a_pat_syms_list(al_tail(ps), xan_t18a_pat_syms(al_head(ps), acc));
  }
}

/// First symbol of an expression (outside quoted data) that is in `names`, or nil.
// local
[[nodiscard]] AlVal xan_t18a_mentions(auto stk, auto names) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_eq(al_head(al_head(stk)), al_sym("quote"))) {
      return xan_t18a_mentions(al_tail(stk), names);
    } else {
      return xan_t18a_mentions(
        al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
        names
      );
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (!(al_eq(al_head(stk), al_sym("_")))) &&
    al_truthy(al_member(al_head(stk), names))) {
    return al_head(stk);
  } else {
    return xan_t18a_mentions(al_tail(stk), names);
  }
}

/// True for a rewritten record or type pattern head.
[[nodiscard]] bool xan_t18a_new_pat_p(auto p) {
  return (al_is_pair(p) &&
    (al_eq(al_head(p), al_sym("__xt18a_rec")) || al_eq(al_head(p), al_sym("__xt18a_ty"))));
}

/// Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
/// rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
// local
[[nodiscard]] AlVal xan_t18a_dx_arm(auto cl, int64_t d) {
  const auto sr = xan_split_match_clause(cl);
  if (al_is_null(al_at_c<0>(sr))) {
    return std::vector<AlVal>{true, cl, nullptr};
  } else {
    const auto pr = xan_t18a_rw_pat(al_at_c<1>(sr), false, nullptr);
    if (al_is_null(al_at_c<0>(pr))) {
      return pr;
    } else {
      const auto ds = al_at_c<2>(pr);
      const auto hit = xan_t18a_mentions(al_list(ds), xan_t18a_pat_syms(al_at_c<1>(pr), nullptr));
      if (!al_is_null(hit)) {
        return xan_t18a_pbad(al_cat("Unmodelled record pattern default: a default names ", al_str(hit), ", a binder of its own arm (a default sees only the scope enclosing the match)"));
      } else {
        return xan_t18a_arm_out(al_at_c<1>(pr), ds, sr, d);
      }
    }
  }
}

/// Rewrite the guard, body and defaults of a clause and assemble it.
// local
[[nodiscard]] AlVal xan_t18a_arm_out(auto pat, auto ds, auto sr, int64_t d) {
  const auto gr = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_t18a_dx(al_at_c<3>(sr), d); }, [&]() { return al_cons(true, true); });
  const auto br = xan_t18a_dx_list(al_at_c<4>(sr), d, nullptr);
  const auto dr = xan_t18a_dx_list(ds, d, nullptr);
  if (al_is_null(al_head(gr))) {
    return std::vector<AlVal>{nullptr, al_tail(gr), nullptr};
  } else if (al_is_null(al_head(br))) {
    return std::vector<AlVal>{nullptr, al_tail(br), nullptr};
  } else if (al_is_null(al_head(dr))) {
    return std::vector<AlVal>{nullptr, al_tail(dr), nullptr};
  } else {
    const auto g = [&]() -> AlVal {
      if (!al_is_null(ds)) {
        return al_list(al_sym("__xt18a_dg"), al_cons(al_sym("__xt18a_ds"), al_tail(dr)), al_tail(gr));
      } else if (al_truthy(al_at_c<2>(sr))) {
        return al_tail(gr);
      } else {
        return nullptr;
      }
    }();
    return std::vector<AlVal>{
      true,
      al_if(al_is_null(g), [&]() { return al_cons(pat, al_tail(br)); }, [&]() { return al_cons(pat, al_cons(al_sym(":when"), al_cons(g, al_tail(br)))); }),
      xan_t18a_new_pat_p(pat),
    };
  }
}

/// Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
/// runtime `Match failure` fallthrough.
// local
[[nodiscard]] AlVal xan_t18a_dx_arms(auto cls, int64_t d, bool typed, auto acc) {
  if (!al_is_pair(cls)) {
    return al_cons(true, al_reverse(al_if(typed, [&]() { return al_cons(al_list(al_sym("__xt18a_end"), nullptr), acc); }, [&]() { return acc; })));
  } else {
    const auto r = xan_t18a_dx_arm(al_head(cls), d);
    if (al_is_null(al_at_c<0>(r))) {
      return al_cons(nullptr, al_at_c<1>(r));
    } else {
      return xan_t18a_dx_arms(
        al_tail(cls),
        d,
        (typed || al_truthy(al_at_c<2>(r))),
        al_cons(al_at_c<1>(r), acc)
      );
    }
  }
}

/// `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
/// by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
// local
[[nodiscard]] AlVal xan_t18a_dx_match(auto e, int64_t d) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, e);
  } else {
    return xan_let_ok(
      (s(xan_t18a_dx(al_head(al_tail(e)), d)))(cls(xan_t18a_dx_arms(al_tail(al_tail(e)), d, false, nullptr))),
      al_cons(true, al_cons(al_sym("match"), al_cons(s, [&]() -> AlVal {
        if (xan_t18a_typed_cls_p(cls)) {
          return xan_list_map(
            [=](auto cl) -> AlVal {
              return xan_t18a_lower_top(cl);
            },
            cls
          );
        } else {
          return cls;
        }
      }())))
    );
  }
}

/// Variant name -> data type name over every `data` declaration of the program (module bodies included).
// local
[[nodiscard]] AlVal xan_t18a_variants(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (!(al_is_pair(al_head(forms)) && al_is_pair(al_tail(al_head(forms))))) {
    return xan_t18a_variants(al_tail(forms), acc);
  } else if (al_equal(xan_t18a_nm(al_head(al_head(forms))), "module")) {
    return xan_t18a_variants(
      al_tail(forms),
      xan_t18a_variants(al_tail(al_tail(al_head(forms))), acc)
    );
  } else if (al_equal(xan_t18a_nm(al_head(al_head(forms))), "data")) {
    const auto dn = al_if(al_is_pair(al_head(al_tail(al_head(forms)))), [&]() { return al_head(al_head(al_tail(al_head(forms)))); }, [&]() { return al_head(al_tail(al_head(forms))); });
    return xan_t18a_variants(
      al_tail(forms),
      xan_t18a_put_variants(al_tail(al_tail(al_head(forms))), dn, acc)
    );
  } else {
    return xan_t18a_variants(al_tail(forms), acc);
  }
}

/// Record the variants of one data declaration.
// local
[[nodiscard]] AlVal xan_t18a_put_variants(auto vs, auto dn, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (al_is_pair(al_head(vs))) {
    return xan_t18a_put_variants(al_tail(vs), dn, al_put(acc, al_head(al_head(vs)), dn));
  } else if (al_is_sym(al_head(vs))) {
    return xan_t18a_put_variants(al_tail(vs), dn, al_put(acc, al_head(vs), dn));
  } else {
    return xan_t18a_put_variants(al_tail(vs), dn, acc);
  }
}

/// Data type of a top-level variant arm pattern, or nil.
// local
[[nodiscard]] AlVal xan_t18a_arm_data(auto pat, auto vars) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_has(vars, pat)) {
    return al_get(vars, pat);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_has(vars, al_head(pat))) {
    return al_get(vars, al_head(pat));
  } else {
    return nullptr;
  }
}

/// Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
// local
[[nodiscard]] bool xan_t18a_adt_typed_p(auto cls, auto vars) {
  const auto ds = xan_t18a_filter(
    [=](auto x) -> AlVal {
      return (!al_is_null(x));
    },
    xan_t18a_map(
      [=](auto cl) -> AlVal {
        if (al_is_pair(cl)) {
          return xan_t18a_arm_data(al_head(cl), vars);
        } else {
          return nullptr;
        }
      },
      cls
    )
  );
  return ((!al_is_null(ds)) &&
    (al_truthy(xan_list_any_p(
        [=](auto cl) -> AlVal {
          return (al_is_pair(cl) && al_is_null(al_head(cl)));
        },
        cls
      )) ||
      al_truthy(xan_list_any_p(
        [=](auto d) -> AlVal {
          return (!(al_eq(d, al_head(ds))));
        },
        ds
      ))));
}

/// Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
/// typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
// local
[[nodiscard]] AlVal xan_t18a_adt_pass(auto e, auto vars) {
  if (!(al_is_pair(e) && al_truthy(xan_proper_list_p(e)))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return e;
  } else if (al_eq(al_head(e), al_sym("match")) && al_is_pair(al_tail(e))) {
    const auto cls = xan_t18a_map(
      [=](auto cl) -> AlVal {
        if (al_is_pair(cl)) {
          return al_cons(al_head(cl), xan_t18a_adt_pass(al_tail(cl), vars));
        } else {
          return cl;
        }
      },
      al_tail(al_tail(e))
    );
    const auto typed = (xan_t18a_typed_cls_p(cls) || xan_t18a_adt_typed_p(cls, vars));
    const auto cls2 = [&]() -> AlVal {
      if (!al_truthy(typed)) {
        return cls;
      } else if (xan_t18a_typed_cls_p(cls)) {
        return cls;
      } else {
        return xan_append_fast(
          xan_t18a_map(
            [=](auto cl) -> AlVal {
              return xan_t18a_lower_top(cl);
            },
            cls
          ),
          al_list(al_list(al_sym("__xt18a_end"), nullptr))
        );
      }
    }();
    return al_cons(al_sym("match"), al_cons(xan_t18a_adt_pass(al_head(al_tail(e)), vars), [&]() -> AlVal {
      if (al_truthy(typed)) {
        return xan_t18a_map(
          [=](auto cl) -> AlVal {
            return xan_t18a_wrap_variant(cl, vars);
          },
          cls2
        );
      } else {
        return cls2;
      }
    }()));
  } else {
    return xan_t18a_map(
      [=](auto x) -> AlVal {
        return xan_t18a_adt_pass(x, vars);
      },
      e
    );
  }
}

/// A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
// local
[[nodiscard]] AlVal xan_t18a_wrap_variant(auto cl, auto vars) {
  const auto d = al_if(al_is_pair(cl), [&]() { return xan_t18a_arm_data(al_head(cl), vars); }, [&]() { return nullptr; });
  if (al_is_null(d)) {
    return cl;
  } else {
    return al_cons(al_list(al_sym("__xt18a_ty"), al_list(al_sym("quote"), d), al_head(cl)), al_tail(cl));
  }
}

/// Untyped map (the pre-pass walks arbitrary source data).
// local
[[nodiscard]] AlVal xan_t18a_map(auto f, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else {
    return al_cons(f(al_head(xs)), xan_t18a_map(f, al_tail(xs)));
  }
}

/// Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
// local
[[nodiscard]] AlVal xan_t18a_lower_top(auto cl) {
  if (al_is_pair(cl) && (!(al_eq(al_head(cl), al_sym("__xt18a_end"))))) {
    return al_cons(xan_t18a_lit_lower(al_head(cl)), al_tail(cl));
  } else {
    return cl;
  }
}

/// Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
/// `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
/// 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
/// `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
[[nodiscard]] AlVal xan_t18a_ty_class(auto ty, auto genv) {
  if (al_is_null(ty)) {
    return al_cons(true, al_sym("nilc"));
  } else if (al_is_sym(ty)) {
    return xan_t18a_ty_class_sym(ty, genv);
  } else if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)))) {
    return xan_t18a_cannot(ty);
  } else {
    return xan_t18a_ty_class_form(ty, genv);
  }
}

/// The fail-closed diagnostic of a type with no model in alien-verify.
// local
[[nodiscard]] AlVal xan_t18a_unmod(auto ty) {
  return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
}

/// The expander's diagnostic for a type with no runtime test.
// local
[[nodiscard]] AlVal xan_t18a_cannot(auto ty) {
  return al_cons(nullptr, al_cat("Match error: type pattern cannot test ", al_format_sexp(ty)));
}

/// Class of a bare type name.
// local
[[nodiscard]] AlVal xan_t18a_ty_class_sym(auto ty, auto genv) {
  const auto s = xan_t18a_nm(ty);
  const auto tctx = xan_ge_tctx(genv);
  const auto tps = al_if(al_is_null(tctx), [&]() { return AlMap{}; }, [&]() { return al_at_c<3>(tctx); });
  const auto pk = xan_packed_vec_kind(s);
  if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return al_cons(true, al_sym("fix"));
  } else if (al_equal(s, "int") || al_equal(s, "integer")) {
    return al_cons(true, al_sym("int"));
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return al_cons(true, al_sym("num"));
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return al_cons(true, al_sym("float"));
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return al_cons(true, al_sym("str"));
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return al_cons(true, al_sym("sym"));
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return al_cons(true, al_sym("bool"));
  } else if (al_equal(s, "any") || al_equal(s, "val")) {
    return al_cons(true, al_sym("any"));
  } else if (al_equal(s, "list")) {
    return al_cons(true, al_sym("list"));
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return al_cons(true, al_sym("vec"));
  } else if (al_equal(s, "map")) {
    return al_cons(true, al_sym("map"));
  } else if (!al_is_null(pk)) {
    return al_cons(true, al_list(al_sym("pk"), al_sym(al_cat(s, "p")), pk));
  } else if (al_truthy(al_member(s, sexp(
    "fn",
    "function",
    "slice",
    "pid",
    "future",
    "strbuf",
    "ext-bytes",
    "mut-bytes",
    "pvec"
  )))) {
    return xan_t18a_unmod(ty);
  } else if ((!al_is_null(tps)) && al_has(tps, ty)) {
    return xan_t18a_cannot(ty);
  } else {
    return xan_t18a_ty_class_named(ty, genv);
  }
}

/// Class of a declared name (struct, data, alias): resolve it through the function's type context.
// local
[[nodiscard]] AlVal xan_t18a_ty_class_named(auto ty, auto genv) {
  if (al_is_null(xan_ge_tctx(genv))) {
    return xan_t18a_cannot(ty);
  } else {
    const auto rr = xan_vc_resolve_local_kind(ty, genv, nullptr, "type pattern");
    if (al_is_null(al_head(rr))) {
      return xan_t18a_cannot(ty);
    } else {
      const auto ex = al_head(al_tail(rr));
      const auto k = al_tail(al_tail(rr));
      if (al_is_pair(k) && al_eq(al_head(k), al_sym("struct")) && al_is_null(al_tail(al_tail(k)))) {
        return al_cons(true, al_if(al_truthy(xan_str_contains_p(xan_t18a_nm(al_head(al_tail(k))), xan_t15_rec_pfx())), [&]() { return al_list(al_sym("rec"), k); }, [&]() { return al_list(al_sym("nom"), k); }));
      } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("data")) && al_is_null(al_tail(al_tail(k)))) {
        return al_cons(true, al_list(al_sym("nom"), k));
      } else if (al_is_pair(k) &&
        (al_eq(al_head(k), al_sym("struct")) || al_eq(al_head(k), al_sym("data")))) {
        return xan_t18a_unmod(ty);
      } else if (al_equal(ex, ty)) {
        return xan_t18a_cannot(ty);
      } else {
        return xan_t18a_alias_class(ty, ex, genv);
      }
    }
  }
}

/// An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
/// tests only the base, so its binder may not carry the refinement).
// local
[[nodiscard]] AlVal xan_t18a_alias_class(auto ty, auto ex, auto genv) {
  if (al_is_pair(ex) && al_eq(al_head(ex), al_sym("__xan_ref"))) {
    return xan_t18a_unmod(ty);
  } else {
    const auto r = xan_t18a_ty_class(ex, genv);
    if (al_truthy(al_head(r))) {
      return r;
    } else {
      return al_cons(nullptr, al_tail(r));
    }
  }
}

/// Class of a compound type form.
// local
[[nodiscard]] AlVal xan_t18a_ty_class_form(auto ty, auto genv) {
  const auto s = xan_t18a_nm(al_head(ty));
  const auto n = xan_proper_list_len(al_tail(ty));
  if (al_equal(s, "quote") &&
    (n == int64_t{1}) &&
    al_truthy(xan_name_sym_p(al_head(al_tail(ty))))) {
    return al_cons(true, al_list(al_sym("symlit"), xan_t18a_nm(al_head(al_tail(ty)))));
  } else if (al_equal(s, "quote") && (n == int64_t{1}) && al_eq(al_head(al_tail(ty)), true)) {
    return al_cons(true, al_list(al_sym("symlit"), "t"));
  } else if (al_equal(s, "?") && (n == int64_t{1})) {
    return xan_let_ok(
      (c(xan_t18a_ty_class(al_head(al_tail(ty)), genv)))(),
      al_cons(true, al_list(al_sym("opt"), c))
    );
  } else if (al_equal(s, "or") && (n >= int64_t{2})) {
    return xan_let_ok(
      (cs(xan_t18a_ty_class_list(al_tail(ty), genv, nullptr)))(),
      al_cons(true, al_cons(al_sym("or"), cs))
    );
  } else if (al_equal(s, "list") && (n == int64_t{1})) {
    return al_cons(true, al_sym("list"));
  } else if ((al_equal(s, "vec") && (n >= int64_t{1})) || al_equal(s, "tuple")) {
    return al_cons(true, al_sym("vec"));
  } else if (al_equal(s, "map") && (n == int64_t{2})) {
    return al_cons(true, al_sym("map"));
  } else if (al_equal(s, "__xan_nom") && (n == int64_t{1})) {
    return xan_t18a_ty_class_named(al_head(al_tail(ty)), genv);
  } else if (al_truthy(al_member(s, sexp("fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref")))) {
    return xan_t18a_unmod(ty);
  } else if (al_truthy(xan_t15_rec_form_p(ty))) {
    return xan_t18a_unmod(ty);
  } else {
    return xan_t18a_ty_class_named(ty, genv);
  }
}

/// Classes of the members of an `or` type.
// local
[[nodiscard]] AlVal xan_t18a_ty_class_list(auto tys, auto genv, auto acc) {
  if (al_is_null(tys)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (c(xan_t18a_ty_class(al_head(tys), genv)))(),
      xan_t18a_ty_class_list(al_tail(tys), genv, al_cons(c, acc))
    );
  }
}

/// Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`?
[[nodiscard]] AlVal xan_t18a_cm(auto c, auto m0) {
  const auto m = al_if(al_truthy(xan_t12_ref_k_p(m0)), [&]() { return xan_t12_ref_k_base(m0); }, [&]() { return m0; });
  if (al_eq(c, al_sym("any"))) {
    return al_sym("yes");
  } else if (al_eq(m, al_sym("any")) ||
    (al_is_pair(m) && al_eq(al_head(m), al_sym("tparam"))) ||
    al_truthy(xan_utd_p(m))) {
    return al_sym("maybe");
  } else if (al_is_pair(c)) {
    return xan_t18a_cm_form(c, m);
  } else {
    return xan_t18a_cm_leaf(c, m);
  }
}

/// xan-t18a-cm for the scalar and container leaf classes.
// local
[[nodiscard]] AlVal xan_t18a_cm_leaf(auto c, auto m) {
  const auto lst = al_or(
    al_eq(m, al_sym("null")),
    [&]() -> AlVal {
      return al_or(
        al_eq(m, al_sym("empty-list")),
        [&]() -> AlVal {
          return al_or(
            xan_list_kind_p(m),
            [&]() -> AlVal {
              return (al_eq(m, al_sym("pair")) || (al_is_pair(m) && al_eq(al_head(m), al_sym("pair"))));
            }
          );
        }
      );
    }
  );
  const auto nilv = (al_eq(m, al_sym("null")) || al_eq(m, al_sym("empty-list")));
  const auto xar_case_k = c;
  if (al_equal(xar_case_k, al_sym("fix"))) {
    if (al_eq(m, al_sym("int"))) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("exint")) || al_eq(m, al_sym("num"))) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    if (al_truthy(xan_int_k_p(m))) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("num"))) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("num"))) {
    if (al_truthy(xan_int_k_p(m)) || al_eq(m, al_sym("num")) || al_eq(m, al_sym("float"))) {
      return al_sym("yes");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("float"))) {
    if (al_eq(m, al_sym("float"))) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("num"))) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    if (al_eq(m, al_sym("str"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_equal(xar_case_k, al_sym("sym"))) {
    if (al_eq(m, al_sym("sym")) || al_truthy(xan_t12_symset_k_p(m))) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("bool"))) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("bool"))) {
    if (al_eq(m, al_sym("bool")) || al_truthy(nilv)) {
      return al_sym("yes");
    } else if (al_truthy(lst) || al_eq(m, al_sym("sym"))) {
      return al_sym("maybe");
    } else if (al_truthy(xan_t12_symset_k_p(m))) {
      if (al_truthy(al_member("t", al_tail(m)))) {
        return al_sym("maybe");
      } else {
        return al_sym("no");
      }
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("nilc"))) {
    if (al_truthy(nilv)) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("bool")) || al_truthy(lst)) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    if (al_truthy(lst)) {
      return al_sym("yes");
    } else if (al_eq(m, al_sym("bool"))) {
      return al_sym("maybe");
    } else if (al_truthy(else_)) {
      return al_sym("no");
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("vec"))) {
    if ((!xan_t18a_rec_kind_p(m)) &&
      (al_truthy(xan_vec_kind_p(m)) ||
        al_truthy(xan_tuple_kind_p(m)) ||
        al_eq(m, al_sym("pvec")) ||
        (al_is_pair(m) &&
          (al_eq(al_head(m), al_sym("pvec")) ||
            al_eq(al_head(m), al_sym("struct")) ||
            al_eq(al_head(m), al_sym("data")))))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_equal(xar_case_k, al_sym("map"))) {
    if (al_eq(m, al_sym("map")) ||
      (al_is_pair(m) && al_eq(al_head(m), al_sym("map"))) ||
      xan_t18a_rec_kind_p(m)) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else {
    return al_sym("maybe");
  }
}

/// True for the struct kind a structural record (Wave-T15 encoding) has.
// local
[[nodiscard]] bool xan_t18a_rec_kind_p(auto m) {
  return (al_is_pair(m) &&
    al_eq(al_head(m), al_sym("struct")) &&
    al_truthy(xan_str_contains_p(xan_t18a_nm(al_head(al_tail(m))), xan_t15_rec_pfx())));
}

/// xan-t18a-cm for compound classes.
// local
[[nodiscard]] AlVal xan_t18a_cm_form(auto c, auto m) {
  const auto hd = al_head(c);
  if (al_eq(hd, al_sym("pk"))) {
    if (al_eq(m, al_nth(int64_t{2}, c))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(hd, al_sym("symlit"))) {
    if (al_truthy(xan_t12_symset_k_p(m))) {
      if (al_truthy(al_member(al_head(al_tail(c)), al_tail(m)))) {
        if (al_is_null(al_tail(al_tail(m)))) {
          return al_sym("yes");
        } else {
          return al_sym("maybe");
        }
      } else {
        return al_sym("no");
      }
    } else if (al_eq(m, al_sym("sym"))) {
      return al_sym("maybe");
    } else if (al_eq(m, al_sym("bool"))) {
      if (al_equal(al_head(al_tail(c)), "t")) {
        return al_sym("maybe");
      } else {
        return al_sym("no");
      }
    } else {
      return al_sym("no");
    }
  } else if (al_eq(hd, al_sym("nom"))) {
    if (al_equal(m, al_head(al_tail(c)))) {
      return al_sym("yes");
    } else if (al_is_pair(m) &&
      (al_eq(al_head(m), al_sym("struct")) || al_eq(al_head(m), al_sym("data")))) {
      return al_sym("no");
    } else if (al_truthy(xan_vec_kind_p(m)) ||
      al_truthy(xan_tuple_kind_p(m)) ||
      al_eq(m, al_sym("pvec")) ||
      (al_is_pair(m) && al_eq(al_head(m), al_sym("pvec")))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(hd, al_sym("rec"))) {
    if (al_equal(m, al_head(al_tail(c)))) {
      return al_sym("yes");
    } else if (xan_t18a_rec_kind_p(m) ||
      al_eq(m, al_sym("map")) ||
      (al_is_pair(m) && al_eq(al_head(m), al_sym("map")))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(hd, al_sym("opt"))) {
    return xan_t18a_cm_or2(xan_t18a_cm(al_sym("nilc"), m), xan_t18a_cm(al_head(al_tail(c)), m));
  } else {
    return xan_t18a_cm_or(al_tail(c), m, al_sym("no"));
  }
}

/// Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are.
// local
[[nodiscard]] AlVal xan_t18a_cm_or2(auto a, auto b) {
  if (al_eq(a, al_sym("yes")) || al_eq(b, al_sym("yes"))) {
    return al_sym("yes");
  } else if (al_eq(a, al_sym("maybe")) || al_eq(b, al_sym("maybe"))) {
    return al_sym("maybe");
  } else {
    return al_sym("no");
  }
}

/// Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no.
// local
[[nodiscard]] AlVal xan_t18a_cm_or(auto cs, auto m, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto r = xan_t18a_cm(al_head(cs), m);
    if (al_eq(r, al_sym("yes"))) {
      return al_sym("yes");
    } else if (al_eq(r, al_sym("maybe"))) {
      return xan_t18a_cm_or(al_tail(cs), m, al_sym("maybe"));
    } else {
      return xan_t18a_cm_or(al_tail(cs), m, acc);
    }
  }
}

/// Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil.
// local
[[nodiscard]] AlVal xan_t18a_nat_kind(auto c) {
  if (al_is_pair(c)) {
    const auto xar_case_k = al_head(c);
    if (al_equal(xar_case_k, al_sym("pk"))) {
      return al_nth(int64_t{2}, c);
    } else if (al_equal(xar_case_k, al_sym("symlit"))) {
      return al_cons(al_sym("symset-inf"), al_list(al_head(al_tail(c))));
    } else if (al_equal(xar_case_k, al_sym("opt"))) {
      const auto k = xan_t18a_nat_kind(al_head(al_tail(c)));
      if (al_is_null(k)) {
        return nullptr;
      } else {
        return xan_make_union_kind(al_list(al_sym("null"), k));
      }
    } else if (al_equal(xar_case_k, al_sym("or"))) {
      const auto ks = xan_list_map(
        [=](auto x) -> AlVal {
          return xan_t18a_nat_kind(x);
        },
        al_tail(c)
      );
      if (al_truthy(al_member(nullptr, ks))) {
        return nullptr;
      } else {
        return xan_make_union_kind(ks);
      }
    } else {
      return nullptr;
    }
  } else {
    const auto xar_case_k = c;
    if (al_equal(xar_case_k, al_sym("fix"))) {
      return al_sym("int");
    } else if (al_equal(xar_case_k, al_sym("int"))) {
      return al_sym("exint");
    } else if (al_equal(xar_case_k, al_sym("num"))) {
      return al_sym("num");
    } else if (al_equal(xar_case_k, al_sym("float"))) {
      return al_sym("float");
    } else if (al_equal(xar_case_k, al_sym("str"))) {
      return al_sym("str");
    } else if (al_equal(xar_case_k, al_sym("sym"))) {
      return al_sym("sym");
    } else if (al_equal(xar_case_k, al_sym("bool"))) {
      return al_sym("bool");
    } else if (al_equal(xar_case_k, al_sym("nilc"))) {
      return al_sym("null");
    } else if (al_equal(xar_case_k, al_sym("list"))) {
      return al_sym("list");
    } else if (al_equal(xar_case_k, al_sym("vec"))) {
      return al_sym("vec");
    } else if (al_equal(xar_case_k, al_sym("map"))) {
      return al_sym("map");
    } else {
      return nullptr;
    }
  }
}

/// Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base.
// local
[[nodiscard]] AlVal xan_t18a_members(auto k) {
  return xan_list_map(
    [=](auto m) -> AlVal {
      if (al_truthy(xan_t12_ref_k_p(m))) {
        return xan_t12_ref_k_base(m);
      } else {
        return m;
      }
    },
    xan_kind_atomic_members(k)
  );
}

/// Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped.
// local
[[nodiscard]] AlVal xan_t18a_base(auto sk0) {
  if (al_truthy(xan_utd_p(sk0))) {
    return al_sym("any");
  } else {
    return xan_make_union_kind(xan_t18a_members(sk0));
  }
}

/// Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`.
// local
[[nodiscard]] AlVal xan_t18a_pred_split(auto op, auto sv, auto k, auto st) {
  const auto sp = xan_vc_split_type_pred_one(op, sv, k, st);
  return xan_let_ok(
    (tp(xan_vc_prune_states(al_head(sp), nullptr)))(fp(xan_vc_prune_states(al_tail(sp), nullptr))),
    al_cons(true, std::vector<AlVal>{tp, fp})
  );
}

/// Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
/// attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
// local
[[nodiscard]] AlVal xan_t18a_fix_split(auto sv, auto st) {
  const auto root = xan_vc_narrow_root_vid(sv, al_at_c<1>(st));
  const auto ar = xan_st_app(
    st,
    "pred:fixnump",
    al_cons(al_sym("pred"), al_sym("fixnump")),
    al_list(root),
    al_sym("bool")
  );
  const auto t_st = xan_st_assert_val_tag_eq(
    xan_st_add_tne(al_tail(ar), al_head(ar), xan_st_false_id()),
    root,
    int64_t{1}
  );
  const auto f_st = xan_st_add_teq(al_tail(ar), al_head(ar), xan_st_false_id());
  return xan_let_ok(
    (tp(xan_vc_prune_states(al_list(t_st), nullptr)))(fp(xan_vc_prune_states(al_list(f_st), nullptr))),
    al_cons(true, std::vector<AlVal>{tp, fp})
  );
}

/// Split one state on identity with a symbol literal (`t` is the canonical true term).
// local
[[nodiscard]] AlVal xan_t18a_eq_split(auto sv, std::string s, auto st) {
  const auto lr = al_if(al_equal(s, "t"), [&]() { return al_cons(xan_st_true_id(), st); }, [&]() { return xan_st_lit(st, al_sym(s), al_sym("sym")); });
  const auto s1 = al_tail(lr);
  return xan_let_ok(
    (tp(xan_vc_prune_states(al_list(xan_st_add_teq(s1, sv, al_head(lr))), nullptr)))(fp(xan_vc_prune_states(al_list(xan_st_add_tne(s1, sv, al_head(lr))), nullptr))),
    al_cons(true, std::vector<AlVal>{tp, fp})
  );
}

/// Split every state of a list by class `c`, accumulating both sides.
// local
[[nodiscard]] AlVal xan_t18a_split_sts(auto c, auto ty, auto sv, auto k, auto sts, auto tacc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{tacc, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_cls_split(c, ty, sv, k, al_head(sts))))(),
      xan_t18a_split_sts(
        c,
        ty,
        sv,
        k,
        al_tail(sts),
        xan_append_fast(tacc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`).
// local
[[nodiscard]] AlVal xan_t18a_split2(auto c1, auto c2, auto ty, auto sv, auto k, auto st) {
  return xan_let_ok(
    (r1(xan_t18a_cls_split(c1, ty, sv, k, st)))(r2(xan_t18a_split_sts(c2, ty, sv, k, al_at_c<1>(r1), nullptr, nullptr))),
    al_cons(true, std::vector<AlVal>{xan_append_fast(al_at_c<0>(r1), al_at_c<0>(r2)), al_at_c<1>(r2)})
  );
}

/// Sequential split over the parts of an `or` class.
// local
[[nodiscard]] AlVal xan_t18a_split_or(auto cs, auto ty, auto sv, auto k, auto sts, auto tacc) {
  if (al_is_null(cs)) {
    return al_cons(true, std::vector<AlVal>{tacc, sts});
  } else {
    return xan_let_ok(
      (r(xan_t18a_split_sts(al_head(cs), ty, sv, k, sts, nullptr, nullptr)))(),
      xan_t18a_split_or(
        al_tail(cs),
        ty,
        sv,
        k,
        al_at_c<1>(r),
        xan_append_fast(tacc, al_at_c<0>(r))
      )
    );
  }
}

/// Runtime split of one state by the exact runtime test of class `c` (contract section 3).
// local
[[nodiscard]] AlVal xan_t18a_cls_split(auto c, auto ty, auto sv, auto k, auto st) {
  if (al_eq(c, al_sym("any"))) {
    return al_cons(true, std::vector<AlVal>{al_list(st), nullptr});
  } else if (al_eq(c, al_sym("fix"))) {
    return xan_t18a_fix_split(sv, st);
  } else if (al_is_pair(c)) {
    const auto xar_case_k = al_head(c);
    if (al_equal(xar_case_k, al_sym("pk"))) {
      return xan_t18a_pred_split(al_nth(int64_t{1}, c), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("symlit"))) {
      return xan_t18a_eq_split(sv, al_head(al_tail(c)), st);
    } else if (al_equal(xar_case_k, al_sym("opt"))) {
      return xan_t18a_split2(al_sym("nilc"), al_head(al_tail(c)), ty, sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("or"))) {
      return xan_t18a_split_or(al_tail(c), ty, sv, k, al_list(st), nullptr);
    } else {
      return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty), " against a value of kind ", al_str(k)));
    }
  } else {
    const auto xar_case_k = c;
    if (al_equal(xar_case_k, al_sym("int"))) {
      return xan_t18a_pred_split(al_sym("numberp"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("float"))) {
      return xan_t18a_pred_split(al_sym("f64p"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("str"))) {
      return xan_t18a_pred_split(al_sym("stringp"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("sym"))) {
      return xan_t18a_pred_split(al_sym("symbolp"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("nilc"))) {
      return xan_t18a_pred_split(al_sym("null"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("vec"))) {
      return xan_t18a_pred_split(al_sym("vecp"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("map"))) {
      return xan_t18a_pred_split(al_sym("mapp"), sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("list"))) {
      return xan_t18a_split2(
        al_sym("nilc"),
        sexp(al_sym("pk"), al_sym("pairp"), al_sym("pair")),
        ty,
        sv,
        k,
        st
      );
    } else if (al_equal(xar_case_k, al_sym("bool"))) {
      return xan_t18a_split2(al_sym("nilc"), sexp(al_sym("symlit"), "t"), ty, sv, k, st);
    } else if (al_equal(xar_case_k, al_sym("num"))) {
      return xan_t18a_split2(al_sym("int"), al_sym("float"), ty, sv, k, st);
    } else {
      return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty)));
    }
  }
}

/// Runtime predicates whose kind-level verdicts can decide a union exactly.
// local
[[nodiscard]] AlVal xan_t18a_preds() {
  return sexp(
    al_sym("numberp"),
    al_sym("stringp"),
    al_sym("f64p"),
    al_sym("symbolp"),
    al_sym("null"),
    al_sym("pairp"),
    al_sym("vecp"),
    al_sym("mapp"),
    al_sym("pvecp"),
    al_sym("i64-vecp"),
    al_sym("i32-vecp"),
    al_sym("u8-vecp"),
    al_sym("f32-vecp"),
    al_sym("f64-vecp"),
    al_sym("pidp"),
    al_sym("slicep"),
    al_sym("strbufp"),
    al_sym("ext-bytes-p"),
    al_sym("mut-bytes-p"),
    al_sym("functionp")
  );
}

/// Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)?
// local
[[nodiscard]] bool xan_t18a_exact_p(auto op, bool pol, auto ms, auto vs) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_eq(al_head(vs), al_sym("maybe"))) {
    return false;
  } else {
    const auto p = xan_pred_kind_match(op, al_head(ms));
    const auto want = (pol ? al_eq(al_head(vs), al_sym("yes")) : al_eq(al_head(vs), al_sym("no")));
    return ((!(al_eq(p, al_sym("maybe")))) &&
      al_eq(al_eq(p, al_sym("yes")), want) &&
      xan_t18a_exact_p(op, pol, al_tail(ms), al_tail(vs)));
  }
}

/// First `(op . pol)` deciding the member verdicts exactly, or nil.
// local
[[nodiscard]] AlVal xan_t18a_find_pred(auto ops, auto ms, auto vs) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (xan_t18a_exact_p(al_head(ops), true, ms, vs)) {
    return al_cons(al_head(ops), true);
  } else if (xan_t18a_exact_p(al_head(ops), false, ms, vs)) {
    return al_cons(al_head(ops), nullptr);
  } else {
    return xan_t18a_find_pred(al_tail(ops), ms, vs);
  }
}

/// Members whose verdict is `yes`.
// local
[[nodiscard]] AlVal xan_t18a_yes_members(auto ms, auto vs, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(vs), al_sym("yes"))) {
    return xan_t18a_yes_members(al_tail(ms), al_tail(vs), al_cons(al_head(ms), acc));
  } else {
    return xan_t18a_yes_members(al_tail(ms), al_tail(vs), acc);
  }
}

/// The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
/// term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
// local
[[nodiscard]] AlVal xan_t18a_narrow(auto sv, auto k, auto st) {
  if (al_eq(k, al_sym("null"))) {
    return std::vector<AlVal>{sv, al_sym("null"), st};
  } else {
    const auto root = xan_vc_narrow_root_vid(sv, al_at_c<1>(st));
    const auto ur = xan_st_app(
      st,
      al_cat("union-narrow:", al_str(k)),
      al_cons(al_sym("union-narrow"), k),
      al_list(root),
      k
    );
    const auto s2 = al_if(al_eq(k, al_sym("int")), [&]() { return xan_st_assume_range(al_tail(ur), al_head(ur), xan_fx_min(), xan_fx_max()); }, [&]() { return al_tail(ur); });
    return std::vector<AlVal>{al_head(ur), k, s2};
  }
}

/// Narrowed binder values for every matched state.
// local
[[nodiscard]] AlVal xan_t18a_narrow_all(auto sv, auto k, auto sts, auto acc) {
  if (al_is_null(sts)) {
    return al_reverse(acc);
  } else {
    return xan_t18a_narrow_all(
      sv,
      k,
      al_tail(sts),
      al_cons(xan_t18a_narrow(sv, k, al_head(sts)), acc)
    );
  }
}

/// Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
/// value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
/// else runs the class's own runtime test and gives the binder the class's natural kind.
[[nodiscard]] AlVal xan_t18a_ty_split(auto c, auto ty, auto sv, auto sk0, auto st) {
  const auto base = xan_t18a_base(sk0);
  const auto ms = xan_t18a_members(base);
  const auto vs = xan_list_map(
    [=](auto m) -> AlVal {
      return xan_t18a_cm(c, m);
    },
    ms
  );
  if (al_truthy(xan_list_all_p(
    [=](auto v) -> AlVal {
      return al_eq(v, al_sym("yes"));
    },
    vs
  ))) {
    return al_cons(true, std::vector<AlVal>{al_list(std::vector<AlVal>{sv, sk0, st}), nullptr});
  } else if (al_truthy(xan_list_all_p(
    [=](auto v) -> AlVal {
      return al_eq(v, al_sym("no"));
    },
    vs
  ))) {
    return al_cons(true, std::vector<AlVal>{nullptr, al_list(st)});
  } else if (al_truthy(xan_list_any_p(
    [=](auto m) -> AlVal {
      return xan_t18a_rec_kind_p(m);
    },
    ms
  ))) {
    return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty), " against a value of kind ", al_str(base), " (structural record member)"));
  } else {
    const auto fp = xan_t18a_find_pred(xan_t18a_preds(), ms, vs);
    if (!al_is_null(fp)) {
      return xan_t18a_ty_split_pred(
        al_head(fp),
        al_truthy(al_tail(fp)),
        sv,
        base,
        xan_make_union_kind(xan_t18a_yes_members(ms, vs, nullptr)),
        st
      );
    } else if (xan_t18a_nominal_members_p(ms, vs)) {
      return xan_t18a_member_split(sv, ms, vs, st);
    } else {
      return xan_t18a_ty_split_cls(c, ty, sv, base, st);
    }
  }
}

/// Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil.
// local
[[nodiscard]] bool xan_t18a_nominal_members_p(auto ms, auto vs) {
  return (al_truthy(xan_list_all_p(
      [=](auto v) -> AlVal {
        return (!(al_eq(v, al_sym("maybe"))));
      },
      vs
    )) &&
    al_truthy(xan_list_all_p(
      [=](auto m) -> AlVal {
        return (al_eq(m, al_sym("null")) ||
          (al_is_pair(m) &&
            (al_eq(al_head(m), al_sym("struct")) || al_eq(al_head(m), al_sym("data"))) &&
            al_is_null(al_tail(al_tail(m))) &&
            (!xan_t18a_rec_kind_p(m))));
      },
      ms
    )));
}

/// Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
/// exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
// local
[[nodiscard]] AlVal xan_t18a_member_split(auto sv, auto ms, auto vs, auto st) {
  const auto root = xan_vc_narrow_root_vid(sv, al_at_c<1>(st));
  const auto ir = xan_st_app(
    st,
    al_cat("t18a-member:", al_format_sexp(ms)),
    al_sym("t18a-member"),
    al_list(root),
    al_sym("int")
  );
  return xan_t18a_member_states(
    sv,
    al_head(ir),
    ms,
    vs,
    int64_t{0},
    al_tail(ir),
    nullptr,
    nullptr
  );
}

/// One state per member: matched members bind the value narrowed to that member, the others fall through.
// local
[[nodiscard]] AlVal xan_t18a_member_states(auto sv, int64_t mid, auto ms, auto vs, int64_t i, auto st, auto macc, auto facc) {
  if (al_is_null(ms)) {
    return xan_let_ok(
      (fp(xan_vc_prune_states(al_reverse(facc), nullptr)))(),
      al_cons(true, std::vector<AlVal>{al_reverse(macc), fp})
    );
  } else {
    const auto si = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(mid), xan_lin_const((int64_t{0} - i))));
    return xan_let_ok(
      (pr(xan_vc_prune_states(al_list(si), nullptr)))(),
      [&]() -> AlVal {
        if (al_is_null(pr)) {
          return xan_t18a_member_states(
            sv,
            mid,
            al_tail(ms),
            al_tail(vs),
            al_fx_add(i, int64_t{1}),
            st,
            macc,
            facc
          );
        } else if (al_eq(al_head(vs), al_sym("yes"))) {
          return xan_t18a_member_states(
            sv,
            mid,
            al_tail(ms),
            al_tail(vs),
            al_fx_add(i, int64_t{1}),
            st,
            al_cons(xan_t18a_narrow(sv, al_head(ms), al_head(pr)), macc),
            facc
          );
        } else {
          return xan_t18a_member_states(
            sv,
            mid,
            al_tail(ms),
            al_tail(vs),
            al_fx_add(i, int64_t{1}),
            st,
            macc,
            al_cons(al_head(pr), facc)
          );
        }
      }()
    );
  }
}

/// Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
/// the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
// local
[[nodiscard]] AlVal xan_t18a_ty_split_pred(auto op, bool pol, auto sv, auto base, auto nk, auto st) {
  return xan_let_ok(
    (r(xan_t18a_pred_split(op, sv, base, st)))(),
    [&]() -> AlVal {
      const auto ms = al_if(pol, [&]() { return al_at_c<0>(r); }, [&]() { return al_at_c<1>(r); });
      const auto fs = al_if(pol, [&]() { return al_at_c<1>(r); }, [&]() { return al_at_c<0>(r); });
      const auto k = al_if(al_truthy(xan_bool_or_opt_bool_p(nk)), [&]() { return xan_utd_kind(nk); }, [&]() { return nk; });
      const auto tags = xan_t18a_no_tags(
        xan_t18a_members(base),
        xan_list_map(
          [=](auto m) -> AlVal {
            return xan_t18a_cm_or_yes(op, pol, m);
          },
          xan_t18a_members(base)
        ),
        nullptr
      );
      return xan_let_ok(
        (fs2(al_if(al_is_null(tags), [&]() { return al_cons(true, fs); }, [&]() { return xan_t18a_tag_split(sv, fs, tags, nullptr); })))(),
        al_cons(true, std::vector<AlVal>{xan_t18a_narrow_all(sv, k, ms, nullptr), fs2})
      );
    }()
  );
}

/// Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it.
// local
[[nodiscard]] AlVal xan_t18a_cm_or_yes(auto op, bool pol, auto m) {
  const auto p = al_eq(xan_pred_kind_match(op, m), al_sym("yes"));
  if (al_eq(p, pol)) {
    return al_sym("yes");
  } else {
    return al_sym("no");
  }
}

/// Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made).
// local
[[nodiscard]] AlVal xan_t18a_no_tags(auto ms, auto vs, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(vs), al_sym("yes"))) {
    return xan_t18a_no_tags(al_tail(ms), al_tail(vs), acc);
  } else {
    const auto tg = xan_kind_disjoint_tag(al_head(ms));
    if (al_is_null(tg)) {
      return nullptr;
    } else if (al_truthy(al_member(tg, acc))) {
      return xan_t18a_no_tags(al_tail(ms), al_tail(vs), acc);
    } else {
      return xan_t18a_no_tags(al_tail(ms), al_tail(vs), al_cons(tg, acc));
    }
  }
}

/// One state per possible runtime tag of the value (a validated union holds one of its members' tags).
// local
[[nodiscard]] AlVal xan_t18a_tag_split(auto sv, auto sts, auto tags, auto acc) {
  if (al_is_null(sts)) {
    return xan_vc_prune_states(al_reverse(acc), nullptr);
  } else {
    const auto root = xan_vc_narrow_root_vid(sv, al_at_c<1>(al_head(sts)));
    return xan_t18a_tag_split(
      sv,
      al_tail(sts),
      tags,
      xan_rev_append(
        xan_list_map(
          [=](auto tg) -> AlVal {
            return xan_st_assert_val_tag_eq(al_head(sts), root, tg);
          },
          tags
        ),
        acc
      )
    );
  }
}

/// Class-test split: the matched side gets the class's natural kind (its runtime test establishes it).
// local
[[nodiscard]] AlVal xan_t18a_ty_split_cls(auto c, auto ty, auto sv, auto base, auto st) {
  const auto nk = xan_t18a_nat_kind(c);
  if (al_is_null(nk)) {
    return al_cons(nullptr, al_cat("Unmodelled type pattern ", al_format_sexp(ty), " against a value of kind ", al_str(base)));
  } else {
    return xan_let_ok(
      (r(xan_t18a_cls_split(c, ty, sv, base, st)))(),
      al_cons(true, std::vector<AlVal>{
        xan_t18a_same_int(
          sv,
          base,
          xan_t18a_narrow_all(sv, nk, al_at_c<0>(r), nullptr),
          nullptr
        ),
        al_at_c<1>(r),
      })
    );
  }
}

/// A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does.
// local
[[nodiscard]] AlVal xan_t18a_same_int(auto sv, auto base, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_reverse(acc);
  } else if (al_eq(al_at_c<1>(al_head(brs)), al_sym("int")) && al_truthy(xan_int_k_p(base))) {
    const auto b = al_head(brs);
    return xan_t18a_same_int(
      sv,
      base,
      al_tail(brs),
      al_cons(std::vector<AlVal>{
        al_at_c<0>(b),
        al_sym("int"),
        xan_st_add_eq_int(
          al_at_c<2>(b),
          xan_lin_add(xan_lin_var(al_at_c<0>(b)), xan_lin_var_c(sv, int64_t{-1}))
        ),
      }, acc)
    );
  } else {
    return xan_t18a_same_int(sv, base, al_tail(brs), al_cons(al_head(brs), acc));
  }
}

/// Value kind of a map kind (`any` for a bare `map`).
// local
[[nodiscard]] AlVal xan_t18a_map_vk(auto k) {
  if (al_is_pair(k) && al_eq(al_head(k), al_sym("map")) && al_is_pair(al_tail(k))) {
    return al_tail(al_tail(k));
  } else {
    return al_sym("any");
  }
}

/// True for a bare or parameterized map kind.
// local
[[nodiscard]] bool xan_t18a_map_k_p(auto k) {
  return (al_eq(k, al_sym("map")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("map"))));
}

/// Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
/// that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
// local
[[nodiscard]] AlVal xan_t18a_map_view(auto sv, auto sk0, auto st) {
  const auto base = xan_t18a_base(sk0);
  const auto ms = xan_t18a_members(base);
  const auto maps = xan_t18a_filter(
    [=](auto m) -> AlVal {
      return xan_t18a_map_k_p(m);
    },
    ms
  );
  const auto anyp = xan_list_any_p(
    [=](auto m) -> AlVal {
      return xan_t18a_opaque_p(m);
    },
    ms
  );
  if (xan_t18a_map_k_p(base)) {
    return al_cons(true, std::vector<AlVal>{al_list(std::vector<AlVal>{sv, xan_t18a_map_vk(base), st}), nullptr});
  } else if (al_truthy(xan_list_any_p(
    [=](auto m) -> AlVal {
      return xan_t18a_rec_kind_p(m);
    },
    ms
  ))) {
    return al_cons(nullptr, al_cat("Unmodelled record pattern on a structural record value of kind ", al_str(base), " (alien-verify models record patterns over map values)"));
  } else if (al_is_null(maps) && (!al_truthy(anyp))) {
    return al_cons(true, std::vector<AlVal>{nullptr, al_list(st)});
  } else {
    const auto mk = al_if(((!al_truthy(anyp)) && al_is_null(al_tail(maps))), [&]() { return al_head(maps); }, [&]() { return al_sym("map"); });
    return xan_let_ok(
      (r(xan_t18a_pred_split(al_sym("mapp"), sv, base, st)))(),
      al_cons(true, std::vector<AlVal>{
        xan_list_map(
          [=](auto b) -> AlVal {
            return std::vector<AlVal>{al_at_c<0>(b), xan_t18a_map_vk(mk), al_at_c<2>(b)};
          },
          xan_t18a_narrow_all(sv, mk, al_at_c<0>(r), nullptr)
        ),
        al_at_c<1>(r),
      })
    );
  }
}

/// Keep the elements satisfying `pred`.
// local
[[nodiscard]] AlVal xan_t18a_filter(auto pred, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(pred(al_head(xs)))) {
    return al_cons(al_head(xs), xan_t18a_filter(pred, al_tail(xs)));
  } else {
    return xan_t18a_filter(pred, al_tail(xs));
  }
}

/// A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind).
// local
[[nodiscard]] bool xan_t18a_opaque_p(auto m) {
  return (al_eq(m, al_sym("any")) ||
    (al_is_pair(m) && al_eq(al_head(m), al_sym("tparam"))) ||
    al_truthy(xan_utd_p(m)));
}

/// Match a sub-pattern against one value on one state (field values are never trusted invariant carriers).
// local
[[nodiscard]] AlVal xan_t18a_sub(auto p, auto vid, auto k, auto env, auto st, auto genv) {
  return xan_vc_match_arm_sts(
    p,
    vid,
    k,
    env,
    al_list(st),
    genv,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Pending defaults of an arm, in written order, under a reserved environment key.
// local
[[nodiscard]] AlVal xan_t18a_pend_key() {
  return al_sym("__xt18a_pend");
}

/// Rows `(vec env st present-count)` from matched `(env . st)` pairs.
// local
[[nodiscard]] AlVal xan_t18a_rows(auto ests, int64_t cnt, auto acc) {
  if (al_is_null(ests)) {
    return acc;
  } else {
    return xan_t18a_rows(
      al_tail(ests),
      cnt,
      al_cons(std::vector<AlVal>{al_head(al_head(ests)), al_tail(al_head(ests)), cnt}, acc)
    );
  }
}

/// One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
/// field's mode. Returns `(cons t (vec rows fall-states))`.
// local
[[nodiscard]] AlVal xan_t18a_field_row(auto k, auto mode, int64_t idx, auto sub, auto mid, auto vk, auto row, auto genv) {
  const auto env = al_at_c<0>(row);
  const auto cnt = al_at_c<2>(row);
  const auto kr = xan_st_lit(al_at_c<1>(row), k, al_sym("sym"));
  const auto hr = xan_st_app(
    al_tail(kr),
    "map-has",
    al_sym("map-has"),
    al_list(mid, al_head(kr)),
    al_sym("bool")
  );
  const auto vr = xan_st_app(
    al_tail(hr),
    "t18a-map-get",
    al_sym("t18a-map-get"),
    al_list(mid, al_head(kr)),
    vk
  );
  const auto s0 = al_tail(vr);
  const auto uk = xan_utd_kind(vk);
  return xan_let_ok(
    (ps(
      xan_vc_prune_states(
        al_list(xan_st_add_tne(s0, al_head(hr), xan_st_false_id())),
        nullptr
      )
    ))(as(
      xan_vc_prune_states(
        al_list(xan_st_add_teq(s0, al_head(hr), xan_st_false_id())),
        nullptr
      )
    )),
    [&]() -> AlVal {
      if (al_eq(mode, al_sym("dflt"))) {
        return al_cons(true, std::vector<AlVal>{
          xan_append_fast(
            xan_list_map(
              [=](auto s) -> AlVal {
                return std::vector<AlVal>{
                  al_if(al_eq(sub, al_sym("_")), [&]() { return env; }, [&]() { return al_put(env, sub, al_cons(al_head(vr), uk)); }),
                  s,
                  al_fx_add(cnt, int64_t{1}),
                };
              },
              ps
            ),
            xan_list_map(
              [=](auto s) -> AlVal {
                return std::vector<AlVal>{
                  al_put(env, xan_t18a_pend_key(), xan_append_fast(
                    al_map_get_or(env, xan_t18a_pend_key(), nullptr),
                    al_list(al_cons(sub, idx))
                  )),
                  s,
                  cnt,
                };
              },
              as
            )
          ),
          nullptr,
        });
      } else {
        return xan_t18a_field_sub(mode, sub, al_head(vr), uk, env, cnt, ps, as, genv);
      }
    }()
  );
}

/// Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
/// against nil, an absent required key falls through.
// local
[[nodiscard]] AlVal xan_t18a_field_sub(auto mode, auto sub, auto vid, auto uk, auto env, int64_t cnt, auto ps, auto as, auto genv) {
  return xan_let_ok(
    (pr(al_if(al_is_null(ps), [&]() { return al_cons(true, std::vector<AlVal>{nullptr, nullptr}); }, [&]() { return xan_t18a_sub(sub, vid, uk, env, al_head(ps), genv); })))(ar(al_if((al_is_null(as) || al_eq(mode, al_sym("req"))), [&]() { return al_cons(true, std::vector<AlVal>{nullptr, nullptr}); }, [&]() { return xan_t18a_sub(sub, xan_st_false_id(), al_sym("null"), env, al_head(as), genv); }))),
    al_cons(true, std::vector<AlVal>{
      xan_t18a_rows(
        al_at_c<0>(ar),
        cnt,
        xan_t18a_rows(al_at_c<0>(pr), al_fx_add(cnt, int64_t{1}), nullptr)
      ),
      xan_append_fast(
        al_at_c<1>(pr),
        xan_append_fast(
          al_at_c<1>(ar),
          al_if(al_eq(mode, al_sym("req")), [&]() { return as; }, [&]() { return nullptr; })
        )
      ),
    })
  );
}

/// Apply one field to every row.
// local
[[nodiscard]] AlVal xan_t18a_field_rows(auto f, auto mid, auto vk, auto rows, auto genv, auto racc, auto facc) {
  if (al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    const auto spec = al_head(al_tail(al_head(al_tail(f))));
    return xan_let_ok(
      (r(
        xan_t18a_field_row(
          al_nth(int64_t{0}, spec),
          al_nth(int64_t{1}, spec),
          al_nth(int64_t{2}, spec),
          al_nth(int64_t{2}, f),
          mid,
          vk,
          al_head(rows),
          genv
        )
      ))(),
      xan_t18a_field_rows(
        f,
        mid,
        vk,
        al_tail(rows),
        genv,
        xan_append_fast(racc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Apply the fields in written order (a nested record's probes run only on rows where its parent field matched).
// local
[[nodiscard]] AlVal xan_t18a_fields(auto fs, auto mid, auto vk, auto rows, auto genv, auto facc) {
  if (al_is_null(fs) || al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{rows, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_field_rows(al_head(fs), mid, vk, rows, genv, nullptr, nullptr)))(),
      xan_t18a_fields(
        al_tail(fs),
        mid,
        vk,
        al_at_c<0>(r),
        genv,
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
/// recorded as not false): a sound lower bound on the map's length.
// local
[[nodiscard]] AlVal xan_t18a_known_keys(auto mid, auto st) {
  return xan_proper_list_len(xan_t18a_known_loop(mid, al_at_c<1>(st), al_at_c<5>(st), nullptr));
}

/// Loop of xan-t18a-known-keys over the term-disequality hypotheses.
// local
[[nodiscard]] AlVal xan_t18a_known_loop(auto mid, auto terms, auto tnes, auto acc) {
  if (al_is_null(tnes)) {
    return acc;
  } else {
    const auto p = al_head(tnes);
    const auto hid = [&]() -> AlVal {
      if (al_tail(p) == xan_st_false_id()) {
        return al_head(p);
      } else if (al_head(p) == xan_st_false_id()) {
        return al_tail(p);
      } else {
        return int64_t{-1};
      }
    }();
    const auto d = al_if(al_has(terms, hid), [&]() { return al_get(terms, hid); }, [&]() { return nullptr; });
    const auto kid = [&]() -> AlVal {
      if ((!al_is_null(d)) &&
        al_eq(al_at_c<0>(d), al_sym("app")) &&
        al_eq(al_at_c<1>(d), al_sym("map-has")) &&
        al_is_pair(al_at_c<2>(d)) &&
        (al_head(al_at_c<2>(d)) == mid) &&
        al_is_pair(al_tail(al_at_c<2>(d))) &&
        xan_t18a_lit_sym_term_p(al_head(al_tail(al_at_c<2>(d))), terms)) {
        return al_head(al_tail(al_at_c<2>(d)));
      } else {
        return nullptr;
      }
    }();
    return xan_t18a_known_loop(
      mid,
      terms,
      al_tail(tnes),
      al_if((al_is_null(kid) || al_truthy(al_member(kid, acc))), [&]() { return acc; }, [&]() { return al_cons(kid, acc); })
    );
  }
}

/// True for a hash-consed symbol literal term (distinct ids are distinct symbols).
// local
[[nodiscard]] bool xan_t18a_lit_sym_term_p(auto tid, auto terms) {
  const auto d = al_if(al_has(terms, tid), [&]() { return al_get(terms, tid); }, [&]() { return nullptr; });
  return ((!al_is_null(d)) &&
    al_eq(al_at_c<0>(d), al_sym("app")) &&
    al_is_pair(al_at_c<1>(d)) &&
    al_eq(al_head(al_at_c<1>(d)), al_sym("lit")) &&
    al_is_sym(al_tail(al_at_c<1>(d))) &&
    (!al_is_null(al_tail(al_at_c<1>(d)))) &&
    al_eq(al_at_c<3>(d), al_sym("sym")));
}

/// Closed record: the map's length equals the number of listed keys present on the row (and is at least the
/// number of distinct keys the path already proves present).
// local
[[nodiscard]] AlVal xan_t18a_closed_rows(auto mid, auto rows, auto macc, auto facc) {
  if (al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{macc, facc});
  } else {
    const auto row = al_head(rows);
    const auto cnt = al_at_c<2>(row);
    const auto lr = xan_st_app(
      al_at_c<1>(row),
      "t18a-map-len",
      al_sym("t18a-map-len"),
      al_list(mid),
      al_sym("int")
    );
    const auto lid = al_head(lr);
    const auto s1 = xan_st_add_le(
      al_tail(lr),
      xan_lin_add(
        xan_lin_var_c(lid, int64_t{-1}),
        xan_lin_const(xan_t18a_known_keys(mid, al_tail(lr)))
      )
    );
    return xan_let_ok(
      (mp(
        xan_vc_prune_states(
          al_list(xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((int64_t{0} - cnt))))),
          nullptr
        )
      ))(fp(
        xan_vc_prune_states(
          al_list(
            xan_st_add_le(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((int64_t{1} - cnt)))),
            xan_st_add_le(
              s1,
              xan_lin_add(xan_lin_var_c(lid, int64_t{-1}), xan_lin_const((cnt + int64_t{1})))
            )
          ),
          nullptr
        )
      )),
      xan_t18a_closed_rows(
        mid,
        al_tail(rows),
        xan_append_fast(
          macc,
          xan_list_map(
            [=](auto s) -> AlVal {
              return al_cons(al_at_c<0>(row), s);
            },
            mp
          )
        ),
        xan_append_fast(facc, fp)
      )
    );
  }
}

/// A record pattern on one map view.
// local
[[nodiscard]] AlVal xan_t18a_rec_row(auto closed, auto fs, auto mv, auto env, auto genv) {
  return xan_let_ok(
    (r(
      xan_t18a_fields(
        fs,
        al_at_c<0>(mv),
        al_at_c<1>(mv),
        al_list(std::vector<AlVal>{env, al_at_c<2>(mv), int64_t{0}}),
        genv,
        nullptr
      )
    ))(),
    [&]() -> AlVal {
      if (al_truthy(closed)) {
        return xan_let_ok(
          (c(xan_t18a_closed_rows(al_at_c<0>(mv), al_at_c<0>(r), nullptr, nullptr)))(),
          al_cons(true, std::vector<AlVal>{al_at_c<0>(c), xan_append_fast(al_at_c<1>(r), al_at_c<1>(c))})
        );
      } else {
        return al_cons(true, std::vector<AlVal>{
          xan_list_map(
            [=](auto row) -> AlVal {
              return al_cons(al_at_c<0>(row), al_at_c<1>(row));
            },
            al_at_c<0>(r)
          ),
          al_at_c<1>(r),
        });
      }
    }()
  );
}

/// A record pattern on every map view.
// local
[[nodiscard]] AlVal xan_t18a_rec_views(auto closed, auto fs, auto mvs, auto env, auto genv, auto macc, auto facc) {
  if (al_is_null(mvs)) {
    return al_cons(true, std::vector<AlVal>{macc, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_rec_row(closed, fs, al_head(mvs), env, genv)))(),
      xan_t18a_rec_views(
        closed,
        fs,
        al_tail(mvs),
        env,
        genv,
        xan_append_fast(macc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker).
[[nodiscard]] bool xan_t18a_pat_p(auto pat) {
  return (al_eq(pat, al_sym("__xt18a_end")) ||
    xan_t18a_new_pat_p(pat) ||
    (al_is_pair(pat) && al_eq(al_head(pat), al_sym("__xt18a_srec"))));
}

/// Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat.
[[nodiscard]] AlVal xan_t18a_vc_match_pat(auto pat, auto sv, auto sk0, auto env, auto st, auto genv, auto trust_inv) {
  if (al_eq(pat, al_sym("__xt18a_end"))) {
    return al_cons(nullptr, "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")");
  } else if (al_eq(al_head(pat), al_sym("__xt18a_ty"))) {
    const auto ty = al_head(al_tail(al_head(al_tail(pat))));
    return xan_let_ok(
      (c(xan_t18a_ty_class(ty, genv)))(cs(xan_t18a_bool_cases(sv, sk0, st)), sp(xan_t18a_ty_split_sts(c, ty, sv, sk0, cs, nullptr, nullptr))),
      xan_t18a_ty_subs(
        al_nth(int64_t{2}, pat),
        al_at_c<0>(sp),
        env,
        genv,
        trust_inv,
        nullptr,
        al_at_c<1>(sp)
      )
    );
  } else if (al_eq(al_head(pat), al_sym("__xt18a_srec"))) {
    return xan_t18a_vc_srec(pat, sv, sk0, env, st, genv);
  } else {
    return xan_let_ok(
      (mv(xan_t18a_map_view(sv, sk0, st)))(r(
        xan_t18a_rec_views(
          al_eq(al_head(al_head(al_tail(al_head(al_tail(pat))))), al_sym("closed")),
          al_tail(al_tail(pat)),
          al_at_c<0>(mv),
          env,
          genv,
          nullptr,
          nullptr
        )
      )),
      al_cons(true, std::vector<AlVal>{al_at_c<0>(r), xan_append_fast(al_at_c<1>(mv), al_at_c<1>(r))})
    );
  }
}

/// Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`.
// local
[[nodiscard]] AlVal xan_t18a_ty_split_sts(auto c, auto ty, auto sv, auto sk0, auto sts, auto macc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{macc, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_ty_split(c, ty, sv, sk0, al_head(sts))))(),
      xan_t18a_ty_split_sts(
        c,
        ty,
        sv,
        sk0,
        al_tail(sts),
        xan_append_fast(macc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
/// `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
/// disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
// local
[[nodiscard]] AlVal xan_t18a_bool_cases(auto sv, auto sk0, auto st) {
  const auto ms = al_if(al_truthy(xan_utd_p(sk0)), [&]() { return nullptr; }, [&]() { return xan_t18a_members(xan_t18a_base(sk0)); });
  if (!(al_truthy(al_member(al_sym("bool"), ms)))) {
    return al_cons(true, al_list(st));
  } else {
    const auto root = xan_vc_narrow_root_vid(sv, al_at_c<1>(st));
    const auto others = xan_t18a_filter(
      [=](auto m) -> AlVal {
        return (!(al_eq(m, al_sym("bool"))));
      },
      ms
    );
    const auto tags = xan_t18a_no_tags(
      others,
      xan_list_map(
        [=]([[maybe_unused]] auto m) -> AlVal {
          return al_sym("no");
        },
        others
      ),
      nullptr
    );
    const auto rest = xan_t18a_bool_ne(sv, root, st);
    const auto rs = [&]() -> AlVal {
      if (al_is_null(others)) {
        return nullptr;
      } else if (al_is_null(tags)) {
        return al_list(rest);
      } else {
        return xan_list_map(
          [=](auto tg) -> AlVal {
            return xan_st_assert_val_tag_eq(rest, root, tg);
          },
          tags
        );
      }
    }();
    return xan_vc_prune_states(
      al_cons(xan_t18a_bool_is(sv, root, xan_st_true_id(), int64_t{3}, st), al_cons(xan_t18a_bool_is(sv, root, xan_st_false_id(), int64_t{14}, st), rs)),
      nullptr
    );
  }
}

/// State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`.
// local
[[nodiscard]] AlVal xan_t18a_bool_is(auto sv, auto root, int64_t b, int64_t tag, auto st) {
  return xan_st_assert_val_tag_eq(xan_st_add_teq(xan_st_add_teq(st, sv, b), root, b), root, tag);
}

/// State where the scrutinee is neither `t` nor `nil`.
// local
[[nodiscard]] AlVal xan_t18a_bool_ne(auto sv, auto root, auto st) {
  const auto s1 = xan_st_add_tne(xan_st_add_tne(st, sv, xan_st_true_id()), sv, xan_st_false_id());
  return xan_st_add_tne(xan_st_add_tne(s1, root, xan_st_true_id()), root, xan_st_false_id());
}

/// The inner pattern of a type pattern on every narrowed value.
/// A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
// local
[[nodiscard]] AlVal xan_t18a_ty_subs(auto p, auto brs, auto env, auto genv, auto trust_inv, auto macc, auto facc) {
  if (al_is_null(brs)) {
    return al_cons(true, std::vector<AlVal>{macc, facc});
  } else {
    const auto b = al_head(brs);
    const auto k = al_at_c<1>(b);
    const auto adt = (al_is_pair(k) && al_eq(al_head(k), al_sym("data")));
    return xan_let_ok(
      (sts(al_if(al_truthy(adt), [&]() { return xan_vc_expand_adt_sts(al_at_c<0>(b), k, al_list(al_at_c<2>(b)), genv, nullptr); }, [&]() { return al_cons(true, al_list(al_at_c<2>(b))); })))(r(
        xan_vc_match_arm_sts(
          p,
          al_at_c<0>(b),
          k,
          env,
          sts,
          genv,
          nullptr,
          al_and(trust_inv, [&]() -> AlVal { return (!al_truthy(xan_utd_p(k))); }),
          nullptr,
          nullptr
        )
      )),
      xan_t18a_ty_subs(
        p,
        al_tail(brs),
        env,
        genv,
        trust_inv,
        xan_append_fast(macc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
[[nodiscard]] bool xan_t18a_dg_p(auto g) {
  return (al_is_pair(g) &&
    al_eq(al_head(g), al_sym("__xt18a_dg")) &&
    al_is_pair(al_tail(g)) &&
    al_is_pair(al_head(al_tail(g))) &&
    al_eq(al_head(al_head(al_tail(g))), al_sym("__xt18a_ds")));
}

/// True when a clause guard is a real `:when` guard (not only the carrier of defaults).
[[nodiscard]] bool xan_t18a_real_guard_p(auto hasg, auto g) {
  return (al_truthy(hasg) && (!(xan_t18a_dg_p(g) && al_eq(al_nth(int64_t{2}, g), true))));
}

/// Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
/// evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
[[nodiscard]] AlVal xan_t18a_guard_ests(auto hasg, auto guard, auto ests, auto env, auto genv) {
  if (xan_t18a_dg_p(guard)) {
    return xan_let_ok(
      (e2(xan_t18a_run_dflts(ests, al_tail(al_head(al_tail(guard))), env, genv, nullptr)))(),
      al_if(al_eq(al_nth(int64_t{2}, guard), true), [&]() { return al_cons(true, al_cons(e2, nullptr)); }, [&]() { return xan_vc_eval_guard_ests(al_nth(int64_t{2}, guard), e2, genv, nullptr, nullptr); })
    );
  } else if (al_truthy(xan_list_any_p(
    [=](auto es) -> AlVal {
      return al_has(al_head(es), xan_t18a_pend_key());
    },
    ests
  ))) {
    return al_cons(nullptr, "Internal verifier error: record pattern defaults without their carrier guard");
  } else if (al_truthy(hasg)) {
    return xan_vc_eval_guard_ests(guard, ests, genv, nullptr, nullptr);
  } else {
    return al_cons(true, al_cons(ests, nullptr));
  }
}

/// Run the pending defaults of every matched state.
// local
[[nodiscard]] AlVal xan_t18a_run_dflts(auto ests, auto ds, auto env, auto genv, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, acc);
  } else {
    const auto es = al_head(ests);
    const auto pend = al_map_get_or(al_head(es), xan_t18a_pend_key(), nullptr);
    return xan_let_ok(
      (r(
        xan_t18a_run_pend(
          pend,
          ds,
          env,
          al_list(al_cons(al_del(al_head(es), xan_t18a_pend_key()), al_tail(es))),
          genv
        )
      ))(),
      al_if((al_fx_add(xan_proper_list_len(acc), xan_proper_list_len(r)) > int64_t{128}), [&]() { return al_cons(nullptr, "Verification failed: branch limit (128) exceeded"); }, [&]() { return xan_t18a_run_dflts(al_tail(ests), ds, env, genv, xan_append_fast(acc, r)); })
    );
  }
}

/// Evaluate pending defaults `(binder . index)` in order on every state, binding each result.
// local
[[nodiscard]] AlVal xan_t18a_run_pend(auto pend, auto ds, auto env, auto ests, auto genv) {
  if (al_is_null(pend)) {
    return al_cons(true, ests);
  } else {
    return xan_let_ok(
      (r(
        xan_t18a_eval_dflt(
          al_head(al_head(pend)),
          al_nth(al_tail(al_head(pend)), ds),
          env,
          ests,
          genv,
          nullptr
        )
      ))(),
      xan_t18a_run_pend(al_tail(pend), ds, env, r, genv)
    );
  }
}

/// One default on every state: evaluated with the enclosing environment, bound into the arm's environment.
// local
[[nodiscard]] AlVal xan_t18a_eval_dflt(auto b, auto d, auto env, auto ests, auto genv, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, acc);
  } else {
    const auto es = al_head(ests);
    return xan_let_ok(
      (brs(xan_vc_eval(d, env, al_tail(es), genv, nullptr)))(),
      xan_t18a_eval_dflt(
        b,
        d,
        env,
        al_tail(ests),
        genv,
        xan_append_fast(
          acc,
          xan_list_map(
            [=](auto br) -> AlVal {
              return al_cons(al_if(al_eq(b, al_sym("_")), [&]() { return al_head(es); }, [&]() { return al_put(al_head(es), b, al_cons(al_at_c<0>(br), al_at_c<1>(br))); }), al_at_c<2>(br));
            },
            brs
          )
        )
      )
    );
  }
}

/// A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker).
[[nodiscard]] bool xan_t18a_typed_cls_p(auto cls) {
  return (al_is_pair(cls) &&
    al_truthy(xan_list_any_p(
      [=](auto cl) -> AlVal {
        return (al_is_pair(cl) && al_eq(al_head(cl), al_sym("__xt18a_end")));
      },
      cls
    )));
}

/// Pattern heads the audit walks as structure: record, field and type encodings.
[[nodiscard]] bool xan_t18a_pat_head_p(auto hd) {
  return (al_eq(hd, al_sym("__xt18a_rec")) ||
    al_eq(hd, al_sym("__xt18a_f")) ||
    al_eq(hd, al_sym("__xt18a_ty")) ||
    al_eq(hd, al_sym("__xt18a_srec")) ||
    al_eq(hd, al_sym("__xt18a_sf")));
}

/// Expression heads of the synthetic default carrier.
[[nodiscard]] bool xan_t18a_expr_head_p(auto hd) {
  return (al_eq(hd, al_sym("__xt18a_dg")) || al_eq(hd, al_sym("__xt18a_ds")));
}

/// True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
/// fallthrough-marker patterns only.
[[nodiscard]] bool xan_t18a_t15_arms_p(auto cls) {
  return al_truthy(xan_list_all_p(
    [=](auto cl) -> AlVal {
      return al_and(
        al_is_pair(cl),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto p = al_head(cl);
            return (al_eq(p, al_sym("_")) || al_eq(p, al_sym("__xt18a_end")) || xan_t18a_new_pat_p(p));
          }();
        }
      );
    },
    cls
  ));
}

/// Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
/// declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
[[nodiscard]] AlVal xan_t18a_t15_match(auto e, auto sr, auto wenv, auto want) {
  const auto rc = al_at_c<1>(wenv);
  const auto cls = xan_list_map(
    [=](auto cl) -> AlVal {
      return al_cons(xan_t18a_t15_pat(al_head(cl), al_at_c<2>(sr), rc), al_tail(cl));
    },
    al_tail(al_tail(e))
  );
  const auto r = xan_t15_rw_arms(cls, wenv, want, true, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(r))) {
    return r;
  } else {
    return xan_t15_ok(
      al_cons(al_sym("match"), al_cons(al_at_c<1>(sr), al_at_c<1>(r))),
      xan_t15_join_kinds(al_at_c<2>(r))
    );
  }
}

/// Resolve one pattern against record shape `sname` (other patterns are kept).
// local
[[nodiscard]] AlVal xan_t18a_t15_pat(auto p, std::string sname, auto rc) {
  if (al_is_pair(p) && al_eq(al_head(p), al_sym("__xt18a_ty"))) {
    return al_list(
      al_sym("__xt18a_ty"),
      al_head(al_tail(p)),
      xan_t18a_t15_pat(al_nth(int64_t{2}, p), sname, rc)
    );
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym("__xt18a_rec")) && al_has(al_at_c<1>(rc), sname)) {
    const auto ri = al_get(al_at_c<1>(rc), sname);
    const auto fs = al_tail(al_tail(p));
    const auto listed = xan_list_map(
      [=](auto f) -> AlVal {
        return al_str(al_head(al_head(al_tail(al_head(al_tail(f))))));
      },
      fs
    );
    return al_cons(al_sym("__xt18a_srec"), al_cons(al_list(
      al_sym("quote"),
      al_list(
        al_eq(al_head(al_head(al_tail(al_head(al_tail(p))))), al_sym("closed")),
        al_at_c<1>(ri),
        xan_t18a_t15_unlisted(ri, al_at_c<2>(ri), listed, nullptr)
      )
    ), xan_list_map(
      [=](auto f) -> AlVal {
        return xan_t18a_t15_field(f, ri, rc);
      },
      fs
    )));
  } else {
    return p;
  }
}

/// Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
/// never-nil optional key) or its flag accessor.
// local
[[nodiscard]] AlVal xan_t18a_t15_unlisted(auto ri, auto fs, auto listed, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_truthy(al_member(al_at_c<0>(al_head(fs)), listed))) {
    return xan_t18a_t15_unlisted(ri, al_tail(fs), listed, acc);
  } else {
    return xan_t18a_t15_unlisted(
      ri,
      al_tail(fs),
      listed,
      al_cons([&]() -> AlVal {
        if (al_truthy(al_at_c<1>(al_head(fs)))) {
          return true;
        } else if (al_truthy(xan_t15_nonnil_ty_p(al_at_c<2>(al_head(fs))))) {
          return al_list(
            al_sym("slot"),
            xan_t15_rec_op(al_at_c<0>(ri), xan_t15_kfield(al_at_c<3>(al_head(fs))))
          );
        } else {
          return xan_t15_rec_op(al_at_c<0>(ri), xan_t15_hfield(al_at_c<3>(al_head(fs))));
        }
      }(), acc)
    );
  }
}

/// One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
/// accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
/// slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
// local
[[nodiscard]] AlVal xan_t18a_t15_field(auto f, auto ri, auto rc) {
  const auto spec = al_head(al_tail(al_head(al_tail(f))));
  const auto k = al_str(al_head(spec));
  const auto fd = xan_t18a_t15_field_of(al_at_c<2>(ri), k);
  const auto kacc = al_if(al_is_null(fd), [&]() { return nullptr; }, [&]() { return xan_t15_rec_op(al_at_c<0>(ri), xan_t15_kfield(al_at_c<3>(fd))); });
  const auto hacc = [&]() -> AlVal {
    if (al_is_null(fd) || al_truthy(al_at_c<1>(fd))) {
      return nullptr;
    } else if (al_truthy(xan_t15_nonnil_ty_p(al_at_c<2>(fd)))) {
      return al_sym("slot");
    } else {
      return xan_t15_rec_op(al_at_c<0>(ri), xan_t15_hfield(al_at_c<3>(fd)));
    }
  }();
  const auto fty = al_if(al_is_null(fd), [&]() { return nullptr; }, [&]() { return al_at_c<2>(fd); });
  const auto sub = al_if((al_is_sym(fty) && (!al_is_null(fty)) && al_has(al_at_c<1>(rc), al_str(fty))), [&]() { return xan_t18a_t15_pat(al_nth(int64_t{2}, f), al_str(fty), rc); }, [&]() { return al_nth(int64_t{2}, f); });
  return al_list(
    al_sym("__xt18a_sf"),
    al_list(
      al_sym("quote"),
      al_list(al_head(spec), al_nth(int64_t{1}, spec), al_nth(int64_t{2}, spec), kacc, hacc)
    ),
    sub
  );
}

/// Declared field of a record shape by key.
// local
[[nodiscard]] AlVal xan_t18a_t15_field_of(auto fs, std::string k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fs)), k)) {
    return al_head(fs);
  } else {
    return xan_t18a_t15_field_of(al_tail(fs), k);
  }
}

/// Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts.
// local
[[nodiscard]] AlVal xan_t18a_acc_env(auto sv, auto sk, auto env) {
  return al_put(env, al_sym("__xt18a_s"), al_cons(sv, sk));
}

/// One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`.
// local
[[nodiscard]] AlVal xan_t18a_sfield_row(auto spec, auto sub, auto sv, auto sk, bool rclosed, auto row, auto genv) {
  const auto env = al_at_c<0>(row);
  const auto st = al_at_c<1>(row);
  const auto mode = al_nth(int64_t{1}, spec);
  const auto kacc = al_nth(int64_t{3}, spec);
  const auto hacc = al_nth(int64_t{4}, spec);
  if (al_is_null(kacc) && (!rclosed)) {
    return al_cons(nullptr, al_cat("Unmodelled record pattern: key ", al_str(al_head(spec)), " is not declared by an open record type"));
  } else if (al_is_null(kacc)) {
    return xan_t18a_sfield_absent(spec, sub, env, st, genv);
  } else if (al_eq(hacc, al_sym("slot"))) {
    return xan_t18a_sfield_slot(spec, sub, sv, sk, env, st, genv);
  } else {
    return xan_let_ok(
      (pr(
        [&]() -> AlVal {
          if (al_is_null(hacc)) {
            return al_cons(true, al_cons(al_list(st), nullptr));
          } else {
            return xan_vc_eval_cond(
              al_list(hacc, al_sym("__xt18a_s")),
              xan_t18a_acc_env(sv, sk, env),
              st,
              genv
            );
          }
        }()
      ))(vr(xan_t18a_sfield_present(spec, sub, sv, sk, env, al_head(pr), genv, nullptr, nullptr)), ar(xan_t18a_sfield_absent_all(spec, sub, env, al_tail(pr), genv, nullptr, nullptr))),
      al_cons(true, std::vector<AlVal>{
        xan_append_fast(al_at_c<0>(vr), al_at_c<0>(ar)),
        xan_append_fast(al_at_c<1>(vr), al_at_c<1>(ar)),
      })
    );
  }
}

/// Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value.
// local
[[nodiscard]] AlVal xan_t18a_sfield_slot(auto spec, auto sub, auto sv, auto sk, auto env, auto st, auto genv) {
  return xan_let_ok(
    (brs(
      xan_vc_eval(
        al_list(al_nth(int64_t{3}, spec), al_sym("__xt18a_s")),
        xan_t18a_acc_env(sv, sk, env),
        st,
        genv,
        nullptr
      )
    ))(vs(xan_t18a_views_all(brs, genv, nullptr))),
    [&]() -> AlVal {
      const auto nils = xan_t18a_filter(
        [=](auto v) -> AlVal {
          return al_eq(al_at_c<1>(v), al_sym("null"));
        },
        vs
      );
      const auto vals = xan_t18a_filter(
        [=](auto v) -> AlVal {
          return (!(al_eq(al_at_c<1>(v), al_sym("null"))));
        },
        vs
      );
      return xan_let_ok(
        (pr(xan_t18a_sfield_views(al_nth(int64_t{1}, spec), sub, env, vals, genv, nullptr, nullptr)))(ar(
          xan_t18a_sfield_absent_all(
            spec,
            sub,
            env,
            xan_list_map(
              [=](auto v) -> AlVal {
                return al_at_c<2>(v);
              },
              nils
            ),
            genv,
            nullptr,
            nullptr
          )
        )),
        al_cons(true, std::vector<AlVal>{
          xan_append_fast(al_at_c<0>(pr), al_at_c<0>(ar)),
          xan_append_fast(al_at_c<1>(pr), al_at_c<1>(ar)),
        })
      );
    }()
  );
}

/// Non-nil views of every read branch.
// local
[[nodiscard]] AlVal xan_t18a_views_all(auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, acc);
  } else {
    return xan_let_ok(
      (vs(xan_t18a_nonnull_views(al_head(brs), genv)))(),
      xan_t18a_views_all(al_tail(brs), genv, xan_append_fast(acc, vs))
    );
  }
}

/// Present field on every state: read the value and match (or bind) the sub-pattern.
// local
[[nodiscard]] AlVal xan_t18a_sfield_present(auto spec, auto sub, auto sv, auto sk, auto env, auto sts, auto genv, auto racc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    return xan_let_ok(
      (brs(
        xan_vc_eval(
          al_list(al_nth(int64_t{3}, spec), al_sym("__xt18a_s")),
          xan_t18a_acc_env(sv, sk, env),
          al_head(sts),
          genv,
          nullptr
        )
      ))(r(xan_t18a_sfield_brs(al_nth(int64_t{1}, spec), sub, env, brs, genv, nullptr, nullptr))),
      xan_t18a_sfield_present(
        spec,
        sub,
        sv,
        sk,
        env,
        al_tail(sts),
        genv,
        xan_append_fast(racc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
/// non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
// local
[[nodiscard]] AlVal xan_t18a_sfield_brs(auto mode, auto sub, auto env, auto brs, auto genv, auto racc, auto facc) {
  if (al_is_null(brs)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    const auto b = al_head(brs);
    return xan_let_ok(
      (vs(xan_t18a_nonnull_views(b, genv)))(),
      xan_let_ok(
        (r(xan_t18a_sfield_views(mode, sub, env, vs, genv, nullptr, nullptr)))(),
        xan_t18a_sfield_brs(
          mode,
          sub,
          env,
          al_tail(brs),
          genv,
          xan_append_fast(racc, al_at_c<0>(r)),
          xan_append_fast(facc, al_at_c<1>(r))
        )
      )
    );
  }
}

/// Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides.
// local
[[nodiscard]] AlVal xan_t18a_nonnull_views(auto b, auto genv) {
  if (!al_truthy(xan_opt_kind_p(xan_strip_utd(al_at_c<1>(b))))) {
    return al_cons(true, al_list(b));
  } else {
    const auto env = al_put(AlMap{}, al_sym("__xt18a_v"), al_cons(al_at_c<0>(b), al_at_c<1>(b)));
    return xan_let_ok(
      (cr(xan_vc_eval_cond(sexp(al_sym("null"), al_sym("__xt18a_v")), env, al_at_c<2>(b), genv)))(),
      [&]() -> AlVal {
        const auto nn = xan_vc_narrow_nonnull_ests(
          sexp(al_sym("null"), al_sym("__xt18a_v")),
          nullptr,
          xan_vc_tag_env(env, al_tail(cr), nullptr)
        );
        return al_cons(true, xan_append_fast(
          xan_list_map(
            [=](auto s) -> AlVal {
              return std::vector<AlVal>{xan_st_false_id(), al_sym("null"), s};
            },
            al_head(cr)
          ),
          xan_list_map(
            [=](auto es) -> AlVal {
              const auto bk = al_get(al_head(es), al_sym("__xt18a_v"));
              return std::vector<AlVal>{al_head(bk), al_tail(bk), al_tail(es)};
            },
            nn
          )
        ));
      }()
    );
  }
}

/// Match or bind the sub-pattern on each value view.
// local
[[nodiscard]] AlVal xan_t18a_sfield_views(auto mode, auto sub, auto env, auto vs, auto genv, auto racc, auto facc) {
  if (al_is_null(vs)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else if (al_eq(mode, al_sym("dflt"))) {
    const auto b = al_head(vs);
    return xan_t18a_sfield_views(
      mode,
      sub,
      env,
      al_tail(vs),
      genv,
      al_cons(std::vector<AlVal>{
        al_if(al_eq(sub, al_sym("_")), [&]() { return env; }, [&]() { return al_put(env, sub, al_cons(al_at_c<0>(b), al_at_c<1>(b))); }),
        al_at_c<2>(b),
      }, racc),
      facc
    );
  } else {
    const auto b = al_head(vs);
    return xan_let_ok(
      (r(
        xan_vc_match_arm_sts(
          sub,
          al_at_c<0>(b),
          al_at_c<1>(b),
          env,
          al_list(al_at_c<2>(b)),
          genv,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        )
      ))(),
      xan_t18a_sfield_views(
        mode,
        sub,
        env,
        al_tail(vs),
        genv,
        xan_append_fast(
          racc,
          xan_list_map(
            [=](auto es) -> AlVal {
              return std::vector<AlVal>{al_head(es), al_tail(es)};
            },
            al_at_c<0>(r)
          )
        ),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Absent field on every state.
// local
[[nodiscard]] AlVal xan_t18a_sfield_absent_all(auto spec, auto sub, auto env, auto sts, auto genv, auto racc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_sfield_absent(spec, sub, env, al_head(sts), genv)))(),
      xan_t18a_sfield_absent_all(
        spec,
        sub,
        env,
        al_tail(sts),
        genv,
        xan_append_fast(racc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Absent field on one state: a required key falls through, an optional one matches nil, a default is pending.
// local
[[nodiscard]] AlVal xan_t18a_sfield_absent(auto spec, auto sub, auto env, auto st, auto genv) {
  const auto mode = al_nth(int64_t{1}, spec);
  if (al_eq(mode, al_sym("req"))) {
    return al_cons(true, std::vector<AlVal>{nullptr, al_list(st)});
  } else if (al_eq(mode, al_sym("dflt"))) {
    return al_cons(true, std::vector<AlVal>{
      al_list(
        std::vector<AlVal>{
          al_put(env, xan_t18a_pend_key(), xan_append_fast(
            al_map_get_or(env, xan_t18a_pend_key(), nullptr),
            al_list(al_cons(sub, al_nth(int64_t{2}, spec)))
          )),
          st,
        }
      ),
      nullptr,
    });
  } else {
    return xan_let_ok(
      (r(
        xan_vc_match_arm_sts(
          sub,
          xan_st_false_id(),
          al_sym("null"),
          env,
          al_list(st),
          genv,
          nullptr,
          nullptr,
          nullptr,
          nullptr
        )
      ))(),
      al_cons(true, std::vector<AlVal>{
        xan_list_map(
          [=](auto es) -> AlVal {
            return std::vector<AlVal>{al_head(es), al_tail(es)};
          },
          al_at_c<0>(r)
        ),
        al_at_c<1>(r),
      })
    );
  }
}

/// Apply one resolved field to every row.
// local
[[nodiscard]] AlVal xan_t18a_sfield_rows(auto f, auto sv, auto sk, bool rclosed, auto rows, auto genv, auto racc, auto facc) {
  if (al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    return xan_let_ok(
      (r(
        xan_t18a_sfield_row(
          al_head(al_tail(al_head(al_tail(f)))),
          al_nth(int64_t{2}, f),
          sv,
          sk,
          rclosed,
          al_head(rows),
          genv
        )
      ))(),
      xan_t18a_sfield_rows(
        f,
        sv,
        sk,
        rclosed,
        al_tail(rows),
        genv,
        xan_append_fast(racc, al_at_c<0>(r)),
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Closed pattern on a closed record: every declared key the pattern does not list must be absent.
// local
[[nodiscard]] AlVal xan_t18a_unlisted_rows(auto accs, auto sv, auto sk, auto rows, auto genv, auto facc) {
  if (al_is_null(accs) || al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{rows, facc});
  } else if (al_eq(al_head(accs), true)) {
    return al_cons(true, std::vector<AlVal>{
      nullptr,
      xan_append_fast(
        facc,
        xan_list_map(
          [=](auto r) -> AlVal {
            return al_at_c<1>(r);
          },
          rows
        )
      ),
    });
  } else if (al_is_pair(al_head(accs))) {
    return xan_let_ok(
      (r(
        xan_t18a_slot_rows(
          al_head(al_tail(al_head(accs))),
          sv,
          sk,
          rows,
          genv,
          nullptr,
          nullptr
        )
      ))(),
      xan_t18a_unlisted_rows(
        al_tail(accs),
        sv,
        sk,
        al_at_c<0>(r),
        genv,
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  } else {
    return xan_let_ok(
      (r(xan_t18a_flag_rows(al_head(accs), sv, sk, rows, genv, nullptr, nullptr)))(),
      xan_t18a_unlisted_rows(
        al_tail(accs),
        sv,
        sk,
        al_at_c<0>(r),
        genv,
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

/// Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through.
// local
[[nodiscard]] AlVal xan_t18a_slot_rows(auto kacc, auto sv, auto sk, auto rows, auto genv, auto racc, auto facc) {
  if (al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    const auto row = al_head(rows);
    return xan_let_ok(
      (brs(
        xan_vc_eval(
          al_list(kacc, al_sym("__xt18a_s")),
          xan_t18a_acc_env(sv, sk, al_at_c<0>(row)),
          al_at_c<1>(row),
          genv,
          nullptr
        )
      ))(vs(xan_t18a_views_all(brs, genv, nullptr))),
      xan_t18a_slot_rows(
        kacc,
        sv,
        sk,
        al_tail(rows),
        genv,
        xan_append_fast(
          racc,
          xan_list_map(
            [=](auto v) -> AlVal {
              return std::vector<AlVal>{al_at_c<0>(row), al_at_c<2>(v)};
            },
            xan_t18a_filter(
              [=](auto v) -> AlVal {
                return al_eq(al_at_c<1>(v), al_sym("null"));
              },
              vs
            )
          )
        ),
        xan_append_fast(
          facc,
          xan_list_map(
            [=](auto v) -> AlVal {
              return al_at_c<2>(v);
            },
            xan_t18a_filter(
              [=](auto v) -> AlVal {
                return (!(al_eq(al_at_c<1>(v), al_sym("null"))));
              },
              vs
            )
          )
        )
      )
    );
  }
}

/// Split rows on a presence flag: absent rows continue, present ones fall through.
// local
[[nodiscard]] AlVal xan_t18a_flag_rows(auto hacc, auto sv, auto sk, auto rows, auto genv, auto racc, auto facc) {
  if (al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{racc, facc});
  } else {
    const auto row = al_head(rows);
    return xan_let_ok(
      (cr(
        xan_vc_eval_cond(
          al_list(hacc, al_sym("__xt18a_s")),
          xan_t18a_acc_env(sv, sk, al_at_c<0>(row)),
          al_at_c<1>(row),
          genv
        )
      ))(),
      xan_t18a_flag_rows(
        hacc,
        sv,
        sk,
        al_tail(rows),
        genv,
        xan_append_fast(
          racc,
          xan_list_map(
            [=](auto s) -> AlVal {
              return std::vector<AlVal>{al_at_c<0>(row), s};
            },
            al_tail(cr)
          )
        ),
        xan_append_fast(facc, al_head(cr))
      )
    );
  }
}

/// A resolved record pattern on a structural record value (validated by its typed boundary).
[[nodiscard]] AlVal xan_t18a_vc_srec(auto pat, auto sv, auto sk0, auto env, auto st, auto genv) {
  const auto spec = al_head(al_tail(al_head(al_tail(pat))));
  const auto pclosed = al_nth(int64_t{0}, spec);
  const auto rclosed = al_nth(int64_t{1}, spec);
  if (!xan_t18a_rec_kind_p(sk0)) {
    return al_cons(nullptr, al_cat("Unmodelled record pattern on a value of kind ", al_str(sk0), " (a structural record is expected)"));
  } else if (al_truthy(pclosed) && (!al_truthy(rclosed))) {
    return al_cons(nullptr, "Unmodelled record pattern: a closed pattern on an open record type");
  } else {
    return xan_let_ok(
      (r(
        xan_t18a_sfields(
          al_tail(al_tail(pat)),
          sv,
          sk0,
          al_truthy(rclosed),
          al_list(std::vector<AlVal>{env, st}),
          genv,
          nullptr
        )
      ))(c(al_if(al_truthy(pclosed), [&]() { return xan_t18a_unlisted_rows(al_nth(int64_t{2}, spec), sv, sk0, al_at_c<0>(r), genv, nullptr); }, [&]() { return al_cons(true, std::vector<AlVal>{al_at_c<0>(r), nullptr}); }))),
      al_cons(true, std::vector<AlVal>{
        xan_list_map(
          [=](auto row) -> AlVal {
            return al_cons(al_at_c<0>(row), al_at_c<1>(row));
          },
          al_at_c<0>(c)
        ),
        xan_append_fast(al_at_c<1>(r), al_at_c<1>(c)),
      })
    );
  }
}

/// Apply the resolved fields in written order.
// local
[[nodiscard]] AlVal xan_t18a_sfields(auto fs, auto sv, auto sk, bool rclosed, auto rows, auto genv, auto facc) {
  if (al_is_null(fs) || al_is_null(rows)) {
    return al_cons(true, std::vector<AlVal>{rows, facc});
  } else {
    return xan_let_ok(
      (r(xan_t18a_sfield_rows(al_head(fs), sv, sk, rclosed, rows, genv, nullptr, nullptr)))(),
      xan_t18a_sfields(
        al_tail(fs),
        sv,
        sk,
        rclosed,
        al_at_c<0>(r),
        genv,
        xan_append_fast(facc, al_at_c<1>(r))
      )
    );
  }
}

