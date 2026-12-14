// [Alien pure view (cpp) | 227 fns, 0 structs | 2 effectful]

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename T> inline bool al_is_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }
  else if constexpr (requires { x.is_f64(); }) return x.is_f64();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] int64_t xae_t18b_hdr_tp_count_loop(auto ps, int64_t acc);
[[nodiscard]] AlVal xae_t18b_strip_eff_syms_loop(auto ps, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_split_eff_loop(auto xs, auto tacc, auto eacc, bool in_eff);
[[nodiscard]] AlVal xae_t18b_repeat_pure(int64_t n, auto acc);
[[nodiscard]] bool xae_t18b_list_has_eff_param_p(auto ps);
[[nodiscard]] bool xae_t18b_chk_eff_arg_list(auto es, auto effset, std::string ctx);
[[nodiscard]] AlVal xae_t18b_evar_walk_list(auto ts, int64_t pol, auto effps, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_evar_walk_uargs(auto as, auto vl, int64_t pol, auto effps, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_evar_walk_rec(auto as, int64_t pol, auto effps, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_evar_walk_dyn(auto as, int64_t pol, auto effps, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_evar_walk_seff_args(auto es, auto vars, int64_t pol, auto effps, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_evar_walk_assoc_binds(auto abinds, auto effps, auto smap, auto acc);
[[nodiscard]] bool xae_t18b_chk_shorthand_list(auto ps, std::string ctx, auto smap);
[[nodiscard]] bool xae_t18b_chk_shorthand_traits(auto trs, std::string tp, std::string ctx, auto smap);
[[nodiscard]] bool xae_t18b_list_has_eff_arg_p(auto xs);
[[nodiscard]] bool xae_t18b_par_hdr_has_t18b_p(auto ps);
[[nodiscard]] AlVal xae_t18b_subst_eff_type_list(auto xs, auto esub, auto acc);
[[nodiscard]] bool xae_t18b_wcons_det_ep_p(auto wcons, std::string ep);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_impl_conc(auto targets, auto eargs, auto items, auto trec, std::string tname, auto eps, auto smap, auto genv);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_impl_par(auto tpdecls, auto targets, auto eargs, auto items, auto trec, std::string tname, auto trait_eps, auto smap, auto genv);
[[nodiscard]] AlVal xae_t18b_try_parse_dyn_spec(auto spec);
[[nodiscard]] AlVal xae_t18b_try_dyn_items(auto xs, std::string tname, auto eacc, auto aacc, bool in_assoc);
[[nodiscard]] bool xae_t18b_validate_dyn_abinds_bangs(auto abinds);
[[nodiscard]] bool xae_t18b_abinds_have_unique_p(auto abinds);
[[nodiscard]] bool xae_t18b_abinds_type_expr_p(auto abinds, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t18b_alias_refs_abinds(auto abinds, auto tpset, auto smap, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_expand_dyn_items(auto xs, auto smap, auto tpset, auto submap, auto visiting, int64_t budget, auto acc, int64_t sz);
[[nodiscard]] AlVal xae_t18b_mod_rw_dyn_items(auto xs, auto tpset, auto env, auto acc);
[[nodiscard]] bool xae_t18b_rec_mentions_self_p(auto xs, std::string tp, auto smap);
[[nodiscard]] bool xae_t18b_list_mentions_self_p(auto xs, std::string tp, auto smap);
[[nodiscard]] AlVal xae_t18b_own_safe_reason(auto trec, auto smap);
[[nodiscard]] AlVal xae_t18b_methods_obj_safe_reason(auto ms, std::string tp, auto smap);
[[nodiscard]] AlVal xae_t18b_supers_obj_safe_reason(auto sups, auto smap, auto seen);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_dfs_visit(std::string tname, auto smap, auto vis, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_dfs_visit_list(auto sups, auto smap, auto vis, auto acc);
[[nodiscard]] AlVal xae_t18b_collect_slots(auto trs, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_append_mslots(std::string tr, auto ms, auto acc);
[[nodiscard]] int64_t xae_t18b_find_slot(auto slots, std::string want_tr, std::string mname, int64_t idx);
[[nodiscard]] AlVal xae_t18b_all_assocs_loop(auto trs, auto smap, auto acc);
[[nodiscard]] AlVal xae_t18b_put_assocs(auto as, std::string tr, auto acc);
[[nodiscard]] bool xae_t18b_chk_abinds_known(auto abinds, auto amap, std::string tname);
[[nodiscard]] bool xae_t18b_chk_dyn_assocs_trs(auto trs, std::string root, auto amap, auto bmap, auto smap);
[[nodiscard]] bool xae_t18b_chk_dyn_assocs_ms(auto ms, std::string root, auto amap, auto bmap);
[[nodiscard]] AlVal xae_t18b_first_unbound_assoc(auto x, auto amap, auto bmap);
[[nodiscard]] bool xae_t18b_validate_abind_tys(auto abinds, auto smap, auto tpset, auto effset);
[[nodiscard]] bool xae_t18b_rt_chk_pack_assocs(auto abinds, auto amap, std::string tname, std::string rkey, std::string spec_str, auto smap);
[[nodiscard]] bool xae_t18b_chk_pack_effs_loop(auto eps, auto vars, auto got_nfs, auto req_es, std::string tname, std::string cstr, std::string spec_str);
[[nodiscard]] AlVal xae_t18b_zip_binds(auto vars, auto args, auto binds);
[[nodiscard]] AlVal xae_t18b_find_in_pats(auto entries, auto ctys);
[[nodiscard]] AlVal xae_t18b_empty_eff_lists(int64_t n, auto acc);
[[nodiscard]] AlVal xae_t18b_eval_eff_list(auto eargs, auto esub, auto acc);
[[nodiscard]] AlVal xae_t18b_solve_par_esub(auto wcons, auto tbinds, auto smap, int64_t depth, auto acc);
[[nodiscard]] AlVal xae_t18b_bind_eff_vars(auto eargs, auto effs, auto acc);
[[nodiscard]] bool xae_t18b_audit_impl_defs(auto dfs, auto effset, auto smap);
[[nodiscard]] bool xae_t18b_smap_has_eff_trait_p(auto ks);
[[nodiscard]] bool xae_t18b_forms_mention_dyn_p(auto x);
[[nodiscard]] bool xae_t18b_vec_mention_dyn_p(auto v, int64_t i, int64_t n);
[[nodiscard]] bool xae_t18b_has_forged_dyn_p(auto x);
[[nodiscard]] bool xae_t18b_vec_forged_dyn_p(auto v, int64_t i, int64_t n);
[[nodiscard]] AlVal xae_t18b_collect_ctx_loop(auto forms, auto smap, auto fsigs, auto sctors, auto saccs);
[[nodiscard]] AlVal xae_t18b_struct_ftys(auto rfs, auto acc);
[[nodiscard]] AlVal xae_t18b_add_struct_accs(std::string sn, auto tps, auto rfs, auto acc);
[[nodiscard]] AlVal xae_t18b_add_data_ctors(auto vs, std::string dn, auto tps, auto acc);
[[nodiscard]] bool xae_t18b_audit_ty_list(auto xs, auto smap, auto tpset, auto effset);
[[nodiscard]] bool xae_t18b_audit_abind_tys(auto abinds, auto smap, auto tpset, auto effset);
[[nodiscard]] AlVal xae_t18b_infer_call(std::string h, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_infer_bi(std::string h, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_all_named_p(auto tys, std::string want);
[[nodiscard]] AlVal xae_t18b_uniform_list_ty(auto tys, auto first);
[[nodiscard]] AlVal xae_t18b_infer_coll(std::string h, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_infer_ctor(auto crec, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_infer_acc(auto arec, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_infer_fn_call(auto sig, auto args, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_lookup_tps(auto tps, auto b, auto acc);
[[nodiscard]] AlVal xae_t18b_infer_list(auto es, auto env, auto tpset, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t18b_infer_seq(auto es, auto env, auto tpset, auto ctx);
[[nodiscard]] AlVal xae_t18b_bind_let_env(auto bnds, auto outer, auto cur, bool is_star, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_traits_cover_p(auto trs, std::string want, auto smap, int64_t depth);
[[nodiscard]] bool xae_t18b_wcons_cover_p(auto wcons, std::string tp, std::string want_tr, auto smap);
[[nodiscard]] bool xae_t18b_chk_pack_conc(std::string tname, auto spec, auto eargs, auto abinds, auto cty, auto smap);
[[nodiscard]] bool xae_t18b_chk_pack_supers(auto trs, auto cty, std::string cstr, auto smap);
[[nodiscard]] bool xae_t18b_chk_pack_assocs(auto abinds, auto amap, std::string tname, auto cty, std::string cstr, std::string spec_str, auto smap);
[[nodiscard]] bool xae_t18b_chk_where_list(auto wcons, auto binds, std::string fnm, auto outer_tpset, auto smap);
[[nodiscard]] AlVal xae_t18b_expand_ty_list(auto xs, auto smap, auto tpset, auto acc);
[[nodiscard]] bool xae_t18b_all_conc_tys_p(auto xs, auto tpset);
[[nodiscard]] AlVal xae_t18b_shadow_pat(auto pat, auto env);
[[nodiscard]] AlVal xae_t18b_shadow_pat_list(auto ps, auto env);
[[nodiscard]] AlVal xae_t18b_audit_some_bnds(auto bnds, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_expr(auto e, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_exprs(auto es, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] AlVal xae_t18b_audit_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_lambda(auto args, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_cond(auto cls, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_case_cls(auto cls, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_match_cls(auto cls, auto sty, int64_t arm_idx, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_param_tys(auto ps, auto smap, auto tpset, auto effset);
[[nodiscard]] bool xae_t18b_audit_impl(auto args, auto ctx);
[[nodiscard]] bool xae_t18b_audit_impl_items(auto items, auto tpset, auto effset, auto cns, auto wcons, auto ctx);
[[nodiscard]] bool xae_t18b_audit_forms(auto forms, auto ctx);
[[nodiscard]] int64_t xae_t18b_param_of_type(auto ps, auto ty, int64_t i);
[[nodiscard]] bool xae_t18b_caps_lists_concrete_p(auto ls);
[[nodiscard]] bool xae_t18b_caps_names_p(auto xs);
[[nodiscard]] int64_t xae_t18b_caps_lists_mask(auto ls, int64_t acc);
[[nodiscard]] int64_t xae_t18b_caps_names_mask(auto xs, int64_t acc);
[[nodiscard]] int64_t xae_t18b_trait_caps_ub(std::string tr, auto smap);
[[nodiscard]] int64_t xae_t18b_impl_effs_ub(auto ks, std::string pfx, auto smap, int64_t acc);
[[nodiscard]] int64_t xae_t18b_caps_raw_mask(auto xs, int64_t acc);

/// True when `texpr` is a `(dyn ...)` proper list form.
[[nodiscard]] bool xae_t18b_dyn_form_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_truthy(xae_case_proper_p(texpr)) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "dyn"));
}

/// True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`).
[[nodiscard]] bool xae_t18b_eff_atom_p(auto x) {
  return al_truthy(xae_eff_sym_shape_p(x));
}

/// True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list).
// local
[[nodiscard]] bool xae_t18b_eff_list_elems_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return ((xae_t18b_eff_atom_p(al_head(xs)) ||
        (al_is_pair(al_head(xs)) && xae_t18b_eff_list_elems_p(al_head(xs)))) &&
      xae_t18b_eff_list_elems_p(al_tail(xs)));
  } else {
    return false;
  }
}

/// True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`.
[[nodiscard]] bool xae_t18b_eff_arg_p(auto x) {
  return (xae_t18b_eff_atom_p(x) || (al_is_pair(x) && xae_t18b_eff_list_elems_p(x)));
}

/// Counts the non-effect type parameters in a raw trait header parameter list.
[[nodiscard]] int64_t xae_t18b_hdr_tp_count(auto ps) {
  return xae_t18b_hdr_tp_count_loop(ps, int64_t{0});
}

/// Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header.
// local
[[nodiscard]] int64_t xae_t18b_hdr_tp_count_loop(auto ps, int64_t acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xae_t18b_hdr_tp_count_loop(
      al_tail(ps),
      al_if((al_truthy(xae_sym_bang_p(p)) || (al_is_pair(p) && al_truthy(xae_sym_bang_p(al_head(p))))), [&]() { return acc; }, [&]() { return al_fx_add(acc, int64_t{1}); })
    );
  }
}

/// Extracts lowercased non-effect type parameter names from a trait header parameter list.
[[nodiscard]] AlVal xae_t18b_strip_eff_syms(auto ps) {
  return xae_t18b_strip_eff_syms_loop(ps, nullptr);
}

/// Accumulates lowercased non-effect symbols from `ps`.
// local
[[nodiscard]] AlVal xae_t18b_strip_eff_syms_loop(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && (!al_is_null(p)) && (!al_truthy(xae_sym_bang_p(p)))) {
      return xae_t18b_strip_eff_syms_loop(al_tail(ps), al_cons(al_string_downcase(al_str(p)), acc));
    } else {
      return xae_t18b_strip_eff_syms_loop(al_tail(ps), acc);
    }
  }
}

/// Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`.
[[nodiscard]] AlVal xae_t18b_split_eff_args(auto xs) {
  return xae_t18b_split_eff_loop(xs, nullptr, nullptr, false);
}

/// Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_split_eff_loop(auto xs, auto tacc, auto eacc, bool in_eff) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(tacc), al_reverse(eacc), nullptr);
  } else {
    const auto x = al_head(xs);
    if (xae_t18b_eff_arg_p(x)) {
      return xae_t18b_split_eff_loop(al_tail(xs), tacc, al_cons(x, eacc), true);
    } else if (in_eff) {
      return std::make_tuple(al_reverse(tacc), al_reverse(eacc), true);
    } else {
      return xae_t18b_split_eff_loop(al_tail(xs), al_cons(x, tacc), eacc, false);
    }
  }
}

/// Strips trailing effect arguments from an impl target list or `:where` constraint argument list.
[[nodiscard]] AlVal xae_t18b_strip_eff_args(auto xs) {
  const auto [targs, _eargs, _bad] = xae_t18b_split_eff_args(xs);
  return targs;
}

/// Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`.
[[nodiscard]] AlVal xae_t18b_unary_wcon_tp(auto w, auto tpset) {
  if (!(al_eq(al_at_c<0>(w), al_sym("trait")))) {
    return nullptr;
  } else {
    const auto targs = xae_t18b_strip_eff_args(al_at_c<2>(w));
    if (al_is_pair(targs) &&
      al_is_null(al_tail(targs)) &&
      al_is_sym(al_head(targs)) &&
      (!al_is_null(al_head(targs))) &&
      al_has(tpset, al_string_downcase(al_str(al_head(targs))))) {
      return al_string_downcase(al_str(al_head(targs)));
    } else {
      return nullptr;
    }
  }
}

/// Lexicographic byte comparison `a < b` on strings for canonical effect sorting.
// local
[[nodiscard]] bool xae_t18b_str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if ((i >= na) && (i >= nb)) {
    return false;
  } else if (i >= na) {
    return true;
  } else if (i >= nb) {
    return false;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xae_t18b_str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
  }
}

/// True when string `a` sorts strictly before string `b`.
// local
[[nodiscard]] bool xae_t18b_str_lt_p(std::string a, std::string b) {
  return xae_t18b_str_lt_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Inserts string `s` into a sorted, deduplicated list of strings.
// local
[[nodiscard]] AlVal xae_t18b_insert_sorted(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return al_list(s);
  } else if (al_equal(s, al_head(xs))) {
    return xs;
  } else if (xae_t18b_str_lt_p(s, al_head(xs))) {
    return al_cons(s, xs);
  } else {
    return al_cons(al_head(xs), xae_t18b_insert_sorted(s, al_tail(xs)));
  }
}

/// Inserts every string from `items` into sorted deduplicated list `acc`.
// local
[[nodiscard]] AlVal xae_t18b_insert_all(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    return xae_t18b_insert_all(al_tail(items), xae_t18b_insert_sorted(al_head(items), acc));
  }
}

/// Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings.
// local
[[nodiscard]] AlVal xae_t18b_flatten_eff(auto e, auto sub, auto acc) {
  if (al_is_null(e)) {
    return acc;
  } else if (al_is_sym(e)) {
    const auto low = al_string_downcase(al_str(e));
    if (al_equal(low, "!pure")) {
      return acc;
    } else if (al_has(sub, low)) {
      return xae_t18b_insert_all(al_get(sub, low), acc);
    } else {
      return xae_t18b_insert_sorted(low, acc);
    }
  } else if (al_is_pair(e)) {
    return xae_t18b_flatten_eff(al_tail(e), sub, xae_t18b_flatten_eff(al_head(e), sub, acc));
  } else {
    return acc;
  }
}

/// Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted.
[[nodiscard]] AlVal xae_t18b_norm_eff(auto e, auto sub) {
  return xae_t18b_flatten_eff(e, sub, nullptr);
}

/// Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`).
[[nodiscard]] std::string xae_t18b_fmt_eff(auto nf) {
  if (al_is_null(nf)) {
    return "!pure";
  } else if (al_is_null(al_tail(nf))) {
    return al_head(nf);
  } else {
    return al_cat("(", al_string_join(nf, " "), ")");
  }
}

/// Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`).
// local
[[nodiscard]] AlVal xae_t18b_nf_to_sexp(auto nf) {
  if (al_is_null(nf)) {
    return al_sym("!pure");
  } else if (al_is_null(al_tail(nf))) {
    return al_sym(al_head(nf));
  } else {
    return xae_syms_of(nf, nullptr);
  }
}

/// Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`).
[[nodiscard]] bool xae_t18b_eff_var_ok_p(auto eff_nf, auto req_nf, AlSym v) {
  if (al_eq(v, al_sym("co"))) {
    return al_truthy(xae_eff_subset_p(eff_nf, req_nf));
  } else if (al_eq(v, al_sym("contra"))) {
    return al_truthy(xae_eff_subset_p(req_nf, eff_nf));
  } else {
    return al_equal(eff_nf, req_nf);
  }
}

/// Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`).
// local
[[nodiscard]] std::string xae_t18b_var_name(AlSym v) {
  if (al_eq(v, al_sym("co"))) {
    return "covariant";
  } else if (al_eq(v, al_sym("contra"))) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/// Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none.
[[nodiscard]] AlVal xae_t18b_trait_eff_rec(std::string tname, auto smap) {
  return al_get(smap, al_sym(al_cat("__trait_eff:", tname)));
}

/// Returns the declared effect parameter list of trait `tname` (or nil).
[[nodiscard]] AlVal xae_t18b_trait_eps(std::string tname, auto smap) {
  const auto r = xae_t18b_trait_eff_rec(tname, smap);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_at_c<0>(r);
  }
}

/// Returns the per-effect-parameter variance list of trait `tname` (or nil).
[[nodiscard]] AlVal xae_t18b_trait_vars(std::string tname, auto smap) {
  const auto r = xae_t18b_trait_eff_rec(tname, smap);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_at_c<1>(r);
  }
}

/// True when any element in normalized effect list `nf` is an effect variable (not a builtin capability).
// local
[[nodiscard]] bool xae_t18b_nf_has_var_p(auto nf) {
  if (!al_is_pair(nf)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto s = al_head(nf);
    const auto b = al_if((al_len(s) > int64_t{1}), [&]() { return al_sub(s, int64_t{1}, al_len(s)); }, [&]() { return ""; });
    return (!al_truthy(xae_cap_name_valid_p(b)));
  }())) {
    return true;
  } else {
    return xae_t18b_nf_has_var_p(al_tail(nf));
  }
}

/// Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil.
// local
[[nodiscard]] AlVal xae_t18b_first_eff_var(auto e) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_is_sym(e)) {
    const auto low = al_string_downcase(al_str(e));
    const auto base = al_if(((al_len(low) > int64_t{1}) && (al_at_c<0>(low) == int64_t{33})), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
    if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base))) {
      return nullptr;
    } else {
      return low;
    }
  } else if (al_is_pair(e)) {
    const auto h = xae_t18b_first_eff_var(al_head(e));
    if (!al_is_null(h)) {
      return h;
    } else {
      return xae_t18b_first_eff_var(al_tail(e));
    }
  } else {
    return nullptr;
  }
}

/// Pads trailing missing effect arguments up to `want` with `'!pure`.
// local
[[nodiscard]] AlVal xae_t18b_pad_effs(auto es, int64_t want) {
  const auto got = xae_proper_list_len_loop(es, int64_t{0});
  if (got >= want) {
    return es;
  } else {
    return al_append(es, xae_t18b_repeat_pure(al_fx_sub(want, got), nullptr));
  }
}

/// Builds a list of `n` `'!pure` symbols.
// local
[[nodiscard]] AlVal xae_t18b_repeat_pure(int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xae_t18b_repeat_pure(al_fx_sub(n, int64_t{1}), al_cons(al_sym("!pure"), acc));
  }
}

/// True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form.
[[nodiscard]] bool xae_t18b_trait_has_eff_p(auto args) {
  return (al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_truthy(xae_case_proper_p(al_head(args))) &&
    xae_t18b_list_has_eff_param_p(al_tail(al_head(args))));
}

/// Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one.
// local
[[nodiscard]] bool xae_t18b_list_has_eff_param_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_truthy(xae_sym_bang_p(al_head(ps))) ||
    (al_is_pair(al_head(ps)) && al_truthy(xae_sym_bang_p(al_head(al_head(ps)))))) {
    return true;
  } else {
    return xae_t18b_list_has_eff_param_p(al_tail(ps));
  }
}

/// Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`.
// local
[[nodiscard]] bool xae_t18b_chk_method_eff_atom(auto x, auto effset, std::string mlow, std::string tname) {
  if (!(al_is_sym(x) && (!al_is_null(x)) && al_truthy(xae_sym_bang_p(x)))) {
    return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause")));
  } else {
    const auto low = al_string_downcase(al_str(x));
    const auto base = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
    if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low)) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Trait error: undeclared effect variable ", low, " in method ", mlow, " of trait ", tname)));
    }
  }
}

/// Validates every element of a parenthesized method effect list.
// local
[[nodiscard]] bool xae_t18b_chk_method_eff_list(auto xs, auto effset, std::string mlow, std::string tname) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause")));
  } else {
    if (al_is_pair(al_head(xs))) {
      (void)(xae_t18b_chk_method_eff_list(al_head(xs), effset, mlow, tname));
    } else {
      (void)(xae_t18b_chk_method_eff_atom(al_head(xs), effset, mlow, tname));
    }
    return xae_t18b_chk_method_eff_list(al_tail(xs), effset, mlow, tname);
  }
}

/// Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`.
[[nodiscard]] bool xae_t18b_chk_method_eff(auto eff, auto effset, std::string mlow, std::string tname) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    return xae_t18b_chk_method_eff_atom(eff, effset, mlow, tname);
  } else if (al_is_pair(eff) && al_truthy(xae_case_proper_p(eff))) {
    return xae_t18b_chk_method_eff_list(eff, effset, mlow, tname);
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause")));
  }
}

/// Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_parse_trait_params(auto ps, std::string tname, auto seen, auto tpacc, auto epacc) {
  if (!al_is_pair(ps)) {
    if (al_is_null(tpacc)) {
      return xae_raise(al_cat("Trait error: trait ", tname, " expects at least 1 type parameter"));
    } else {
      return std::make_tuple(al_reverse(tpacc), al_reverse(epacc));
    }
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_truthy(xae_sym_bang_p(al_head(p)))) {
      return xae_raise(al_cat("Trait error: effect parameter ", al_string_downcase(al_str(al_head(p))), " of trait ", tname, " cannot carry trait constraints"));
    } else if (!(al_is_sym(p) && (!al_is_null(p)))) {
      return xae_raise(al_cat("Trait error: invalid type parameter in trait ", tname));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_truthy(xae_sym_bang_p(p))) {
        const auto base = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if ((al_len(base) == int64_t{0}) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xae_cap_name_valid_p(base)) ||
          al_truthy(xae_type_fbip_base_p(base)) ||
          (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
          return xae_raise(al_cat("Trait error: invalid effect parameter ", low, " in the header of trait ", tname));
        } else if (al_has(seen, low)) {
          return xae_raise(al_cat("Trait error: trait ", tname, " declares effect parameter ", low, " twice"));
        } else {
          return xae_t18b_parse_trait_params(
            al_tail(ps),
            tname,
            al_put(seen, low, true),
            tpacc,
            al_cons(low, epacc)
          );
        }
      } else if (al_truthy(xae_t15_kw_sym_p(low))) {
        return xae_raise(al_cat("Type error: keyword ", low, " is not a type parameter"));
      } else if (al_truthy(xae_known_type_sym_p(p)) || (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        return xae_raise(al_cat("Trait error: invalid type parameter ", low, " in trait ", tname));
      } else if (al_has(seen, low)) {
        return xae_raise(al_cat("Trait error: trait ", tname, " declares type parameter ", low, " twice"));
      } else {
        return xae_t18b_parse_trait_params(
          al_tail(ps),
          tname,
          al_put(seen, low, true),
          al_cons(low, tpacc),
          epacc
        );
      }
    }
  }
}

/// Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_parse_trait_hdr(auto hdr, auto smap) {
  if ((!al_is_pair(hdr)) ||
    (!al_truthy(xae_case_proper_p(hdr))) ||
    (!al_is_sym(al_head(hdr))) ||
    al_is_null(al_head(hdr)) ||
    (!al_is_pair(al_tail(hdr)))) {
    return xae_raise("Trait error: expected (trait (Name a ...) ...)");
  } else {
    const auto raw = al_str(al_head(hdr));
    [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
    const auto low = al_string_downcase(raw);
    if (al_truthy(xae_sym_bang_p(al_head(hdr))) ||
      al_truthy(xae_user_type_name_clash_p(al_sym(xae_base_name(low)))) ||
      al_truthy(xae_t15_kw_sym_p(xae_base_name(low))) ||
      (!al_truthy(xae_qual_name_ok_p(low)))) {
      return xae_raise(al_cat("Trait error: invalid trait name ", low));
    } else if (!(al_is_null(xae_lookup_trait(low, smap)))) {
      return xae_raise(al_cat("Trait error: duplicate trait ", low));
    } else if ((!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", low)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", low)))))) ||
      (!(al_is_null(xae_lookup_alias(low, smap))))) {
      return xae_raise(al_cat("Trait error: trait ", low, " conflicts with an existing type"));
    } else {
      const auto [tps, eps] = xae_t18b_parse_trait_params(al_tail(hdr), low, AlMap{}, nullptr, nullptr);
      return std::make_tuple(low, tps, eps);
    }
  }
}

/// Validates an effect argument expression against capabilities, `!pure`, and declared `effset`.
// local
[[nodiscard]] bool xae_t18b_chk_eff_arg(auto e, auto effset, std::string ctx) {
  if (al_is_null(e)) {
    return true;
  } else if (al_is_sym(e)) {
    if (!xae_t18b_eff_atom_p(e)) {
      return al_truthy(xae_raise(al_cat("Type error: invalid effect argument ", xae_format_sexp(e), " in ", ctx)));
    } else {
      const auto low = al_string_downcase(al_str(e));
      const auto base = al_sub(low, int64_t{1}, al_len(low));
      if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low)) {
        return true;
      } else {
        return al_truthy(xae_raise(al_cat("Type error: unknown effect ", low)));
      }
    }
  } else if (al_is_pair(e) && al_truthy(xae_case_proper_p(e))) {
    return xae_t18b_chk_eff_arg_list(e, effset, ctx);
  } else {
    return al_truthy(xae_raise(al_cat("Type error: invalid effect argument ", xae_format_sexp(e), " in ", ctx)));
  }
}

/// Validates each effect argument in a list against `effset`.
// local
[[nodiscard]] bool xae_t18b_chk_eff_arg_list(auto es, auto effset, std::string ctx) {
  if (!al_is_pair(es)) {
    return true;
  } else {
    (void)(xae_t18b_chk_eff_arg(al_head(es), effset, ctx));
    return xae_t18b_chk_eff_arg_list(al_tail(es), effset, ctx);
  }
}

/// Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_parse_supers(auto es, std::string tname, auto tps, auto effset, auto smap, auto seen, auto nacc, auto macc, auto eacc) {
  if (!al_is_pair(es)) {
    return std::make_tuple(al_reverse(nacc), al_reverse(macc), al_reverse(eacc));
  } else {
    const auto e = al_head(es);
    if (!(al_is_pair(e) &&
      al_truthy(xae_case_proper_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_is_pair(al_tail(e)))) {
      return xae_raise(al_cat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname));
    } else {
      const auto sn = al_string_downcase(al_str(al_head(e)));
      const auto strec = xae_lookup_trait(sn, smap);
      if (al_equal(sn, tname)) {
        return xae_raise(al_cat("Trait error: supertrait cycle: ", tname, " -> ", tname));
      } else if (al_is_null(strec)) {
        return xae_raise(al_cat("Trait error: unknown supertrait ", sn, " of trait ", tname));
      } else {
        const auto [targs, eargs, bad] = xae_t18b_split_eff_args(al_tail(e));
        const auto want_t = xae_proper_list_len_loop(xae_t15_trec_tps(strec), int64_t{0});
        const auto got_t = xae_proper_list_len_loop(targs, int64_t{0});
        const auto want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(sn, smap), int64_t{0});
        const auto got_e = xae_proper_list_len_loop(eargs, int64_t{0});
        if (al_truthy(bad)) {
          return xae_raise(al_cat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname));
        } else if (!(want_t == got_t)) {
          return xae_raise(al_cat("Type error: trait ", sn, " expects ", al_str(want_t), " type arguments, got ", al_str(got_t)));
        } else if (got_e > want_e) {
          return xae_raise(al_cat("Trait error: supertrait ", sn, " of trait ", tname, " expects at most ", al_str(want_e), " effect arguments, got ", al_str(got_e)));
        } else {
          [[maybe_unused]] const auto _ec = xae_t18b_chk_eff_arg_list(eargs, effset, al_cat("supertrait ", sn));
          const auto idxs = xae_t15_super_arg_idxs(targs, tps, sn, tname, nullptr);
          const auto skey = al_cat(sn, ":", xae_format_sexp(idxs));
          const auto padded = xae_t18b_pad_effs(eargs, want_e);
          if (al_has(seen, skey)) {
            return xae_raise(al_cat("Trait error: duplicate supertrait ", sn, " in trait ", tname));
          } else {
            return xae_t18b_parse_supers(
              al_tail(es),
              tname,
              tps,
              effset,
              smap,
              al_put(seen, skey, true),
              al_if(al_truthy(xae_eff_member_p(sn, nacc)), [&]() { return nacc; }, [&]() { return al_cons(sn, nacc); }),
              al_cons(al_cons(sn, idxs), macc),
              al_cons(al_cons(sn, padded), eacc)
            );
          }
        }
      }
    }
  }
}

/// Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`.
// local
[[nodiscard]] bool xae_t18b_chk_method_params(auto ps, std::string mlow, std::string tname, auto smap, auto tpset, auto effset) {
  if (al_is_null(ps)) {
    return true;
  } else if (!al_is_pair(ps)) {
    return al_truthy(xae_raise(al_cat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname)));
  } else {
    const auto p = al_head(ps);
    if ((!al_is_pair(p)) ||
      (!(xae_proper_list_len_loop(p, int64_t{0}) == int64_t{2})) ||
      (!al_is_sym(al_head(p))) ||
      al_is_null(al_head(p))) {
      return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)")));
    } else {
      (void)(xae_validate_and_expand_ret_type(al_head(al_tail(p)), smap, tpset, effset));
      return xae_t18b_chk_method_params(al_tail(ps), mlow, tname, smap, tpset, effset);
    }
  }
}

/// Parses one method signature or default method of an effect-parameterized trait.
// local
[[nodiscard]] AlVal xae_t18b_parse_trait_method(auto item, std::string tname, auto tps, auto tpset, auto effset, auto amap, auto seen, auto smap) {
  const auto is_def = al_and(al_is_pair(item), [&]() -> AlVal { return xae_impl_def_head_p(al_head(item)); });
  const auto msig = al_if(al_truthy(is_def), [&]() { return al_tail(item); }, [&]() { return item; });
  const auto n = al_if(al_is_pair(msig), [&]() { return xae_proper_list_len_loop(msig, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((!al_is_pair(msig)) || (!al_is_sym(al_head(msig))) || al_is_null(al_head(msig))) {
    return xae_raise(al_cat("Trait error: malformed method signature in trait ", tname));
  } else {
    const auto mraw = al_str(al_head(msig));
    const auto mlow = al_string_downcase(mraw);
    const auto params0 = al_if((n >= int64_t{2}), [&]() { return al_head(al_tail(msig)); }, [&]() { return nullptr; });
    const auto arrow = al_if((n >= int64_t{3}), [&]() { return al_nth(int64_t{2}, msig); }, [&]() { return nullptr; });
    const auto ret0 = al_if((n >= int64_t{4}), [&]() { return al_nth(int64_t{3}, msig); }, [&]() { return nullptr; });
    const auto tail = al_if((n >= int64_t{4}), [&]() { return al_tail(al_tail(al_tail(al_tail(msig)))); }, [&]() { return nullptr; });
    const auto has_eff = al_and(al_is_pair(tail), [&]() -> AlVal { return xae_trait_cap_form_p(al_head(tail)); });
    const auto eff = al_if(al_truthy(has_eff), [&]() { return al_head(tail); }, [&]() { return nullptr; });
    const auto rest = al_if(al_truthy(has_eff), [&]() { return al_tail(tail); }, [&]() { return tail; });
    const auto owner = xae_trait_of_method(mlow, smap);
    if ((al_len(mraw) == int64_t{0}) ||
      (!al_truthy(xae_qual_name_ok_p(mlow))) ||
      al_truthy(xae_sym_bang_p(al_head(msig)))) {
      return xae_raise(al_cat("Trait error: invalid method name ", mlow, " in trait ", tname));
    } else if (al_has(seen, mlow) ||
      (!al_is_null(owner)) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__trait_at:", mlow))))))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"));
    } else if ((n < int64_t{4}) ||
      (!al_is_sym(arrow)) ||
      (!(al_equal(al_string_downcase(al_str(arrow)), "->")))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"));
    } else if (xae_proper_list_len_loop(params0, int64_t{0}) < int64_t{1}) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"));
    } else if (al_truthy(xae_params_bind_result_p(params0))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"));
    } else {
      [[maybe_unused]] const auto _rn = xae_chk_reserved_name(al_sym(mlow));
      [[maybe_unused]] const auto _ef = xae_t18b_chk_method_eff(eff, effset, mlow, tname);
      const auto params = xae_t15_expand_params_assoc(params0, amap, tps, nullptr);
      const auto ret = xae_t15_expand_bare_assoc(ret0, amap, tps);
      [[maybe_unused]] const auto _uq = xae_trait_chk_unique(params, ret, mlow, tname);
      [[maybe_unused]] const auto _pc = xae_t18b_chk_method_params(params, mlow, tname, smap, tpset, effset);
      [[maybe_unused]] const auto _rc = xae_validate_and_expand_ret_type(
        al_head(xae_split_ret_refinement(ret, smap, tpset)),
        smap,
        tpset,
        effset
      );
      [[maybe_unused]] const auto _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap);
      const auto self = [&]() -> AlVal {
        const auto si = xae_trait_self_idx(params, al_head(tps), int64_t{0});
        if (si < int64_t{0}) {
          return int64_t{0};
        } else {
          return si;
        }
      }();
      const auto ar = xae_proper_list_len_loop(params, int64_t{0});
      if (al_truthy(is_def)) {
        const auto [ctrs, body] = xae_trait_split_ctrs(rest, nullptr);
        if (!al_is_pair(body)) {
          return xae_raise(al_cat("Trait error: default method ", mlow, " of trait ", tname, " has no body"));
        } else {
          [[maybe_unused]] const auto _bv = xae_validate_exprs_types(body, smap, tpset, effset);
          return std::vector<AlVal>{
            mlow,
            params,
            ret,
            eff,
            self,
            ar,
            ctrs,
            std::vector<AlVal>{
              al_if(al_truthy(has_eff), [&]() { return al_list(eff); }, [&]() { return nullptr; }),
              body,
            },
          };
        }
      } else {
        (void)(xae_trait_chk_contracts(rest, mlow, tname));
        return std::vector<AlVal>{mlow, params, ret, eff, self, ar, rest};
      }
    }
  }
}

/// Parses all methods of an effect-parameterized trait in declaration order.
// local
[[nodiscard]] AlVal xae_t18b_parse_trait_methods(auto ms, std::string tname, auto tps, auto tpset, auto effset, auto amap, auto seen, auto smap, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else {
    const auto rec = xae_t18b_parse_trait_method(al_head(ms), tname, tps, tpset, effset, amap, seen, smap);
    return xae_t18b_parse_trait_methods(
      al_tail(ms),
      tname,
      tps,
      tpset,
      effset,
      amap,
      al_put(seen, al_at_c<0>(rec), true),
      smap,
      al_cons(rec, acc)
    );
  }
}

/// True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause.
// local
[[nodiscard]] bool xae_t18b_ms_use_ep_p(auto ms, std::string ep) {
  if (!al_is_pair(ms)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto m = al_head(ms);
    return al_or(
      xae_t12_mentions_p(al_at_c<3>(m), ep),
      [&]() -> AlVal {
        return al_or(
          xae_t12_mentions_p(al_at_c<2>(m), ep),
          [&]() -> AlVal {
            return xae_t12_mentions_p(al_at_c<1>(m), ep);
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xae_t18b_ms_use_ep_p(al_tail(ms), ep);
  }
}

/// True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`.
// local
[[nodiscard]] bool xae_t18b_seffs_use_ep_p(auto seffs, std::string ep) {
  if (!al_is_pair(seffs)) {
    return false;
  } else if (al_truthy(xae_t12_mentions_p(al_tail(al_head(seffs)), ep))) {
    return true;
  } else {
    return xae_t18b_seffs_use_ep_p(al_tail(seffs), ep);
  }
}

/// Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument.
// local
[[nodiscard]] bool xae_t18b_chk_eparams_used(auto eps, auto ms, auto seffs, std::string tname) {
  if (!al_is_pair(eps)) {
    return true;
  } else if (xae_t18b_ms_use_ep_p(ms, al_head(eps)) || xae_t18b_seffs_use_ep_p(seffs, al_head(eps))) {
    return xae_t18b_chk_eparams_used(al_tail(eps), ms, seffs, tname);
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: effect parameter ", al_head(eps), " of trait ", tname, " is not used by any method")));
  }
}

/// Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk(auto ty, int64_t pol, auto effps, auto smap, auto acc) {
  if (al_truthy(xae_sym_bang_p(ty))) {
    return xae_evar_mark(ty, pol, effps, acc);
  } else if (!al_is_pair(ty)) {
    return acc;
  } else if (!al_truthy(xae_case_proper_p(ty))) {
    return acc;
  } else if (xae_t18b_eff_arg_p(ty)) {
    return xae_t18b_evar_walk_list(ty, pol, effps, smap, acc);
  } else if (!(al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty))))) {
    return xae_t18b_evar_walk_list(ty, int64_t{3}, effps, smap, acc);
  } else {
    const auto h = xae_unbang_type_str(al_head(ty));
    const auto as = al_tail(ty);
    if (al_equal(h, "fn") || al_equal(h, "function")) {
      const auto a1 = xae_t18b_evar_walk_list(
        al_if((al_is_pair(as) && al_is_pair(al_head(as))), [&]() { return al_head(as); }, [&]() { return nullptr; }),
        xae_evar_flip(pol),
        effps,
        smap,
        acc
      );
      const auto a2 = al_if((al_is_pair(as) && al_is_pair(al_tail(as))), [&]() { return xae_t18b_evar_walk(al_head(al_tail(as)), pol, effps, smap, a1); }, [&]() { return a1; });
      if (al_is_pair(as) && al_is_pair(al_tail(as)) && al_is_pair(al_tail(al_tail(as)))) {
        return xae_t18b_evar_walk(al_nth(int64_t{2}, as), pol, effps, smap, a2);
      } else {
        return a2;
      }
    } else if (al_equal(h, "dyn")) {
      return xae_t18b_evar_walk_dyn(as, pol, effps, smap, acc);
    } else if (al_equal(h, "record")) {
      return xae_t18b_evar_walk_rec(as, pol, effps, smap, acc);
    } else if (al_equal(h, "vec") || al_equal(h, "map")) {
      return xae_t18b_evar_walk_list(as, int64_t{3}, effps, smap, acc);
    } else if (al_truthy(xae_builtin_type_ctor_p(h))) {
      return xae_t18b_evar_walk_list(as, pol, effps, smap, acc);
    } else {
      return xae_t18b_evar_walk_uargs(as, al_get(smap, xae_evar_key(h)), pol, effps, smap, acc);
    }
  }
}

/// Walks a list of type expressions at one polarity.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_list(auto ts, int64_t pol, auto effps, auto smap, auto acc) {
  if (!al_is_pair(ts)) {
    return acc;
  } else {
    return xae_t18b_evar_walk_list(
      al_tail(ts),
      pol,
      effps,
      smap,
      xae_t18b_evar_walk(al_head(ts), pol, effps, smap, acc)
    );
  }
}

/// Walks user-type arguments using recorded variance list `vl`.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_uargs(auto as, auto vl, int64_t pol, auto effps, auto smap, auto acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    const auto p = ((xae_t18b_eff_arg_p(al_head(as)) && al_is_pair(vl) && al_eq(al_head(vl), al_sym("co"))) ? pol : int64_t{3});
    return xae_t18b_evar_walk_uargs(
      al_tail(as),
      al_if(al_is_pair(vl), [&]() { return al_tail(vl); }, [&]() { return nullptr; }),
      pol,
      effps,
      smap,
      xae_t18b_evar_walk(al_head(as), p, effps, smap, acc)
    );
  }
}

/// Walks `(record (:k T) ...)` field types at polarity `pol`.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_rec(auto as, int64_t pol, auto effps, auto smap, auto acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    const auto f = al_head(as);
    const auto ft = [&]() -> AlVal {
      if (al_is_pair(f) && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{2})) {
        return al_head(al_tail(f));
      } else if (al_is_pair(f) && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
        return al_nth(int64_t{2}, f);
      } else {
        return nullptr;
      }
    }();
    return xae_t18b_evar_walk_rec(
      al_tail(as),
      pol,
      effps,
      smap,
      al_if(al_is_null(ft), [&]() { return acc; }, [&]() { return xae_t18b_evar_walk(ft, pol, effps, smap, acc); })
    );
  }
}

/// Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_dyn(auto as, int64_t pol, auto effps, auto smap, auto acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(as));
    if (al_is_null(sp)) {
      return acc;
    } else {
      const auto vars = xae_t18b_trait_vars(al_at_c<0>(sp), smap);
      const auto a1 = xae_t18b_evar_walk_seff_args(al_at_c<1>(sp), vars, pol, effps, smap, acc);
      return xae_t18b_evar_walk_assoc_binds(al_at_c<2>(sp), effps, smap, a1);
    }
  }
}

/// Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`).
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_seff_args(auto es, auto vars, int64_t pol, auto effps, auto smap, auto acc) {
  if (!al_is_pair(es)) {
    return acc;
  } else {
    const auto v = al_if(al_is_pair(vars), [&]() { return al_head(vars); }, [&]() { return al_sym("inv"); });
    const auto p = [&]() -> AlVal {
      if (al_eq(v, al_sym("co"))) {
        return pol;
      } else if (al_eq(v, al_sym("contra"))) {
        return xae_evar_flip(pol);
      } else {
        return int64_t{3};
      }
    }();
    return xae_t18b_evar_walk_seff_args(
      al_tail(es),
      al_if(al_is_pair(vars), [&]() { return al_tail(vars); }, [&]() { return nullptr; }),
      pol,
      effps,
      smap,
      xae_t18b_evar_walk(al_head(es), p, effps, smap, acc)
    );
  }
}

/// Walks bound associated types in a `dyn` spec at invariant polarity `3`.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_assoc_binds(auto abinds, auto effps, auto smap, auto acc) {
  if (!al_is_pair(abinds)) {
    return acc;
  } else {
    return xae_t18b_evar_walk_assoc_binds(
      al_tail(abinds),
      effps,
      smap,
      xae_t18b_evar_walk(al_tail(al_head(abinds)), int64_t{3}, effps, smap, acc)
    );
  }
}

/// Walks all methods of a trait to accumulate per-effect-parameter polarities.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_methods(auto ms, auto effps, auto tpset, auto smap, auto acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    const auto ptys = xae_evar_expand(xae_t15_param_tys(al_at_c<1>(m), nullptr), smap, tpset, nullptr);
    const auto rty = xae_expand_type(al_at_c<2>(m), smap, tpset, AlMap{}, AlMap{});
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xae_t18b_evar_walk_list(ptys, int64_t{2}, effps, smap, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xae_t18b_evar_walk(rty, int64_t{1}, effps, smap, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xae_t18b_evar_walk(al_at_c<3>(m), int64_t{1}, effps, smap, _x_th_3);
    return xae_t18b_evar_walk_methods(al_tail(ms), effps, tpset, smap, _x_th_4);
  }
}

/// Propagates supertrait effect variances onto a subtrait's effect parameters.
// local
[[nodiscard]] AlVal xae_t18b_evar_walk_supers(auto seffs, auto effps, auto smap, auto acc) {
  if (!al_is_pair(seffs)) {
    return acc;
  } else {
    const auto se = al_head(seffs);
    const auto svars = xae_t18b_trait_vars(al_head(se), smap);
    return xae_t18b_evar_walk_supers(
      al_tail(seffs),
      effps,
      smap,
      xae_t18b_evar_walk_seff_args(al_tail(se), svars, int64_t{1}, effps, smap, acc)
    );
  }
}

/// Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`.
// local
[[nodiscard]] AlVal xae_t18b_pols_to_vars(auto eps, auto pols, auto acc) {
  if (!al_is_pair(eps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_map_get_or(pols, al_head(eps), int64_t{0});
    return xae_t18b_pols_to_vars(
      al_tail(eps),
      pols,
      al_cons([&]() -> AlVal {
        if (p == int64_t{2}) {
          return al_sym("contra");
        } else if (p == int64_t{3}) {
          return al_sym("inv");
        } else {
          return al_sym("co");
        }
      }(), acc)
    );
  }
}

/// Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait.
// local
[[nodiscard]] AlVal xae_t18b_compute_trait_vars(auto eps, auto ms, auto seffs, auto tpset, auto smap) {
  const auto effps = xae_tparam_set(eps, AlMap{});
  const auto p1 = xae_t18b_evar_walk_methods(ms, effps, tpset, smap, AlMap{});
  const auto p2 = xae_t18b_evar_walk_supers(seffs, effps, smap, p1);
  return xae_t18b_pols_to_vars(eps, p2, nullptr);
}

/// Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_trait(auto args, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto [tname, tps, eps] = xae_t18b_parse_trait_hdr(al_head(args), smap);
  const auto tpset = xae_tparam_set(tps, AlMap{});
  const auto effset = xae_tparam_set(eps, AlMap{});
  const auto body = al_tail(args);
  const auto has_sup = al_and(al_is_pair(body), [&]() -> AlVal { return xae_super_kw_p(al_head(body)); });
  const auto sup_es = [&]() -> AlVal {
    if (al_truthy(has_sup)) {
      if (!al_is_pair(al_tail(body))) {
        return xae_raise(al_cat("Trait error: :super of trait ", tname, " names no supertrait"));
      } else {
        const auto es = xae_super_spec_entries(al_head(al_tail(body)));
        if (al_is_null(es)) {
          return xae_raise(al_cat("Trait error: malformed :super clause in trait ", tname));
        } else {
          return es;
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto raw_items = al_if(al_truthy(has_sup), [&]() { return al_tail(al_tail(body)); }, [&]() { return body; });
  const auto [sups, smaps, seffs] = xae_t18b_parse_supers(
    sup_es,
    tname,
    tps,
    effset,
    smap,
    AlMap{},
    nullptr,
    nullptr,
    nullptr
  );
  const auto [aes, mitems] = xae_t15_split_trait_items(raw_items, nullptr, nullptr);
  if (al_is_null(mitems) && al_is_null(sups) && al_is_null(aes)) {
    return xae_raise(al_cat("Trait error: trait ", tname, " declares no methods"));
  } else {
    const auto assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, AlMap{}, nullptr);
    const auto smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, int64_t{0}), smap);
    const auto amap = xae_t15_assoc_map(assocs, AlMap{});
    const auto ms = xae_t18b_parse_trait_methods(
      mitems,
      tname,
      tps,
      tpset,
      effset,
      amap,
      AlMap{},
      smap1,
      nullptr
    );
    [[maybe_unused]] const auto _eu = xae_t18b_chk_eparams_used(eps, ms, seffs, tname);
    [[maybe_unused]] const auto _mm = xae_trait_chk_method_mods(ms, tname);
    [[maybe_unused]] const auto _fr = xae_trait_chk_free(ms, tname, genv);
    const auto vars = xae_t18b_compute_trait_vars(eps, ms, seffs, tpset, smap1);
    const auto trec = std::vector<AlVal>{tname, al_head(tps), ms, sups, tps, assocs, smaps};
    const auto smap2 = al_put(al_put(al_put(smap1, al_sym("__xat_any_trait"), true), xae_trait_key(tname), trec), al_sym(al_cat("__trait_eff:", tname)), std::vector<AlVal>{eps, vars, seffs});
    const auto g1 = xae_genv_with_structs(genv, smap2);
    const auto g2 = xae_trait_register_methods(ms, tname, g1);
    [[maybe_unused]] const auto _dc = al_if(al_is_null(al_tail(tps)), [&]() { return xae_trait_chk_defaults(ms, tname, al_head(tps), sups, xae_genv_structs(g2)); }, [&]() { return true; });
    return std::make_tuple(al_sym(tname), g2);
  }
}

/// Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header.
[[nodiscard]] bool xae_t18b_chk_hdr_shorthand(auto hdr, std::string ctx, auto smap) {
  if (!al_is_pair(hdr)) {
    return true;
  } else {
    const auto ps = al_if((al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))), [&]() { return al_tail(hdr); }, [&]() { return hdr; });
    return xae_t18b_chk_shorthand_list(ps, ctx, smap);
  }
}

/// Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters.
// local
[[nodiscard]] bool xae_t18b_chk_shorthand_list(auto ps, std::string ctx, auto smap) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && (!al_is_null(p)) && al_equal(al_string_downcase(al_str(p)), ":where")) {
      return true;
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      (void)(xae_t18b_chk_shorthand_traits(
        al_tail(p),
        al_string_downcase(al_str(al_head(p))),
        ctx,
        smap
      ));
      return xae_t18b_chk_shorthand_list(al_tail(ps), ctx, smap);
    } else {
      return xae_t18b_chk_shorthand_list(al_tail(ps), ctx, smap);
    }
  }
}

/// Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic.
// local
[[nodiscard]] bool xae_t18b_chk_shorthand_traits(auto trs, std::string tp, std::string ctx, auto smap) {
  if (!al_is_pair(trs)) {
    return true;
  } else {
    const auto tr = al_head(trs);
    if (al_is_sym(tr) &&
      (!al_is_null(tr)) &&
      al_is_pair(xae_t18b_trait_eps(al_string_downcase(al_str(tr)), smap))) {
      const auto tn = al_string_downcase(al_str(tr));
      return al_truthy(xae_raise(al_cat("Type error: constraint (", tp, " ", tn, ") in ", ctx, " must give the effect arguments of trait ", tn, "; write :where (", tn, " ", tp, " !e)")));
    } else {
      return xae_t18b_chk_shorthand_traits(al_tail(trs), tp, ctx, smap);
    }
  }
}

/// Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments.
[[nodiscard]] bool xae_t18b_validate_where_cons(auto wcons, std::string ctx, auto tpset, auto effset, auto smap) {
  if (!al_is_pair(wcons)) {
    return true;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait"))) {
      const auto tr = al_at_c<1>(c);
      const auto trec = xae_lookup_trait(tr, smap);
      if (al_is_null(trec)) {
        return al_truthy(xae_raise(al_cat("Type error: unknown trait ", tr, " in :where of ", ctx)));
      } else {
        const auto [targs, eargs, bad] = xae_t18b_split_eff_args(al_at_c<2>(c));
        const auto want_t = xae_proper_list_len_loop(xae_t15_trec_tps(trec), int64_t{0});
        const auto got_t = xae_proper_list_len_loop(targs, int64_t{0});
        const auto want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tr, smap), int64_t{0});
        const auto got_e = xae_proper_list_len_loop(eargs, int64_t{0});
        if (al_truthy(bad)) {
          return al_truthy(xae_raise(al_cat("Type error: malformed :where constraint for trait ", tr, " in ", ctx)));
        } else if (!(got_t == want_t)) {
          return al_truthy(xae_raise(al_cat("Type error: trait ", tr, " expects ", al_str(want_t), " type arguments, got ", al_str(got_t))));
        } else if (got_e > want_e) {
          return al_truthy(xae_raise(al_cat("Type error: trait ", tr, " expects at most ", al_str(want_e), " effect arguments, got ", al_str(got_e))));
        } else {
          (void)(xae_t18b_chk_eff_arg_list(eargs, effset, ctx));
          return xae_t18b_validate_where_cons(al_tail(wcons), ctx, tpset, effset, smap);
        }
      }
    } else {
      const auto anm = al_at_c<1>(c);
      const auto arec = xae_t15_lookup_assoc(anm, smap);
      if (al_is_null(arec)) {
        return al_truthy(xae_raise(al_cat("Type error: unknown associated type ", anm, " in :where of ", ctx)));
      } else {
        return xae_t18b_validate_where_cons(al_tail(wcons), ctx, tpset, effset, smap);
      }
    }
  }
}

/// True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`.
[[nodiscard]] bool xae_t18b_impl_needs_p(auto args, auto smap) {
  if (!(al_is_pair(args) && al_truthy(xae_case_proper_p(args)))) {
    return false;
  } else {
    const auto isp = al_and(
      xae_t15_impl_par_form_p(args),
      [&]() -> AlVal {
        return (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap))));
      }
    );
    const auto hdr = al_if(al_truthy(isp), [&]() { return al_head(al_tail(args)); }, [&]() { return al_head(args); });
    const auto tname = al_if((al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))), [&]() { return al_string_downcase(al_str(al_head(hdr))); }, [&]() { return ""; });
    return (((!(al_equal(tname, ""))) && (!(al_is_null(xae_t18b_trait_eff_rec(tname, smap))))) ||
      (al_is_pair(hdr) && xae_t18b_list_has_eff_arg_p(al_tail(hdr))) ||
      (al_truthy(isp) && al_is_pair(al_head(args)) && xae_t18b_par_hdr_has_t18b_p(al_head(args))));
  }
}

/// True when `xs` contains any effect argument shape.
// local
[[nodiscard]] bool xae_t18b_list_has_eff_arg_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t18b_eff_arg_p(al_head(xs))) {
    return true;
  } else {
    return xae_t18b_list_has_eff_arg_p(al_tail(xs));
  }
}

/// True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail.
// local
[[nodiscard]] bool xae_t18b_par_hdr_has_t18b_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_truthy(xae_sym_bang_p(al_head(ps)))) {
    return true;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), ":where")) {
    return true;
  } else {
    return xae_t18b_par_hdr_has_t18b_p(al_tail(ps));
  }
}

/// Builds an effect substitution map `ep_i -> norm(earg_i)`.
// local
[[nodiscard]] AlVal xae_t18b_build_esub(auto eps, auto eargs, auto acc) {
  if ((!al_is_pair(eps)) || (!al_is_pair(eargs))) {
    return acc;
  } else {
    return xae_t18b_build_esub(
      al_tail(eps),
      al_tail(eargs),
      al_put(acc, al_head(eps), xae_t18b_norm_eff(al_head(eargs), AlMap{}))
    );
  }
}

/// Normalizes every effect argument in `eargs` into a list of sorted capability-name lists.
// local
[[nodiscard]] AlVal xae_t18b_norm_eff_list(auto eargs, auto acc) {
  if (!al_is_pair(eargs)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_norm_eff_list(
      al_tail(eargs),
      al_cons(xae_t18b_norm_eff(al_head(eargs), AlMap{}), acc)
    );
  }
}

/// Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`.
// local
[[nodiscard]] AlVal xae_t18b_subst_eff_type(auto texpr, auto esub) {
  if (al_len(esub) == int64_t{0}) {
    return texpr;
  } else if (al_truthy(xae_sym_bang_p(texpr))) {
    const auto low = al_string_downcase(al_str(texpr));
    if (al_has(esub, low)) {
      return xae_t18b_nf_to_sexp(al_get(esub, low));
    } else {
      return texpr;
    }
  } else if (!al_is_pair(texpr)) {
    return texpr;
  } else if (!al_truthy(xae_case_proper_p(texpr))) {
    return texpr;
  } else if (xae_t18b_eff_arg_p(texpr)) {
    return xae_t18b_nf_to_sexp(xae_t18b_norm_eff(texpr, esub));
  } else if (al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto hs = al_string_downcase(al_str(al_head(texpr)));
    const auto as = al_tail(texpr);
    if ((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as))) {
      const auto nps = xae_t18b_subst_eff_type_list(al_head(as), esub, nullptr);
      const auto nr = xae_t18b_subst_eff_type(al_head(al_tail(as)), esub);
      if (al_is_pair(al_tail(al_tail(as)))) {
        const auto nf = xae_t18b_norm_eff(al_nth(int64_t{2}, as), esub);
        if (al_is_null(nf)) {
          return al_list(al_head(texpr), nps, nr);
        } else {
          return al_list(al_head(texpr), nps, nr, xae_t18b_nf_to_sexp(nf));
        }
      } else {
        return al_list(al_head(texpr), nps, nr);
      }
    } else if (al_equal(hs, "dyn")) {
      return al_cons(al_head(texpr), xae_t18b_subst_eff_type_list(as, esub, nullptr));
    } else {
      return al_cons(al_head(texpr), xae_t18b_subst_eff_type_list(as, esub, nullptr));
    }
  } else {
    return xae_t18b_subst_eff_type_list(texpr, esub, nullptr);
  }
}

/// Maps `xae-t18b-subst-eff-type` across a list.
// local
[[nodiscard]] AlVal xae_t18b_subst_eff_type_list(auto xs, auto esub, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_subst_eff_type_list(
      al_tail(xs),
      esub,
      al_cons(xae_t18b_subst_eff_type(al_head(xs), esub), acc)
    );
  }
}

/// Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint.
// local
[[nodiscard]] bool xae_t18b_chk_impl_det(auto eps, auto wcons, std::string tname) {
  if (!al_is_pair(eps)) {
    return true;
  } else if (xae_t18b_wcons_det_ep_p(wcons, al_head(eps))) {
    return xae_t18b_chk_impl_det(al_tail(eps), wcons, tname);
  } else {
    return al_truthy(xae_raise(al_cat("Impl error: effect parameter ", al_head(eps), " of impl of trait ", tname, " is not determined by a :where constraint")));
  }
}

/// True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`.
// local
[[nodiscard]] bool xae_t18b_wcons_det_ep_p(auto wcons, std::string ep) {
  if (!al_is_pair(wcons)) {
    return false;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait"))) {
      const auto [_ta, ea, _b] = xae_t18b_split_eff_args(al_at_c<2>(c));
      if (al_truthy(xae_t12_mentions_p(ea, ep))) {
        return true;
      } else {
        return xae_t18b_wcons_det_ep_p(al_tail(wcons), ep);
      }
    } else {
      return xae_t18b_wcons_det_ep_p(al_tail(wcons), ep);
    }
  }
}

/// Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_install_impl_defs(auto dfs, auto trec, std::string tname, std::string key, auto tpset, auto effset, auto esub, auto abinds, auto genv, auto tbl) {
  if (!al_is_pair(dfs)) {
    return std::make_tuple(tbl, genv);
  } else {
    const auto d = al_head(dfs);
    if (!(al_is_pair(d) &&
      al_truthy(xae_case_proper_p(d)) &&
      al_truthy(xae_impl_def_head_p(al_head(d))) &&
      al_is_pair(al_tail(d)) &&
      al_is_sym(al_head(al_tail(d))) &&
      (!al_is_null(al_head(al_tail(d)))))) {
      return xae_raise(al_cat("Impl error: malformed method definition in impl of trait ", tname));
    } else {
      const auto mlow = al_string_downcase(al_str(al_head(al_tail(d))));
      const auto rec = xae_trait_method_rec(al_at_c<2>(trec), mlow);
      if (al_is_null(rec)) {
        return xae_raise(al_cat("Impl error: trait ", tname, " has no method ", mlow));
      } else if (al_has(tbl, al_sym(al_at_c<0>(rec)))) {
        return xae_raise(al_cat("Impl error: duplicate method ", al_at_c<0>(rec), " in impl of trait ", tname, " for ", key));
      } else {
        const auto mnm = al_at_c<0>(rec);
        const auto params_raw = al_nth(int64_t{2}, d);
        [[maybe_unused]] const auto _ar = xae_impl_chk_arity(params_raw, rec, mnm, tname, key);
        const auto after = al_tail(al_tail(al_tail(d)));
        const auto has_ret = xae_return_arrow_p(after);
        const auto rawret = al_if(al_truthy(has_ret), [&]() { return xae_return_type_with_body(after, "impl"); }, [&]() { return nullptr; });
        const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
        const auto impl_eff = xae_defun_cap_spec(after1);
        const auto rem = xae_split_defun_cap(after1, effset);
        const auto exp_nf = xae_t18b_norm_eff(al_at_c<3>(rec), esub);
        const auto got_nf = xae_t18b_norm_eff(impl_eff, AlMap{});
        [[maybe_unused]] const auto _ec = al_if(al_equal(exp_nf, got_nf), [&]() { return true; }, [&]() { return xae_raise(al_cat("Impl error: method ", mnm, " of trait ", tname, " for ", key, " declares effects that differ from the trait")); });
        const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
        const auto body = al_at_c<3>(cinfo);
        const auto smap = xae_genv_structs(genv);
        const auto pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset);
        [[maybe_unused]] const auto _rv = al_if((al_at_c<2>(pinfo) >= int64_t{0}), [&]() { return xae_raise(al_cat("Impl error: method ", mnm, " of trait ", tname, " cannot take &rest parameters")); }, [&]() { return true; });
        [[maybe_unused]] const auto _rtv = [&]() -> AlVal {
          if (al_truthy(has_ret)) {
            return xae_validate_and_expand_ret_type(
              al_head(xae_split_ret_refinement(rawret, smap, tpset)),
              smap,
              tpset,
              effset
            );
          } else {
            return true;
          }
        }();
        [[maybe_unused]] const auto _bv = xae_validate_exprs_types(body, smap, tpset, effset);
        const auto binds = xae_trait_ctr_binds(al_at_c<1>(rec), params_raw, nullptr);
        const auto tctrs = al_if((al_len(rec) >= int64_t{7}), [&]() { return al_at_c<6>(rec); }, [&]() { return nullptr; });
        const auto treqs = xae_trait_ctr_preds(tctrs, "requires", binds, nullptr);
        const auto tens = xae_trait_ctr_preds(tctrs, "ensures", binds, nullptr);
        const auto preqs = al_append(al_at_c<1>(pinfo), al_append(treqs, al_at_c<0>(cinfo)));
        const auto pens = al_append(tens, al_at_c<1>(cinfo));
        const auto clenv = al_if(((al_len(tpset) > int64_t{0}) || (al_len(effset) > int64_t{0})), [&]() { return al_list(al_cons(al_sym("__xa_tscope"), al_cons(tpset, effset))); }, [&]() { return nullptr; });
        const auto clo = xae_make_clo_tr(
          al_at_c<0>(pinfo),
          body,
          clenv,
          genv,
          al_cat(tname, ":", key, ":", mnm),
          preqs,
          pens,
          al_at_c<2>(cinfo),
          xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
          al_if(al_truthy(has_ret), [&]() { return xae_ret_marker(al_head(xae_split_ret_refinement(rawret, smap, tpset)), tpset, smap); }, [&]() { return nullptr; }),
          int64_t{-1}
        );
        const auto ng = xae_env_define_global(
          al_sym(xae_xat_impl_name(tname, key, mnm)),
          clo,
          xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
        );
        return xae_t18b_install_impl_defs(
          al_tail(dfs),
          trec,
          tname,
          key,
          tpset,
          effset,
          esub,
          abinds,
          ng,
          al_put(tbl, al_sym(mnm), true)
        );
      }
    }
  }
}

/// Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_fill_defaults(auto ms, std::string tname, std::string key, auto submap, auto esub, auto tpset, auto effset, auto genv, auto tbl) {
  if (!al_is_pair(ms)) {
    return std::make_tuple(tbl, genv);
  } else {
    const auto rec = al_head(ms);
    const auto mnm = al_at_c<0>(rec);
    if ((!(al_is_null(al_get(tbl, al_sym(mnm))))) ||
      (al_len(rec) < int64_t{8}) ||
      (!al_is_vec(al_at_c<7>(rec)))) {
      return xae_t18b_fill_defaults(al_tail(ms), tname, key, submap, esub, tpset, effset, genv, tbl);
    } else {
      const auto dvec = al_at_c<7>(rec);
      const auto params_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at_c<1>(rec), submap), esub);
      const auto ret_raw = xae_t18b_subst_eff_type(xae_t15_subst_many(al_at_c<2>(rec), submap), esub);
      const auto smap = xae_genv_structs(genv);
      const auto pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, tpset, effset);
      const auto clo = xae_make_clo_tr(
        al_at_c<0>(pinfo),
        al_at_c<1>(dvec),
        nullptr,
        genv,
        al_cat(tname, ":", key, ":", mnm),
        al_at_c<1>(pinfo),
        nullptr,
        nullptr,
        xae_opt_pts(xae_params_ptypes(params_raw, tpset, smap)),
        xae_ret_marker(ret_raw, tpset, smap),
        int64_t{-1}
      );
      const auto ng = xae_env_define_global(
        al_sym(xae_xat_impl_name(tname, key, mnm)),
        clo,
        xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv)
      );
      return xae_t18b_fill_defaults(
        al_tail(ms),
        tname,
        key,
        submap,
        esub,
        tpset,
        effset,
        ng,
        al_put(tbl, al_sym(mnm), true)
      );
    }
  }
}

/// Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`.
[[nodiscard]] AlVal xae_t18b_eval_impl(auto args, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto isp = al_and(
    xae_t15_impl_par_form_p(args),
    [&]() -> AlVal {
      return (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap))));
    }
  );
  const auto hdr = al_if(al_truthy(isp), [&]() { return al_head(al_tail(args)); }, [&]() { return al_head(args); });
  const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
  if (!(al_is_pair(hdr) &&
    al_truthy(xae_case_proper_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return xae_raise("Impl error: expected (impl (Trait Type ...) ...)");
  } else {
    const auto tname = al_string_downcase(al_str(al_head(hdr)));
    const auto trec = xae_lookup_trait(tname, smap);
    if (al_is_null(trec)) {
      return xae_raise(al_cat("Impl error: unknown trait ", tname));
    } else {
      const auto [targets, eargs, bad] = xae_t18b_split_eff_args(al_tail(hdr));
      const auto tps = xae_t15_trec_tps(trec);
      const auto eps = xae_t18b_trait_eps(tname, smap);
      const auto want_t = xae_proper_list_len_loop(tps, int64_t{0});
      const auto got_t = xae_proper_list_len_loop(targets, int64_t{0});
      const auto want_e = xae_proper_list_len_loop(eps, int64_t{0});
      const auto got_e = xae_proper_list_len_loop(eargs, int64_t{0});
      if (al_truthy(bad)) {
        return xae_raise(al_cat("Impl error: malformed impl header for trait ", tname));
      } else if (!(want_t == got_t)) {
        return xae_raise(al_cat("Type error: trait ", tname, " expects ", al_str(want_t), " type arguments, got ", al_str(got_t)));
      } else if (got_e > want_e) {
        return xae_raise(al_cat("Impl error: trait ", tname, " expects at most ", al_str(want_e), " effect arguments, got ", al_str(got_e)));
      } else if (al_truthy(isp)) {
        return xae_t18b_eval_impl_par(
          al_head(args),
          targets,
          xae_t18b_pad_effs(eargs, want_e),
          items,
          trec,
          tname,
          eps,
          smap,
          genv
        );
      } else {
        return xae_t18b_eval_impl_conc(
          targets,
          xae_t18b_pad_effs(eargs, want_e),
          items,
          trec,
          tname,
          eps,
          smap,
          genv
        );
      }
    }
  }
}

/// Checks concrete impl effect arguments for forbidden effect variables before normalizing.
// local
[[nodiscard]] bool xae_t18b_chk_conc_effs(auto eargs, std::string tname, std::string key) {
  if (!al_is_pair(eargs)) {
    return true;
  } else {
    const auto fv = xae_t18b_first_eff_var(al_head(eargs));
    if (!al_is_null(fv)) {
      return al_truthy(xae_raise(al_cat("Impl error: concrete impl of trait ", tname, " for ", key, " cannot use effect variable ", fv)));
    } else {
      return xae_t18b_chk_conc_effs(al_tail(eargs), tname, key);
    }
  }
}

/// Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_impl_conc(auto targets, auto eargs, auto items, auto trec, std::string tname, auto eps, auto smap, auto genv) {
  const auto tys = xae_t15_chk_conc_targets(targets, tname, smap, nullptr);
  const auto key = xae_t15_tuple_key(tys);
  [[maybe_unused]] const auto _ce = xae_t18b_chk_conc_effs(eargs, tname, key);
  const auto pats = xae_t15_conc_pats(tys, nullptr);
  [[maybe_unused]] const auto _ov = xae_t15_chk_overlap(pats, key, tname, smap);
  [[maybe_unused]] const auto _dp = al_if(al_is_null(xae_lookup_impl(tname, key, smap)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Impl error: duplicate impl of trait ", tname, " for ", key)); });
  const auto esub = xae_t18b_build_esub(eps, eargs, AlMap{});
  const auto neffs = xae_t18b_norm_eff_list(eargs, nullptr);
  const auto [abs, dfs] = xae_t15_split_trait_items(items, nullptr, nullptr);
  const auto abinds = xae_t15_parse_impl_assocs(abs, trec, tname, key, AlMap{}, smap, AlMap{});
  const auto submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, AlMap{});
  const auto [tbl1, g1] = xae_t18b_install_impl_defs(
    dfs,
    trec,
    tname,
    key,
    AlMap{},
    AlMap{},
    esub,
    abinds,
    genv,
    AlMap{}
  );
  const auto [tbl2, g2] = xae_t18b_fill_defaults(
    al_at_c<2>(trec),
    tname,
    key,
    submap,
    esub,
    AlMap{},
    AlMap{},
    g1,
    tbl1
  );
  [[maybe_unused]] const auto _cm = xae_impl_chk_complete(al_at_c<2>(trec), tbl2, tname, key);
  const auto sm0 = xae_genv_structs(g2);
  const auto old_ps = al_map_get_or(sm0, al_sym(al_cat("__impl_pats:", tname)), nullptr);
  const auto ent = std::vector<AlVal>{key, pats, nullptr, abinds, targets};
  const auto pend = std::vector<AlVal>{tname, key, targets, AlMap{}, nullptr, abinds, trec};
  const auto sm1 = al_put(al_put(al_put(al_put(al_put(sm0, xae_impl_key(tname, key), tbl2), al_sym(al_cat("__impl_pats:", tname)), al_cons(ent, old_ps)), al_sym(al_cat("__impl_at:", tname, ":", key)), abinds), al_sym(al_cat("__impl_eff:", tname, ":", key)), std::vector<AlVal>{al_sym("conc"), neffs}), al_sym("__xat_t15_pending"), al_cons(pend, al_map_get_or(sm0, al_sym("__xat_t15_pending"), nullptr)));
  return std::make_tuple(al_sym(al_cat(tname, ":", key)), xae_genv_with_structs(g2, sm1));
}

/// Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_impl_par(auto tpdecls, auto targets, auto eargs, auto items, auto trec, std::string tname, auto trait_eps, auto smap, auto genv) {
  [[maybe_unused]] const auto _sh = xae_t18b_chk_shorthand_list(tpdecls, al_cat("impl ", tname), smap);
  const auto [tps, eps, cns, wcons] = xae_parse_fn_tparams_loop(
    tpdecls,
    al_cat("impl ", tname),
    AlMap{},
    nullptr,
    nullptr,
    nullptr
  );
  if (al_is_null(tps)) {
    return xae_raise(al_cat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"));
  } else {
    const auto tpset = xae_tparam_set(tps, AlMap{});
    const auto effset = xae_tparam_set(eps, AlMap{});
    const auto cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
    [[maybe_unused]] const auto _wc = xae_t18b_validate_where_cons(wcons, al_cat("impl ", tname), tpset, effset, smap);
    [[maybe_unused]] const auto _dt = xae_t18b_chk_impl_det(eps, wcons, tname);
    [[maybe_unused]] const auto _ea = xae_t18b_chk_eff_arg_list(eargs, effset, al_cat("impl ", tname));
    const auto [pats, _seen] = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, AlMap{}, nullptr, nullptr);
    const auto key = xae_t15_pat_key(pats, nullptr);
    [[maybe_unused]] const auto _ov = xae_t15_chk_overlap(pats, key, tname, smap);
    [[maybe_unused]] const auto _dp = al_if(al_is_null(xae_lookup_impl(tname, key, smap)), [&]() { return true; }, [&]() { return xae_raise(al_cat("Impl error: duplicate impl of trait ", tname, " for ", key)); });
    [[maybe_unused]] const auto _cv = xae_impl_par_chk_cons(cns2, tname, key, smap);
    const auto esub = xae_t18b_build_esub(trait_eps, eargs, AlMap{});
    const auto [abs, dfs] = xae_t15_split_trait_items(items, nullptr, nullptr);
    const auto abinds = xae_t15_parse_impl_assocs(abs, trec, tname, key, tpset, smap, AlMap{});
    const auto submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, AlMap{});
    const auto [tbl1, g1] = xae_t18b_install_impl_defs(
      dfs,
      trec,
      tname,
      key,
      tpset,
      effset,
      esub,
      abinds,
      genv,
      AlMap{}
    );
    const auto [tbl2, g2] = xae_t18b_fill_defaults(
      al_at_c<2>(trec),
      tname,
      key,
      submap,
      esub,
      tpset,
      effset,
      g1,
      tbl1
    );
    [[maybe_unused]] const auto _cm = xae_impl_chk_complete(al_at_c<2>(trec), tbl2, tname, key);
    const auto sm0 = xae_genv_structs(g2);
    const auto old_ps = al_map_get_or(sm0, al_sym(al_cat("__impl_pats:", tname)), nullptr);
    const auto ent = std::vector<AlVal>{key, pats, cns2, abinds, targets};
    const auto pend = std::vector<AlVal>{tname, key, targets, tpset, cns2, abinds, trec};
    const auto sm1 = al_put(al_put(al_put(al_put(al_put(sm0, xae_impl_key(tname, key), tbl2), al_sym(al_cat("__impl_pats:", tname)), al_cons(ent, old_ps)), al_sym(al_cat("__impl_at:", tname, ":", key)), abinds), al_sym(al_cat("__impl_eff:", tname, ":", key)), std::vector<AlVal>{al_sym("par"), tps, eps, wcons, eargs, pats}), al_sym("__xat_t15_pending"), al_cons(pend, al_map_get_or(sm0, al_sym("__xat_t15_pending"), nullptr)));
    return std::make_tuple(al_sym(al_cat(tname, ":", key)), xae_genv_with_structs(g2, sm1));
  }
}

/// Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic.
// local
[[nodiscard]] bool xae_t18b_chk_no_dyn_eff(auto e, std::string tname) {
  if (al_is_null(e)) {
    return true;
  } else if (al_is_sym(e)) {
    if (al_equal(al_string_downcase(al_str(e)), "!dyn")) {
      return al_truthy(xae_raise(al_cat("Type error: !dyn is not an effect argument of (dyn ", tname, ")")));
    } else {
      return true;
    }
  } else if (al_is_pair(e)) {
    (void)(xae_t18b_chk_no_dyn_eff(al_head(e), tname));
    return xae_t18b_chk_no_dyn_eff(al_tail(e), tname);
  } else {
    return true;
  }
}

/// Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic.
// local
[[nodiscard]] AlVal xae_t18b_parse_dyn_assoc(auto x, std::string tname) {
  if (al_is_pair(x) &&
    al_truthy(xae_case_proper_p(x)) &&
    (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{3}) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    al_equal(al_string_downcase(al_str(al_head(x))), "=") &&
    al_is_pair(al_head(al_tail(x))) &&
    al_truthy(xae_case_proper_p(al_head(al_tail(x)))) &&
    (xae_proper_list_len_loop(al_head(al_tail(x)), int64_t{0}) == int64_t{1}) &&
    al_is_sym(al_head(al_head(al_tail(x)))) &&
    (!al_is_null(al_head(al_head(al_tail(x)))))) {
    return al_cons(al_string_downcase(al_str(al_head(al_head(al_tail(x))))), al_nth(int64_t{2}, x));
  } else {
    return xae_raise(al_cat("Type error: malformed dyn binding ", xae_format_sexp(x), " in (dyn ", tname, ")"));
  }
}

/// Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_parse_dyn_items(auto xs, std::string tname, auto eacc, auto aacc, auto seen, bool in_assoc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(eacc), al_reverse(aacc));
  } else {
    const auto x = al_head(xs);
    if ((!in_assoc) && xae_t18b_eff_arg_p(x)) {
      (void)(xae_t18b_chk_no_dyn_eff(x, tname));
      return xae_t18b_parse_dyn_items(al_tail(xs), tname, al_cons(x, eacc), aacc, seen, false);
    } else if (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "=")) {
      const auto ab = xae_t18b_parse_dyn_assoc(x, tname);
      if (al_has(seen, al_head(ab))) {
        return xae_raise(al_cat("Type error: duplicate associated type binding ", al_head(ab), " in (dyn ", tname, ")"));
      } else {
        return xae_t18b_parse_dyn_items(
          al_tail(xs),
          tname,
          eacc,
          al_cons(ab, aacc),
          al_put(seen, al_head(ab), true),
          true
        );
      }
    } else {
      return xae_raise(al_cat("Type error: malformed dyn type (dyn (", tname, " ...))"));
    }
  }
}

/// Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`.
[[nodiscard]] AlVal xae_t18b_parse_dyn_spec(auto spec) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    return std::vector<AlVal>{al_string_downcase(al_str(spec)), nullptr, nullptr};
  } else if (al_is_pair(spec) &&
    al_truthy(xae_case_proper_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    const auto tname = al_string_downcase(al_str(al_head(spec)));
    const auto [eargs, abinds] = xae_t18b_parse_dyn_items(al_tail(spec), tname, nullptr, nullptr, AlMap{}, false);
    return std::vector<AlVal>{tname, eargs, abinds};
  } else {
    return xae_raise(al_cat("Type error: malformed dyn type (dyn ", xae_format_sexp(spec), ")"));
  }
}

/// Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed.
[[nodiscard]] AlVal xae_t18b_try_parse_dyn_spec(auto spec) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    return std::vector<AlVal>{al_string_downcase(al_str(spec)), nullptr, nullptr};
  } else if (al_is_pair(spec) &&
    al_truthy(xae_case_proper_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    return xae_t18b_try_dyn_items(
      al_tail(spec),
      al_string_downcase(al_str(al_head(spec))),
      nullptr,
      nullptr,
      false
    );
  } else {
    return nullptr;
  }
}

/// Non-throwing parser for `dyn-spec` trailing items.
// local
[[nodiscard]] AlVal xae_t18b_try_dyn_items(auto xs, std::string tname, auto eacc, auto aacc, bool in_assoc) {
  if (!al_is_pair(xs)) {
    return std::vector<AlVal>{tname, al_reverse(eacc), al_reverse(aacc)};
  } else {
    const auto x = al_head(xs);
    if ((!in_assoc) && xae_t18b_eff_arg_p(x)) {
      return xae_t18b_try_dyn_items(al_tail(xs), tname, al_cons(x, eacc), aacc, false);
    } else if (al_is_pair(x) &&
      al_truthy(xae_case_proper_p(x)) &&
      (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{3}) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "=") &&
      al_is_pair(al_head(al_tail(x))) &&
      al_truthy(xae_case_proper_p(al_head(al_tail(x)))) &&
      (xae_proper_list_len_loop(al_head(al_tail(x)), int64_t{0}) == int64_t{1}) &&
      al_is_sym(al_head(al_head(al_tail(x)))) &&
      (!al_is_null(al_head(al_head(al_tail(x)))))) {
      return xae_t18b_try_dyn_items(
        al_tail(xs),
        tname,
        eacc,
        al_cons(al_cons(al_string_downcase(al_str(al_head(al_head(al_tail(x))))), al_nth(int64_t{2}, x)), aacc),
        true
      );
    } else {
      return nullptr;
    }
  }
}

/// Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`.
[[nodiscard]] bool xae_t18b_validate_dyn_bangs([[maybe_unused]] auto texpr, auto args) {
  if (!(al_is_pair(args) && al_is_null(al_tail(args)))) {
    return al_truthy(xae_raise("Type error: dyn expects 1 type argument"));
  } else {
    const auto sp = xae_t18b_parse_dyn_spec(al_head(args));
    return xae_t18b_validate_dyn_abinds_bangs(al_at_c<2>(sp));
  }
}

/// Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside).
// local
[[nodiscard]] bool xae_t18b_validate_dyn_abinds_bangs(auto abinds) {
  if (!al_is_pair(abinds)) {
    return true;
  } else {
    (void)(xae_validate_type_expr_bangs_in(al_tail(al_head(abinds)), nullptr, nullptr));
    return xae_t18b_validate_dyn_abinds_bangs(al_tail(abinds));
  }
}

/// True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation.
[[nodiscard]] bool xae_t18b_dyn_has_unique_p(auto texpr) {
  if (!(al_is_pair(al_tail(texpr)) && al_is_null(al_tail(al_tail(texpr))))) {
    return false;
  } else {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(al_tail(texpr)));
    if (al_is_null(sp)) {
      return false;
    } else {
      return xae_t18b_abinds_have_unique_p(al_at_c<2>(sp));
    }
  }
}

/// Walks bound associated types checking `xae-type-has-unique-p`.
// local
[[nodiscard]] bool xae_t18b_abinds_have_unique_p(auto abinds) {
  if (!al_is_pair(abinds)) {
    return false;
  } else if (al_truthy(xae_type_has_unique_p(al_tail(al_head(abinds))))) {
    return true;
  } else {
    return xae_t18b_abinds_have_unique_p(al_tail(abinds));
  }
}

/// Shape check for `(dyn ...)` inside `xae-type-expr-p`.
[[nodiscard]] bool xae_t18b_dyn_type_expr_p(auto args, auto smap, auto tpset) {
  return (al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_truthy([&]() -> AlVal {
      const auto sp = xae_t18b_try_parse_dyn_spec(al_head(args));
      return ((!al_is_null(sp)) && xae_t18b_abinds_type_expr_p(al_at_c<2>(sp), smap, tpset));
    }()));
}

/// Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`.
// local
[[nodiscard]] bool xae_t18b_abinds_type_expr_p(auto abinds, auto smap, auto tpset) {
  if (!al_is_pair(abinds)) {
    return true;
  } else if (al_truthy(xae_type_expr_p(al_tail(al_head(abinds)), smap, tpset))) {
    return xae_t18b_abinds_type_expr_p(al_tail(abinds), smap, tpset);
  } else {
    return false;
  }
}

/// Collects alias references inside bound associated types of `(dyn ...)`.
[[nodiscard]] AlVal xae_t18b_alias_refs_dyn(auto texpr, auto tpset, auto smap, auto acc) {
  if (!(al_is_pair(al_tail(texpr)) && al_is_null(al_tail(al_tail(texpr))))) {
    return acc;
  } else {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(al_tail(texpr)));
    if (al_is_null(sp)) {
      return acc;
    } else {
      return xae_t18b_alias_refs_abinds(al_at_c<2>(sp), tpset, smap, acc);
    }
  }
}

/// Accumulates alias references across `abinds`.
// local
[[nodiscard]] AlVal xae_t18b_alias_refs_abinds(auto abinds, auto tpset, auto smap, auto acc) {
  if (!al_is_pair(abinds)) {
    return acc;
  } else {
    return xae_t18b_alias_refs_abinds(
      al_tail(abinds),
      tpset,
      smap,
      xae_alias_refs_loop(al_tail(al_head(abinds)), tpset, smap, acc)
    );
  }
}

/// Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_expand_dyn_in(auto texpr, auto smap, auto tpset, auto submap, auto visiting, int64_t budget) {
  const auto args = al_tail(texpr);
  if (!(al_is_pair(args) && al_is_null(al_tail(args)))) {
    return std::make_tuple(texpr, int64_t{1}, budget);
  } else {
    const auto spec = al_head(args);
    if (al_is_sym(spec)) {
      return std::make_tuple(texpr, int64_t{1}, budget);
    } else if (!(al_is_pair(spec) && al_truthy(xae_case_proper_p(spec)) && al_is_sym(al_head(spec)))) {
      return std::make_tuple(texpr, int64_t{1}, budget);
    } else {
      const auto [nitems, sz, b1] = xae_t18b_expand_dyn_items(
        al_tail(spec),
        smap,
        tpset,
        submap,
        visiting,
        budget,
        nullptr,
        int64_t{1}
      );
      return std::make_tuple(al_list(al_head(texpr), al_cons(al_head(spec), nitems)), al_fx_add(int64_t{1}, sz), b1);
    }
  }
}

/// Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18b_expand_dyn_items(auto xs, auto smap, auto tpset, auto submap, auto visiting, int64_t budget, auto acc, int64_t sz) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), sz, budget);
  } else {
    const auto x = al_head(xs);
    if (xae_t18b_eff_arg_p(x)) {
      const auto se0 = al_if(al_is_sym(x), [&]() { return xae_subst_eff(x, submap); }, [&]() { return xae_subst_eff_elems(x, submap, nullptr); });
      const auto se = al_if(al_is_null(se0), [&]() { return al_sym("!pure"); }, [&]() { return se0; });
      return xae_t18b_expand_dyn_items(
        al_tail(xs),
        smap,
        tpset,
        submap,
        visiting,
        budget,
        al_cons(se, acc),
        al_fx_add(sz, int64_t{1})
      );
    } else if (al_is_pair(x) &&
      (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{3}) &&
      al_is_sym(al_head(x)) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "=")) {
      const auto [et, esz, b1] = xae_expand_type_in(al_nth(int64_t{2}, x), smap, tpset, submap, visiting, budget);
      return xae_t18b_expand_dyn_items(
        al_tail(xs),
        smap,
        tpset,
        submap,
        visiting,
        b1,
        al_cons(al_list(al_head(x), al_head(al_tail(x)), et), acc),
        al_fx_add(sz, esz)
      );
    } else {
      return xae_t18b_expand_dyn_items(
        al_tail(xs),
        smap,
        tpset,
        submap,
        visiting,
        budget,
        al_cons(x, acc),
        al_fx_add(sz, int64_t{1})
      );
    }
  }
}

/// Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`).
[[nodiscard]] AlVal xae_t18b_mod_rw_dyn_spec(auto spec, auto tpset, auto env) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    return xae_mod_rw_sym(spec, AlMap{}, nullptr, env);
  } else if (al_is_pair(spec) &&
    al_truthy(xae_case_proper_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    return al_cons(xae_mod_rw_sym(al_head(spec), AlMap{}, nullptr, env), xae_t18b_mod_rw_dyn_items(al_tail(spec), tpset, env, nullptr));
  } else {
    return spec;
  }
}

/// Module-flattens the effect and associated-type binding items of a `dyn-spec`.
// local
[[nodiscard]] AlVal xae_t18b_mod_rw_dyn_items(auto xs, auto tpset, auto env, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(xs);
    return xae_t18b_mod_rw_dyn_items(
      al_tail(xs),
      tpset,
      env,
      al_cons([&]() -> AlVal {
        if (al_is_pair(x) &&
          (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{3}) &&
          al_is_sym(al_head(x)) &&
          al_equal(al_string_downcase(al_str(al_head(x))), "=") &&
          al_is_pair(al_head(al_tail(x))) &&
          al_is_sym(al_head(al_head(al_tail(x))))) {
          return al_list(
            al_head(x),
            al_list(xae_mod_rw_sym(al_head(al_head(al_tail(x))), AlMap{}, nullptr, env)),
            xae_mod_rw_type(al_nth(int64_t{2}, x), tpset, env)
          );
        } else {
          return x;
        }
      }(), acc)
    );
  }
}

/// Module-flattens a `(dyn ...)` type expression.
[[nodiscard]] AlVal xae_t18b_mod_rw_dyn_type(auto texpr, auto tpset, auto env) {
  if (al_is_pair(al_tail(texpr)) && al_is_null(al_tail(al_tail(texpr)))) {
    return al_list(al_head(texpr), xae_t18b_mod_rw_dyn_spec(al_head(al_tail(texpr)), tpset, env));
  } else {
    return texpr;
  }
}

/// Module-flattens a `(pack-dyn spec expr)` expression.
[[nodiscard]] AlVal xae_t18b_mod_rw_pack_dyn(auto hd, auto args, auto lex, auto env) {
  if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args)))) {
    return al_list(
      hd,
      xae_t18b_mod_rw_dyn_spec(al_head(args), xae_mod_env_tpset(env), env),
      xae_mod_rw_expr(al_head(al_tail(args)), lex, env)
    );
  } else {
    return al_cons(hd, xae_mod_rw_exprs(args, lex, env));
  }
}

/// True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections.
// local
[[nodiscard]] bool xae_t18b_mentions_self_p(auto texpr, std::string tp, auto smap) {
  if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    return al_equal(al_string_downcase(al_str(texpr)), tp);
  } else if (al_truthy(xae_t12_quote_type_p(texpr)) || al_truthy(xae_sym_bang_p(texpr))) {
    return false;
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto hs = al_string_downcase(al_str(al_head(texpr)));
    if ((!(al_is_null(xae_t15_lookup_assoc(hs, smap)))) &&
      al_is_pair(al_tail(texpr)) &&
      al_is_null(al_tail(al_tail(texpr))) &&
      al_is_sym(al_head(al_tail(texpr))) &&
      (!al_is_null(al_head(al_tail(texpr)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(texpr)))), tp)) {
      return false;
    } else if (al_truthy(xae_t15_record_head_p(hs))) {
      return xae_t18b_rec_mentions_self_p(al_tail(texpr), tp, smap);
    } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
      return ((al_is_pair(al_tail(texpr)) &&
          xae_t18b_list_mentions_self_p(al_head(al_tail(texpr)), tp, smap)) ||
        (al_is_pair(al_tail(texpr)) &&
          al_is_pair(al_tail(al_tail(texpr))) &&
          xae_t18b_mentions_self_p(al_nth(int64_t{2}, texpr), tp, smap)));
    } else {
      return xae_t18b_list_mentions_self_p(al_tail(texpr), tp, smap);
    }
  } else if (al_is_pair(texpr)) {
    return (xae_t18b_mentions_self_p(al_head(texpr), tp, smap) ||
      xae_t18b_mentions_self_p(al_tail(texpr), tp, smap));
  } else {
    return false;
  }
}

/// Checks whether any field type in a raw `(record ...)` body mentions `tp`.
// local
[[nodiscard]] bool xae_t18b_rec_mentions_self_p(auto xs, std::string tp, auto smap) {
  if (!al_is_pair(xs)) {
    return false;
  } else {
    const auto f = al_head(xs);
    const auto ft = [&]() -> AlVal {
      if (al_is_pair(f) && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{2})) {
        return al_head(al_tail(f));
      } else if (al_is_pair(f) && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
        return al_nth(int64_t{2}, f);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(ft)) && xae_t18b_mentions_self_p(ft, tp, smap)) {
      return true;
    } else {
      return xae_t18b_rec_mentions_self_p(al_tail(xs), tp, smap);
    }
  }
}

/// Checks whether any element in `xs` mentions `tp` outside direct associated-type projections.
// local
[[nodiscard]] bool xae_t18b_list_mentions_self_p(auto xs, std::string tp, auto smap) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t18b_mentions_self_p(al_head(xs), tp, smap)) {
    return true;
  } else {
    return xae_t18b_list_mentions_self_p(al_tail(xs), tp, smap);
  }
}

/// Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not.
// local
[[nodiscard]] AlVal xae_t18b_obj_safe_reason(std::string tname, auto smap, auto seen) {
  const auto trec = xae_lookup_trait(tname, smap);
  if (al_is_null(trec)) {
    return nullptr;
  } else if (al_has(seen, tname)) {
    return nullptr;
  } else {
    const auto own = xae_t18b_own_safe_reason(trec, smap);
    if (!al_is_null(own)) {
      return own;
    } else {
      return xae_t18b_supers_obj_safe_reason(al_at_c<3>(trec), smap, al_put(seen, tname, true));
    }
  }
}

/// Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
/// nowhere else), or nil when it passes them.
// local
[[nodiscard]] AlVal xae_t18b_own_safe_reason(auto trec, auto smap) {
  const auto tps = xae_t15_trec_tps(trec);
  const auto ntps = xae_proper_list_len_loop(tps, int64_t{0});
  if (!(ntps == int64_t{1})) {
    return al_cat("it has ", al_str(ntps), " type parameters (dyn needs exactly one)");
  } else {
    return xae_t18b_methods_obj_safe_reason(al_at_c<2>(trec), al_head(tps), smap);
  }
}

/// Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil.
// local
[[nodiscard]] AlVal xae_t18b_methods_obj_safe_reason(auto ms, std::string tp, auto smap) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else {
    const auto m = al_head(ms);
    const auto mnm = al_at_c<0>(m);
    const auto ps = al_at_c<1>(m);
    const auto ret = al_at_c<2>(m);
    const auto p0ok = (al_is_pair(ps) &&
      al_is_pair(al_head(ps)) &&
      al_is_pair(al_tail(al_head(ps))) &&
      al_is_sym(al_head(al_tail(al_head(ps)))) &&
      (!al_is_null(al_head(al_tail(al_head(ps))))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(ps))))), tp));
    const auto rest_ptys = al_if(al_is_pair(ps), [&]() { return xae_t15_param_tys(al_tail(ps), nullptr); }, [&]() { return nullptr; });
    if (!al_truthy(p0ok)) {
      return al_cat("method ", mnm, " does not take Self as its first parameter");
    } else if (xae_t18b_list_mentions_self_p(rest_ptys, tp, smap) ||
      xae_t18b_mentions_self_p(ret, tp, smap)) {
      return al_cat("method ", mnm, " mentions Self outside its receiver");
    } else {
      return xae_t18b_methods_obj_safe_reason(al_tail(ms), tp, smap);
    }
  }
}

/// Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
/// de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
// local
[[nodiscard]] AlVal xae_t18b_supers_obj_safe_reason(auto sups, auto smap, auto seen) {
  if (!al_is_pair(sups)) {
    return nullptr;
  } else {
    const auto s = al_head(sups);
    const auto trec = xae_lookup_trait(s, smap);
    if (al_has(seen, s)) {
      return xae_t18b_supers_obj_safe_reason(al_tail(sups), smap, seen);
    } else if (al_is_pair(xae_t18b_trait_eps(s, smap)) ||
      (al_truthy(trec) && (!(al_is_null(xae_t18b_own_safe_reason(trec, smap)))))) {
      return al_cat("supertrait ", s, " is not object safe");
    } else {
      return xae_t18b_supers_obj_safe_reason(
        al_append(al_tail(sups), al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return al_at_c<3>(trec); })),
        smap,
        al_put(seen, s, true)
      );
    }
  }
}

/// Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure.
[[nodiscard]] bool xae_t18b_chk_object_safe(std::string tname, auto smap) {
  const auto trec = xae_lookup_trait(tname, smap);
  if (al_is_null(trec)) {
    return al_truthy(xae_raise(al_cat("Type error: unknown trait ", tname, " in a dyn type")));
  } else {
    const auto reason = xae_t18b_obj_safe_reason(tname, smap, AlMap{});
    if (al_is_null(reason)) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Trait error: trait ", tname, " is not object safe: ", reason)));
    }
  }
}

/// Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`.
// local
[[nodiscard]] AlVal xae_t18b_dfs_traits(std::string tname, auto smap) {
  const auto [ord, _vis] = xae_t18b_dfs_visit(tname, smap, AlMap{}, nullptr);
  return al_reverse(ord);
}

/// Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_dfs_visit(std::string tname, auto smap, auto vis, auto acc) {
  if (al_has(vis, tname)) {
    return std::make_tuple(acc, vis);
  } else {
    const auto trec = xae_lookup_trait(tname, smap);
    if (al_is_null(trec)) {
      return std::make_tuple(acc, vis);
    } else {
      return xae_t18b_dfs_visit_list(
        al_at_c<3>(trec),
        smap,
        al_put(vis, tname, true),
        al_cons(tname, acc)
      );
    }
  }
}

/// Visits each supertrait in `:super` declaration order, threading `vis` and `acc`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_dfs_visit_list(auto sups, auto smap, auto vis, auto acc) {
  if (!al_is_pair(sups)) {
    return std::make_tuple(acc, vis);
  } else {
    const auto [a1, v1] = xae_t18b_dfs_visit(al_head(sups), smap, vis, acc);
    return xae_t18b_dfs_visit_list(al_tail(sups), smap, v1, a1);
  }
}

/// Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`.
[[nodiscard]] AlVal xae_t18b_dyn_slots(std::string tname, auto smap) {
  return xae_t18b_collect_slots(xae_t18b_dfs_traits(tname, smap), smap, nullptr);
}

/// Appends each trait's methods in declaration order across canonical trait list `trs`.
// local
[[nodiscard]] AlVal xae_t18b_collect_slots(auto trs, auto smap, auto acc) {
  if (!al_is_pair(trs)) {
    return al_reverse(acc);
  } else {
    const auto trec = xae_lookup_trait(al_head(trs), smap);
    return xae_t18b_collect_slots(
      al_tail(trs),
      smap,
      al_if(al_is_null(trec), [&]() { return acc; }, [&]() { return xae_t18b_append_mslots(al_head(trs), al_at_c<2>(trec), acc); })
    );
  }
}

/// Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`.
// local
[[nodiscard]] AlVal xae_t18b_append_mslots(std::string tr, auto ms, auto acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    const auto m = al_head(ms);
    return xae_t18b_append_mslots(
      tr,
      al_tail(ms),
      al_cons(std::vector<AlVal>{tr, al_at_c<0>(m), al_at_c<5>(m)}, acc)
    );
  }
}

/// Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent.
[[nodiscard]] int64_t xae_t18b_dyn_method_slot(std::string dyn_tr, std::string want_tr, std::string mname, auto smap) {
  return xae_t18b_find_slot(xae_t18b_dyn_slots(dyn_tr, smap), want_tr, mname, int64_t{0});
}

/// Linear search over canonical vtable slots for `(want-tr, mname)`.
// local
[[nodiscard]] int64_t xae_t18b_find_slot(auto slots, std::string want_tr, std::string mname, int64_t idx) {
  if (!al_is_pair(slots)) {
    return int64_t{-1};
  } else {
    const auto s = al_head(slots);
    if (al_equal(al_at_c<0>(s), want_tr) && al_equal(al_at_c<1>(s), mname)) {
      return idx;
    } else {
      return xae_t18b_find_slot(al_tail(slots), want_tr, mname, al_fx_add(idx, int64_t{1}));
    }
  }
}

/// Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits.
// local
[[nodiscard]] AlVal xae_t18b_all_dyn_assocs(std::string tname, auto smap) {
  return xae_t18b_all_assocs_loop(xae_t18b_dfs_traits(tname, smap), smap, AlMap{});
}

/// Inserts each trait's associated types into `acc`.
// local
[[nodiscard]] AlVal xae_t18b_all_assocs_loop(auto trs, auto smap, auto acc) {
  if (!al_is_pair(trs)) {
    return acc;
  } else {
    const auto trec = xae_lookup_trait(al_head(trs), smap);
    return xae_t18b_all_assocs_loop(
      al_tail(trs),
      smap,
      al_if(al_is_null(trec), [&]() { return acc; }, [&]() { return xae_t18b_put_assocs(xae_t15_trec_assocs(trec), al_head(trs), acc); })
    );
  }
}

/// Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`.
// local
[[nodiscard]] AlVal xae_t18b_put_assocs(auto as, std::string tr, auto acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    return xae_t18b_put_assocs(al_tail(as), tr, al_put(acc, al_at_c<0>(al_head(as)), tr));
  }
}

/// Builds lowercase lookup map from `((anm . T) ...)` assoc bindings.
// local
[[nodiscard]] AlVal xae_t18b_abind_map(auto abinds, auto acc) {
  if (!al_is_pair(abinds)) {
    return acc;
  } else {
    return xae_t18b_abind_map(
      al_tail(abinds),
      al_put(acc, al_head(al_head(abinds)), al_tail(al_head(abinds)))
    );
  }
}

/// Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound.
[[nodiscard]] bool xae_t18b_chk_dyn_assocs(std::string tname, auto abinds, auto smap) {
  const auto amap = xae_t18b_all_dyn_assocs(tname, smap);
  const auto bmap = xae_t18b_abind_map(abinds, AlMap{});
  (void)(xae_t18b_chk_abinds_known(abinds, amap, tname));
  return xae_t18b_chk_dyn_assocs_trs(xae_t18b_dfs_traits(tname, smap), tname, amap, bmap, smap);
}

/// Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait.
// local
[[nodiscard]] bool xae_t18b_chk_abinds_known(auto abinds, auto amap, std::string tname) {
  if (!al_is_pair(abinds)) {
    return true;
  } else if (!(al_has(amap, al_head(al_head(abinds))))) {
    return al_truthy(xae_raise(al_cat("Type error: trait ", tname, " has no associated type ", al_head(al_head(abinds)))));
  } else {
    return xae_t18b_chk_abinds_known(al_tail(abinds), amap, tname);
  }
}

/// Checks every method across `trs` binds every associated type it mentions in `bmap`.
// local
[[nodiscard]] bool xae_t18b_chk_dyn_assocs_trs(auto trs, std::string root, auto amap, auto bmap, auto smap) {
  if (!al_is_pair(trs)) {
    return true;
  } else {
    const auto trec = xae_lookup_trait(al_head(trs), smap);
    if (al_is_null(trec)) {
      (void)(true);
    } else {
      (void)(xae_t18b_chk_dyn_assocs_ms(al_at_c<2>(trec), root, amap, bmap));
    }
    return xae_t18b_chk_dyn_assocs_trs(al_tail(trs), root, amap, bmap, smap);
  }
}

/// Checks every method record in `ms` for unbound associated types referenced in params or return type.
// local
[[nodiscard]] bool xae_t18b_chk_dyn_assocs_ms(auto ms, std::string root, auto amap, auto bmap) {
  if (!al_is_pair(ms)) {
    return true;
  } else {
    const auto m = al_head(ms);
    const auto mnm = al_at_c<0>(m);
    const auto u1 = xae_t18b_first_unbound_assoc(xae_t15_param_tys(al_at_c<1>(m), nullptr), amap, bmap);
    const auto u2 = al_if(al_is_null(u1), [&]() { return xae_t18b_first_unbound_assoc(al_at_c<2>(m), amap, bmap); }, [&]() { return u1; });
    if (!al_is_null(u2)) {
      return al_truthy(xae_raise(al_cat("Type error: (dyn ", root, ") must bind associated type ", u2, " used by method ", mnm, "; write (dyn (", root, " (= (", u2, ") T)))")));
    } else {
      return xae_t18b_chk_dyn_assocs_ms(al_tail(ms), root, amap, bmap);
    }
  }
}

/// Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`.
// local
[[nodiscard]] AlVal xae_t18b_first_unbound_assoc(auto x, auto amap, auto bmap) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    const auto low = al_string_downcase(al_str(x));
    if (al_has(amap, low) && (!(al_has(bmap, low)))) {
      return low;
    } else {
      return nullptr;
    }
  } else if (al_is_pair(x)) {
    const auto h = xae_t18b_first_unbound_assoc(al_head(x), amap, bmap);
    if (!al_is_null(h)) {
      return h;
    } else {
      return xae_t18b_first_unbound_assoc(al_tail(x), amap, bmap);
    }
  } else {
    return nullptr;
  }
}

/// Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
/// object safety, effect arg count, and associated type bindings).
[[nodiscard]] bool xae_t18b_validate_dyn_type(auto args, auto smap, auto tpset, auto effset) {
  if (!(al_is_pair(args) && al_is_null(al_tail(args)))) {
    return al_truthy(xae_raise("Type error: dyn expects 1 type argument"));
  } else {
    const auto sp = xae_t18b_parse_dyn_spec(al_head(args));
    const auto tname = al_at_c<0>(sp);
    const auto eargs = al_at_c<1>(sp);
    const auto abinds = al_at_c<2>(sp);
    [[maybe_unused]] const auto _ea = xae_t18b_chk_eff_arg_list(eargs, effset, al_cat("(dyn ", tname, ")"));
    [[maybe_unused]] const auto _ab = xae_t18b_validate_abind_tys(abinds, smap, tpset, effset);
    const auto trec = xae_lookup_trait(tname, smap);
    if (al_is_null(trec)) {
      return true;
    } else {
      const auto want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), int64_t{0});
      const auto got_e = xae_proper_list_len_loop(eargs, int64_t{0});
      if (got_e > want_e) {
        return al_truthy(xae_raise(al_cat("Type error: (dyn ", tname, ") expects at most ", al_str(want_e), " effect arguments, got ", al_str(got_e))));
      } else {
        (void)(xae_t18b_chk_object_safe(tname, smap));
        return xae_t18b_chk_dyn_assocs(tname, abinds, smap);
      }
    }
  }
}

/// Validates each bound type `T` in `abinds` with `xae-validate-type-expr`.
// local
[[nodiscard]] bool xae_t18b_validate_abind_tys(auto abinds, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(abinds)) {
    return true;
  } else {
    (void)(xae_validate_type_expr(al_tail(al_head(abinds)), smap, tpset, effset, true, nullptr));
    return xae_t18b_validate_abind_tys(al_tail(abinds), smap, tpset, effset);
  }
}

/// Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow).
[[nodiscard]] bool xae_t18b_validate_pack_dyn_expr(auto args, auto smap, auto tpset, auto effset) {
  if (!(al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_is_null(al_tail(al_tail(args))) || (!(al_equal(xae_t21n_pack_okey(args), "")))))) {
    return al_truthy(xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)"));
  } else {
    (void)(xae_t18b_validate_dyn_type(al_list(al_head(args)), smap, tpset, effset));
    return al_truthy(xae_validate_expr_types(al_head(al_tail(args)), smap, tpset, effset));
  }
}

/// Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`.
[[nodiscard]] std::string xae_t18b_norm_dyn(auto typ, [[maybe_unused]] auto smap) {
  if (al_is_pair(al_tail(typ)) && al_is_null(al_tail(al_tail(typ)))) {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(al_tail(typ)));
    if (al_is_null(sp)) {
      return "vec";
    } else {
      return al_cat("dyn:", al_at_c<0>(sp));
    }
  } else {
    return "vec";
  }
}

/// Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
/// name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
/// is identical in both engines.
[[nodiscard]] std::string xae_t18b_dyn_nom(std::string tname) {
  if ((al_len(tname) > int64_t{0}) &&
    (!(al_at_c<0>(tname) == int64_t{124})) &&
    (al_string_find(tname, "|(", int64_t{0}) < int64_t{0})) {
    return tname;
  } else {
    return al_cat("|", al_str(al_len(tname)), ":", tname);
  }
}

/// Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted).
[[nodiscard]] std::string xae_t18b_dyn_unnom(std::string s) {
  const auto c = (((al_len(s) > int64_t{2}) && (al_at_c<0>(s) == int64_t{124})) ? al_string_find(s, ":", int64_t{1}) : int64_t{-1});
  const auto n = al_if((c > int64_t{1}), [&]() { return xae_parse_uint_loop(s, int64_t{1}, c, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((n >= int64_t{0}) && (n <= al_fx_sub(al_len(s), al_fx_add(c, int64_t{1})))) {
    return al_sub(s, al_fx_add(c, int64_t{1}), al_fx_add(c, al_fx_add(int64_t{1}, n)));
  } else {
    return s;
  }
}

/// Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
/// `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
[[nodiscard]] bool xae_t18b_dyn_ok_p(std::string pt, auto v, auto smap) {
  const auto tname = al_sub(pt, int64_t{4}, al_len(pt));
  const auto slots = xae_t18b_dyn_slots(tname, smap);
  const auto tag = al_sym(al_cat("__struct_ dyn:", xae_t18b_dyn_nom(tname)));
  return (al_truthy(xae_plain_vec_p(v)) &&
    (al_len(v) == al_fx_add(xae_proper_list_len_loop(slots, int64_t{0}), int64_t{2})) &&
    al_eq(al_at_c<0>(v), tag));
}

/// True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0.
[[nodiscard]] bool xae_t18b_dyn_val_p(auto v) {
  return (al_truthy(xae_plain_vec_p(v)) &&
    (al_len(v) >= int64_t{2}) &&
    al_is_sym(al_at_c<0>(v)) &&
    al_truthy(xae_str_pfx_p(al_string_downcase(al_str(al_at_c<0>(v))), "__struct_ dyn:")));
}

/// Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_t18b_disp_dyn(auto dval, std::string tr, std::string m, auto arg_vals, auto smap, auto genv, int64_t d) {
  const auto tags = al_string_downcase(al_str(al_at_c<0>(dval)));
  const auto dyn_tr = xae_t18b_dyn_unnom(al_sub(tags, int64_t{14}, al_len(tags)));
  const auto sidx = xae_t18b_dyn_method_slot(dyn_tr, tr, m, smap);
  if (sidx < int64_t{0}) {
    return xae_raise(al_cat("Type error: type (dyn ", dyn_tr, ") does not implement trait ", tr, " (calling trait method ", m, ")"));
  } else if (al_fx_add(int64_t{2}, sidx) >= al_len(dval)) {
    return xae_raise("Runtime type error");
  } else {
    return xae_apply_tail_d(al_at(dval, al_fx_add(int64_t{2}, sidx)), arg_vals, genv, d);
  }
}

/// Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method.
// local
[[nodiscard]] AlVal xae_t18b_thunk_arg_syms(int64_t k, int64_t i, auto acc) {
  if (i > k) {
    return al_reverse(acc);
  } else {
    return xae_t18b_thunk_arg_syms(
      k,
      al_fx_add(i, int64_t{1}),
      al_cons(al_sym(al_cat("_a", al_str(i))), acc)
    );
  }
}

/// Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args).
// local
[[nodiscard]] AlVal xae_t18b_zero_list(int64_t k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xae_t18b_zero_list(al_fx_sub(k, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
/// a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
/// whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
/// generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
/// the positions bound to bare template variables): the static pass emits the specialization list only after checking
/// every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
/// an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
/// base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
// local
[[nodiscard]] AlVal xae_t18b_build_thunks(auto slots, std::string tname, auto self_val, auto smap, auto genv, std::string okey, auto ospecs, auto acc) {
  if (!al_is_pair(slots)) {
    return al_reverse(acc);
  } else {
    const auto sl = al_head(slots);
    const auto otr = al_at_c<0>(sl);
    const auto mnm = al_at_c<1>(sl);
    const auto ar = al_at_c<2>(sl);
    const auto rkey = al_if(al_equal(okey, ""), [&]() { return xae_trait_resolve_val(otr, self_val, smap); }, [&]() { return okey; });
    const auto sfn = al_if((al_is_null(rkey) || (!al_is_pair(ospecs))), [&]() { return nullptr; }, [&]() { return xae_t21n_pack_slot_fn(ospecs, otr, rkey, mnm); });
    if (al_is_null(rkey)) {
      return xae_raise(al_cat("Type error: type ", xae_trait_val_tyname(self_val, smap), " does not implement trait ", otr));
    } else {
      [[maybe_unused]] const auto _pc = al_if(al_is_null(sfn), [&]() { return xae_trait_par_chk(otr, rkey, self_val, smap); }, [&]() { return xae_t21n_pack_slot_chk(ospecs, otr, rkey, self_val, smap); });
      const auto callee = al_if(al_is_null(sfn), [&]() { return xae_impl_fn_sym(otr, rkey, mnm); }, [&]() { return sfn; });
      const auto fn = al_get(xae_genv_bindings(genv), callee);
      if (!al_truthy(functionp(fn))) {
        return xae_raise(al_cat("Type error: impl of trait ", otr, " for type ", rkey, " defines no method ", mnm));
      } else {
        const auto extras = xae_t18b_thunk_arg_syms(al_fx_sub(ar, int64_t{1}), int64_t{1}, nullptr);
        const auto params = al_cons(al_sym("_d"), extras);
        const auto body = al_list(al_cons(callee, al_cons(al_list(al_sym("__xae_b_vec-ref"), al_sym("_d"), int64_t{1}), extras)));
        const auto ptypes = al_cons(al_cat("dyn:", tname), xae_t18b_zero_list(al_fx_sub(ar, int64_t{1}), nullptr));
        const auto clo = xae_make_clo_t(
          params,
          body,
          nullptr,
          genv,
          al_cat("__xat_dyn_", tname, "_", rkey, "_", mnm),
          nullptr,
          nullptr,
          nullptr,
          ptypes,
          nullptr
        );
        return xae_t18b_build_thunks(
          al_tail(slots),
          tname,
          self_val,
          smap,
          genv,
          okey,
          ospecs,
          al_cons(clo, acc)
        );
      }
    }
  }
}

/// Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call).
// local
[[nodiscard]] bool xae_t18b_rt_chk_pack(std::string tname, auto spec, auto eargs, auto abinds, auto self_val, auto smap, std::string okey) {
  const auto rkey = al_if(al_equal(okey, ""), [&]() { return xae_trait_resolve_val(tname, self_val, smap); }, [&]() { return okey; });
  const auto eps = xae_t18b_trait_eps(tname, smap);
  const auto vars = xae_t18b_trait_vars(tname, smap);
  const auto padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, int64_t{0}));
  const auto ierec = al_if(al_is_null(rkey), [&]() { return nullptr; }, [&]() { return al_get(smap, al_sym(al_cat("__impl_eff:", tname, ":", rkey))); });
  const auto spec_str = al_string_downcase(xae_format_sexp(al_list(al_sym("dyn"), spec)));
  if ((!al_is_null(ierec)) && al_eq(al_at_c<0>(ierec), al_sym("conc"))) {
    (void)(xae_t18b_chk_pack_effs_loop(eps, vars, al_at_c<1>(ierec), padded, tname, rkey, spec_str));
  } else {
    (void)(true);
  }
  if ((!al_is_null(rkey)) && al_is_pair(abinds)) {
    const auto amap = xae_t18b_all_dyn_assocs(tname, smap);
    return xae_t18b_rt_chk_pack_assocs(abinds, amap, tname, rkey, spec_str, smap);
  } else {
    return true;
  }
}

/// Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`.
// local
[[nodiscard]] bool xae_t18b_rt_chk_pack_assocs(auto abinds, auto amap, std::string tname, std::string rkey, std::string spec_str, auto smap) {
  if (!al_is_pair(abinds)) {
    return true;
  } else {
    const auto anm = al_head(al_head(abinds));
    const auto req_ty = xae_expand_type(al_tail(al_head(abinds)), smap, AlMap{}, AlMap{}, AlMap{});
    const auto otr = al_map_get_or(amap, anm, tname);
    const auto ikey = xae_trait_resolve_name(otr, rkey, smap);
    const auto im = al_if(al_is_null(ikey), [&]() { return nullptr; }, [&]() { return al_get(smap, al_sym(al_cat("__impl_at:", otr, ":", ikey))); });
    const auto got_raw = al_if(al_is_null(im), [&]() { return nullptr; }, [&]() { return al_get(im, anm); });
    if ((!al_is_null(got_raw)) && (!(al_truthy(xae_t15_has_open_ty_p(got_raw, AlMap{}, smap))))) {
      const auto got_ty = xae_expand_type(got_raw, smap, AlMap{}, AlMap{}, AlMap{});
      if (!(al_equal(al_string_downcase(xae_format_sexp(got_ty)), al_string_downcase(xae_format_sexp(req_ty))))) {
        return al_truthy(xae_raise(al_cat("Type error: pack-dyn: impl ", tname, " for ", rkey, " binds ", anm, " to ", al_string_downcase(xae_format_sexp(got_ty)), ", but ", spec_str, " requires ", al_string_downcase(xae_format_sexp(req_ty)))));
      } else {
        return xae_t18b_rt_chk_pack_assocs(al_tail(abinds), amap, tname, rkey, spec_str, smap);
      }
    } else {
      return xae_t18b_rt_chk_pack_assocs(al_tail(abinds), amap, tname, rkey, spec_str, smap);
    }
  }
}

/// Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
/// append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_eval_pack_dyn_d(auto args, auto lenv, auto genv, int64_t d) {
  if (!(al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    (al_is_null(al_tail(al_tail(args))) || (!(al_equal(xae_t21n_pack_okey(args), "")))))) {
    return xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
  } else {
    const auto smap = xae_genv_structs(genv);
    const auto spec = al_head(args);
    const auto sp = xae_t18b_parse_dyn_spec(spec);
    const auto tname = al_at_c<0>(sp);
    const auto eargs = al_at_c<1>(sp);
    const auto abinds = al_at_c<2>(sp);
    [[maybe_unused]] const auto _os = xae_t18b_chk_object_safe(tname, smap);
    [[maybe_unused]] const auto _ab = xae_t18b_chk_dyn_assocs(tname, abinds, smap);
    const auto want_e = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), int64_t{0});
    if (xae_proper_list_len_loop(eargs, int64_t{0}) > want_e) {
      return xae_raise(al_cat("Type error: (dyn ", tname, ") expects at most ", al_str(want_e), " effect arguments"));
    } else {
      const auto [self_val, ng1] = xae_eval_nt_d(al_head(al_tail(args)), lenv, genv, d);
      const auto smap1 = xae_genv_structs(ng1);
      const auto slots = xae_t18b_dyn_slots(tname, smap1);
      const auto okey = xae_t21n_pack_okey(args);
      const auto thunks = xae_t18b_build_thunks(
        slots,
        tname,
        self_val,
        smap1,
        ng1,
        okey,
        xae_t21n_pack_ospecs(args),
        nullptr
      );
      [[maybe_unused]] const auto _rc = xae_t18b_rt_chk_pack(tname, spec, eargs, abinds, self_val, smap1, okey);
      const auto tag = al_sym(al_cat("__struct_ dyn:", xae_t18b_dyn_nom(tname)));
      return std::make_tuple(al_vec_from_list(al_cons(tag, al_cons(self_val, thunks))), ng1);
    }
  }
}

/// Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`.
// local
[[nodiscard]] bool xae_t18b_chk_pack_effs_loop(auto eps, auto vars, auto got_nfs, auto req_es, std::string tname, std::string cstr, std::string spec_str) {
  if ((!al_is_pair(eps)) || (!al_is_pair(req_es))) {
    return true;
  } else {
    const auto ep = al_head(eps);
    const auto v = al_if(al_is_pair(vars), [&]() { return al_head(vars); }, [&]() { return al_sym("inv"); });
    const auto gnf = al_if(al_is_pair(got_nfs), [&]() { return al_head(got_nfs); }, [&]() { return nullptr; });
    const auto rnf = xae_t18b_norm_eff(al_head(req_es), AlMap{});
    if (xae_t18b_nf_has_var_p(gnf) ||
      xae_t18b_nf_has_var_p(rnf) ||
      xae_t18b_eff_var_ok_p(gnf, rnf, v)) {
      return xae_t18b_chk_pack_effs_loop(
        al_tail(eps),
        al_if(al_is_pair(vars), [&]() { return al_tail(vars); }, [&]() { return nullptr; }),
        al_if(al_is_pair(got_nfs), [&]() { return al_tail(got_nfs); }, [&]() { return nullptr; }),
        al_tail(req_es),
        tname,
        cstr,
        spec_str
      );
    } else {
      return al_truthy(xae_raise(al_cat("Type error: pack-dyn: impl ", tname, " for ", cstr, " has effects ", xae_t18b_fmt_eff(gnf), " incompatible with ", spec_str, " (", xae_t18b_var_name(v), " effect parameter ", ep, ")")));
    }
  }
}

/// Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12).
// local
[[nodiscard]] bool xae_t18b_chk_where_effs_loop(auto eps, auto vars, auto got_nfs, auto req_es, std::string tname, std::string cstr, std::string fnm) {
  if ((!al_is_pair(eps)) || (!al_is_pair(req_es))) {
    return true;
  } else {
    const auto ep = al_head(eps);
    const auto v = al_if(al_is_pair(vars), [&]() { return al_head(vars); }, [&]() { return al_sym("inv"); });
    const auto gnf = al_if(al_is_pair(got_nfs), [&]() { return al_head(got_nfs); }, [&]() { return nullptr; });
    const auto rnf = xae_t18b_norm_eff(al_head(req_es), AlMap{});
    if (xae_t18b_nf_has_var_p(gnf) ||
      xae_t18b_nf_has_var_p(rnf) ||
      xae_t18b_eff_var_ok_p(gnf, rnf, v)) {
      return xae_t18b_chk_where_effs_loop(
        al_tail(eps),
        al_if(al_is_pair(vars), [&]() { return al_tail(vars); }, [&]() { return nullptr; }),
        al_if(al_is_pair(got_nfs), [&]() { return al_tail(got_nfs); }, [&]() { return nullptr; }),
        al_tail(req_es),
        tname,
        cstr,
        fnm
      );
    } else {
      return al_truthy(xae_raise(al_cat("Type error: impl ", tname, " for ", cstr, " has effects ", xae_t18b_fmt_eff(gnf), " incompatible with ", xae_t18b_fmt_eff(rnf), " required by ", fnm, " (", xae_t18b_var_name(v), " effect parameter ", ep, ")")));
    }
  }
}

/// Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_match_pat(auto pat, auto cty, auto binds) {
  const auto k = al_at_c<0>(pat);
  if (al_eq(k, al_sym("var"))) {
    return std::make_tuple(true, al_put(binds, al_at_c<1>(pat), cty));
  } else if (al_eq(k, al_sym("conc"))) {
    if (al_is_sym(cty) &&
      (!al_is_null(cty)) &&
      al_equal(al_string_downcase(al_str(cty)), al_at_c<1>(pat))) {
      return std::make_tuple(true, binds);
    } else {
      return std::make_tuple(nullptr, binds);
    }
  } else if (al_eq(k, al_sym("ctor"))) {
    if (al_is_pair(cty) &&
      al_is_sym(al_head(cty)) &&
      (!al_is_null(al_head(cty))) &&
      al_equal(al_string_downcase(al_str(al_head(cty))), al_at_c<1>(pat)) &&
      (xae_proper_list_len_loop(al_tail(cty), int64_t{0}) == xae_proper_list_len_loop(al_at_c<2>(pat), int64_t{0}))) {
      return std::make_tuple(true, xae_t18b_zip_binds(al_at_c<2>(pat), al_tail(cty), binds));
    } else {
      return std::make_tuple(nullptr, binds);
    }
  } else {
    return std::make_tuple(nullptr, binds);
  }
}

/// Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`.
[[nodiscard]] AlVal xae_t18b_zip_binds(auto vars, auto args, auto binds) {
  if ((!al_is_pair(vars)) || (!al_is_pair(args))) {
    return binds;
  } else {
    return xae_t18b_zip_binds(
      al_tail(vars),
      al_tail(args),
      al_put(binds, al_head(vars), al_head(args))
    );
  }
}

/// Matches a tuple of concrete types `ctys` against pattern tuple `pats`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18b_match_pats(auto pats, auto ctys, auto binds) {
  if (al_is_null(pats) && al_is_null(ctys)) {
    return std::make_tuple(true, binds);
  } else if (al_is_null(pats) || al_is_null(ctys)) {
    return std::make_tuple(nullptr, binds);
  } else {
    const auto [ok, b1] = xae_t18b_match_pat(al_head(pats), al_head(ctys), binds);
    if (al_truthy(ok)) {
      return xae_t18b_match_pats(al_tail(pats), al_tail(ctys), b1);
    } else {
      return std::make_tuple(nullptr, binds);
    }
  }
}

/// Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`.
// local
[[nodiscard]] AlVal xae_t18b_find_impl_entry(std::string tname, auto ctys, auto smap) {
  const auto hit = xae_t18b_find_in_pats(
    al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tname)), nullptr),
    ctys
  );
  if (!al_is_null(hit)) {
    return hit;
  } else if (al_is_pair(ctys) &&
    al_is_null(al_tail(ctys)) &&
    al_is_sym(al_head(ctys)) &&
    (!al_is_null(al_head(ctys)))) {
    const auto rk = xae_trait_resolve_name(tname, al_string_downcase(al_str(al_head(ctys))), smap);
    if (al_is_null(rk)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        rk,
        AlMap{},
        al_map_get_or(smap, al_sym(al_cat("__impl_at:", tname, ":", rk)), AlMap{}),
      };
    }
  } else if (al_is_pair(ctys) &&
    al_is_null(al_tail(ctys)) &&
    al_is_pair(al_head(ctys)) &&
    al_is_sym(al_head(al_head(ctys)))) {
    const auto hd = al_string_downcase(al_str(al_head(al_head(ctys))));
    const auto rk = xae_trait_resolve_name(tname, hd, smap);
    if (al_is_null(rk)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        rk,
        AlMap{},
        al_map_get_or(smap, al_sym(al_cat("__impl_at:", tname, ":", rk)), AlMap{}),
      };
    }
  } else {
    return nullptr;
  }
}

/// Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil.
// local
[[nodiscard]] AlVal xae_t18b_find_in_pats(auto entries, auto ctys) {
  if (!al_is_pair(entries)) {
    return nullptr;
  } else {
    const auto e = al_head(entries);
    const auto [ok, b] = xae_t18b_match_pats(al_at_c<1>(e), ctys, AlMap{});
    if (al_truthy(ok)) {
      return std::vector<AlVal>{al_at_c<0>(e), b, al_at_c<3>(e)};
    } else {
      return xae_t18b_find_in_pats(al_tail(entries), ctys);
    }
  }
}

/// Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists.
[[nodiscard]] AlVal xae_t18b_eff_of(std::string tname, auto ctys, auto smap, int64_t depth) {
  if (depth > int64_t{16}) {
    return nullptr;
  } else {
    const auto hit = xae_t18b_find_impl_entry(tname, ctys, smap);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto key = al_at_c<0>(hit);
      const auto tbinds = al_at_c<1>(hit);
      const auto ierec = al_get(smap, al_sym(al_cat("__impl_eff:", tname, ":", key)));
      const auto want = xae_proper_list_len_loop(xae_t18b_trait_eps(tname, smap), int64_t{0});
      if (al_is_null(ierec)) {
        return al_cons(true, xae_t18b_empty_eff_lists(want, nullptr));
      } else if (al_eq(al_at_c<0>(ierec), al_sym("conc"))) {
        return al_cons(true, al_at_c<1>(ierec));
      } else {
        const auto wcons = al_at_c<3>(ierec);
        const auto raw_ea = al_at_c<4>(ierec);
        const auto esub = xae_t18b_solve_par_esub(wcons, tbinds, smap, al_fx_add(depth, int64_t{1}), AlMap{});
        return al_cons(true, xae_t18b_eval_eff_list(raw_ea, esub, nullptr));
      }
    }
  }
}

/// Builds a list of `n` empty (`!pure`) normalized effect lists.
// local
[[nodiscard]] AlVal xae_t18b_empty_eff_lists(int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xae_t18b_empty_eff_lists(al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Evaluates each effect argument in `eargs` under `esub` into normalized cap lists.
// local
[[nodiscard]] AlVal xae_t18b_eval_eff_list(auto eargs, auto esub, auto acc) {
  if (!al_is_pair(eargs)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_eval_eff_list(
      al_tail(eargs),
      esub,
      al_cons(xae_t18b_norm_eff(al_head(eargs), esub), acc)
    );
  }
}

/// Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`.
// local
[[nodiscard]] AlVal xae_t18b_solve_par_esub(auto wcons, auto tbinds, auto smap, int64_t depth, auto acc) {
  if (!al_is_pair(wcons)) {
    return acc;
  } else {
    const auto c = al_head(wcons);
    if (!(al_eq(al_at_c<0>(c), al_sym("trait")))) {
      return xae_t18b_solve_par_esub(al_tail(wcons), tbinds, smap, depth, acc);
    } else {
      const auto [targs, eargs, _b] = xae_t18b_split_eff_args(al_at_c<2>(c));
      const auto tr = al_at_c<1>(c);
      const auto sub_targs = xae_t15_subst_many_list(targs, tbinds, nullptr);
      const auto effs = xae_t18b_eff_of(tr, sub_targs, smap, depth);
      return xae_t18b_solve_par_esub(
        al_tail(wcons),
        tbinds,
        smap,
        depth,
        al_if(al_is_null(effs), [&]() { return acc; }, [&]() { return xae_t18b_bind_eff_vars(eargs, al_tail(effs), acc); })
      );
    }
  }
}

/// Unions resolved effect lists into `acc` for each bare effect variable in `eargs`.
// local
[[nodiscard]] AlVal xae_t18b_bind_eff_vars(auto eargs, auto effs, auto acc) {
  if ((!al_is_pair(eargs)) || (!al_is_pair(effs))) {
    return acc;
  } else {
    const auto ea = al_head(eargs);
    return xae_t18b_bind_eff_vars(
      al_tail(eargs),
      al_tail(effs),
      [&]() -> AlVal {
        if (xae_t18b_eff_atom_p(ea)) {
          const auto low = al_string_downcase(al_str(ea));
          const auto base = al_sub(low, int64_t{1}, al_len(low));
          if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base))) {
            return acc;
          } else {
            return al_put(acc, low, xae_t18b_insert_all(al_head(effs), al_map_get_or(acc, low, nullptr)));
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods.
[[nodiscard]] bool xae_t18b_audit_top_impl(auto args, auto smap) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto isp = al_and(
      xae_t15_impl_par_form_p(args),
      [&]() -> AlVal {
        return (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap))));
      }
    );
    const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
    if (al_truthy(isp)) {
      const auto [_tps, eps, _cns, _wc] = xae_parse_fn_tparams_loop(al_head(args), "impl", AlMap{}, nullptr, nullptr, nullptr);
      return xae_t18b_audit_impl_defs(items, xae_tparam_set(eps, AlMap{}), smap);
    } else {
      return xae_t18b_audit_impl_defs(items, AlMap{}, smap);
    }
  }
}

/// Audits each `(def ...)` inside an impl using the enclosing impl's `effset`.
// local
[[nodiscard]] bool xae_t18b_audit_impl_defs(auto dfs, auto effset, auto smap) {
  if (!al_is_pair(dfs)) {
    return true;
  } else {
    const auto d = al_head(dfs);
    if (al_is_pair(d) &&
      al_truthy(xae_impl_def_head_p(al_head(d))) &&
      al_is_pair(al_tail(d)) &&
      al_is_pair(al_tail(al_tail(d))) &&
      al_is_pair(al_tail(al_tail(al_tail(d))))) {
      const auto dargs = al_tail(d);
      const auto params = al_head(al_tail(dargs));
      const auto tpset = xae_implicit_tpset(smap);
      const auto after = al_tail(al_tail(dargs));
      const auto has_ret = xae_return_arrow_p(after);
      const auto rpair = al_if(al_truthy(has_ret), [&]() { return xae_split_ret_refinement(al_head(al_tail(after)), smap, tpset); }, [&]() { return al_cons(nullptr, nullptr); });
      const auto rty = al_if(al_truthy(has_ret), [&]() { return xae_xat_decl_tyname(al_head(rpair), tpset, smap); }, [&]() { return ""; });
      const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
      const auto rem = xae_split_defun_cap(after1, effset);
      const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
      const auto reqs = al_append(xae_xat_param_preds(params, nullptr), al_at_c<0>(cinfo));
      const auto ens = al_if(al_is_null(al_tail(rpair)), [&]() { return al_at_c<1>(cinfo); }, [&]() { return al_cons(al_tail(rpair), al_at_c<1>(cinfo)); });
      const auto sh0 = xae_xat_shadow_params(params, AlMap{}, tpset, smap);
      (void)(xae_xat_audit_def_parts(
        al_at_c<3>(cinfo),
        reqs,
        ens,
        al_at_c<2>(cinfo),
        sh0,
        rty,
        smap,
        true
      ));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_impl_defs(al_tail(dfs), effset, smap);
  }
}

/// Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait.
// local
[[nodiscard]] bool xae_t18b_prog_needs_audit_p(auto forms, auto smap) {
  return (xae_t18b_smap_has_eff_trait_p(al_map_keys(smap)) || xae_t18b_forms_mention_dyn_p(forms));
}

/// Checks whether `smap` holds any `__trait_eff:*` key.
// local
[[nodiscard]] bool xae_t18b_smap_has_eff_trait_p(auto ks) {
  if (!al_is_pair(ks)) {
    return false;
  } else if (al_truthy(xae_str_pfx_p(al_str(al_head(ks)), "__trait_eff:"))) {
    return true;
  } else {
    return xae_t18b_smap_has_eff_trait_p(al_tail(ks));
  }
}

/// Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors).
// local
[[nodiscard]] bool xae_t18b_forms_mention_dyn_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    const auto low = al_string_downcase(al_str(x));
    return (al_equal(low, "dyn") ||
      al_equal(low, "pack-dyn") ||
      al_truthy(xae_str_pfx_p(low, "__struct_ dyn:")));
  } else if (al_is_vec(x)) {
    return xae_t18b_vec_mention_dyn_p(x, int64_t{0}, al_len(x));
  } else if (al_is_pair(x)) {
    if (al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      al_truthy([&]() -> AlVal {
        const auto h = al_string_downcase(al_str(al_head(x)));
        return (al_equal(h, "quote") || al_equal(h, "quasiquote"));
      }())) {
      return xae_t18b_has_forged_dyn_p(al_tail(x));
    } else {
      return (xae_t18b_forms_mention_dyn_p(al_head(x)) || xae_t18b_forms_mention_dyn_p(al_tail(x)));
    }
  } else {
    return false;
  }
}

/// Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`.
// local
[[nodiscard]] bool xae_t18b_vec_mention_dyn_p(auto v, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (xae_t18b_forms_mention_dyn_p(al_at(v, i))) {
    return true;
  } else {
    return xae_t18b_vec_mention_dyn_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol.
[[nodiscard]] bool xae_t18b_has_forged_dyn_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_truthy(xae_str_pfx_p(al_string_downcase(al_str(x)), "__struct_ dyn:"));
  } else if (al_is_vec(x)) {
    return xae_t18b_vec_forged_dyn_p(x, int64_t{0}, al_len(x));
  } else if (al_is_pair(x)) {
    return (xae_t18b_has_forged_dyn_p(al_head(x)) || xae_t18b_has_forged_dyn_p(al_tail(x)));
  } else {
    return false;
  }
}

/// Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol.
// local
[[nodiscard]] bool xae_t18b_vec_forged_dyn_p(auto v, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else if (xae_t18b_has_forged_dyn_p(al_at(v, i))) {
    return true;
  } else {
    return xae_t18b_vec_forged_dyn_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`.
// local
[[nodiscard]] AlVal xae_t18b_collect_ctx(auto forms, auto smap) {
  return xae_t18b_collect_ctx_loop(forms, smap, AlMap{}, AlMap{}, AlMap{});
}

/// Spine loop populating static audit context maps from top-level forms.
// local
[[nodiscard]] AlVal xae_t18b_collect_ctx_loop(auto forms, auto smap, auto fsigs, auto sctors, auto saccs) {
  if (!al_is_pair(forms)) {
    return std::vector<AlVal>{smap, fsigs, sctors, saccs, nullptr};
  } else {
    const auto f = al_head(forms);
    const auto h = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if (al_equal(h, "progn")) {
      return xae_t18b_collect_ctx_loop(
        al_append(al_tail(f), al_tail(forms)),
        smap,
        fsigs,
        sctors,
        saccs
      );
    } else if ((al_equal(h, "struct") || al_equal(h, "defstruct")) && al_is_pair(al_tail(f))) {
      const auto hi = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
      const auto sn = al_at_c<0>(hi);
      const auto tps = al_at_c<2>(hi);
      const auto mp = xae_split_mod_prefix(sn);
      const auto mk = al_cat(al_head(mp), "make-", al_tail(mp));
      const auto rfs = xae_defstruct_raw_fields(al_tail(al_tail(f)), xae_tparam_set(tps, AlMap{}), smap);
      const auto ftys = xae_t18b_struct_ftys(rfs, nullptr);
      const auto sa2 = xae_t18b_add_struct_accs(sn, tps, rfs, saccs);
      return xae_t18b_collect_ctx_loop(
        al_tail(forms),
        smap,
        fsigs,
        al_put(sctors, mk, std::vector<AlVal>{sn, tps, ftys}),
        sa2
      );
    } else if (al_equal(h, "data") && al_is_pair(al_tail(f))) {
      const auto hi = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
      const auto dn = al_at_c<0>(hi);
      const auto tps = al_at_c<2>(hi);
      const auto sc2 = xae_t18b_add_data_ctors(al_tail(al_tail(f)), dn, tps, sctors);
      return xae_t18b_collect_ctx_loop(al_tail(forms), smap, fsigs, sc2, saccs);
    } else if (al_truthy(xae_impl_def_head_p(al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; }))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      const auto hi = xae_parse_fn_hdr(al_head(al_tail(f)));
      const auto fnm = al_string_downcase(al_str(al_at_c<0>(hi)));
      const auto ptys = xae_t15_param_tys(al_nth(int64_t{2}, f), nullptr);
      const auto after = al_tail(al_tail(al_tail(f)));
      const auto rty = al_if(al_truthy(xae_return_arrow_p(after)), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; });
      return xae_t18b_collect_ctx_loop(
        al_tail(forms),
        smap,
        al_put(fsigs, fnm, std::vector<AlVal>{
          fnm,
          al_at_c<1>(hi),
          al_at_c<3>(hi),
          ptys,
          rty,
          al_at_c<5>(hi),
          al_vec_get_or(hi, int64_t{6}, nullptr),
        }),
        sctors,
        saccs
      );
    } else {
      return xae_t18b_collect_ctx_loop(al_tail(forms), smap, fsigs, sctors, saccs);
    }
  }
}

/// Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields.
// local
[[nodiscard]] AlVal xae_t18b_struct_ftys(auto rfs, auto acc) {
  if (!al_is_pair(rfs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(rfs);
    return xae_t18b_struct_ftys(
      al_tail(rfs),
      al_cons(al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`.
// local
[[nodiscard]] AlVal xae_t18b_add_struct_accs(std::string sn, auto tps, auto rfs, auto acc) {
  if (!al_is_pair(rfs)) {
    return acc;
  } else {
    const auto f = al_head(rfs);
    const auto fnm = al_if(al_is_pair(f), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return al_string_downcase(al_str(f)); });
    const auto fty = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    return xae_t18b_add_struct_accs(
      sn,
      tps,
      al_tail(rfs),
      al_if(al_is_null(fty), [&]() { return acc; }, [&]() { return al_put(acc, al_cat(sn, "-", fnm), std::vector<AlVal>{sn, tps, fty}); })
    );
  }
}

/// Registers ADT variant constructors into `sctors`.
// local
[[nodiscard]] AlVal xae_t18b_add_data_ctors(auto vs, std::string dn, auto tps, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    if (al_is_sym(v) && (!al_is_null(v))) {
      return xae_t18b_add_data_ctors(
        al_tail(vs),
        dn,
        tps,
        al_put(acc, al_string_downcase(al_str(v)), std::vector<AlVal>{dn, tps, nullptr})
      );
    } else if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
      const auto ftys = xae_t18b_struct_ftys(al_tail(v), nullptr);
      return xae_t18b_add_data_ctors(
        al_tail(vs),
        dn,
        tps,
        al_put(acc, al_string_downcase(al_str(al_head(v))), std::vector<AlVal>{dn, tps, ftys})
      );
    } else {
      return xae_t18b_add_data_ctors(al_tail(vs), dn, tps, acc);
    }
  }
}

/// Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`.
// local
[[nodiscard]] bool xae_t18b_audit_ty_expr(auto texpr, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(texpr)) {
    return true;
  } else if (xae_t18b_dyn_form_p(texpr)) {
    (void)(xae_t18b_validate_dyn_type(al_tail(texpr), smap, tpset, effset));
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(al_tail(texpr)));
    if (al_is_null(sp)) {
      return true;
    } else {
      return xae_t18b_audit_abind_tys(al_at_c<2>(sp), smap, tpset, effset);
    }
  } else if (al_truthy(xae_t12_quote_type_p(texpr))) {
    return true;
  } else {
    return xae_t18b_audit_ty_list(texpr, smap, tpset, effset);
  }
}

/// Walks a list of type subexpressions checking nested `(dyn ...)` forms.
// local
[[nodiscard]] bool xae_t18b_audit_ty_list(auto xs, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    (void)(xae_t18b_audit_ty_expr(al_head(xs), smap, tpset, effset));
    return xae_t18b_audit_ty_list(al_tail(xs), smap, tpset, effset);
  }
}

/// Walks bound types in `abinds` for nested `(dyn ...)` checks.
// local
[[nodiscard]] bool xae_t18b_audit_abind_tys(auto abinds, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(abinds)) {
    return true;
  } else {
    (void)(xae_t18b_audit_ty_expr(al_tail(al_head(abinds)), smap, tpset, effset));
    return xae_t18b_audit_abind_tys(al_tail(abinds), smap, tpset, effset);
  }
}

/// Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`.
[[nodiscard]] AlVal xae_t18b_infer_ty(auto e, auto env, auto tpset, auto ctx) {
  if (al_is_null(e)) {
    return nullptr;
  } else if (al_eq(e, true)) {
    return al_sym("bool");
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_is_f64(e)) {
    return al_sym("f64");
  } else if (al_is_int(e)) {
    if (al_truthy(xae_fix61p(e))) {
      return al_sym("i64");
    } else {
      return al_sym("int");
    }
  } else if (al_is_sym(e)) {
    return al_map_get_or(env, al_string_downcase(al_str(e)), nullptr);
  } else if (al_is_pair(e) &&
    al_truthy(xae_case_proper_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e)))) {
    return xae_t18b_infer_call(al_string_downcase(al_str(al_head(e))), al_tail(e), env, tpset, ctx);
  } else {
    return nullptr;
  }
}

/// Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
/// opacity checks still see dyn values flowing through mixed-type conditionals.
// local
[[nodiscard]] AlVal xae_t18b_join_dyn(auto t1, auto t2, auto smap, auto tpset) {
  if ((!al_is_null(t1)) &&
    (!al_is_null(t2)) &&
    al_equal(al_string_downcase(xae_format_sexp(t1)), al_string_downcase(xae_format_sexp(t2)))) {
    return t1;
  } else if ((!(al_is_null(xae_t18b_dyn_trait_in(t1, smap, tpset, int64_t{0})))) ||
    (!(al_is_null(xae_t18b_dyn_trait_in(t2, smap, tpset, int64_t{0}))))) {
    return al_list(
      al_sym("or"),
      al_if(al_is_null(t1), [&]() { return al_sym("any"); }, [&]() { return t1; }),
      al_if(al_is_null(t2), [&]() { return al_sym("any"); }, [&]() { return t2; })
    );
  } else {
    return nullptr;
  }
}

/// Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
[[nodiscard]] AlVal xae_t18b_infer_cond(auto cls, auto env, auto tpset, auto ctx, auto first) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    const auto rem = al_tail(cls);
    if (!(al_is_pair(cl) && al_truthy(xae_case_proper_p(cl)) && al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto ty = xae_t18b_infer_seq(al_tail(cl), env, tpset, ctx);
      const auto acc = al_if(al_is_null(first), [&]() { return ty; }, [&]() { return xae_t18b_join_dyn(first, ty, al_at_c<0>(ctx), tpset); });
      if (al_is_null(acc)) {
        return nullptr;
      } else if (al_is_null(rem)) {
        if (al_is_sym(al_head(cl)) &&
          (!al_is_null(al_head(cl))) &&
          al_truthy([&]() -> AlVal {
            const auto s = al_string_downcase(al_str(al_head(cl)));
            return ((al_equal(s, "t") || al_equal(s, "else")) && (!(al_has(env, s))));
          }())) {
          return acc;
        } else if (!(al_is_null(xae_t18b_dyn_trait_in(acc, al_at_c<0>(ctx), tpset, int64_t{0})))) {
          return al_list(al_sym("?"), acc);
        } else {
          return nullptr;
        }
      } else {
        return xae_t18b_infer_cond(rem, env, tpset, ctx, acc);
      }
    }
  }
}

/// Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
[[nodiscard]] AlVal xae_t18b_infer_match(auto cls, auto env, auto tpset, auto ctx, auto first) {
  if (!al_is_pair(cls)) {
    return first;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xae_case_proper_p(cl)) && al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto env2 = xae_t18b_shadow_pat(al_head(cl), env);
      const auto rest = al_tail(cl);
      const auto body = [&]() -> AlVal {
        if (al_is_pair(rest) &&
          al_is_sym(al_head(rest)) &&
          (!al_is_null(al_head(rest))) &&
          al_equal(al_string_downcase(al_str(al_head(rest))), ":when") &&
          al_is_pair(al_tail(rest))) {
          return al_tail(al_tail(rest));
        } else {
          return rest;
        }
      }();
      const auto ty = xae_t18b_infer_seq(body, env2, tpset, ctx);
      const auto acc = al_if(al_is_null(first), [&]() { return ty; }, [&]() { return xae_t18b_join_dyn(first, ty, al_at_c<0>(ctx), tpset); });
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        return xae_t18b_infer_match(al_tail(cls), env, tpset, ctx, acc);
      }
    }
  }
}

/// Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions.
// local
[[nodiscard]] AlVal xae_t18b_infer_case(auto cls, auto env, auto tpset, auto ctx, auto first) {
  if (!al_is_pair(cls)) {
    return first;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xae_case_proper_p(cl)) && al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto ty = xae_t18b_infer_seq(al_tail(cl), env, tpset, ctx);
      const auto acc = al_if(al_is_null(first), [&]() { return ty; }, [&]() { return xae_t18b_join_dyn(first, ty, al_at_c<0>(ctx), tpset); });
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        return xae_t18b_infer_case(al_tail(cls), env, tpset, ctx, acc);
      }
    }
  }
}

/// Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing.
// local
[[nodiscard]] AlVal xae_t18b_infer_call(std::string h, auto args, auto env, auto tpset, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  if (al_equal(h, "quote")) {
    if (!al_is_pair(args)) {
      return nullptr;
    } else if (al_eq(al_head(args), true)) {
      return al_sym("bool");
    } else if (al_is_sym(al_head(args)) && (!al_is_null(al_head(args)))) {
      return al_sym("sym");
    } else if (al_is_f64(al_head(args))) {
      return al_sym("f64");
    } else if (al_is_str(al_head(args))) {
      return al_sym("str");
    } else if (al_is_int(al_head(args)) && al_truthy(xae_fix61p(al_head(args)))) {
      return al_sym("i64");
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "pack-dyn") && al_is_pair(args)) {
    return al_list(al_sym("dyn"), al_head(args));
  } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
    if (al_is_pair(args)) {
      return xae_t18b_infer_seq(
        al_tail(args),
        xae_t18b_bind_let_env(al_head(args), env, env, al_equal(h, "let*"), tpset, ctx),
        tpset,
        ctx
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "progn") || al_equal(h, "with-arena") || al_equal(h, "catch-return")) {
    return xae_t18b_infer_seq(args, env, tpset, ctx);
  } else if (al_equal(h, "if") && (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{3})) {
    const auto t1 = xae_t18b_infer_ty(al_head(al_tail(args)), env, tpset, ctx);
    const auto t2 = xae_t18b_infer_ty(al_nth(int64_t{2}, args), env, tpset, ctx);
    if ((!al_is_null(t1)) && al_is_null(al_nth(int64_t{2}, args))) {
      return al_list(al_sym("?"), t1);
    } else if (al_is_null(al_head(al_tail(args))) && (!al_is_null(t2))) {
      return al_list(al_sym("?"), t2);
    } else {
      return xae_t18b_join_dyn(t1, t2, smap, tpset);
    }
  } else if (al_equal(h, "if") && (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
    const auto t1 = xae_t18b_infer_ty(al_head(al_tail(args)), env, tpset, ctx);
    if (!(al_is_null(xae_t18b_dyn_trait_in(t1, smap, tpset, int64_t{0})))) {
      return al_list(al_sym("?"), t1);
    } else {
      return nullptr;
    }
  } else if (al_equal(h, "cond")) {
    return xae_t18b_infer_cond(args, env, tpset, ctx, nullptr);
  } else if (al_equal(h, "case") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return xae_t18b_infer_case(al_tail(args), env, tpset, ctx, nullptr);
  } else if (al_equal(h, "match") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    return xae_t18b_infer_match(al_tail(args), env, tpset, ctx, nullptr);
  } else if (al_equal(h, "car") ||
    al_equal(h, "first") ||
    al_equal(h, "list-head-or") ||
    al_equal(h, "cadr") ||
    al_equal(h, "cdr") ||
    al_equal(h, "rest") ||
    al_equal(h, "cddr") ||
    al_equal(h, "at") ||
    al_equal(h, "vec-ref") ||
    al_equal(h, "vec-get-or") ||
    al_equal(h, "elt") ||
    al_equal(h, "nth") ||
    al_equal(h, "pvec-ref") ||
    al_equal(h, "pvec-get") ||
    al_equal(h, "pvec-get-or") ||
    al_equal(h, "get") ||
    al_equal(h, "map-get") ||
    al_equal(h, "get-or") ||
    al_equal(h, "map-get-or") ||
    al_equal(h, "vec-set") ||
    al_equal(h, "pvec-set") ||
    al_equal(h, "pvec-push") ||
    al_equal(h, "put") ||
    al_equal(h, "map-put")) {
    if (al_has(env, h)) {
      return nullptr;
    } else {
      return xae_t18b_infer_coll(h, args, env, tpset, ctx);
    }
  } else if (al_has(env, h)) {
    return nullptr;
  } else if (al_has(al_at_c<2>(ctx), h)) {
    return xae_t18b_infer_ctor(al_get(al_at_c<2>(ctx), h), args, env, tpset, ctx);
  } else if (al_has(al_at_c<3>(ctx), h)) {
    return xae_t18b_infer_acc(al_get(al_at_c<3>(ctx), h), args, env, tpset, ctx);
  } else if (al_has(al_at_c<1>(ctx), h)) {
    return xae_t18b_infer_fn_call(al_get(al_at_c<1>(ctx), h), args, env, tpset, ctx);
  } else {
    return xae_t18b_infer_bi(h, args, env, tpset, ctx);
  }
}

/// Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
/// `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
/// receiver in both engines; nil for any other builtin.
// local
[[nodiscard]] AlVal xae_t18b_infer_bi(std::string h, auto args, auto env, auto tpset, auto ctx) {
  if (xae_str_index(
    h,
    al_list("len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"),
    int64_t{0}
  ) >= int64_t{0}) {
    return al_sym("i64");
  } else if (xae_str_index(
    h,
    al_list("cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"),
    int64_t{0}
  ) >= int64_t{0}) {
    return al_sym("str");
  } else if (al_equal(h, "sym")) {
    return al_sym("sym");
  } else if (xae_str_index(
    h,
    al_list(
      "null",
      "pairp",
      "vecp",
      "mapp",
      "numberp",
      "stringp",
      "symbolp",
      "f64p",
      "not",
      "equal",
      "eq",
      "<",
      ">",
      "<=",
      ">=",
      "=",
      "fx<",
      "fx>",
      "fx<=",
      "fx>=",
      "fx=",
      "f64<",
      "f64>",
      "f64="
    ),
    int64_t{0}
  ) >= int64_t{0}) {
    return al_sym("bool");
  } else if (xae_str_index(h, al_list("f64+", "f64-", "f64*", "f64/", "float"), int64_t{0}) >= int64_t{0}) {
    return al_sym("f64");
  } else if (al_equal(h, "list")) {
    return xae_t18b_uniform_list_ty(xae_t18b_infer_list(args, env, tpset, ctx, nullptr), nullptr);
  } else if (xae_str_index(h, al_list("+", "-", "*"), int64_t{0}) >= int64_t{0}) {
    const auto tys = xae_t18b_infer_list(args, env, tpset, ctx, nullptr);
    if (xae_t18b_all_named_p(tys, "i64")) {
      return al_sym("i64");
    } else if (xae_t18b_all_named_p(tys, "f64")) {
      return al_sym("f64");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`.
// local
[[nodiscard]] bool xae_t18b_all_named_p(auto tys, std::string want) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_is_sym(al_head(tys)) &&
    (!al_is_null(al_head(tys))) &&
    al_equal(al_string_downcase(al_str(al_head(tys))), want)) {
    return xae_t18b_all_named_p(al_tail(tys), want);
  } else {
    return false;
  }
}

/// `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`.
// local
[[nodiscard]] AlVal xae_t18b_uniform_list_ty(auto tys, auto first) {
  if (al_is_null(tys)) {
    if (al_is_null(first)) {
      return nullptr;
    } else {
      return al_list(al_sym("list"), first);
    }
  } else if (al_is_null(al_head(tys))) {
    return nullptr;
  } else if (al_is_null(first)) {
    return xae_t18b_uniform_list_ty(al_tail(tys), al_head(tys));
  } else if (al_equal(al_string_downcase(xae_format_sexp(al_head(tys))), al_string_downcase(xae_format_sexp(first)))) {
    return xae_t18b_uniform_list_ty(al_tail(tys), first);
  } else {
    return nullptr;
  }
}

/// Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`.
[[nodiscard]] AlVal xae_t18b_rec_fty(auto fields, std::string klow, bool wrap_opt) {
  if (!al_is_pair(fields)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fields)), klow)) {
    if (wrap_opt && al_truthy(al_at_c<1>(al_head(fields)))) {
      return al_list(al_sym("?"), al_at_c<2>(al_head(fields)));
    } else {
      return al_at_c<2>(al_head(fields));
    }
  } else {
    return xae_t18b_rec_fty(al_tail(fields), klow, wrap_opt);
  }
}

/// Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "".
// local
[[nodiscard]] std::string xae_t18b_lit_kw(auto e) {
  const auto k = [&]() -> AlVal {
    if (al_is_pair(e) &&
      al_is_sym(al_head(e)) &&
      al_equal(al_string_downcase(al_str(al_head(e))), "quote") &&
      al_is_pair(al_tail(e)) &&
      al_is_null(al_tail(al_tail(e)))) {
      return al_head(al_tail(e));
    } else {
      return e;
    }
  }();
  if (al_is_sym(k) &&
    (!al_is_null(k)) &&
    al_truthy(xae_t15_kw_sym_p(al_string_downcase(al_str(k))))) {
    return al_string_downcase(al_str(k));
  } else {
    return "";
  }
}

/// Infers element/container result type for standard collection read/update builtins after expanding aliases.
// local
[[nodiscard]] AlVal xae_t18b_infer_coll(std::string h, auto args, auto env, auto tpset, auto ctx) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto ct0 = xae_t18b_infer_ty(al_head(args), env, tpset, ctx);
    const auto ct = al_if(al_is_null(ct0), [&]() { return nullptr; }, [&]() { return xae_expand_type(ct0, al_at_c<0>(ctx), tpset, AlMap{}, AlMap{}); });
    const auto ch = al_if((al_is_pair(ct) && al_is_sym(al_head(ct)) && (!al_is_null(al_head(ct)))), [&]() { return xae_unbang_type_str(al_head(ct)); }, [&]() { return ""; });
    if (al_is_null(ct)) {
      return nullptr;
    } else if (al_equal(h, "car") ||
      al_equal(h, "first") ||
      al_equal(h, "list-head-or") ||
      al_equal(h, "cadr")) {
      if ((al_equal(ch, "list") || al_equal(ch, "pair")) && al_is_pair(al_tail(ct))) {
        return al_head(al_tail(ct));
      } else {
        return nullptr;
      }
    } else if (al_equal(h, "cdr") || al_equal(h, "rest") || al_equal(h, "cddr")) {
      if (al_equal(ch, "list")) {
        return ct;
      } else if (al_equal(ch, "pair") && al_is_pair(al_tail(al_tail(ct)))) {
        return al_nth(int64_t{2}, ct);
      } else {
        return nullptr;
      }
    } else if (al_equal(h, "at") ||
      al_equal(h, "vec-ref") ||
      al_equal(h, "vec-get-or") ||
      al_equal(h, "elt") ||
      al_equal(h, "nth") ||
      al_equal(h, "pvec-ref") ||
      al_equal(h, "pvec-get") ||
      al_equal(h, "pvec-get-or")) {
      if ((al_equal(ch, "vec") ||
          al_equal(ch, "vector") ||
          al_equal(ch, "pvec") ||
          al_equal(ch, "list")) &&
        al_is_pair(al_tail(ct))) {
        return al_head(al_tail(ct));
      } else if ((al_equal(ch, "tuple") || al_equal(ch, "pair")) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(integerp(al_head(al_tail(args)))) &&
        (al_head(al_tail(args)) >= int64_t{0})) {
        const auto slots = al_tail(ct);
        if (al_head(al_tail(args)) < xae_proper_list_len_loop(slots, int64_t{0})) {
          return al_nth(al_head(al_tail(args)), slots);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or")) {
      const auto is_or = (al_equal(h, "get-or") || al_equal(h, "map-get-or"));
      if (al_equal(ch, "map") && al_is_pair(al_tail(al_tail(ct)))) {
        if (al_truthy(is_or)) {
          return al_nth(int64_t{2}, ct);
        } else {
          return al_list(al_sym("?"), al_nth(int64_t{2}, ct));
        }
      } else if (al_truthy(xae_t15_record_head_p(ch)) && al_is_pair(al_tail(args))) {
        const auto kw = xae_t18b_lit_kw(al_head(al_tail(args)));
        if (al_equal(kw, "")) {
          return nullptr;
        } else {
          return xae_t18b_rec_fty(al_at_c<1>(xae_t15_parse_record(ct)), kw, (!al_truthy(is_or)));
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(h, "vec-set") ||
      al_equal(h, "pvec-set") ||
      al_equal(h, "pvec-push") ||
      al_equal(h, "put") ||
      al_equal(h, "map-put")) {
      return ct0;
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xae_t18b_infer_ctor(auto crec, auto args, auto env, auto tpset, auto ctx) {
  const auto sn = al_at_c<0>(crec);
  const auto tps = al_at_c<1>(crec);
  const auto ftys = al_at_c<2>(crec);
  if (al_is_null(tps)) {
    return al_sym(sn);
  } else {
    const auto ctpset = xae_tparam_set(tps, AlMap{});
    const auto atys = xae_t18b_infer_list(args, env, tpset, ctx, nullptr);
    const auto [ok, b] = xae_t15_match_ty_list(ftys, atys, ctpset, al_at_c<0>(ctx), AlMap{});
    if (al_truthy(ok) && al_truthy(xae_t12s_subset_map_p(tps, b))) {
      return al_cons(al_sym(sn), xae_t18b_lookup_tps(tps, b, nullptr));
    } else {
      return nullptr;
    }
  }
}

/// Infers the field type of a struct accessor call `(Box-v b)`.
// local
[[nodiscard]] AlVal xae_t18b_infer_acc(auto arec, auto args, auto env, auto tpset, auto ctx) {
  if (!(al_is_pair(args) && al_is_null(al_tail(args)))) {
    return nullptr;
  } else {
    const auto sn = al_at_c<0>(arec);
    const auto tps = al_at_c<1>(arec);
    const auto fty = al_at_c<2>(arec);
    if (al_is_null(tps)) {
      return fty;
    } else {
      const auto vt = xae_t18b_infer_ty(al_head(args), env, tpset, ctx);
      if (al_is_pair(vt) &&
        al_is_sym(al_head(vt)) &&
        al_equal(al_string_downcase(al_str(al_head(vt))), sn) &&
        (xae_proper_list_len_loop(al_tail(vt), int64_t{0}) == xae_proper_list_len_loop(tps, int64_t{0}))) {
        return xae_t15_subst_many(fty, xae_t18b_zip_binds(tps, al_tail(vt), AlMap{}));
      } else {
        return nullptr;
      }
    }
  }
}

/// Infers the return type of a call to a top-level typed `def`.
// local
[[nodiscard]] AlVal xae_t18b_infer_fn_call(auto sig, auto args, auto env, auto tpset, auto ctx) {
  const auto tps = al_at_c<1>(sig);
  const auto rty = al_at_c<4>(sig);
  if (al_is_null(rty)) {
    return nullptr;
  } else if (al_is_null(tps)) {
    return rty;
  } else {
    const auto ftpset = xae_tparam_set(tps, AlMap{});
    const auto atys = xae_t18b_infer_list(args, env, tpset, ctx, nullptr);
    const auto [ok, b] = xae_t15_match_ty_list(al_at_c<3>(sig), atys, ftpset, al_at_c<0>(ctx), AlMap{});
    if (al_truthy(ok) && al_truthy(xae_t12s_subset_map_p(tps, b))) {
      return xae_t15_subst_many(rty, b);
    } else {
      return nullptr;
    }
  }
}

/// Looks up each type parameter in `b`, preserving order.
// local
[[nodiscard]] AlVal xae_t18b_lookup_tps(auto tps, auto b, auto acc) {
  if (!al_is_pair(tps)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_lookup_tps(al_tail(tps), b, al_cons(al_get(b, al_head(tps)), acc));
  }
}

/// Infers raw types across an argument list.
// local
[[nodiscard]] AlVal xae_t18b_infer_list(auto es, auto env, auto tpset, auto ctx, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_infer_list(
      al_tail(es),
      env,
      tpset,
      ctx,
      al_cons(xae_t18b_infer_ty(al_head(es), env, tpset, ctx), acc)
    );
  }
}

/// Infers the type of the last expression in a sequence.
// local
[[nodiscard]] AlVal xae_t18b_infer_seq(auto es, auto env, auto tpset, auto ctx) {
  if (!al_is_pair(es)) {
    return nullptr;
  } else if (al_is_null(al_tail(es))) {
    return xae_t18b_infer_ty(al_head(es), env, tpset, ctx);
  } else {
    return xae_t18b_infer_seq(al_tail(es), env, tpset, ctx);
  }
}

/// Extends `env` with raw types from `let`/`let*`/`par-let` bindings.
// local
[[nodiscard]] AlVal xae_t18b_bind_let_env(auto bnds, auto outer, auto cur, bool is_star, auto tpset, auto ctx) {
  if (!al_is_pair(bnds)) {
    return cur;
  } else {
    const auto b = al_head(bnds);
    const auto renv = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t18b_bind_let_env(al_tail(bnds), outer, cur, is_star, tpset, ctx);
    } else {
      const auto lhs = al_head(b);
      if (al_is_pair(lhs) &&
        al_is_sym(al_head(lhs)) &&
        (!al_is_null(al_head(lhs))) &&
        al_is_pair(al_tail(lhs))) {
        return xae_t18b_bind_let_env(
          al_tail(bnds),
          outer,
          al_put(cur, al_string_downcase(al_str(al_head(lhs))), al_head(al_tail(lhs))),
          is_star,
          tpset,
          ctx
        );
      } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
        return xae_t18b_bind_let_env(
          al_tail(bnds),
          outer,
          al_put(cur, al_string_downcase(al_str(lhs)), xae_t18b_infer_ty(al_head(al_tail(b)), renv, tpset, ctx)),
          is_star,
          tpset,
          ctx
        );
      } else {
        return xae_t18b_bind_let_env(al_tail(bnds), outer, cur, is_star, tpset, ctx);
      }
    }
  }
}

/// Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`).
// local
[[nodiscard]] AlVal xae_t18b_bind_params_env(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      return xae_t18b_bind_params_env(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(al_head(p))), al_head(al_tail(p)))
      );
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      return xae_t18b_bind_params_env(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(p)), nullptr)
      );
    } else {
      return xae_t18b_bind_params_env(al_tail(ps), env);
    }
  }
}

/// Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait).
// local
[[nodiscard]] bool xae_t18b_tp_has_trait_p(std::string tp, std::string want_tr, auto cns, auto wcons, auto smap) {
  return (xae_t18b_traits_cover_p(xae_tcon_traits_of(cns, tp), want_tr, smap, int64_t{0}) ||
    xae_t18b_wcons_cover_p(wcons, tp, want_tr, smap));
}

/// True when any trait in `trs` equals `want` or inherits `want` as a supertrait.
// local
[[nodiscard]] bool xae_t18b_traits_cover_p(auto trs, std::string want, auto smap, int64_t depth) {
  if ((!al_is_pair(trs)) || (depth > int64_t{16})) {
    return false;
  } else if (al_equal(al_head(trs), want)) {
    return true;
  } else {
    const auto trec = xae_lookup_trait(al_head(trs), smap);
    const auto sups = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return al_at_c<3>(trec); });
    if (xae_t18b_traits_cover_p(sups, want, smap, al_fx_add(depth, int64_t{1}))) {
      return true;
    } else {
      return xae_t18b_traits_cover_p(al_tail(trs), want, smap, depth);
    }
  }
}

/// True when any `:where` trait constraint on bare `tp` covers `want-tr`.
// local
[[nodiscard]] bool xae_t18b_wcons_cover_p(auto wcons, std::string tp, std::string want_tr, auto smap) {
  if (!al_is_pair(wcons)) {
    return false;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait")) &&
      al_truthy([&]() -> AlVal {
        const auto ta = xae_t18b_strip_eff_args(al_at_c<2>(c));
        return (al_is_pair(ta) &&
          al_is_null(al_tail(ta)) &&
          al_is_sym(al_head(ta)) &&
          al_equal(al_string_downcase(al_str(al_head(ta))), tp));
      }()) &&
      xae_t18b_traits_cover_p(al_list(al_at_c<1>(c)), want_tr, smap, int64_t{0})) {
      return true;
    } else {
      return xae_t18b_wcons_cover_p(al_tail(wcons), tp, want_tr, smap);
    }
  }
}

/// Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none.
// local
[[nodiscard]] AlVal xae_t18b_wcon_effs_of(auto wcons, std::string tp, std::string tname) {
  if (!al_is_pair(wcons)) {
    return nullptr;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait")) && al_equal(al_at_c<1>(c), tname)) {
      const auto [ta, ea, _b] = xae_t18b_split_eff_args(al_at_c<2>(c));
      if (al_is_pair(ta) &&
        al_is_null(al_tail(ta)) &&
        al_is_sym(al_head(ta)) &&
        al_equal(al_string_downcase(al_str(al_head(ta))), tp)) {
        return al_cons(true, ea);
      } else {
        return xae_t18b_wcon_effs_of(al_tail(wcons), tp, tname);
      }
    } else {
      return xae_t18b_wcon_effs_of(al_tail(wcons), tp, tname);
    }
  }
}

/// Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality).
// local
[[nodiscard]] bool xae_t18b_audit_pack_dyn(auto args, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return al_truthy(xae_raise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)"));
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto spec = al_head(args);
    const auto sp = xae_t18b_parse_dyn_spec(spec);
    const auto tname = al_at_c<0>(sp);
    const auto eargs = al_at_c<1>(sp);
    const auto abinds = al_at_c<2>(sp);
    [[maybe_unused]] const auto _kt = al_if(al_is_null(xae_lookup_trait(tname, smap)), [&]() { return xae_raise(al_cat("Type error: unknown trait ", tname, " in a dyn type")); }, [&]() { return true; });
    [[maybe_unused]] const auto _vd = xae_t18b_validate_dyn_type(al_list(spec), smap, tpset, effset);
    [[maybe_unused]] const auto _ea = xae_t18b_audit_expr(al_head(al_tail(args)), env, tpset, effset, cns, wcons, ctx);
    const auto cty0 = xae_t18b_infer_ty(al_head(al_tail(args)), env, tpset, ctx);
    if (al_is_null(cty0) || (al_is_sym(cty0) && al_equal(al_string_downcase(al_str(cty0)), "any"))) {
      return al_truthy(xae_raise(al_cat("Type error: pack-dyn needs a statically known receiver type for trait ", tname, "; annotate the operand")));
    } else {
      const auto cty = xae_expand_type(cty0, smap, tpset, AlMap{}, AlMap{});
      if (al_is_sym(cty) && al_has(tpset, al_string_downcase(al_str(cty)))) {
        const auto tp = al_string_downcase(al_str(cty));
        if (!(xae_t18b_tp_has_trait_p(tp, tname, cns, wcons, smap))) {
          return al_truthy(xae_raise(al_cat("Type error: type ", tp, " does not implement trait ", tname)));
        } else {
          const auto wres = xae_t18b_wcon_effs_of(wcons, tp, tname);
          if (al_is_null(wres)) {
            return true;
          } else {
            const auto eps = xae_t18b_trait_eps(tname, smap);
            const auto vars = xae_t18b_trait_vars(tname, smap);
            const auto want = xae_proper_list_len_loop(eps, int64_t{0});
            const auto gnfs = xae_t18b_norm_eff_list(xae_t18b_pad_effs(al_tail(wres), want), nullptr);
            const auto req = xae_t18b_pad_effs(eargs, want);
            const auto spec_str = al_string_downcase(xae_format_sexp(al_list(al_sym("dyn"), spec)));
            return xae_t18b_chk_pack_effs_loop(eps, vars, gnfs, req, tname, tp, spec_str);
          }
        }
      } else {
        return xae_t18b_chk_pack_conc(tname, spec, eargs, abinds, cty, smap);
      }
    }
  }
}

/// Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types.
// local
[[nodiscard]] bool xae_t18b_chk_pack_conc(std::string tname, auto spec, auto eargs, auto abinds, auto cty, auto smap) {
  const auto cstr = al_string_downcase(xae_format_sexp(cty));
  const auto spec_str = al_string_downcase(xae_format_sexp(al_list(al_sym("dyn"), spec)));
  const auto eps = xae_t18b_trait_eps(tname, smap);
  const auto vars = xae_t18b_trait_vars(tname, smap);
  const auto padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, int64_t{0}));
  const auto effs = xae_t18b_eff_of(tname, al_list(cty), smap, int64_t{0});
  if (al_is_null(effs)) {
    return al_truthy(xae_raise(al_cat("Type error: type ", cstr, " does not implement trait ", tname)));
  } else {
    (void)(xae_t18b_chk_pack_effs_loop(eps, vars, al_tail(effs), padded, tname, cstr, spec_str));
    (void)(xae_t18b_chk_pack_supers(xae_t18b_dfs_traits(tname, smap), cty, cstr, smap));
    return xae_t18b_chk_pack_assocs(
      abinds,
      xae_t18b_all_dyn_assocs(tname, smap),
      tname,
      cty,
      cstr,
      spec_str,
      smap
    );
  }
}

/// Checks that concrete type `cty` implements every supertrait in `trs`.
// local
[[nodiscard]] bool xae_t18b_chk_pack_supers(auto trs, auto cty, std::string cstr, auto smap) {
  if (!al_is_pair(trs)) {
    return true;
  } else if (al_is_null(xae_t18b_find_impl_entry(al_head(trs), al_list(cty), smap))) {
    return al_truthy(xae_raise(al_cat("Type error: type ", cstr, " does not implement trait ", al_head(trs))));
  } else {
    return xae_t18b_chk_pack_supers(al_tail(trs), cty, cstr, smap);
  }
}

/// Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`.
// local
[[nodiscard]] bool xae_t18b_chk_pack_assocs(auto abinds, auto amap, std::string tname, auto cty, std::string cstr, std::string spec_str, auto smap) {
  if (!al_is_pair(abinds)) {
    return true;
  } else {
    const auto anm = al_head(al_head(abinds));
    const auto req_ty = xae_expand_type(al_tail(al_head(abinds)), smap, AlMap{}, AlMap{}, AlMap{});
    const auto otr = al_map_get_or(amap, anm, tname);
    const auto hit = xae_t18b_find_impl_entry(otr, al_list(cty), smap);
    const auto raw_got = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<2>(hit), anm); });
    if (al_is_null(raw_got)) {
      return xae_t18b_chk_pack_assocs(al_tail(abinds), amap, tname, cty, cstr, spec_str, smap);
    } else {
      const auto sub_got = xae_t15_subst_many(raw_got, al_at_c<1>(hit));
      const auto got_ty = xae_expand_type(sub_got, smap, AlMap{}, AlMap{}, AlMap{});
      const auto gs = al_string_downcase(xae_format_sexp(got_ty));
      const auto rs = al_string_downcase(xae_format_sexp(req_ty));
      if (!(al_equal(gs, rs))) {
        return al_truthy(xae_raise(al_cat("Type error: pack-dyn: impl ", tname, " for ", cstr, " binds ", anm, " to ", gs, ", but ", spec_str, " requires ", rs)));
      } else {
        return xae_t18b_chk_pack_assocs(al_tail(abinds), amap, tname, cty, cstr, spec_str, smap);
      }
    }
  }
}

/// Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`.
// local
[[nodiscard]] bool xae_t18b_audit_where_call(std::string fnm, auto sig, auto args, auto env, auto tpset, auto ctx) {
  const auto wcons = al_at_c<6>(sig);
  if (al_is_null(wcons)) {
    return true;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto ftps = al_at_c<1>(sig);
    const auto ftpset = xae_tparam_set(ftps, AlMap{});
    const auto atys = xae_t18b_infer_list(args, env, tpset, ctx, nullptr);
    const auto [ok, b] = xae_t15_match_ty_list(al_at_c<3>(sig), atys, ftpset, smap, AlMap{});
    if (!al_truthy(ok)) {
      return true;
    } else {
      return xae_t18b_chk_where_list(wcons, b, fnm, tpset, smap);
    }
  }
}

/// Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`.
// local
[[nodiscard]] bool xae_t18b_chk_where_list(auto wcons, auto binds, std::string fnm, auto outer_tpset, auto smap) {
  if (!al_is_pair(wcons)) {
    return true;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait"))) {
      const auto [targs, eargs, _b] = xae_t18b_split_eff_args(al_at_c<2>(c));
      const auto tr = al_at_c<1>(c);
      const auto eps = xae_t18b_trait_eps(tr, smap);
      const auto vars = xae_t18b_trait_vars(tr, smap);
      if (al_is_pair(eps)) {
        const auto stargs = xae_t15_subst_many_list(targs, binds, nullptr);
        const auto ctys = xae_t18b_expand_ty_list(stargs, smap, outer_tpset, nullptr);
        if (xae_t18b_all_conc_tys_p(ctys, outer_tpset)) {
          const auto padded = xae_t18b_pad_effs(eargs, xae_proper_list_len_loop(eps, int64_t{0}));
          const auto effs = xae_t18b_eff_of(tr, ctys, smap, int64_t{0});
          const auto cstr = al_if((al_is_pair(ctys) && al_is_null(al_tail(ctys))), [&]() { return al_string_downcase(xae_format_sexp(al_head(ctys))); }, [&]() { return al_string_downcase(xae_format_sexp(ctys)); });
          if (al_is_null(effs)) {
            (void)(true);
          } else {
            (void)(xae_t18b_chk_where_effs_loop(eps, vars, al_tail(effs), padded, tr, cstr, fnm));
          }
        } else {
          (void)(true);
        }
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t18b_chk_where_list(al_tail(wcons), binds, fnm, outer_tpset, smap);
  }
}

/// Expands aliases across a list of types for concrete `:where` checking.
// local
[[nodiscard]] AlVal xae_t18b_expand_ty_list(auto xs, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t18b_expand_ty_list(
      al_tail(xs),
      smap,
      tpset,
      al_cons(xae_expand_type(al_head(xs), smap, tpset, AlMap{}, AlMap{}), acc)
    );
  }
}

/// True when every type in `xs` is non-nil and not an open type parameter in `tpset`.
// local
[[nodiscard]] bool xae_t18b_all_conc_tys_p(auto xs, auto tpset) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_is_null(al_head(xs)) ||
    (al_is_sym(al_head(xs)) && al_has(tpset, al_string_downcase(al_str(al_head(xs)))))) {
    return false;
  } else {
    return xae_t18b_all_conc_tys_p(al_tail(xs), tpset);
  }
}

/// Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type.
// local
[[nodiscard]] AlVal xae_t18b_shadow_pat(auto pat, auto env) {
  if (al_is_sym(pat) && (!al_is_null(pat))) {
    const auto s = al_string_downcase(al_str(pat));
    if (al_equal(s, "_") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_truthy(xae_t15_kw_sym_p(s))) {
      return env;
    } else {
      return al_put(env, s, nullptr);
    }
  } else if (!(al_is_pair(pat) && al_is_sym(al_head(pat)) && (!al_is_null(al_head(pat))))) {
    return env;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return env;
    } else if (al_equal(hn, ":") && al_is_pair(al_tail(pat))) {
      return xae_t18b_shadow_pat(al_head(al_tail(pat)), env);
    } else if (al_equal(hn, "record")) {
      const auto it = xae_t18_rec_extract_items(al_tail(pat), nullptr, nullptr);
      return xae_t18b_shadow_pat_list(al_tail(it), xae_t18b_shadow_pat_list(al_head(it), env));
    } else {
      return xae_t18b_shadow_pat_list(al_tail(pat), env);
    }
  }
}

/// Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols.
// local
[[nodiscard]] AlVal xae_t18b_shadow_pat_list(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    return xae_t18b_shadow_pat_list(al_tail(ps), xae_t18b_shadow_pat(al_head(ps), env));
  }
}

/// Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values.
// local
[[nodiscard]] bool xae_t18b_audit_some(std::string h, auto args, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return true;
  } else {
    const auto sp = xae_t18_parse_some(h, args);
    const auto env2 = xae_t18b_audit_some_bnds(al_at_c<0>(sp), env, tpset, effset, cns, wcons, ctx);
    if (al_equal(h, "if-some")) {
      (void)(xae_t18b_audit_expr(al_at_c<1>(sp), env2, tpset, effset, cns, wcons, ctx));
      if (al_truthy(al_at_c<2>(sp))) {
        return xae_t18b_audit_expr(al_at_c<3>(sp), env, tpset, effset, cns, wcons, ctx);
      } else {
        return true;
      }
    } else {
      return xae_t18b_audit_exprs(al_at_c<1>(sp), env2, tpset, effset, cns, wcons, ctx);
    }
  }
}

/// Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types.
// local
[[nodiscard]] AlVal xae_t18b_audit_some_bnds(auto bnds, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(bnds)) {
    return env;
  } else {
    const auto b = al_head(bnds);
    const auto var = al_string_downcase(al_str(al_at_c<0>(b)));
    const auto dty = al_at_c<1>(b);
    const auto init = al_at_c<2>(b);
    [[maybe_unused]] const auto _a = (al_is_null(dty) ? true : xae_t18b_audit_ty_expr(dty, al_at_c<0>(ctx), tpset, effset));
    [[maybe_unused]] const auto _e = xae_t18b_audit_expr(init, env, tpset, effset, cns, wcons, ctx);
    const auto ity = al_if((!al_is_null(dty)), [&]() { return dty; }, [&]() { return xae_t18b_infer_ty(init, env, tpset, ctx); });
    const auto nt = [&]() -> AlVal {
      if (al_is_pair(ity) &&
        al_is_sym(al_head(ity)) &&
        (!al_is_null(al_head(ity))) &&
        al_equal(al_string_downcase(al_str(al_head(ity))), "?") &&
        al_is_pair(al_tail(ity))) {
        return al_head(al_tail(ity));
      } else {
        return ity;
      }
    }();
    return xae_t18b_audit_some_bnds(
      al_tail(bnds),
      al_put(env, var, nt),
      tpset,
      effset,
      cns,
      wcons,
      ctx
    );
  }
}

/// Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches.
// local
[[nodiscard]] bool xae_t18b_audit_ifmatch(std::string h, auto args, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args))))) {
    return true;
  } else {
    const auto sp = xae_t18_parse_ifmatch(h, args);
    const auto pat = al_at_c<0>(sp);
    const auto scrut = al_at_c<1>(sp);
    [[maybe_unused]] const auto _s = xae_t18b_audit_expr(scrut, env, tpset, effset, cns, wcons, ctx);
    const auto sty = xae_t18b_infer_ty(scrut, env, tpset, ctx);
    [[maybe_unused]] const auto _op = xae_t18b_chk_pat_opaque(pat, sty, int64_t{1}, al_at_c<0>(ctx), tpset, ctx);
    [[maybe_unused]] const auto _df = xae_t18_walk_pat_dflts(
      pat,
      [=](auto de) -> AlVal {
        return xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx);
      }
    );
    const auto env2 = xae_t18b_shadow_pat(pat, env);
    if (al_equal(h, "if-match")) {
      (void)(xae_t18b_audit_expr(al_at_c<2>(sp), env2, tpset, effset, cns, wcons, ctx));
      if (al_truthy(al_at_c<3>(sp))) {
        return xae_t18b_audit_expr(al_at_c<4>(sp), env, tpset, effset, cns, wcons, ctx);
      } else {
        return true;
      }
    } else {
      return xae_t18b_audit_exprs(al_at_c<2>(sp), env2, tpset, effset, cns, wcons, ctx);
    }
  }
}

/// Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
/// included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
// local
[[nodiscard]] bool xae_t18b_audit_expr(auto e, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (al_is_vec(e)) {
    if (xae_t18b_has_forged_dyn_p(e)) {
      return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
    } else {
      return true;
    }
  } else if (!(al_is_pair(e) && al_truthy(xae_case_proper_p(e)))) {
    return true;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    if (!(al_is_sym(hd) && (!al_is_null(hd)))) {
      return xae_t18b_audit_exprs(e, env, tpset, effset, cns, wcons, ctx);
    } else {
      const auto h = al_string_downcase(al_str(hd));
      if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
        if (xae_t18b_has_forged_dyn_p(args)) {
          return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
        } else if (al_equal(h, "quasiquote")) {
          return xae_t18b_audit_exprs(xae_t12_qq_code(e), env, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "__xa_vec_lit")) {
        if (xae_t18b_has_forged_dyn_p(args)) {
          return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
        } else {
          return true;
        }
      } else if (al_equal(h, "pack-dyn")) {
        return xae_t18b_audit_pack_dyn(args, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "vec") &&
        al_is_pair(args) &&
        al_is_pair(al_head(args)) &&
        al_is_sym(al_head(al_head(args))) &&
        al_equal(al_string_downcase(al_str(al_head(al_head(args)))), "quote") &&
        al_is_pair(al_tail(al_head(args))) &&
        al_is_sym(al_head(al_tail(al_head(args)))) &&
        al_truthy(xae_str_pfx_p(
          al_string_downcase(al_str(al_head(al_tail(al_head(args))))),
          "__struct_ dyn:"
        ))) {
        return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
      } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
        if (al_is_pair(args)) {
          const auto env2 = xae_t18b_audit_let_bnds(
            al_head(args),
            env,
            env,
            al_equal(h, "let*"),
            tpset,
            effset,
            cns,
            wcons,
            ctx
          );
          return xae_t18b_audit_exprs(al_tail(args), env2, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "lambda")) {
        return xae_t18b_audit_lambda(args, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          (void)(xae_t18b_audit_param_tys(al_head(args), al_at_c<0>(ctx), tpset, effset));
          (void)(xae_t18b_audit_expr(al_head(al_tail(args)), env, tpset, effset, cns, wcons, ctx));
          return xae_t18b_audit_exprs(
            al_tail(al_tail(args)),
            xae_t18b_bind_params_env(al_head(args), env),
            tpset,
            effset,
            cns,
            wcons,
            ctx
          );
        } else {
          return true;
        }
      } else if (al_equal(h, "cond")) {
        return xae_t18b_audit_cond(args, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "case")) {
        if (al_is_pair(args)) {
          (void)(xae_t18b_audit_expr(al_head(args), env, tpset, effset, cns, wcons, ctx));
          return xae_t18b_audit_case_cls(al_tail(args), env, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "match")) {
        if (al_is_pair(args)) {
          [[maybe_unused]] const auto _s = xae_t18b_audit_expr(al_head(args), env, tpset, effset, cns, wcons, ctx);
          const auto sty = xae_t18b_infer_ty(al_head(args), env, tpset, ctx);
          return xae_t18b_audit_match_cls(
            al_tail(args),
            sty,
            int64_t{1},
            env,
            tpset,
            effset,
            cns,
            wcons,
            ctx
          );
        } else {
          return true;
        }
      } else if (al_equal(h, "recv-match")) {
        return xae_t18b_audit_match_cls(args, nullptr, int64_t{1}, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "if-some") || al_equal(h, "when-some")) {
        return xae_t18b_audit_some(h, args, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "if-match") || al_equal(h, "when-match")) {
        return xae_t18b_audit_ifmatch(h, args, env, tpset, effset, cns, wcons, ctx);
      } else {
        (void)(xae_t18b_audit_exprs(args, env, tpset, effset, cns, wcons, ctx));
        (void)(xae_t18b_chk_bi_opaque(h, args, env, tpset, ctx));
        if ((!(al_has(env, h))) && al_has(al_at_c<1>(ctx), h)) {
          return xae_t18b_audit_where_call(h, al_get(al_at_c<1>(ctx), h), args, env, tpset, ctx);
        } else {
          return true;
        }
      }
    }
  }
}

/// Audits a sequence of expressions.
// local
[[nodiscard]] bool xae_t18b_audit_exprs(auto es, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(es)) {
    return true;
  } else {
    (void)(xae_t18b_audit_expr(al_head(es), env, tpset, effset, cns, wcons, ctx));
    return xae_t18b_audit_exprs(al_tail(es), env, tpset, effset, cns, wcons, ctx);
  }
}

/// Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env.
// local
[[nodiscard]] AlVal xae_t18b_audit_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(bnds)) {
    return cur;
  } else {
    const auto b = al_head(bnds);
    const auto renv = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t18b_audit_let_bnds(
        al_tail(bnds),
        outer,
        cur,
        is_star,
        tpset,
        effset,
        cns,
        wcons,
        ctx
      );
    } else {
      const auto lhs = al_head(b);
      if (al_is_pair(lhs) && al_is_pair(al_tail(lhs))) {
        (void)(xae_t18b_audit_ty_expr(al_head(al_tail(lhs)), al_at_c<0>(ctx), tpset, effset));
      } else {
        (void)(true);
      }
      (void)(xae_t18b_audit_exprs(al_tail(b), renv, tpset, effset, cns, wcons, ctx));
      const auto next = [&]() -> AlVal {
        if (al_is_pair(lhs) &&
          al_is_sym(al_head(lhs)) &&
          (!al_is_null(al_head(lhs))) &&
          al_is_pair(al_tail(lhs))) {
          return al_put(cur, al_string_downcase(al_str(al_head(lhs))), al_head(al_tail(lhs)));
        } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
          return al_put(cur, al_string_downcase(al_str(lhs)), xae_t18b_infer_ty(al_head(al_tail(b)), renv, tpset, ctx));
        } else {
          return cur;
        }
      }();
      return xae_t18b_audit_let_bnds(
        al_tail(bnds),
        outer,
        next,
        is_star,
        tpset,
        effset,
        cns,
        wcons,
        ctx
      );
    }
  }
}

/// Audits a `lambda` form's parameter/return type annotations and body expressions.
// local
[[nodiscard]] bool xae_t18b_audit_lambda(auto args, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto ps = al_head(args);
    const auto after = al_tail(args);
    const auto has_ret = xae_return_arrow_p(after);
    const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    (void)(xae_t18b_audit_param_tys(ps, al_at_c<0>(ctx), tpset, effset));
    if (al_truthy(has_ret)) {
      (void)(xae_t18b_audit_ty_expr(al_head(al_tail(after)), al_at_c<0>(ctx), tpset, effset));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_exprs(
      body,
      xae_t18b_bind_params_env(ps, env),
      tpset,
      effset,
      cns,
      wcons,
      ctx
    );
  }
}

/// Audits `cond` clause lists.
// local
[[nodiscard]] bool xae_t18b_audit_cond(auto cls, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_t18b_audit_exprs(al_head(cls), env, tpset, effset, cns, wcons, ctx));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_cond(al_tail(cls), env, tpset, effset, cns, wcons, ctx);
  }
}

/// Audits `case` clause bodies.
// local
[[nodiscard]] bool xae_t18b_audit_case_cls(auto cls, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_t18b_audit_exprs(al_tail(al_head(cls)), env, tpset, effset, cns, wcons, ctx));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_case_cls(al_tail(cls), env, tpset, effset, cns, wcons, ctx);
  }
}

/// Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies.
// local
[[nodiscard]] bool xae_t18b_audit_match_cls(auto cls, auto sty, int64_t arm_idx, auto env, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto pat = al_head(cl);
      [[maybe_unused]] const auto _op = xae_t18b_chk_pat_opaque(pat, sty, arm_idx, al_at_c<0>(ctx), tpset, ctx);
      [[maybe_unused]] const auto _df = xae_t18_walk_pat_dflts(
        pat,
        [=](auto de) -> AlVal {
          return xae_t18b_audit_expr(de, env, tpset, effset, cns, wcons, ctx);
        }
      );
      const auto aenv = xae_t18b_shadow_pat(pat, env);
      const auto rest = al_tail(cl);
      if (al_is_pair(rest) &&
        al_is_sym(al_head(rest)) &&
        al_equal(al_string_downcase(al_str(al_head(rest))), ":when") &&
        al_is_pair(al_tail(rest))) {
        (void)(xae_t18b_audit_expr(al_head(al_tail(rest)), aenv, tpset, effset, cns, wcons, ctx));
        (void)(xae_t18b_audit_exprs(al_tail(al_tail(rest)), aenv, tpset, effset, cns, wcons, ctx));
      } else {
        (void)(xae_t18b_audit_exprs(rest, aenv, tpset, effset, cns, wcons, ctx));
      }
    } else {
      (void)(true);
    }
    return xae_t18b_audit_match_cls(
      al_tail(cls),
      sty,
      al_fx_add(arm_idx, int64_t{1}),
      env,
      tpset,
      effset,
      cns,
      wcons,
      ctx
    );
  }
}

/// Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types.
// local
[[nodiscard]] bool xae_t18b_audit_param_tys(auto ps, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p))) {
      (void)(xae_t18b_audit_ty_expr(al_head(al_tail(p)), smap, tpset, effset));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_param_tys(al_tail(ps), smap, tpset, effset);
  }
}

/// Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`.
// local
[[nodiscard]] bool xae_t18b_audit_def(auto f, auto extra_tpset, auto extra_effset, auto extra_cns, auto extra_wcons, auto ctx) {
  if ((!al_is_pair(al_tail(f))) ||
    (!al_is_pair(al_tail(al_tail(f)))) ||
    (!al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return true;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
    const auto tpset = map_merge(extra_tpset, al_at_c<2>(hinfo));
    const auto effset = map_merge(extra_effset, al_at_c<4>(hinfo));
    const auto cns = al_append(extra_cns, al_at_c<5>(hinfo));
    const auto wcons = al_append(extra_wcons, al_vec_get_or(hinfo, int64_t{6}, nullptr));
    const auto ps = al_nth(int64_t{2}, f);
    const auto after = al_tail(al_tail(al_tail(f)));
    const auto has_ret = xae_return_arrow_p(after);
    const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto has_cap = al_and(
      al_is_pair(after1),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(after1)),
          [&]() -> AlVal {
            return xae_trait_cap_form_p(al_head(after1));
          }
        );
      }
    );
    const auto rem = al_if(al_truthy(has_cap), [&]() { return al_tail(after1); }, [&]() { return after1; });
    const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
    const auto env0 = xae_t18b_bind_params_env(ps, AlMap{});
    const auto fnm = al_string_downcase(al_str(al_at_c<0>(hinfo)));
    const auto ctx1 = al_put(ctx, int64_t{4}, fnm);
    (void)(xae_t18b_audit_param_tys(ps, smap, tpset, effset));
    if (al_truthy(has_ret)) {
      (void)(xae_t18b_audit_ty_expr(al_head(al_tail(after)), smap, tpset, effset));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_exprs(al_at_c<3>(cinfo), env0, tpset, effset, cns, wcons, ctx1);
  }
}

/// Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects).
// local
[[nodiscard]] bool xae_t18b_audit_top(auto f, auto ctx) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    return xae_t18b_audit_expr(f, AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr, ctx);
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    const auto smap = al_at_c<0>(ctx);
    if (al_equal(h, "progn")) {
      return xae_t18b_audit_forms(al_tail(f), ctx);
    } else if (al_equal(h, "struct") || al_equal(h, "defstruct")) {
      const auto hi = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
      const auto tpset = xae_tparam_set(al_at_c<2>(hi), AlMap{});
      const auto effset = xae_evar_effps(al_at_c<2>(hi), AlMap{});
      return xae_t18b_audit_ty_list(al_tail(al_tail(f)), smap, tpset, effset);
    } else if (al_equal(h, "data")) {
      const auto hi = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
      const auto tpset = xae_tparam_set(al_at_c<2>(hi), AlMap{});
      const auto effset = xae_evar_effps(al_at_c<2>(hi), AlMap{});
      return xae_t18b_audit_ty_list(al_tail(al_tail(f)), smap, tpset, effset);
    } else if (al_equal(h, "type")) {
      if (al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
        const auto hi = xae_parse_type_alias_hdr(al_head(al_tail(f)));
        const auto tps = al_at_c<2>(hi);
        const auto tpset = xae_tparam_set(tps, AlMap{});
        const auto effset = xae_evar_effps(tps, AlMap{});
        return xae_t18b_audit_ty_expr(al_nth(int64_t{2}, f), smap, tpset, effset);
      } else {
        return true;
      }
    } else if (al_equal(h, "trait")) {
      return true;
    } else if (al_equal(h, "impl")) {
      return xae_t18b_audit_impl(al_tail(f), ctx);
    } else if (al_truthy(xae_impl_def_head_p(al_head(f)))) {
      return xae_t18b_audit_def(f, AlMap{}, AlMap{}, nullptr, nullptr, ctx);
    } else if (al_equal(h, "export") ||
      al_equal(h, "extern-c") ||
      al_equal(h, "export-c") ||
      al_equal(h, "defmacro") ||
      al_equal(h, "__xa_mod_priv_meta") ||
      al_equal(h, "__xa_type_meta")) {
      return true;
    } else {
      return xae_t18b_audit_expr(f, AlMap{}, AlMap{}, AlMap{}, nullptr, nullptr, ctx);
    }
  }
}

/// Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints.
// local
[[nodiscard]] bool xae_t18b_audit_impl(auto args, auto ctx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto isp = al_and(
      xae_t15_impl_par_form_p(args),
      [&]() -> AlVal {
        return (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap))));
      }
    );
    const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
    if (al_truthy(isp)) {
      const auto [tps, eps, cns, wcons] = xae_parse_fn_tparams_loop(al_head(args), "impl", AlMap{}, nullptr, nullptr, nullptr);
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto effset = xae_tparam_set(eps, AlMap{});
      const auto cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
      return xae_t18b_audit_impl_items(items, tpset, effset, cns2, wcons, ctx);
    } else {
      return xae_t18b_audit_impl_items(items, AlMap{}, AlMap{}, nullptr, nullptr, ctx);
    }
  }
}

/// Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block.
// local
[[nodiscard]] bool xae_t18b_audit_impl_items(auto items, auto tpset, auto effset, auto cns, auto wcons, auto ctx) {
  if (!al_is_pair(items)) {
    return true;
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_truthy(xae_impl_def_head_p(al_head(it)))) {
      (void)(xae_t18b_audit_def(it, tpset, effset, cns, wcons, ctx));
    } else if (al_truthy(xae_t15_assoc_form_p(it)) &&
      (xae_proper_list_len_loop(it, int64_t{0}) == int64_t{3})) {
      (void)(xae_t18b_audit_ty_expr(al_nth(int64_t{2}, it), al_at_c<0>(ctx), tpset, effset));
    } else {
      (void)(true);
    }
    return xae_t18b_audit_impl_items(al_tail(items), tpset, effset, cns, wcons, ctx);
  }
}

/// Audits every top-level form in `forms`.
// local
[[nodiscard]] bool xae_t18b_audit_forms(auto forms, auto ctx) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    (void)(xae_t18b_audit_top(al_head(forms), ctx));
    return xae_t18b_audit_forms(al_tail(forms), ctx);
  }
}

/// Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference.
[[nodiscard]] AlVal xae_t18b_reg_struct_ctor(auto f, auto smap) {
  const auto hdr = al_head(al_tail(f));
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    const auto sn = al_string_downcase(al_str(hdr));
    const auto mp = xae_split_mod_prefix(sn);
    const auto mk = al_cat(al_head(mp), "make-", al_tail(mp));
    return al_put(smap, al_sym(al_cat("__t15_ctor:", mk)), al_sym(sn));
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    const auto hi = xae_parse_type_hdr(hdr, "Struct error");
    const auto sn = al_at_c<0>(hi);
    const auto tps = al_at_c<2>(hi);
    const auto mp = xae_split_mod_prefix(sn);
    const auto mk = al_cat(al_head(mp), "make-", al_tail(mp));
    const auto rfs = xae_defstruct_raw_fields(al_tail(al_tail(f)), xae_tparam_set(tps, AlMap{}), smap);
    const auto ftys = xae_t18b_struct_ftys(rfs, nullptr);
    return al_put(smap, al_sym(al_cat("__t15_gctor:", mk)), std::vector<AlVal>{sn, tps, ftys});
  } else {
    return smap;
  }
}

/// Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference.
[[nodiscard]] AlVal xae_t18b_infer_t15_gctor(auto grec, auto args, auto env, auto ctx) {
  const auto sn = al_at_c<0>(grec);
  const auto tps = al_at_c<1>(grec);
  const auto ftys = al_at_c<2>(grec);
  const auto ctpset = xae_tparam_set(tps, AlMap{});
  const auto atys = xae_t15_infer_arg_tys(args, env, ctx, nullptr);
  const auto [ok, b] = xae_t15_match_ty_list(ftys, atys, ctpset, al_at_c<0>(ctx), AlMap{});
  if (al_truthy(ok) && al_truthy(xae_t12s_subset_map_p(tps, b))) {
    return al_cons(al_sym(sn), xae_t18b_lookup_tps(tps, b, nullptr));
  } else {
    return nullptr;
  }
}

/// Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`.
[[nodiscard]] bool xae_t18b_audit_program(auto forms, auto smap) {
  if (!(xae_t18b_prog_needs_audit_p(forms, smap))) {
    return true;
  } else {
    return xae_t18b_audit_forms(forms, xae_t18b_collect_ctx(forms, smap));
  }
}

/// Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
/// of its capability clause: the constraint's first type argument must be the declared type of a parameter
/// (index -1 when none is, so the call is charged the trait's upper bound).
[[nodiscard]] AlVal xae_t18b_caps_wspec(auto wcons, auto params, auto effset, auto acc) {
  if (!al_is_pair(wcons)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(wcons);
    if (al_is_vec(c) &&
      al_eq(al_at_c<0>(c), al_sym("trait")) &&
      al_is_pair(al_at_c<2>(c)) &&
      al_truthy(xae_caps_mentions_p(al_tail(al_at_c<2>(c)), effset))) {
      return xae_t18b_caps_wspec(
        al_tail(wcons),
        params,
        effset,
        al_cons(std::vector<AlVal>{
          al_string_downcase(al_str(al_at_c<1>(c))),
          xae_t18b_param_of_type(params, al_head(al_at_c<2>(c)), int64_t{0}),
        }, acc)
      );
    } else {
      return xae_t18b_caps_wspec(al_tail(wcons), params, effset, acc);
    }
  }
}

/// Index of the first parameter annotated exactly with type `ty`, or -1.
[[nodiscard]] int64_t xae_t18b_param_of_type(auto ps, auto ty, int64_t i) {
  if (!al_is_pair(ps)) {
    return int64_t{-1};
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_equal(xae_format_sexp(al_head(al_tail(al_head(ps)))), xae_format_sexp(ty))) {
    return i;
  } else {
    return xae_t18b_param_of_type(al_tail(ps), ty, al_fx_add(i, int64_t{1}));
  }
}

/// Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
/// argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
/// instance, parameterized impls included.
[[nodiscard]] int64_t xae_t18b_caps_wspec_ub(auto ws, auto arg_vals, auto genv) {
  if (!al_is_pair(ws)) {
    return int64_t{0};
  } else {
    const auto w = al_head(ws);
    const auto tr = al_at_c<0>(w);
    const auto i = al_at_c<1>(w);
    const auto smap = xae_genv_structs(genv);
    const auto v = al_if(((i >= int64_t{0}) && (i < xae_proper_list_len_loop(arg_vals, int64_t{0}))), [&]() { return al_nth(i, arg_vals); }, [&]() { return nullptr; });
    const auto ty = al_if((i >= int64_t{0}), [&]() { return xae_trait_val_tyname(v, smap); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_null(ty), [&]() { return nullptr; }, [&]() { return xae_t18b_eff_of(tr, al_list(al_sym(ty)), smap, int64_t{0}); });
    const auto m = al_if((al_truthy(r) && xae_t18b_caps_lists_concrete_p(al_tail(r))), [&]() { return xae_t18b_caps_lists_mask(al_tail(r), int64_t{0}); }, [&]() { return xae_t18b_trait_caps_ub(tr, smap); });
    return (m | xae_t18b_caps_wspec_ub(al_tail(ws), arg_vals, genv));
  }
}

/// True when normalized effect lists name only capabilities (no effect variable left open).
[[nodiscard]] bool xae_t18b_caps_lists_concrete_p(auto ls) {
  if (!al_is_pair(ls)) {
    return true;
  } else if (xae_t18b_caps_names_p(al_head(ls))) {
    return xae_t18b_caps_lists_concrete_p(al_tail(ls));
  } else {
    return false;
  }
}

/// True when every `"!cap"` of a normalized effect list is a capability name.
[[nodiscard]] bool xae_t18b_caps_names_p(auto xs) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_is_str(al_head(xs)) &&
    (al_len(al_head(xs)) > int64_t{1}) &&
    al_truthy(xae_cap_name_valid_p(al_sub(al_head(xs), int64_t{1}, al_len(al_head(xs)))))) {
    return xae_t18b_caps_names_p(al_tail(xs));
  } else {
    return false;
  }
}

/// OR of the capability masks of normalized effect lists.
[[nodiscard]] int64_t xae_t18b_caps_lists_mask(auto ls, int64_t acc) {
  if (!al_is_pair(ls)) {
    return acc;
  } else {
    return xae_t18b_caps_lists_mask(
      al_tail(ls),
      (acc | xae_t18b_caps_names_mask(al_head(ls), int64_t{0}))
    );
  }
}

/// OR of the capability masks of one normalized effect list.
[[nodiscard]] int64_t xae_t18b_caps_names_mask(auto xs, int64_t acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_str(al_head(xs)) && (al_len(al_head(xs)) > int64_t{1})) {
    const auto m = xae_cap_name_mask(al_sub(al_head(xs), int64_t{1}, al_len(al_head(xs))));
    return xae_t18b_caps_names_mask(
      al_tail(xs),
      al_if((m > int64_t{0}), [&]() { return (acc | m); }, [&]() { return acc; })
    );
  } else {
    return xae_t18b_caps_names_mask(al_tail(xs), acc);
  }
}

/// Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl.
[[nodiscard]] int64_t xae_t18b_trait_caps_ub(std::string tr, auto smap) {
  return xae_t18b_impl_effs_ub(
    al_map_keys(smap),
    al_cat("__impl_eff:", al_cat(tr, ":")),
    smap,
    int64_t{0}
  );
}

/// Worker of `xae-t18b-trait-caps-ub` over the type registry keys.
[[nodiscard]] int64_t xae_t18b_impl_effs_ub(auto ks, std::string pfx, auto smap, int64_t acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto ks2 = al_if(al_is_sym(k), [&]() { return al_str(k); }, [&]() { return ""; });
    const auto hit = ((al_len(ks2) >= al_len(pfx)) && al_equal(al_sub(ks2, int64_t{0}, al_len(pfx)), pfx));
    const auto rec = al_if(al_truthy(hit), [&]() { return al_get(smap, k); }, [&]() { return nullptr; });
    const auto m = [&]() -> AlVal {
      if (!al_is_vec(rec)) {
        return int64_t{0};
      } else if (al_eq(al_at_c<0>(rec), al_sym("conc"))) {
        return xae_t18b_caps_lists_mask(al_at_c<1>(rec), int64_t{0});
      } else {
        return xae_t18b_caps_raw_mask(al_at_c<4>(rec), int64_t{0});
      }
    }();
    return xae_t18b_impl_effs_ub(al_tail(ks), pfx, smap, (acc | m));
  }
}

/// Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped).
[[nodiscard]] int64_t xae_t18b_caps_raw_mask(auto xs, int64_t acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    const auto s = al_string_downcase(al_str(al_head(xs)));
    const auto m = al_if((al_len(s) > int64_t{1}), [&]() { return xae_cap_name_mask(al_sub(s, int64_t{1}, al_len(s))); }, [&]() { return int64_t{0}; });
    return xae_t18b_caps_raw_mask(
      al_tail(xs),
      al_if((m > int64_t{0}), [&]() { return (acc | m); }, [&]() { return acc; })
    );
  } else if (al_is_pair(al_head(xs))) {
    return xae_t18b_caps_raw_mask(al_tail(xs), xae_t18b_caps_raw_mask(al_head(xs), acc));
  } else {
    return xae_t18b_caps_raw_mask(al_tail(xs), acc);
  }
}

