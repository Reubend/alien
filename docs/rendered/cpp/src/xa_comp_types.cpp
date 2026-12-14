// [Alien pure view (cpp) | 189 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_typ_pred_refine_nt(auto c, auto tgt);
[[nodiscard]] AlVal xa_typ_env_shadow(auto syms, auto env);
[[nodiscard]] AlVal xa_typ_never_nil_all_p(auto ms);
[[nodiscard]] AlVal xa_typ_eval(auto expr, auto env, auto kstk, auto state);
[[nodiscard]] AlVal xa_typ_cont(auto val, auto kstk, auto state);
[[nodiscard]] AlVal xa_typ_opt_like_p(auto tp);
[[nodiscard]] AlVal xa_typ_non_num_all_p(auto ms);
[[nodiscard]] AlVal xa_typ_non_pair_all_p(auto ms);
[[nodiscard]] AlVal xa_typ_chk_loop(auto stk, auto state);
[[nodiscard]] AlVal xa_gtyp_mk_opt(auto t0);
[[nodiscard]] AlVal xa_gtyp_or_add_list(auto ms, auto acc);
[[nodiscard]] AlVal xa_gtyp_mk_or(auto ms);
[[nodiscard]] AlVal xa_gtyp_subst_eff(auto eff, auto tmap);
[[nodiscard]] AlVal xa_gtyp_subst_eff_loop(auto evs, auto tmap, auto mask, auto acc);
[[nodiscard]] AlVal xa_gtyp_chk_eff_var_names(auto evs);
[[nodiscard]] AlVal xa_gtyp_raw_cont(auto val, auto tmap, auto st0, auto kstk);
[[nodiscard]] AlVal xa_gtyp_fresh_tmap_walk(auto stk, auto alltp, auto tmap, auto gid, auto st0, auto sig, auto shd);
[[nodiscard]] AlVal xa_gtyp_lr_roots(auto sig);
[[nodiscard]] AlVal xa_gtyp_fresh_lr_loop(auto stk, auto shd, auto tmap, auto gid, auto st0);
[[nodiscard]] AlVal xa_gtyp_lr_push(auto typ, auto rem, auto st0);
[[nodiscard]] AlVal xa_gtyp_gen_app_tm(auto typ, auto st0);
[[nodiscard]] AlVal xa_gtyp_lr_push_targs(auto hs, auto args, auto idx, auto st0, auto rem);
[[nodiscard]] AlVal xa_gtyp_tparam_role(auto hs, auto idx, auto st0);
[[nodiscard]] AlVal xa_gtyp_tm_role_items(auto tm);
[[nodiscard]] AlVal xa_gtyp_trole_key(auto hs, auto idx);
[[nodiscard]] AlVal xa_gtyp_trole_loop(auto frs, auto vis, auto st0, auto ln, auto rw, auto vl);
[[nodiscard]] AlVal xa_gtyp_trole_targs(auto hs, auto tm, auto args, auto idx, auto frs, auto vis, auto st0, auto ln, auto rw, auto vl);
[[nodiscard]] AlVal xa_gtyp_lr_slot_p(auto kstk, auto st0);
[[nodiscard]] AlVal xa_gtyp_lr_term(auto low, auto tmap);
[[nodiscard]] AlVal xa_gtyp_deref(auto tp, auto subst);
[[nodiscard]] AlVal xa_gtyp_resolve_ev(auto tp, auto subst, auto kstk, auto n);
[[nodiscard]] AlVal xa_gtyp_resolve_cont(auto val, auto subst, auto kstk, auto n);
[[nodiscard]] AlVal xa_gtyp_fmt_eval_n(auto tp, auto subst, auto kstk, auto n);
[[nodiscard]] AlVal xa_gtyp_fmt_cont_n(auto val, auto subst, auto kstk, auto n);
[[nodiscard]] AlVal xa_gtyp_occurs_n(auto uid, auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_mk_h(auto ctor, auto ds, auto obl);
[[nodiscard]] AlVal xa_gtyp_het_obl(auto h);
[[nodiscard]] AlVal xa_gtyp_het_obl_collect(auto ts, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_het_distinct(auto ts, auto subst, auto acc, auto n);
[[nodiscard]] AlVal xa_gtyp_het_closed_p(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_het_own_obl(auto h, auto subst);
[[nodiscard]] AlVal xa_gtyp_het_elems(auto h);

/// Builds a list of `n` `0` (`any`) gradual-type tags.
[[nodiscard]] AlVal xa_typ_mk_zeros(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_typ_mk_zeros((n - int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// Returns the tail (result-producing) expression of a `progn`/`let`/clause body list.
[[nodiscard]] AlVal xa_typ_last_expr(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_typ_last_expr(al_tail(xs));
  }
}

/// Lattice join of two gradual types: ignores unreachable `"__err__"` branches and widens mismatches to `0` (`any`).
[[nodiscard]] AlVal xa_typ_join2(auto acc, auto val) {
  if (al_equal(val, "__err__")) {
    return acc;
  } else if (al_equal(val, int64_t{0})) {
    return int64_t{0};
  } else if (al_is_null(acc)) {
    return val;
  } else if (al_equal(acc, val)) {
    return acc;
  } else if ((al_equal(acc, int64_t{1}) && al_equal(val, "i64b")) ||
    (al_equal(acc, "i64b") && al_equal(val, int64_t{1}))) {
    return int64_t{1};
  } else if ((al_equal(acc, "i64b") && al_equal(val, "int")) ||
    (al_equal(acc, "int") && al_equal(val, "i64b"))) {
    return "int";
  } else {
    return int64_t{0};
  }
}

/// Tests whether a mono-pass descriptor is one of the numeric scalars (`1` is `i64`, `"i64b"` is signed 64-bit literal).
[[nodiscard]] AlVal xa_typ_num_base_mono_p(auto d) {
  return (al_equal(d, int64_t{1}) ||
    al_equal(d, "i64b") ||
    al_equal(d, "int") ||
    al_equal(d, "num") ||
    al_equal(d, "f64"));
}

/// Mono-pass result type of a 2-argument `+`/`-`/`*`/`/`: keeps the legacy `f64 x f64 -> f64` and
/// `otherwise gradual` rules untouched, and adds the exact lattice once an `int` or `num` operand appears
/// (`i64 x int -> int`, `int x f64 -> num`, `num x anything-numeric -> num`), so an inexact result never
/// reaches an `i64`, `int` or `f64` slot unchecked.
[[nodiscard]] AlVal xa_typ_num_res_mono(auto a, auto b) {
  if (al_equal(a, "f64") && al_equal(b, "f64")) {
    return "f64";
  } else if (al_is_null(al_and(xa_typ_num_base_mono_p(a), [&]() -> AlVal { return xa_typ_num_base_mono_p(b); }))) {
    return int64_t{0};
  } else if (al_is_null(xa_str_in(a, "int", "num")) && al_is_null(xa_str_in(b, "int", "num"))) {
    return int64_t{0};
  } else if ((al_equal(a, int64_t{1}) || al_equal(a, "i64b") || al_equal(a, "int")) &&
    (al_equal(b, int64_t{1}) || al_equal(b, "i64b") || al_equal(b, "int"))) {
    return "int";
  } else {
    return "num";
  }
}

/// Mono descriptor of an integer literal in Pass A: a 61-bit fixnum is `i64` (`1`); a BigInt inside the signed
/// 64-bit range stays gradual (`0`) in Pass A so Pass B (`xa-gtyp-int-lit-type` -> `"i64b"`) enforces flow-sensitive
/// `(? i64)` narrowing, strict-mode non-numeric rejections, and nominal newtype isolation; anything wider is `int`.
[[nodiscard]] AlVal xa_typ_int_lit_type(auto x) {
  if (al_truthy(xa_fixnum_fits(x))) {
    return int64_t{1};
  } else if ((x >= int64_t{-9223372036854775807LL-1}) && (x <= int64_t{9223372036854775807LL})) {
    return int64_t{0};
  } else {
    return "int";
  }
}

/// Mono-pass type of a `quote` literal: `nil`/`t`/`f64`/number/string/symbol/vec map to their scalar type, a pair
/// literal is `"pair"` (or `"vec"` when it is a `__xa_vec_lit` wrapper), and anything unexpected stays gradual (`0`).
[[nodiscard]] AlVal xa_typ_quote_type(auto qv) {
  if (al_is_null(qv)) {
    return int64_t{0};
  } else if (al_eq(qv, true)) {
    return "bool";
  } else if (al_is_f64(qv)) {
    return "f64";
  } else if (al_is_int(qv)) {
    return xa_typ_int_lit_type(qv);
  } else if (al_is_str(qv)) {
    return "str";
  } else if (al_is_sym(qv)) {
    return xa_sym_mk(al_str(qv));
  } else if (al_is_pair(qv)) {
    if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
      return "vec";
    } else {
      return "pair";
    }
  } else if (al_is_vec(qv)) {
    return "vec";
  } else {
    return int64_t{0};
  }
}

/// Queues short-circuit operands that must have the selected truth value.
[[nodiscard]] AlVal xa_typ_f64_push_tests(auto tests, auto truth, auto stk) {
  if (al_is_pair(tests)) {
    return xa_typ_f64_push_tests(
      al_tail(tests),
      truth,
      al_cons(al_cons(al_head(tests), truth), stk)
    );
  } else {
    return stk;
  }
}

/// Names the scalar type a 1-argument numeric predicate proves about its argument, or `nil` for every other
/// builtin: `f64p` proves `f64`, `integerp` proves the exact `int`, and `fixnump` proves the 61-bit `i64`.
[[nodiscard]] AlVal xa_typ_scalar_pred_target(auto name) {
  if (al_equal(name, "f64p")) {
    return "f64";
  } else if (al_equal(name, "integerp")) {
    return "int";
  } else if (al_equal(name, "fixnump")) {
    return "i64";
  } else {
    return nullptr;
  }
}

/// Collects `(local . proved-scalar-type)` facts from unshadowed `f64p` / `integerp` / `fixnump` calls along a test path.
[[nodiscard]] AlVal xa_typ_f64_test_vars(auto stk, auto env, auto funs, auto mset, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto test = al_head(al_head(stk));
    const auto truth = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_pair(test) && al_is_sym(al_head(test))) {
      const auto hn = al_str(al_head(test));
      const auto c0 = al_if((al_len(hn) > int64_t{0}), [&]() { return al_at_c<0>(hn); }, [&]() { return int64_t{0}; });
      const auto args = al_tail(test);
      if ((al_truthy(truth) && (c0 == int64_t{97}) && al_equal(hn, "and")) ||
        (al_is_null(truth) && (c0 == int64_t{111}) && al_equal(hn, "or"))) {
        return xa_typ_f64_test_vars(xa_typ_f64_push_tests(args, truth, rem), env, funs, mset, acc);
      } else if (((c0 == int64_t{101}) || (c0 == int64_t{95})) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_null(al_tail(al_tail(args)))) {
        const auto eqf = xa_sym_mono_eq_fact(hn, args, env, funs, mset, truth);
        return xa_typ_f64_test_vars(
          rem,
          env,
          funs,
          mset,
          al_if(al_is_null(eqf), [&]() { return acc; }, [&]() { return al_cons(eqf, acc); })
        );
      } else if (al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        ((c0 == int64_t{110}) ||
          (c0 == int64_t{102}) ||
          (c0 == int64_t{105}) ||
          (c0 == int64_t{95}))) {
        const auto is_al = al_and((c0 == int64_t{95}), [&]() -> AlVal { return xa_bi_alias_p(hn); });
        const auto name = al_if(al_truthy(is_al), [&]() { return xa_bi_name(hn); }, [&]() { return hn; });
        const auto isnot = al_equal(name, "not");
        const auto tgt = al_if(al_is_sym(al_head(args)), [&]() { return xa_typ_scalar_pred_fact(name, truth); }, [&]() { return nullptr; });
        if (!(al_truthy(isnot) || al_truthy(tgt))) {
          return xa_typ_f64_test_vars(rem, env, funs, mset, acc);
        } else if ((!al_truthy(is_al)) &&
          (al_truthy(xa_sb_has_p(hn, env)) || al_truthy(xa_sb_has_p(hn, funs)))) {
          return xa_typ_f64_test_vars(rem, env, funs, mset, acc);
        } else if (al_truthy(isnot)) {
          return xa_typ_f64_test_vars(
            al_cons(al_cons(al_head(args), al_is_null(truth)), rem),
            env,
            funs,
            mset,
            acc
          );
        } else {
          const auto vn = al_str(al_head(args));
          return xa_typ_f64_test_vars(
            rem,
            env,
            funs,
            mset,
            al_if((al_truthy(xa_sb_has_p(vn, env)) && al_is_null(xa_sb_has_p(vn, mset))), [&]() { return al_cons(al_cons(vn, tgt), acc); }, [&]() { return acc; })
          );
        }
      } else {
        return xa_typ_f64_test_vars(rem, env, funs, mset, acc);
      }
    } else {
      return xa_typ_f64_test_vars(rem, env, funs, mset, acc);
    }
  }
}

/// Refined mono descriptor a local of current type `tp` takes once a scalar predicate proving `tgt` holds,
/// or `'dead` when no value of `tp` can satisfy the predicate (making the branch unreachable). `fixnump` and
/// `integerp` accept every exact-integer, `num` or gradual type, nullable or not, keeping `i64` (also from `opt:i64`).
/// A compound `(or ...)` / `(opt ...)` descriptor is refined, never killed: `(or int str)` under `integerp`
/// narrows to its integer member exactly as `(or f64 str)` under `f64p` narrows to `f64`. A newtype is read through
/// its erased base (`xa-typ-pred-refine-nt`).
[[nodiscard]] AlVal xa_typ_pred_refine_one(auto tp, auto tgt) {
  if (al_truthy(xa_sym_lit_p(tgt)) ||
    (al_is_pair(tgt) && al_eq(al_head(tgt), al_sym("sym-not")))) {
    return xa_sym_mono_refine(tp, tgt);
  } else if (al_truthy(xa_nt_code_p(tp))) {
    return xa_typ_pred_refine_nt(tp, tgt);
  } else if (al_truthy(xa_typ_is_opt_p(tp)) && al_truthy(xa_nt_code_p(xa_typ_opt_inner(tp)))) {
    return xa_typ_pred_refine_nt(xa_typ_opt_inner(tp), tgt);
  } else if (al_equal(tgt, "f64")) {
    if (al_equal(tp, int64_t{1}) ||
      (al_is_str(tp) &&
        (!(al_truthy(xa_str_in(tp, "f64", "opt:f64", "float", "any", "__err__", "num", "opt:num")))))) {
      return al_sym("dead");
    } else {
      return "f64";
    }
  } else if (al_equal(tgt, "int")) {
    if (al_equal(tp, int64_t{1}) || al_equal(tp, "opt:i64")) {
      return int64_t{1};
    } else if (al_is_null(tp) || al_equal(tp, int64_t{0})) {
      return "int";
    } else if (al_is_null(al_is_str(tp))) {
      return "int";
    } else if (al_truthy(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
      return "int";
    } else {
      return al_sym("dead");
    }
  } else {
    if (al_equal(tp, int64_t{1}) || al_equal(tp, "opt:i64")) {
      return int64_t{1};
    } else if (al_is_null(tp) || al_equal(tp, int64_t{0})) {
      return int64_t{1};
    } else if (al_is_null(al_is_str(tp))) {
      return int64_t{1};
    } else if (al_truthy(xa_str_in(tp, "int", "num", "opt:int", "opt:num", "any", "__err__"))) {
      return int64_t{1};
    } else {
      return al_sym("dead");
    }
  }
}

/// Refined mono descriptor of a newtype local (nominal code `c`, a nullable one without its `opt:`) once a scalar
/// predicate proving `tgt` holds: the newtype is erased to its base, so `(fixnump uid)` holds for every `UserId`. It
/// stays itself (never the bare scalar, which would drop its identity) when its representation class
/// (`xa-nt-code-cls`: `f` for `f64`, `i` for `i64`, `o` for any other base) may pass the test, and the path is dead
/// only when the class cannot.
[[nodiscard]] AlVal xa_typ_pred_refine_nt(auto c, auto tgt) {
  const auto cls = xa_nt_code_cls(c);
  if (al_equal(cls, "o")) {
    return c;
  } else if (al_equal(tgt, "f64")) {
    if (al_equal(cls, "f")) {
      return c;
    } else {
      return al_sym("dead");
    }
  } else {
    if (al_equal(cls, "i")) {
      return c;
    } else {
      return al_sym("dead");
    }
  }
}

/// Refines immutable locals through `(local . proved-type)` facts and returns nil when one of them makes the
/// path unreachable.
[[nodiscard]] AlVal xa_typ_f64_refine(auto vars, auto env) {
  if (al_is_null(vars)) {
    return al_cons(true, env);
  } else {
    const auto vn = al_head(al_head(vars));
    const auto tgt = al_tail(al_head(vars));
    const auto nt = xa_typ_pred_refine_fact(xa_sb_get_val(vn, env), tgt);
    if (al_eq(nt, al_sym("dead"))) {
      return nullptr;
    } else {
      return xa_typ_f64_refine(al_tail(vars), xa_avl_put(vn, nt, env));
    }
  }
}

/// Extracts `(vnm . struct-name)` from a `match`-generated boxed or raw struct predicate expression, or `nil`.
[[nodiscard]] AlVal xa_struct_match_test_pair(auto test) {
  if (al_is_pair(test) &&
    al_is_sym(al_head(test)) &&
    (al_equal(al_str(al_head(test)), "__xa_raw_f64_struct_p") ||
      al_equal(al_str(al_head(test)), "__xa_raw_i64_struct_p")) &&
    al_equal(xa_list_len(al_tail(test)), int64_t{3}) &&
    al_is_sym(al_nth(int64_t{1}, test))) {
    const auto qtag = al_nth(int64_t{3}, test);
    if (al_is_pair(qtag) &&
      al_equal(al_head(qtag), al_sym("quote")) &&
      al_is_pair(al_tail(qtag)) &&
      al_is_sym(al_nth(int64_t{1}, qtag))) {
      const auto qs = al_str(al_nth(int64_t{1}, qtag));
      if ((al_len(qs) >= int64_t{10}) && al_equal(al_sub(qs, int64_t{0}, int64_t{9}), "__struct_")) {
        return al_cons(al_str(al_nth(int64_t{1}, test)), al_sub(qs, int64_t{9}, al_len(qs)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_is_pair(test) &&
    al_is_sym(al_head(test)) &&
    al_equal(al_str(al_head(test)), "and") &&
    al_equal(xa_list_len(al_tail(test)), int64_t{2})) {
    const auto p1 = al_nth(int64_t{1}, test);
    const auto p2 = al_nth(int64_t{2}, test);
    if (al_is_pair(p1) &&
      al_is_sym(al_head(p1)) &&
      (al_equal(al_str(al_head(p1)), "__xa_plain_vec_p") ||
        al_equal(al_str(al_head(p1)), "__xa_b_vecp")) &&
      al_equal(xa_list_len(al_tail(p1)), int64_t{1}) &&
      al_is_sym(al_nth(int64_t{1}, p1)) &&
      al_is_pair(p2) &&
      al_is_sym(al_head(p2)) &&
      al_equal(al_str(al_head(p2)), "and") &&
      al_equal(xa_list_len(al_tail(p2)), int64_t{2})) {
      const auto p2b = al_nth(int64_t{2}, p2);
      if (al_is_pair(p2b) &&
        al_is_sym(al_head(p2b)) &&
        al_equal(al_str(al_head(p2b)), "__xa_b_eq") &&
        al_equal(xa_list_len(al_tail(p2b)), int64_t{2})) {
        const auto qtag = al_nth(int64_t{2}, p2b);
        if (al_is_pair(qtag) &&
          al_equal(al_head(qtag), al_sym("quote")) &&
          al_is_pair(al_tail(qtag)) &&
          al_is_sym(al_nth(int64_t{1}, qtag))) {
          const auto qs = al_str(al_nth(int64_t{1}, qtag));
          if ((al_len(qs) >= int64_t{10}) && al_equal(al_sub(qs, int64_t{0}, int64_t{9}), "__struct_")) {
            return al_cons(al_str(al_nth(int64_t{1}, p1)), al_sub(qs, int64_t{9}, al_len(qs)));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tests whether a `match`-generated struct predicate is statically guaranteed true in mono env `env`.
[[nodiscard]] AlVal xa_typ_struct_match_always_true_p(auto test, auto env, auto state) {
  const auto pr = xa_struct_match_test_pair(test);
  if (al_is_null(pr)) {
    return nullptr;
  } else {
    const auto vnm = al_head(pr);
    const auto sn = al_tail(pr);
    const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, al_nth(int64_t{3}, state))), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, env); });
    return ((!al_is_null(hit)) && al_equal(al_tail(hit), al_cat("struct:", sn)));
  }
}

/// Applies float facts to the selected branch of a test, pruning unreachable `else` branches of `match` struct checks.
[[nodiscard]] AlVal xa_typ_f64_test_env(auto test, auto truth, auto env, auto state) {
  if (al_is_null(truth) && al_truthy(xa_typ_struct_match_always_true_p(test, env, state))) {
    return nullptr;
  } else {
    return xa_typ_f64_refine(
      xa_typ_f64_test_vars(
        al_list(al_cons(test, truth)),
        env,
        al_nth(int64_t{5}, state),
        al_nth(int64_t{3}, state),
        nullptr
      ),
      env
    );
  }
}

/// Looks up a variable's gradual type in the local type environment, defaulting to `0` (`any`).
[[nodiscard]] AlVal xa_typ_env_get(auto nm, auto env) {
  const auto hit = xa_avl_get(nm, env);
  if (al_is_null(hit)) {
    return int64_t{0};
  } else {
    return al_tail(hit);
  }
}

/// Binds formal parameters to their declared gradual types in the local type environment (shadowing extras to `0`).
[[nodiscard]] AlVal xa_typ_env_bind_params(auto params, auto ptypes, auto env) {
  if (al_is_null(params)) {
    return env;
  } else if (al_is_null(ptypes)) {
    return xa_typ_env_shadow(params, env);
  } else {
    return xa_typ_env_bind_params(
      al_tail(params),
      al_tail(ptypes),
      xa_avl_put(al_str(al_head(params)), al_head(ptypes), env)
    );
  }
}

/// Refines dynamic locals through held-`f64p` facts as `xa-gtyp-f64p-kind` classifies them, returning nil only when
/// one makes the path unreachable; every other numeric fact is left to `xa-gtyp-narrow-pred-num`.
[[nodiscard]] AlVal xa_gtyp_f64_refine(auto vars, auto env, auto subst) {
  if (al_is_null(vars)) {
    return al_cons(true, env);
  } else {
    const auto vn = al_head(al_head(vars));
    const auto k = al_if(al_equal(al_tail(al_head(vars)), "f64"), [&]() { return xa_gtyp_f64p_kind(xa_sb_get_val(vn, al_head(env)), subst); }, [&]() { return al_sym("keep"); });
    if (al_eq(k, al_sym("dead"))) {
      return nullptr;
    } else if (al_eq(k, al_sym("f64"))) {
      return xa_gtyp_f64_refine(al_tail(vars), xa_gtyp_env_put(vn, "f64", env), subst);
    } else {
      return xa_gtyp_f64_refine(al_tail(vars), env, subst);
    }
  }
}

/// Tests whether a `match`-generated boxed or raw struct predicate is statically guaranteed true because `v` already holds non-nullable `struct:<name>`.
[[nodiscard]] AlVal xa_gtyp_struct_match_always_true_p(auto test, auto env, auto state, auto subst) {
  const auto pr = xa_struct_match_test_pair(test);
  if (al_is_null(pr)) {
    return nullptr;
  } else {
    const auto vnm = al_head(pr);
    const auto sn = al_tail(pr);
    const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, al_at_c<4>(state))), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, al_head(env)); });
    const auto cur = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(al_tail(hit), subst); });
    return (al_equal(cur, al_cat("struct:", sn)) ||
      (al_is_pair(cur) && al_equal(al_head(cur), "g") && al_equal(al_nth(int64_t{1}, cur), sn)));
  }
}

/// Applies float facts after resolving any substitutions already established by the test, and prunes
/// unreachable `else` branches of `match`-generated struct checks when the scrutinee already has that struct type.
[[nodiscard]] AlVal xa_gtyp_f64_test_env(auto test, auto truth, auto env, auto state, auto subst) {
  if (al_is_null(truth) &&
    al_truthy(xa_gtyp_struct_match_always_true_p(test, env, state, subst))) {
    return nullptr;
  } else {
    return xa_gtyp_f64_refine(
      xa_typ_f64_test_vars(
        al_list(al_cons(test, truth)),
        al_head(env),
        al_at_c<1>(state),
        al_at_c<4>(state),
        nullptr
      ),
      env,
      subst
    );
  }
}

/// Shadows a list of newly bound variable names (bare or typed pairs) to `0` (`any`) in the gradual type environment.
[[nodiscard]] AlVal xa_typ_env_shadow(auto syms, auto env) {
  if (al_is_null(syms)) {
    return env;
  } else {
    const auto nm = xa_chk_binder_name(al_head(syms));
    return xa_typ_env_shadow(
      al_tail(syms),
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return xa_avl_put(al_str(nm), int64_t{0}, env); })
    );
  }
}

/// Explicit-stack scan collecting `__xa_setq`-mutated variable names so the type inferencer widens them to `0` (`any`).
[[nodiscard]] AlVal xa_typ_scan_mset_loop(auto stk, auto mset) {
  if (al_is_null(stk)) {
    return mset;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(expr))) {
      return xa_typ_scan_mset_loop(rem, mset);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_typ_scan_mset_loop(xa_rev_prepend(expr, rem), mset);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_typ_scan_mset_loop(rem, mset);
        } else if (al_equal(hn, "__xa_setq")) {
          const auto nmset = al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return xa_avl_put(al_str(al_head(args)), true, mset); }, [&]() { return mset; });
          return xa_typ_scan_mset_loop(
            al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }),
            nmset
          );
        } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
          return xa_typ_scan_mset_loop(
            xa_rev_prepend(al_tail(args), xa_push_mc_rhss(al_head(args), rem)),
            mset
          );
        } else if (al_equal(hn, "mv-let")) {
          return xa_typ_scan_mset_loop(xa_rev_prepend(al_tail(args), rem), mset);
        } else if (al_equal(hn, "lambda")) {
          return xa_typ_scan_mset_loop(
            xa_rev_prepend(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem),
            mset
          );
        } else if (al_equal(hn, "case")) {
          return xa_typ_scan_mset_loop(
            al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)),
            mset
          );
        } else if (al_equal(hn, "cond")) {
          return xa_typ_scan_mset_loop(xa_leaf_cond_push(args, rem), mset);
        } else {
          return xa_typ_scan_mset_loop(xa_rev_prepend(args, rem), mset);
        }
      }
    }
  }
}

/// Recognizes a `cond` catch-all that codegen also treats as unconditional: `t` unless a local `t` is in scope, or
/// `else`/`otherwise` unless bound as a local or a module function (the `xa-air-l-kw-free-p` rule).
[[nodiscard]] AlVal xa_typ_cond_catch_all_p(auto test, auto lex, auto funs) {
  if (al_is_null(test) || al_is_null(al_is_sym(test))) {
    return nullptr;
  } else if (al_equal(test, true)) {
    return al_is_null(xa_avl_get("t", lex));
  } else {
    const auto nm = al_str(test);
    return ((al_equal(nm, "else") || al_equal(nm, "otherwise")) &&
      al_is_null(xa_avl_get(nm, lex)) &&
      al_is_null(xa_sb_has_p(nm, funs)));
  }
}

/// Tests whether a mono gradual type never holds `nil` at runtime (fixnum, `f64`, string, symbol, slice, pid, packed
/// vector, `vec`, `pvec`, `map`, `pair`, function, future, tuple or struct/ADT); `any`, `bool`, `list` and `opt:*` may.
[[nodiscard]] AlVal xa_typ_never_nil_p(auto tp) {
  if (al_equal(tp, int64_t{1})) {
    return true;
  } else if (al_truthy(xa_norm_or_desc_p(tp))) {
    return xa_typ_never_nil_all_p(al_tail(tp));
  } else if (al_is_null(al_is_str(tp))) {
    return nullptr;
  } else if (al_truthy(xa_typ_is_struct_p(tp)) ||
    al_truthy(xa_typ_is_tup_p(tp)) ||
    al_truthy(xa_typ_is_vecn_p(tp)) ||
    al_truthy(xa_sym_lit_p(tp))) {
    return true;
  } else {
    return xa_str_in(
      tp,
      "f64",
      "str",
      "sym",
      "slice",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "vec",
      "pvec",
      "map",
      "pair",
      "fn",
      "future",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    );
  }
}

/// Tests whether every member of a closed-union descriptor never holds `nil` at runtime.
[[nodiscard]] AlVal xa_typ_never_nil_all_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_typ_never_nil_p(al_head(ms)))) {
    return xa_typ_never_nil_all_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Recognizes a `cond` test naming an unmutated local whose mono type never holds `nil`, so the clause always runs;
/// with `defer` (checking only) an `opt:*` local also qualifies under `?has_gen`, as `xa-gtyp-check-mod` then checks
/// its flow-narrowed fallthrough precisely.
[[nodiscard]] AlVal xa_typ_cond_local_never_nil_p(auto test, auto env, auto state, auto defer) {
  if (al_is_null(test) || al_is_null(al_is_sym(test))) {
    return nullptr;
  } else {
    const auto nm = al_str(test);
    const auto hit = xa_avl_get(nm, env);
    const auto stypes = al_nth(int64_t{2}, state);
    return al_and(
      (!al_is_null(hit)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_sb_has_p(nm, al_nth(int64_t{3}, state))),
          [&]() -> AlVal {
            return al_or(
              xa_typ_never_nil_p(al_tail(hit)),
              [&]() -> AlVal {
                return al_and(
                  defer,
                  [&]() -> AlVal {
                    return al_and(
                      xa_typ_is_opt_p(al_tail(hit)),
                      [&]() -> AlVal {
                        return al_and((!al_is_null(stypes)), [&]() -> AlVal { return xa_sb_has_p(" ?has_gen", stypes); });
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
  }
}

/// Collects reachable `cond` arm tails when no path can fall through the last clause: a catch-all ends the scan, while
/// a never-`nil` local test (`exh`) closes the fallthrough and later arms still join.
[[nodiscard]] AlVal xa_typ_cond_exprs(auto cls, auto env, auto state, auto acc, auto exh) {
  if (al_is_null(cls)) {
    if (al_truthy(exh)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto test = al_head(cl);
      const auto branch = xa_typ_f64_test_env(test, true, env, state);
      const auto next = xa_typ_f64_test_env(test, nullptr, env, state);
      const auto nacc = al_if(al_truthy(branch), [&]() { return al_cons(al_cons(xa_typ_last_expr(al_tail(cl)), al_tail(branch)), acc); }, [&]() { return acc; });
      if (al_is_null(next) ||
        al_truthy(xa_typ_cond_catch_all_p(test, env, al_nth(int64_t{5}, state)))) {
        return al_reverse(nacc);
      } else {
        return xa_typ_cond_exprs(
          al_tail(cls),
          al_tail(next),
          state,
          nacc,
          al_or(
            exh,
            [&]() -> AlVal {
              return xa_typ_cond_local_never_nil_p(test, env, state, nullptr);
            }
          )
        );
      }
    }
  }
}

/// Extracts tail expressions of all `case` branches when an `else`/`t` default arm is present.
[[nodiscard]] AlVal xa_typ_case_exprs(auto cls, auto hasdef, auto acc) {
  if (al_is_null(cls)) {
    if (al_truthy(hasdef)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto isdef = al_or(hasdef, [&]() -> AlVal { return xa_case_is_def_head_p(al_head(cl)); });
      return xa_typ_case_exprs(al_tail(cls), isdef, al_cons(xa_typ_last_expr(al_tail(cl)), acc));
    }
  }
}

/// Looks up a struct's 1-based field type directly in the `stypes` table, defaulting to `0`.
[[nodiscard]] AlVal xa_typ_st_field(auto sname, auto idx, auto stypes) {
  if (al_is_null(stypes)) {
    return int64_t{0};
  } else {
    const auto rec = xa_sb_get_val(sname, stypes);
    if (al_is_null(rec)) {
      return int64_t{0};
    } else if ((idx < int64_t{1}) || (idx > al_head(rec))) {
      return int64_t{0};
    } else {
      return al_nth((idx - int64_t{1}), al_tail(rec));
    }
  }
}

/// Checks whether `(quote __struct_<name>)` names a declared struct matching `hn`'s layout (`vec` vs raw f64/i64),
/// returning `(list st ftypes)` or `nil`.
[[nodiscard]] AlVal xa_typ_vec_struct_spec(auto hn, auto args, auto stypes) {
  if (al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_is_sym(al_head(al_head(args))) &&
    al_equal(al_str(al_head(al_head(args))), "quote") &&
    al_is_pair(al_tail(al_head(args))) &&
    al_is_null(al_tail(al_tail(al_head(args)))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(args)))) {
    const auto qs = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(args))));
    if (al_equal(qs, "__pvec")) {
      if (al_equal(hn, "vec") && al_equal(xa_list_len(args), int64_t{5})) {
        return al_list("pvec", al_list(int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}));
      } else {
        return nullptr;
      }
    } else if ((al_len(qs) >= int64_t{10}) && al_equal(al_sub(qs, int64_t{0}, int64_t{9}), "__struct_")) {
      const auto st = al_cat("struct:", al_sub(qs, int64_t{9}, al_len(qs)));
      const auto rec = xa_sb_get_val(st, stypes);
      if ((!al_is_null(rec)) &&
        (al_head(rec) >= int64_t{0}) &&
        al_equal(xa_list_len(al_tail(args)), al_head(rec))) {
        const auto ftypes = al_tail(rec);
        const auto isgen = xa_typ_stypes_generic_p(st, stypes);
        const auto israwf64 = al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_f64_fields_p(ftypes); });
        const auto israwi64 = al_and(
          al_is_null(israwf64),
          [&]() -> AlVal {
            return al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_i64_fields_p(ftypes); });
          }
        );
        const auto repok = [&]() -> AlVal {
          if (al_equal(hn, "vec")) {
            return (al_is_null(israwf64) && al_is_null(israwi64));
          } else if (al_equal(hn, "__xa_raw_f64_struct")) {
            return israwf64;
          } else {
            return israwi64;
          }
        }();
        if (al_truthy(repok)) {
          return al_list(st, ftypes);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Checks whether `(vec <tagk> ...)` names a declared ADT variant with matching arity, returning `(list dstr ftypes)` or `nil`.
[[nodiscard]] AlVal xa_typ_vec_adt_spec(auto hn, auto args, auto stypes) {
  if (al_equal(hn, "vec") && al_is_pair(args) && al_is_int(al_head(args))) {
    const auto tagk = al_head(args);
    const auto dstr = xa_sb_get_val(al_cat("datatag:", al_str(tagk)), stypes);
    if (al_is_null(dstr)) {
      return nullptr;
    } else {
      const auto tname = al_sub(dstr, int64_t{7}, al_len(dstr));
      const auto dhit = xa_sb_get_val(al_cat("data:", tname), stypes);
      if (al_is_null(dhit)) {
        return nullptr;
      } else {
        const auto base = al_head(dhit);
        const auto vmeta = al_nth(int64_t{1}, dhit);
        const auto idx = (tagk - base);
        if ((idx >= int64_t{0}) && (idx < xa_list_len(vmeta))) {
          const auto ftypes = al_nth(int64_t{3}, al_nth(idx, vmeta));
          if (al_equal(xa_list_len(al_tail(args)), xa_list_len(ftypes))) {
            return al_list(dstr, ftypes);
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Gives the generated nullary constructor's singleton literal its declared ADT type without retyping user literals.
[[nodiscard]] AlVal xa_typ_nullary_adt_literal(auto args, auto fn, auto stypes) {
  if (al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_is_int(al_head(args)) &&
    (!al_is_f64(al_head(args)))) {
    const auto tag = al_head(args);
    const auto spec = xa_typ_vec_adt_spec("vec", args, stypes);
    if (al_is_null(spec)) {
      return nullptr;
    } else {
      const auto ty = al_head(spec);
      const auto rec = xa_sb_get_val(al_cat("data:", al_sub(ty, int64_t{7}, al_len(ty))), stypes);
      const auto variant = al_nth((tag - al_head(rec)), al_nth(int64_t{1}, rec));
      if (al_equal(fn, al_str(al_head(variant)))) {
        return ty;
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Advances explicit-stack field-type validation for a candidate struct/ADT `(vec tag ...)` constructor call.
[[nodiscard]] AlVal xa_typ_vec_chk_step(auto st, auto fb, auto es, auto fts, auto env, auto kstk, auto state) {
  if (al_is_null(es)) {
    return xa_typ_cont(st, kstk, state);
  } else {
    const auto ft = al_head(fts);
    if (al_is_null(ft) || al_equal(ft, int64_t{0}) || al_equal(ft, "bool")) {
      return xa_typ_vec_chk_step(st, fb, al_tail(es), al_tail(fts), env, kstk, state);
    } else {
      return xa_typ_eval(
        al_head(es),
        env,
        al_cons(al_list(int64_t{12}, st, fb, al_tail(es), al_tail(fts), env, ft), kstk),
        state
      );
    }
  }
}

/// Types `(vec tag ...)` and raw struct constructors as `"struct:<name>"` or `"pvec"` only when arity, layout,
/// and every element statically fit the declared fields; otherwise falls back to `"vec"` (or `0` for raw ops).
[[nodiscard]] AlVal xa_typ_eval_vec(auto hn, auto args, auto env, auto kstk, auto state) {
  const auto stypes = al_nth(int64_t{2}, state);
  const auto fb = al_if(al_equal(hn, "vec"), [&]() { return "vec"; }, [&]() { return int64_t{0}; });
  const auto sp0 = xa_typ_vec_struct_spec(hn, args, stypes);
  const auto sp = al_if((!al_is_null(sp0)), [&]() { return sp0; }, [&]() { return xa_typ_vec_adt_spec(hn, args, stypes); });
  if (al_is_null(sp)) {
    return xa_typ_cont(fb, kstk, state);
  } else {
    return xa_typ_vec_chk_step(
      al_nth(int64_t{0}, sp),
      fb,
      al_tail(args),
      al_nth(int64_t{1}, sp),
      env,
      kstk,
      state
    );
  }
}

/// Looks up a struct or ADT record in `stypes`, normalizing bare names with the `"struct:"` prefix.
[[nodiscard]] AlVal xa_typ_stypes_rec(auto sname, auto stypes) {
  if (al_is_null(stypes)) {
    return nullptr;
  } else {
    const auto hit = xa_sb_get_val(sname, stypes);
    if (!al_is_null(hit)) {
      return hit;
    } else if ((al_len(sname) >= int64_t{7}) &&
      al_equal(al_sub(sname, int64_t{0}, int64_t{7}), "struct:")) {
      return nullptr;
    } else {
      return xa_sb_get_val(al_cat("struct:", al_string_downcase(sname)), stypes);
    }
  }
}

/// Infers the result type of `vec-set`/`put` on a struct: preserves `"struct:<name>"` only if the updated
/// slot's value matches; an ADT target always widens to `"vec"` (its variant, hence field types, is unknown).
[[nodiscard]] AlVal xa_typ_vecset_struct(auto hn, auto val, auto args, auto env, auto rem, auto state) {
  const auto rec = xa_typ_stypes_rec(val, al_nth(int64_t{2}, state));
  [[maybe_unused]] const auto _seal = al_if(al_is_null(rec), [&]() { return true; }, [&]() { return xa_ref_vecset_seal(hn, xa_ref_type_nm(val)); });
  if (al_is_null(rec)) {
    return xa_typ_cont(val, rem, state);
  } else if (al_head(rec) < int64_t{0}) {
    return xa_typ_cont("vec", rem, state);
  } else {
    const auto nf = al_head(rec);
    const auto ftypes = al_tail(rec);
    const auto isgen = xa_typ_stypes_generic_p(val, al_nth(int64_t{2}, state));
    const auto israwf64 = al_and(
      al_is_null(isgen),
      [&]() -> AlVal {
        return al_and(
          (nf >= int64_t{1}),
          [&]() -> AlVal {
            return al_and((nf <= int64_t{6}), [&]() -> AlVal { return xa_typ_all_f64_fields_p(ftypes); });
          }
        );
      }
    );
    const auto israwi64 = [&]() -> AlVal {
      if (al_truthy(israwf64)) {
        return nullptr;
      } else {
        return al_and(
          al_is_null(isgen),
          [&]() -> AlVal {
            return al_and(
              (nf >= int64_t{1}),
              [&]() -> AlVal {
                return al_and((nf <= int64_t{6}), [&]() -> AlVal { return xa_typ_all_i64_fields_p(ftypes); });
              }
            );
          }
        );
      }
    }();
    if (al_equal(xa_list_len(args), int64_t{3}) &&
      al_is_int(al_nth(int64_t{1}, args)) &&
      (al_nth(int64_t{1}, args) >= int64_t{1}) &&
      (al_nth(int64_t{1}, args) <= nf)) {
      const auto exp_ = [&]() -> AlVal {
        if (al_truthy(israwf64)) {
          return "f64";
        } else if (al_truthy(israwi64)) {
          return int64_t{1};
        } else {
          return al_nth((al_nth(int64_t{1}, args) - int64_t{1}), ftypes);
        }
      }();
      if (al_is_null(exp_) || al_equal(exp_, int64_t{0})) {
        return xa_typ_cont(val, rem, state);
      } else {
        return xa_typ_eval(
          al_nth(int64_t{2}, args),
          env,
          al_cons(al_list(int64_t{13}, val, exp_), rem),
          state
        );
      }
    } else {
      return xa_typ_cont("vec", rem, state);
    }
  }
}

/// Detects whether a function body is a single `__xa_raw_i64_ref` accessor (which may return arbitrary i64,
/// not guaranteed 61-bit fixnum).
[[nodiscard]] AlVal xa_typ_body_is_raw_i64_ref_p(auto body) {
  if (al_is_pair(body) && al_is_null(al_tail(body))) {
    const auto e = al_head(body);
    return (al_is_pair(e) && al_is_sym(al_head(e)) && al_equal(al_str(al_head(e)), "__xa_raw_i64_ref"));
  } else {
    return nullptr;
  }
}

/// Detects whether a function body is a raw-i64 struct constructor or single-field `vec-set` updater.
[[nodiscard]] AlVal xa_typ_body_is_raw_i64_ctor_p(auto body) {
  if (al_is_pair(body) && al_is_null(al_tail(body))) {
    const auto e = al_head(body);
    if (al_is_pair(e) && al_is_sym(al_head(e))) {
      const auto hn = al_str(al_head(e));
      if (al_equal(hn, "__xa_raw_i64_struct")) {
        return true;
      } else if (al_equal(hn, "vec-set")) {
        return (al_equal(xa_list_len(al_tail(e)), int64_t{3}) &&
          al_is_sym(al_nth(int64_t{1}, e)) &&
          al_is_int(al_nth(int64_t{2}, e)) &&
          al_is_sym(al_nth(int64_t{3}, e)));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 field accessor (not a user wrapper expanded by `-O2`).
[[nodiscard]] AlVal xa_typ_stypes_has_ri64_ref_p(auto fname, auto body, auto stypes) {
  if (al_is_null(xa_typ_body_is_raw_i64_ref_p(body))) {
    return nullptr;
  } else if ((!al_is_null(stypes)) && al_truthy(xa_sb_has_p(" ?ri64_tracked", stypes))) {
    return (!(al_is_null(xa_sb_get_val(al_cat(" ?ri64ref:", fname), stypes))));
  } else {
    return true;
  }
}

/// Verifies that `fname` was originally a pre-`-O2` generated raw-i64 constructor/updater (not a user wrapper expanded by `-O2`).
[[nodiscard]] AlVal xa_typ_stypes_has_ri64_ctor_p(auto fname, auto body, auto stypes) {
  if (al_is_null(xa_typ_body_is_raw_i64_ctor_p(body))) {
    return nullptr;
  } else if ((!al_is_null(stypes)) && al_truthy(xa_sb_has_p(" ?ri64_tracked", stypes))) {
    return (!(al_is_null(xa_sb_get_val(al_cat(" ?ri64ctor:", fname), stypes))));
  } else {
    return true;
  }
}

/// Checks whether a function name is a genuine raw-i64 struct field accessor via `xa-typ-stypes-has-ri64-ref-p`.
[[nodiscard]] AlVal xa_typ_fn_is_raw_i64_p(auto hn, auto funs, auto stypes) {
  const auto frec = xa_sb_get_val(hn, funs);
  if (al_is_null(frec)) {
    return nullptr;
  } else {
    return xa_typ_stypes_has_ri64_ref_p(hn, al_nth(int64_t{3}, frec), stypes);
  }
}

/// Returns a struct field's gradual type. Under sound/inference modes (`(nth 4 state)` non-nil), only
/// unforgeable raw-f64 structs guarantee their field type (`"f64"`); boxed and raw-i64 structs widen to `0`.
[[nodiscard]] AlVal xa_typ_st_field_for(auto sname, auto idx, auto state) {
  const auto ft = xa_typ_st_field(sname, idx, al_nth(int64_t{2}, state));
  if (al_is_null(al_nth(int64_t{4}, state))) {
    return ft;
  } else {
    const auto rec = xa_typ_stypes_rec(sname, al_nth(int64_t{2}, state));
    if ((!al_is_null(rec)) &&
      al_is_null(xa_typ_stypes_generic_p(sname, al_nth(int64_t{2}, state))) &&
      (al_head(rec) >= int64_t{1}) &&
      (al_head(rec) <= int64_t{6}) &&
      al_truthy(xa_typ_all_f64_fields_p(al_tail(rec))) &&
      al_equal(ft, "f64")) {
      return "f64";
    } else {
      return int64_t{0};
    }
  }
}

/// Looks up a callee's gradual return type (widening raw-i64 accessors in infer/sound mode and treating
/// direct self-calls as `"__err__"` bottom in return-inference mode).
[[nodiscard]] AlVal xa_typ_eval_fn_ret(auto hn, auto kstk, auto state) {
  const auto fhit = xa_sb_get_val(hn, al_nth(int64_t{1}, state));
  const auto rt = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
  if (!(al_equal(rt, int64_t{0}))) {
    if ((!(al_is_null(al_nth(int64_t{4}, state)))) &&
      al_equal(rt, int64_t{1}) &&
      al_truthy(xa_typ_fn_is_raw_i64_p(hn, al_nth(int64_t{5}, state), al_nth(int64_t{2}, state)))) {
      return xa_typ_cont(int64_t{0}, kstk, state);
    } else {
      return xa_typ_cont(rt, kstk, state);
    }
  } else if (al_eq(al_nth(int64_t{4}, state), true) && al_equal(hn, al_head(state))) {
    return xa_typ_cont("__err__", kstk, state);
  } else {
    return xa_typ_cont(int64_t{0}, kstk, state);
  }
}

/// Type-inference call dispatcher handling internal parallel ops, shadowing locals, struct/ADT constructors,
/// `vec-ref`/`at`/`put`, and builtins.
[[nodiscard]] AlVal xa_typ_eval_call(auto hn0, auto args, auto env, auto kstk, auto state) {
  if (al_equal(hn0, "__xa_par_vec") || al_equal(hn0, "__xa_par_run")) {
    return xa_typ_cont("vec", kstk, state);
  } else if (al_equal(hn0, "__xa_par_ref")) {
    return xa_typ_cont(int64_t{0}, kstk, state);
  } else if (al_equal(hn0, "__xa_future")) {
    return xa_typ_cont("future", kstk, state);
  } else if (al_truthy(xa_nt_cast_head_p(hn0))) {
    return xa_typ_cont(
      xa_nt_cast_code(args, al_nth(int64_t{2}, state), al_head(state)),
      kstk,
      state
    );
  } else if (!(al_is_null(xa_sb_has_p(hn0, env)))) {
    return xa_typ_cont(int64_t{0}, kstk, state);
  } else if (al_truthy(xa_sb_has_p(hn0, al_nth(int64_t{5}, state)))) {
    const auto fhit = xa_sb_get_val(hn0, al_nth(int64_t{1}, state));
    const auto rt = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
    if (al_equal(rt, int64_t{0}) &&
      al_is_null(al_nth(int64_t{4}, state)) &&
      al_truthy(xa_pub_std_name_p(hn0)) &&
      al_is_null(xa_sb_get_val(al_cat(" ?user_std:", hn0), al_nth(int64_t{2}, state)))) {
      const auto bt = xa_typ_builtin_ret(hn0, xa_list_len(args));
      if (!(al_equal(bt, int64_t{0}))) {
        return xa_typ_cont(bt, kstk, state);
      } else {
        return xa_typ_eval_fn_ret(hn0, kstk, state);
      }
    } else {
      return xa_typ_eval_fn_ret(hn0, kstk, state);
    }
  } else {
    const auto hn = xa_bi_name(hn0);
    const auto argc = xa_list_len(args);
    if (al_equal(hn, "error") || al_equal(hn, "__xa_contract_fail")) {
      return xa_typ_cont("__err__", kstk, state);
    } else if (al_equal(hn, "not")) {
      return xa_typ_cont("bool", kstk, state);
    } else if (al_equal(hn, "cons")) {
      return xa_typ_cont(
        al_if(al_equal(argc, int64_t{2}), [&]() { return "pair"; }, [&]() { return int64_t{0}; }),
        kstk,
        state
      );
    } else if (al_equal(hn, "list")) {
      return xa_typ_cont(
        al_if((argc > int64_t{0}), [&]() { return "list"; }, [&]() { return int64_t{0}; }),
        kstk,
        state
      );
    } else if (al_equal(hn, "vec") ||
      al_equal(hn, "__xa_raw_f64_struct") ||
      al_equal(hn, "__xa_raw_i64_struct")) {
      return xa_typ_eval_vec(hn, args, env, kstk, state);
    } else if (al_equal(hn, "__xa_raw_f64_ref")) {
      return xa_typ_cont("f64", kstk, state);
    } else if (al_equal(hn, "__xa_raw_i64_ref")) {
      return xa_typ_cont(int64_t{0}, kstk, state);
    } else if (al_equal(hn, "__xa_plain_vec_p") ||
      al_equal(hn, "__xa_raw_f64_struct_p") ||
      al_equal(hn, "__xa_raw_i64_struct_p")) {
      return xa_typ_cont("bool", kstk, state);
    } else if (al_equal(hn, "vec-set")) {
      if (argc >= int64_t{1}) {
        return xa_typ_eval(al_head(args), env, al_cons(al_list(int64_t{5}, args, env), kstk), state);
      } else {
        return xa_typ_cont("vec", kstk, state);
      }
    } else if (al_equal(hn, "vec-ref")) {
      if (al_equal(argc, int64_t{2}) &&
        al_is_int(al_nth(int64_t{1}, args)) &&
        (al_nth(int64_t{1}, args) >= int64_t{1})) {
        return xa_typ_eval(
          al_head(args),
          env,
          al_cons(al_list(int64_t{4}, al_nth(int64_t{1}, args)), kstk),
          state
        );
      } else {
        return xa_typ_cont(int64_t{0}, kstk, state);
      }
    } else if (al_equal(hn, "at") && al_equal(argc, int64_t{2})) {
      return xa_typ_eval(
        al_head(args),
        env,
        al_cons(al_list(int64_t{6}, al_nth(int64_t{1}, args)), kstk),
        state
      );
    } else if (al_equal(hn, "put") && al_equal(argc, int64_t{3})) {
      return xa_typ_eval(al_head(args), env, al_cons(al_list(int64_t{7}, args, env), kstk), state);
    } else if (al_truthy(xa_str_in(hn, "get", "map-get")) &&
      al_equal(argc, int64_t{2}) &&
      al_truthy(xa_rec_kw_lit_p(al_nth(int64_t{1}, args)))) {
      return xa_typ_eval(
        al_head(args),
        env,
        al_cons(al_list(int64_t{15}, al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, args)))), kstk),
        state
      );
    } else if (al_equal(hn, "int") && al_equal(argc, int64_t{1})) {
      return xa_typ_eval(al_head(args), env, al_cons(al_list(int64_t{8}), kstk), state);
    } else if (al_equal(hn, "mod") && al_equal(argc, int64_t{2})) {
      return xa_typ_eval(al_nth(int64_t{1}, args), env, al_cons(al_list(int64_t{8}), kstk), state);
    } else if (al_equal(argc, int64_t{2}) &&
      (al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*") || al_equal(hn, "/"))) {
      return xa_typ_eval(
        al_head(args),
        env,
        al_cons(al_list(int64_t{9}, al_nth(int64_t{1}, args), env), kstk),
        state
      );
    } else if (al_truthy(xa_vlu_bi_p(hn, argc))) {
      return xa_typ_eval(
        al_head(args),
        env,
        al_cons(al_list(
          int64_t{16},
          al_if((al_equal(hn, "vec-append") && al_equal(argc, int64_t{2})), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; }),
          env
        ), kstk),
        state
      );
    } else {
      const auto bt = xa_typ_builtin_ret(hn, argc);
      if (!(al_equal(bt, int64_t{0}))) {
        return xa_typ_cont(bt, kstk, state);
      } else {
        return xa_typ_eval_fn_ret(hn0, kstk, state);
      }
    }
  }
}

/// Lowercase numeric-tower name the `(quote <T>)` tag of a typed `let`/`let*` binder declares, or nil for every
/// other tag. Only `int` and `num` are read here, and only when the module declares no struct or ADT shadowing
/// that name: they are the two annotations the generic pass reads back wider than a literal initializer's own
/// `i64` or `f64`, so Pass A must honour them or the two passes disagree about the binding's type.
[[nodiscard]] AlVal xa_typ_ann_num_name(auto tag, auto state) {
  if (al_is_pair(tag) &&
    al_is_sym(al_head(tag)) &&
    al_equal(al_str(al_head(tag)), "quote") &&
    al_is_pair(al_tail(tag)) &&
    al_is_null(al_tail(al_tail(tag))) &&
    al_is_sym(al_nth(int64_t{1}, tag)) &&
    (!(al_is_null(al_nth(int64_t{1}, tag))))) {
    const auto s = al_string_downcase(al_str(al_nth(int64_t{1}, tag)));
    if (!(al_is_null(xa_typ_stypes_rec(s, al_nth(int64_t{2}, state))))) {
      return nullptr;
    } else if (al_equal(s, "int")) {
      return "int";
    } else if (al_equal(s, "num") || al_equal(s, "number")) {
      return "num";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Widens a typed binder's initializer type to the `int` or `num` the binder declares, leaving every other
/// inferred type exactly as it was: `(let (((x int) 5)) x)` infers `int`, not the literal's `i64`.
[[nodiscard]] AlVal xa_typ_ann_widen(auto d, auto val) {
  if (al_equal(d, "int")) {
    if (al_equal(val, int64_t{1}) || al_equal(val, "i64b") || al_equal(val, "int")) {
      return "int";
    } else {
      return val;
    }
  } else if (al_equal(d, "num")) {
    if (al_equal(val, int64_t{1}) ||
      (al_is_str(val) && al_truthy(xa_str_in(val, "i64b", "int", "num", "f64", "float")))) {
      return "num";
    } else {
      return val;
    }
  } else {
    return val;
  }
}

/// Type-inference step for `let`/`let*`, threading inferred initializer types into the body environment.
[[nodiscard]] AlVal xa_typ_eval_let(auto isstar, auto args, auto env, auto kstk, auto state) {
  const auto bnds = al_head(args);
  const auto body = al_tail(args);
  if (al_is_null(body)) {
    return xa_typ_cont(int64_t{0}, kstk, state);
  } else {
    const auto lastb = xa_typ_last_expr(body);
    if (al_is_null(bnds)) {
      return xa_typ_eval(lastb, env, kstk, state);
    } else {
      const auto b0 = al_head(bnds);
      const auto v0 = al_str(xa_mac_bnd_var(b0));
      const auto fr = al_if(al_truthy(isstar), [&]() { return al_list(int64_t{2}, v0, al_tail(bnds), lastb, env); }, [&]() { return al_list(int64_t{1}, v0, al_tail(bnds), lastb, env, env); });
      return xa_typ_eval(al_nth(int64_t{1}, b0), env, al_cons(fr, kstk), state);
    }
  }
}

/// Legacy-pass view of a Wave-T18 pattern marker: a typed match chain (`__xa_mexh`) and a field default
/// (`__xa_mdflt`) are typed as their wrapped code; every binder, probe and narrowing marker is unknown (0), since
/// only the generic checker models narrowed pattern types.
[[nodiscard]] AlVal xa_typ_eval_mty_marker(auto args, auto env, auto kstk, auto state) {
  if (al_truthy(xa_mty_legacy_inner_p(args))) {
    return xa_typ_eval(al_nth(int64_t{1}, args), env, kstk, state);
  } else {
    return xa_typ_cont(int64_t{0}, kstk, state);
  }
}

/// Legacy-pass view of an ADT `match` field-read marker (see `xa-gtyp-mfld-spec`): the accessor call `(acc v)`
/// whose type the binder takes when `v` is statically the variant's monomorphic ADT (ignoring lexical shadowing of
/// `acc`, since runtime projection lowers directly to `__xa_b_vec-ref`), else nil.
[[nodiscard]] AlVal xa_typ_mfld_call(auto args, auto env) {
  const auto spec = xa_gtyp_mfld_spec(args);
  const auto rhs = al_if(al_is_null(spec), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, args); });
  const auto vs = [&]() -> AlVal {
    if (al_is_pair(rhs) &&
      al_is_pair(al_tail(rhs)) &&
      al_is_sym(al_nth(int64_t{1}, rhs)) &&
      (!(al_is_null(al_nth(int64_t{1}, rhs))))) {
      return al_nth(int64_t{1}, rhs);
    } else {
      return nullptr;
    }
  }();
  const auto vh = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_str(vs), env); });
  if ((!al_is_null(vh)) && al_equal(al_tail(vh), al_cat("struct:", al_nth(int64_t{1}, spec)))) {
    return al_list(al_head(spec), vs);
  } else {
    return nullptr;
  }
}

/// Legacy type of a generic ADT `match` field binder from the marker's instantiated raw-type hint (see
/// `xa-mac-mfld-hint`), when the matched value is statically that ADT and the accessor is unshadowed; else nil.
[[nodiscard]] AlVal xa_typ_mfld_hint(auto args, auto env, auto state) {
  const auto spec = xa_gtyp_mfld_spec(args);
  const auto call = al_if((al_is_pair(spec) && al_is_pair(al_tail(al_tail(spec)))), [&]() { return xa_typ_mfld_call(args, env); }, [&]() { return nullptr; });
  const auto ty = [&]() -> AlVal {
    if (al_is_null(call)) {
      return int64_t{0};
    } else {
      return xa_norm_type_in(
        al_nth(int64_t{2}, spec),
        al_nth(int64_t{2}, state),
        true,
        nullptr,
        true
      );
    }
  }();
  if (al_equal(ty, int64_t{0})) {
    return nullptr;
  } else {
    return ty;
  }
}

/// Core explicit-stack gradual type inferencer computing the static type of an expression under `env` and `state`.
[[nodiscard]] AlVal xa_typ_eval(auto expr, auto env, auto kstk, auto state) {
  if (al_is_null(expr)) {
    return xa_typ_cont("nil", kstk, state);
  } else if (al_is_f64(expr)) {
    return xa_typ_cont("f64", kstk, state);
  } else if (al_is_int(expr)) {
    return xa_typ_cont(xa_typ_int_lit_type(expr), kstk, state);
  } else if (al_is_str(expr)) {
    return xa_typ_cont("str", kstk, state);
  } else if (al_is_sym(expr)) {
    const auto nm = al_str(expr);
    const auto hit = xa_avl_get(nm, env);
    if (al_is_null(al_is_null(hit))) {
      return xa_typ_cont(al_tail(hit), kstk, state);
    } else if (al_equal(nm, "t")) {
      return xa_typ_cont("bool", kstk, state);
    } else {
      return xa_typ_cont(int64_t{0}, kstk, state);
    }
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_typ_cont(int64_t{0}, kstk, state);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_typ_cont(int64_t{0}, kstk, state);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote")) {
        return xa_typ_cont(xa_typ_quote_type(al_head(args)), kstk, state);
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xa_typ_cont(
          al_or(
            xa_typ_nullary_adt_literal(args, al_nth(int64_t{0}, state), al_nth(int64_t{2}, state)),
            [&]() -> AlVal {
              return "vec";
            }
          ),
          kstk,
          state
        );
      } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
        if (al_is_null(args)) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else {
          return xa_typ_eval(xa_typ_last_expr(args), env, kstk, state);
        }
      } else if (al_equal(hn, "__xa_uniq")) {
        if (al_truthy(xa_mty_marker_spec(args))) {
          return xa_typ_eval_mty_marker(args, env, kstk, state);
        } else if (al_truthy(xa_trdyn_mspec(args))) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else if (al_truthy(xa_typ_mfld_hint(args, env, state))) {
          return xa_typ_cont(xa_typ_mfld_hint(args, env, state), kstk, state);
        } else if (al_truthy(xa_typ_mfld_call(args, env))) {
          return xa_typ_eval_fn_ret(al_str(al_head(xa_typ_mfld_call(args, env))), kstk, state);
        } else if (al_is_pair(al_tail(args)) &&
          al_is_pair(al_tail(al_tail(args))) &&
          al_truthy(xa_cc_copy_tag_p(al_nth(int64_t{2}, args)))) {
          return xa_typ_eval(al_nth(int64_t{1}, al_nth(int64_t{2}, args)), env, kstk, state);
        } else if (al_is_pair(al_tail(args))) {
          const auto d = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return xa_typ_ann_num_name(al_nth(int64_t{2}, args), state); }, [&]() { return nullptr; });
          return xa_typ_eval(
            al_nth(int64_t{1}, args),
            env,
            al_if(al_is_null(d), [&]() { return kstk; }, [&]() { return al_cons(al_list(int64_t{14}, d), kstk); }),
            state
          );
        } else {
          return xa_typ_cont(int64_t{0}, kstk, state);
        }
      } else if (al_equal(hn, "let")) {
        return xa_typ_eval_let(nullptr, args, env, kstk, state);
      } else if (al_equal(hn, "let*")) {
        return xa_typ_eval_let(true, args, env, kstk, state);
      } else if (al_equal(hn, "mv-let")) {
        const auto body = al_tail(al_tail(args));
        if (al_is_null(body)) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else {
          return xa_typ_eval(xa_typ_last_expr(body), xa_typ_env_shadow(al_head(args), env), kstk, state);
        }
      } else if (al_equal(hn, "lambda")) {
        return xa_typ_cont("fn", kstk, state);
      } else if (al_equal(hn, "__xa_setq")) {
        if (al_is_pair(al_tail(args))) {
          return xa_typ_eval(al_nth(int64_t{1}, args), env, kstk, state);
        } else {
          return xa_typ_cont(int64_t{0}, kstk, state);
        }
      } else if (al_equal(hn, "if")) {
        if (al_equal(xa_list_len(args), int64_t{3})) {
          const auto yes = xa_typ_f64_test_env(al_head(args), true, env, state);
          const auto no = xa_typ_f64_test_env(al_head(args), nullptr, env, state);
          if (al_is_null(yes)) {
            if (al_truthy(no)) {
              return xa_typ_eval(al_nth(int64_t{2}, args), al_tail(no), kstk, state);
            } else {
              return xa_typ_cont("__err__", kstk, state);
            }
          } else if (al_is_null(no)) {
            return xa_typ_eval(al_nth(int64_t{1}, args), al_tail(yes), kstk, state);
          } else {
            return xa_typ_eval(
              al_nth(int64_t{1}, args),
              al_tail(yes),
              al_cons(al_list(int64_t{0}, nullptr, al_list(al_nth(int64_t{2}, args)), al_tail(no)), kstk),
              state
            );
          }
        } else {
          return xa_typ_cont(int64_t{0}, kstk, state);
        }
      } else if (al_equal(hn, "cond")) {
        const auto es = xa_typ_cond_exprs(args, env, state, nullptr, nullptr);
        if (al_is_null(es)) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else {
          return xa_typ_eval(
            al_head(al_head(es)),
            al_tail(al_head(es)),
            al_cons(al_list(int64_t{11}, nullptr, al_tail(es)), kstk),
            state
          );
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else {
          const auto es = xa_typ_case_exprs(al_tail(args), nullptr, nullptr);
          if (al_is_null(es)) {
            return xa_typ_cont(int64_t{0}, kstk, state);
          } else {
            return xa_typ_eval(
              al_head(es),
              env,
              al_cons(al_list(int64_t{0}, nullptr, al_tail(es), env), kstk),
              state
            );
          }
        }
      } else if (al_equal(hn, "and")) {
        if (al_is_null(args)) {
          return xa_typ_cont("bool", kstk, state);
        } else {
          return xa_typ_eval(xa_typ_last_expr(args), env, al_cons(al_list(int64_t{3}), kstk), state);
        }
      } else if (al_equal(hn, "or")) {
        if (al_is_null(args)) {
          return xa_typ_cont(int64_t{0}, kstk, state);
        } else {
          return xa_typ_eval(
            al_head(args),
            env,
            al_cons(al_list(int64_t{0}, nullptr, al_tail(args), env), kstk),
            state
          );
        }
      } else if (al_equal(hn, "__xa_while") || al_equal(hn, "catch-return") || al_equal(hn, "return-val")) {
        return xa_typ_cont(int64_t{0}, kstk, state);
      } else if (al_equal(hn, "values")) {
        if (al_is_null(args)) {
          return xa_typ_cont("nil", kstk, state);
        } else {
          return xa_typ_cont(int64_t{0}, kstk, state);
        }
      } else {
        return xa_typ_eval_call(hn, args, env, kstk, state);
      }
    }
  }
}

/// Continuation machine for `xa-typ-eval` handling branch joins, `let`/`let*` bindings, struct
/// indexing/updates, `int`, and `+`/`-`/`*`/`/` f64 propagation.
[[nodiscard]] AlVal xa_typ_cont(auto val, auto kstk, auto state) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto nacc = xa_typ_join2(al_nth(int64_t{1}, fr), val);
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_equal(nacc, int64_t{0})) {
        return xa_typ_cont(int64_t{0}, rem, state);
      } else if (al_is_null(todo)) {
        return xa_typ_cont(
          al_if(al_is_null(nacc), [&]() { return int64_t{0}; }, [&]() { return nacc; }),
          rem,
          state
        );
      } else {
        return xa_typ_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{0}, nacc, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          state
        );
      }
    } else if (al_equal(kind, int64_t{11})) {
      const auto joined = xa_typ_join2(al_nth(int64_t{1}, fr), val);
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_equal(joined, int64_t{0}) || al_is_null(todo)) {
        return xa_typ_cont(joined, rem, state);
      } else {
        return xa_typ_eval(
          al_head(al_head(todo)),
          al_tail(al_head(todo)),
          al_cons(al_list(int64_t{11}, joined, al_tail(todo)), rem),
          state
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto vn = al_nth(int64_t{1}, fr);
      const auto btodo = al_nth(int64_t{2}, fr);
      const auto lastb = al_nth(int64_t{3}, fr);
      const auto oenv = al_nth(int64_t{4}, fr);
      const auto cenv = al_nth(int64_t{5}, fr);
      const auto btyp = al_if((al_equal(val, "__err__") || (!(al_is_null(xa_sb_has_p(vn, al_nth(int64_t{3}, state)))))), [&]() { return int64_t{0}; }, [&]() { return val; });
      const auto nenv = xa_avl_put(vn, btyp, cenv);
      if (al_is_null(btodo)) {
        return xa_typ_eval(lastb, nenv, rem, state);
      } else {
        const auto bn = al_head(btodo);
        const auto nvn = al_str(xa_mac_bnd_var(bn));
        return xa_typ_eval(
          al_nth(int64_t{1}, bn),
          oenv,
          al_cons(al_list(int64_t{1}, nvn, al_tail(btodo), lastb, oenv, nenv), rem),
          state
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      const auto vn = al_nth(int64_t{1}, fr);
      const auto btodo = al_nth(int64_t{2}, fr);
      const auto lastb = al_nth(int64_t{3}, fr);
      const auto cenv = al_nth(int64_t{4}, fr);
      const auto btyp = al_if((al_equal(val, "__err__") || (!(al_is_null(xa_sb_has_p(vn, al_nth(int64_t{3}, state)))))), [&]() { return int64_t{0}; }, [&]() { return val; });
      const auto nenv = xa_avl_put(vn, btyp, cenv);
      if (al_is_null(btodo)) {
        return xa_typ_eval(lastb, nenv, rem, state);
      } else {
        const auto bn = al_head(btodo);
        const auto nvn = al_str(xa_mac_bnd_var(bn));
        return xa_typ_eval(
          al_nth(int64_t{1}, bn),
          nenv,
          al_cons(al_list(int64_t{2}, nvn, al_tail(btodo), lastb, nenv), rem),
          state
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      return xa_typ_cont(
        al_if(al_equal(val, "bool"), [&]() { return "bool"; }, [&]() { return int64_t{0}; }),
        rem,
        state
      );
    } else if (al_equal(kind, int64_t{4})) {
      if (al_truthy(xa_typ_is_struct_p(val))) {
        return xa_typ_cont(xa_typ_st_field_for(val, al_nth(int64_t{1}, fr), state), rem, state);
      } else {
        return xa_typ_cont(int64_t{0}, rem, state);
      }
    } else if (al_equal(kind, int64_t{5})) {
      if (al_truthy(xa_typ_is_struct_p(val))) {
        return xa_typ_vecset_struct(
          "vec-set",
          val,
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          rem,
          state
        );
      } else {
        return xa_typ_cont("vec", rem, state);
      }
    } else if (al_equal(kind, int64_t{6})) {
      if (al_equal(val, "str") ||
        al_equal(val, "slice") ||
        al_equal(val, "i32-vec") ||
        al_equal(val, "u8-vec")) {
        return xa_typ_cont(int64_t{1}, rem, state);
      } else if (al_equal(val, "f64-vec") || al_equal(val, "f32-vec")) {
        return xa_typ_cont("f64", rem, state);
      } else {
        const auto arg1 = al_nth(int64_t{1}, fr);
        if (al_truthy(xa_typ_is_struct_p(val)) && al_is_int(arg1) && (arg1 >= int64_t{1})) {
          return xa_typ_cont(xa_typ_st_field_for(val, arg1, state), rem, state);
        } else {
          return xa_typ_cont(int64_t{0}, rem, state);
        }
      }
    } else if (al_equal(kind, int64_t{7})) {
      if (al_equal(val, "map") ||
        al_equal(val, "vec") ||
        al_equal(val, "i64-vec") ||
        al_equal(val, "f64-vec") ||
        al_equal(val, "f32-vec") ||
        al_equal(val, "i32-vec") ||
        al_equal(val, "u8-vec")) {
        return xa_typ_cont(val, rem, state);
      } else if (al_truthy(xa_typ_is_struct_p(val))) {
        return xa_typ_vecset_struct(
          "put",
          val,
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          rem,
          state
        );
      } else {
        return xa_typ_cont(int64_t{0}, rem, state);
      }
    } else if (al_equal(kind, int64_t{8})) {
      return xa_typ_cont(
        [&]() -> AlVal {
          if (al_equal(val, int64_t{1})) {
            return int64_t{1};
          } else if (al_equal(val, "int") || al_equal(val, "num")) {
            return "int";
          } else {
            return int64_t{0};
          }
        }(),
        rem,
        state
      );
    } else if (al_equal(kind, int64_t{9})) {
      if (al_truthy(xa_typ_num_base_mono_p(val))) {
        return xa_typ_eval(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_cons(al_list(int64_t{10}, val), rem),
          state
        );
      } else {
        return xa_typ_cont(int64_t{0}, rem, state);
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_typ_cont(xa_typ_num_res_mono(al_nth(int64_t{1}, fr), val), rem, state);
    } else if (al_equal(kind, int64_t{12})) {
      if (al_equal(val, al_nth(int64_t{6}, fr))) {
        return xa_typ_vec_chk_step(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          rem,
          state
        );
      } else {
        return xa_typ_cont(al_nth(int64_t{2}, fr), rem, state);
      }
    } else if (al_equal(kind, int64_t{13})) {
      if (al_equal(val, "__err__")) {
        return xa_typ_cont("__err__", rem, state);
      } else {
        return xa_typ_cont(
          al_if(al_equal(val, al_nth(int64_t{2}, fr)), [&]() { return al_nth(int64_t{1}, fr); }, [&]() { return "vec"; }),
          rem,
          state
        );
      }
    } else if (al_equal(kind, int64_t{14})) {
      return xa_typ_cont(xa_typ_ann_widen(al_nth(int64_t{1}, fr), val), rem, state);
    } else if (al_equal(kind, int64_t{15})) {
      return xa_typ_cont(xa_rec_mono_get(val, al_nth(int64_t{1}, fr)), rem, state);
    } else if (al_equal(kind, int64_t{16})) {
      const auto k = xa_vlu_mono_vec_kind(val);
      if (al_is_str(k)) {
        return xa_typ_cont(k, rem, state);
      } else if (!(al_is_null(al_nth(int64_t{1}, fr)))) {
        return xa_typ_eval(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_cons(al_list(int64_t{16}, nullptr, nullptr), rem),
          state
        );
      } else {
        return xa_typ_cont(int64_t{0}, rem, state);
      }
    } else {
      return xa_typ_cont(int64_t{0}, rem, state);
    }
  }
}

/// Evaluates `xa-typ-eval` and maps unreachable `"__err__"` bottom results back to `0` (`any`).
[[nodiscard]] AlVal xa_typ_infer_val(auto expr, auto env, auto state) {
  const auto r = xa_typ_eval(expr, env, nullptr, state);
  if (al_equal(r, "__err__")) {
    return int64_t{0};
  } else {
    return r;
  }
}

/// Merges declared `i64` parameter types with inferred fixparam flags so codegen treats either as proven fixnum.
[[nodiscard]] AlVal xa_typ_merge_fp_flags(auto ptypes, auto pflags, auto acc) {
  if (al_is_null(ptypes)) {
    return al_reverse(acc);
  } else {
    const auto pt = al_head(ptypes);
    const auto pf = al_if(al_is_null(pflags), [&]() { return int64_t{0}; }, [&]() { return al_head(pflags); });
    const auto nf = ((al_equal(pt, int64_t{1}) || al_equal(pf, int64_t{1})) ? int64_t{1} : int64_t{0});
    return xa_typ_merge_fp_flags(
      al_tail(ptypes),
      al_if(al_is_null(pflags), [&]() { return nullptr; }, [&]() { return al_tail(pflags); }),
      al_cons(nf, acc)
    );
  }
}

/// Checks whether a fixparam flag list contains at least one proven fixnum (`1`) parameter.
[[nodiscard]] AlVal xa_typ_has_one_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), int64_t{1})) {
    return true;
  } else {
    return xa_typ_has_one_p(al_tail(xs));
  }
}

/// Refines untyped (`0`) parameter slots in `ftypes` to `1` (`i64`) whenever inter-procedural fixparam
/// inference proved them fixnum.
[[nodiscard]] AlVal xa_typ_enrich_ptypes(auto ptypes, auto pflags, auto acc) {
  if (al_is_null(ptypes)) {
    return al_reverse(acc);
  } else {
    const auto pt = al_head(ptypes);
    const auto pf = al_if(al_is_null(pflags), [&]() { return int64_t{0}; }, [&]() { return al_head(pflags); });
    const auto nt = al_if((al_equal(pt, int64_t{0}) && al_equal(pf, int64_t{1})), [&]() { return int64_t{1}; }, [&]() { return pt; });
    return xa_typ_enrich_ptypes(
      al_tail(ptypes),
      al_if(al_is_null(pflags), [&]() { return nullptr; }, [&]() { return al_tail(pflags); }),
      al_cons(nt, acc)
    );
  }
}

/// Converts a fixparam flag list (`1`/`0`) into a gradual parameter-type list for functions lacking explicit
/// annotations.
[[nodiscard]] AlVal xa_typ_flags_to_ptypes(auto pflags, auto acc) {
  if (al_is_null(pflags)) {
    return al_reverse(acc);
  } else {
    return xa_typ_flags_to_ptypes(
      al_tail(pflags),
      al_cons((al_equal(al_head(pflags), int64_t{1}) ? int64_t{1} : int64_t{0}), acc)
    );
  }
}

/// Synchronizes `ftypes` and `xcmfixparams` bidirectionally across all functions so declared `i64` params
/// and inferred fixparams reinforce each other.
[[nodiscard]] AlVal xa_typ_sync_fix_loop(auto names, auto funs, auto ftypes, auto fixp) {
  if (al_is_null(names)) {
    return al_cons(ftypes, fixp);
  } else {
    const auto fn = al_head(names);
    const auto fhit = xa_sb_get_val(fn, ftypes);
    const auto pflags = xa_sb_get_val(fn, fixp);
    if (!al_is_null(fhit)) {
      const auto ptypes = al_head(fhit);
      const auto ret = al_tail(fhit);
      const auto mflags = xa_typ_merge_fp_flags(ptypes, pflags, nullptr);
      const auto nfixp = al_if(al_truthy(xa_typ_has_one_p(mflags)), [&]() { return xa_sb_put(fn, mflags, fixp); }, [&]() { return fixp; });
      const auto eptypes = al_if(al_is_null(pflags), [&]() { return ptypes; }, [&]() { return xa_typ_enrich_ptypes(ptypes, pflags, nullptr); });
      const auto nftypes = al_if(al_is_null(pflags), [&]() { return ftypes; }, [&]() { return xa_sb_put(fn, al_cons(eptypes, ret), ftypes); });
      return xa_typ_sync_fix_loop(al_tail(names), funs, nftypes, nfixp);
    } else if (!al_is_null(pflags)) {
      if (al_truthy(xa_typ_has_one_p(pflags))) {
        const auto nptypes = xa_typ_flags_to_ptypes(pflags, nullptr);
        return xa_typ_sync_fix_loop(
          al_tail(names),
          funs,
          xa_sb_put(fn, al_cons(nptypes, int64_t{0}), ftypes),
          fixp
        );
      } else {
        return xa_typ_sync_fix_loop(al_tail(names), funs, ftypes, fixp);
      }
    } else {
      return xa_typ_sync_fix_loop(al_tail(names), funs, ftypes, fixp);
    }
  }
}

/// Reuse mutability facts across the gradual passes, generic inference, and bottom-flag probes.
[[nodiscard]] AlVal xa_typ_build_msets(auto names, auto funs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fn = al_head(names);
    const auto body = al_nth(int64_t{3}, al_get(funs, fn));
    const auto ms = al_if(al_is_null(body), [&]() { return nullptr; }, [&]() { return xa_typ_scan_mset_loop(body, nullptr); });
    return xa_typ_build_msets(
      al_tail(names),
      funs,
      al_if(al_is_null(ms), [&]() { return acc; }, [&]() { return al_put(acc, fn, ms); })
    );
  }
}

/// Runs one inter-procedural gradual return-type inference pass over functions whose return type is still `0` (`any`).
[[nodiscard]] AlVal xa_typ_infer_round(auto names, auto funs, auto ftypes, auto stypes, auto msets) {
  if (al_is_null(names)) {
    return ftypes;
  } else {
    const auto fn = al_head(names);
    const auto fhit = xa_sb_get_val(fn, ftypes);
    const auto ptypes = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return al_head(fhit); });
    const auto ret = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
    if (!(al_equal(ret, int64_t{0}))) {
      return xa_typ_infer_round(al_tail(names), funs, ftypes, stypes, msets);
    } else {
      const auto frec = xa_sb_get_val(fn, funs);
      const auto params = al_nth(int64_t{2}, frec);
      const auto body = al_nth(int64_t{3}, frec);
      if (al_is_null(body)) {
        return xa_typ_infer_round(al_tail(names), funs, ftypes, stypes, msets);
      } else {
        const auto mset = al_get(msets, fn);
        const auto env0 = xa_typ_env_bind_params(params, ptypes, nullptr);
        const auto state = al_list(fn, ftypes, stypes, mset, true, funs);
        const auto inf = xa_typ_infer_val(xa_typ_last_expr(body), env0, state);
        if (al_equal(inf, int64_t{0}) || al_equal(inf, "nil")) {
          return xa_typ_infer_round(al_tail(names), funs, ftypes, stypes, msets);
        } else {
          const auto nptypes = al_if(al_is_null(ptypes), [&]() { return xa_typ_mk_zeros(xa_list_len(params), nullptr); }, [&]() { return ptypes; });
          return xa_typ_infer_round(
            al_tail(names),
            funs,
            xa_sb_put(fn, al_cons(nptypes, inf), ftypes),
            stypes,
            msets
          );
        }
      }
    }
  }
}

/// Expected argument-type table for `f32-vec`, `i32-vec`, and `u8-vec` builtins indexed by call arity and
/// argument position.
[[nodiscard]] AlVal xa_typ_builtin_vec3_arg(auto hn, auto argc, auto idx) {
  if ((al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "f32-vec-len", "f32-vec-sum"))) ||
    (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "f32-vec-dot", "f32-vec-add")))) {
    return "f32-vec";
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f32-vec-scale")) {
    if (al_equal(idx, int64_t{0})) {
      return "f32-vec";
    } else {
      return int64_t{0};
    }
  } else if ((al_equal(argc, int64_t{2}) && al_equal(hn, "f32-vec-ref")) ||
    (al_equal(argc, int64_t{3}) && al_equal(hn, "f32-vec-set"))) {
    if (al_equal(idx, int64_t{0})) {
      return "f32-vec";
    } else if (al_equal(idx, int64_t{1})) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f32-vec-make")) {
    if (al_equal(idx, int64_t{0})) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if ((al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "i32-vec-len", "i32-vec-sum"))) ||
    (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hn, "i32-vec-add", "i32-vec-dot")))) {
    return "i32-vec";
  } else if ((al_equal(argc, int64_t{2}) && al_equal(hn, "i32-vec-ref")) ||
    (al_equal(argc, int64_t{3}) && al_equal(hn, "i32-vec-set"))) {
    if (al_equal(idx, int64_t{0})) {
      return "i32-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "i32-vec-make")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "u8-vec-len", "u8-vec-sum"))) {
    return "u8-vec";
  } else if ((al_equal(argc, int64_t{2}) &&
      al_truthy(xa_str_in(hn, "u8-vec-ref", "u8-vec-u16-at", "u8-vec-u32-at", "u8-vec-u56-at"))) ||
    (al_equal(argc, int64_t{3}) &&
      al_truthy(xa_str_in(
        hn,
        "u8-vec-set",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "u8-vec-find"
      ))) ||
    (al_equal(argc, int64_t{4}) && al_equal(hn, "u8-vec-fill"))) {
    if (al_equal(idx, int64_t{0})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "u8-vec-make")) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "u8-vec-copy-str")) {
    if (al_equal(idx, int64_t{0})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{1})) {
      return int64_t{1};
    } else {
      return "str";
    }
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "u8-vec-copy-str-2d")) {
    if (al_equal(idx, int64_t{0})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{4})) {
      return "str";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{5}) && al_truthy(xa_str_in(hn, "u8-vec-copy", "u8-vec-eq-range"))) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{2})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "u8-vec-lut256")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{2}) || al_equal(idx, int64_t{4})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "u8-vec-swizzle4")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{2})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "u8-vec-deinterleave")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{3})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{7}) && al_equal(hn, "u8-vec-interleave")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{2})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-blit-2d")) {
    if (al_equal(idx, int64_t{0}) || al_equal(idx, int64_t{3})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-byte-op")) {
    if (al_equal(idx, int64_t{1})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{3}) || al_equal(idx, int64_t{5})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-macc-u8")) {
    if (al_equal(idx, int64_t{1})) {
      return int64_t{1};
    } else if (al_equal(idx, int64_t{6}) || al_equal(idx, int64_t{7})) {
      return "i64-vec";
    } else {
      return "u8-vec";
    }
  } else if (al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-resample-h")) {
    if (al_equal(idx, int64_t{0})) {
      return "i32-vec";
    } else if (al_equal(idx, int64_t{2})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{1}) || al_equal(idx, int64_t{3})) {
      return int64_t{1};
    } else {
      return "i64-vec";
    }
  } else if (al_equal(argc, int64_t{8}) && al_equal(hn, "u8-vec-resample-v16")) {
    if (al_equal(idx, int64_t{0})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{2})) {
      return "i32-vec";
    } else if (al_equal(idx, int64_t{1}) || al_equal(idx, int64_t{3})) {
      return int64_t{1};
    } else {
      return "i64-vec";
    }
  } else if (al_equal(argc, int64_t{9}) && al_equal(hn, "u8-vec-png-unfilter-row")) {
    if (al_equal(idx, int64_t{2}) || al_equal(idx, int64_t{6})) {
      return "u8-vec";
    } else if (al_equal(idx, int64_t{4})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "u8-vec-vp8-lpf")) {
    if (al_equal(idx, int64_t{1})) {
      return "u8-vec";
    } else {
      return int64_t{1};
    }
  } else {
    return nullptr;
  }
}

/// Recognize the arity of each strbuf append for typing and ownership transfer.
[[nodiscard]] AlVal xa_strbuf_update_p(auto hn, auto argc) {
  return al_or(
    al_and(
      al_equal(argc, int64_t{2}),
      [&]() -> AlVal {
        return al_or(
          xa_str_in(hn, "strbuf-push-byte!", "strbuf-push-str!", "strbuf-push-i64!"),
          [&]() -> AlVal {
            return al_or(xa_word_push_p(hn), [&]() -> AlVal { return xa_word_pushf_p(hn); });
          }
        );
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_equal(argc, (al_equal(hn, "strbuf-push-backref!") ? int64_t{3} : int64_t{4})),
        [&]() -> AlVal {
          return xa_str_in(hn, "strbuf-push-slice!", "strbuf-push-backref!");
        }
      );
    }
  );
}

/// Filters builtin signatures by initial byte before checking arity and argument position.
[[nodiscard]] AlVal xa_typ_builtin_arg_type(auto hn, auto argc, auto idx) {
  if (al_len(hn) == int64_t{0}) {
    return int64_t{0};
  } else {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{101}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "ext-bytes-from-str")) {
            return "str";
          } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "ext-bytes-len")) {
            return "ext-bytes";
          } else if (al_equal(argc, int64_t{2}) &&
            al_truthy(xa_str_in(
              hn,
              "ext-bytes-u8-at",
              "ext-bytes-u16-at",
              "ext-bytes-u32-at",
              "ext-bytes-i64-at",
              "ext-bytes-u64-at"
            ))) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "ext-bytes-eq")) {
            return "ext-bytes";
          } else if (al_equal(argc, int64_t{3}) &&
            al_truthy(xa_str_in(hn, "ext-bytes-slice", "ext-bytes-to-str"))) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "ext-bytes-eq-str-at")) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else if (al_equal(idx, int64_t{1})) {
              return int64_t{1};
            } else {
              return "str";
            }
          } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "ext-bytes-crc32c")) {
            if (al_equal(idx, int64_t{1})) {
              return "ext-bytes";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "ext-bytes-cmp-str-range")) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else if (al_equal(idx, int64_t{3})) {
              return "str";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{4}) &&
            al_truthy(xa_str_in(hn, "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else if (al_equal(idx, int64_t{2})) {
              return "f32-vec";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{9}) && al_equal(hn, "ext-bytes-f32-dot-batch")) {
            if (al_equal(idx, int64_t{0})) {
              return "f32-vec";
            } else if (al_equal(idx, int64_t{1})) {
              return "ext-bytes";
            } else if (al_equal(idx, int64_t{5})) {
              return "i32-vec";
            } else if (al_equal(idx, int64_t{8})) {
              return "f64-vec";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "ext-bytes-f32-certify-slab")) {
            if (al_equal(idx, int64_t{0})) {
              return "ext-bytes";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "ext-bytes-f32-beam-search")) {
            if (al_equal(idx, int64_t{0})) {
              return "f32-vec";
            } else if (al_equal(idx, int64_t{1})) {
              return "ext-bytes";
            } else if (al_equal(idx, int64_t{2})) {
              return "i64-vec";
            } else {
              return "f64-vec";
            }
          } else {
            return int64_t{0};
          }
        }
        case int64_t{102}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "ffi-ext-bytes-wrap")) {
            return int64_t{1};
          } else if (al_equal(argc, int64_t{3}) &&
            al_truthy(xa_str_in(hn, "ffi-f64-dot-ptr", "ffi-f64-dot-norm-ptr"))) {
            return "int";
          } else if ((al_equal(hn, "fx-") && (al_equal(argc, int64_t{1}) || al_equal(argc, int64_t{2}))) ||
            (al_equal(argc, int64_t{2}) &&
              al_truthy(xa_str_in(
                hn,
                "fx+",
                "fx*",
                "fx/",
                "fxmod",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "fxmulhi"
              )))) {
            return int64_t{1};
          } else if ((al_equal(argc, int64_t{1}) &&
              al_truthy(xa_str_in(
                hn,
                "f64sqrt",
                "f64-floor",
                "f64-ceil",
                "f64-trunc",
                "f64->int",
                "f64->str",
                "f64->bits"
              ))) ||
            (al_equal(argc, int64_t{2}) &&
              al_truthy(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "f64<", "f64>", "f64=")))) {
            return "f64";
          } else if ((al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "f64-vec-len", "f64-vec-sum"))) ||
            (al_equal(argc, int64_t{2}) &&
              al_truthy(xa_str_in(hn, "f64-vec-dot", "f64-vec-add", "f64-vec-mul")))) {
            return "f64-vec";
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f64-vec-scale")) {
            if (al_equal(idx, int64_t{0})) {
              return "f64-vec";
            } else {
              return "f64";
            }
          } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "f64-vec-set")) {
            if (al_equal(idx, int64_t{0})) {
              return "f64-vec";
            } else if (al_equal(idx, int64_t{1})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f64-vec-ref")) {
            if (al_equal(idx, int64_t{0})) {
              return "f64-vec";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "f64-vec-make")) {
            if (al_equal(idx, int64_t{0})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "force")) {
            return "future";
          } else {
            const auto ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
            if (al_is_null(ty)) {
              return int64_t{0};
            } else {
              return ty;
            }
          }
        }
        case int64_t{105}:
        {
          if (al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "i64-popcnt", "i64-ctz", "i64-clz"))) {
            return "int";
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "i64-vec-make")) {
            return int64_t{1};
          } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "i64-vec-len", "i64-vec-sum"))) {
            return "i64-vec";
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "i64-vec-ref")) {
            if (al_equal(idx, int64_t{0})) {
              return "i64-vec";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "i64-vec-set")) {
            if (al_equal(idx, int64_t{0})) {
              return "i64-vec";
            } else if (al_equal(idx, int64_t{1})) {
              return int64_t{1};
            } else {
              return "int";
            }
          } else {
            const auto ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
            if (al_is_null(ty)) {
              return int64_t{0};
            } else {
              return ty;
            }
          }
        }
        case int64_t{117}:
        {
          const auto ty = xa_typ_builtin_vec3_arg(hn, argc, idx);
          if (al_is_null(ty)) {
            return xa_word_arg_type(hn, argc, idx);
          } else {
            return ty;
          }
        }
        case int64_t{98}:
        case int64_t{99}:
        case int64_t{104}:
        case int64_t{110}:
        case int64_t{115}:
        case int64_t{116}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "strbuf-new")) {
            return int64_t{1};
          } else if (al_equal(argc, int64_t{1}) &&
            al_truthy(xa_str_in(hn, "strbuf-to-str", "strbuf-len", "strbuf-clear!"))) {
            return "strbuf";
          } else if (al_truthy(xa_strbuf_update_p(hn, argc))) {
            if (al_equal(idx, int64_t{0})) {
              return "strbuf";
            } else if (al_equal(hn, "strbuf-push-i64!")) {
              return int64_t{0};
            } else if (al_equal(idx, int64_t{1}) &&
              al_truthy(xa_str_in(hn, "strbuf-push-str!", "strbuf-push-slice!"))) {
              return "str";
            } else if (al_truthy(xa_word_pushf_p(hn))) {
              return "num";
            } else {
              if (al_truthy(xa_word_push_p(hn))) {
                return "int";
              } else {
                return int64_t{1};
              }
            }
          } else if ((al_equal(argc, int64_t{4}) && al_equal(hn, "bytes-find-byte-in")) ||
            (al_equal(argc, int64_t{3}) &&
              al_truthy(xa_str_in(hn, "bytes-find-json-special", "bytes-skip-json-ws"))) ||
            (al_equal(argc, int64_t{2}) && al_equal(hn, "bytes-find-html-special"))) {
            if (al_equal(idx, int64_t{0})) {
              return "str";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "bytes-span-eq")) {
            if (al_equal(idx, int64_t{1})) {
              return int64_t{1};
            } else {
              return "str";
            }
          } else if (al_truthy(xa_str_in(hn, "string-append", "cat")) ||
            (al_equal(argc, int64_t{2}) && al_equal(hn, "hmac-sha256")) ||
            (al_equal(argc, int64_t{1}) &&
              al_truthy(xa_str_in(
                hn,
                "string-length",
                "string-downcase",
                "string-to-symbol",
                "sha256",
                "try-parse-lisp"
              )))) {
            return "str";
          } else if ((al_equal(argc, int64_t{2}) &&
              al_truthy(xa_str_in(hn, "string-ref", "char-code-at", "byte"))) ||
            (al_equal(argc, int64_t{3}) && al_truthy(xa_str_in(hn, "substring", "sub")))) {
            if (al_equal(idx, int64_t{0})) {
              return "str";
            } else {
              return int64_t{1};
            }
          } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "symbol-to-string")) {
            return "sym";
          } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "number-to-string")) {
            return "int";
          } else if (al_equal(argc, int64_t{2}) && al_equal(idx, int64_t{0}) && al_equal(hn, "send")) {
            return "pid";
          } else if (al_equal(argc, int64_t{2}) && al_equal(idx, int64_t{0}) && al_equal(hn, "has")) {
            return "map";
          } else {
            return xa_word_arg_type(hn, argc, idx);
          }
        }
        case int64_t{100}:
        case int64_t{103}:
        case int64_t{109}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "monitor")) {
            return "pid";
          } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "mod")) {
            return "int";
          } else if ((al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hn, "map-len", "map-keys"))) ||
            (al_equal(argc, int64_t{2}) &&
              (al_equal(hn, "map-merge") ||
                (al_equal(idx, int64_t{0}) &&
                  al_truthy(xa_str_in(hn, "map-get", "get", "map-has", "map-del", "del"))))) ||
            (al_equal(argc, int64_t{3}) &&
              al_equal(idx, int64_t{0}) &&
              al_truthy(xa_str_in(hn, "map-put", "map-get-or", "get-or"))) ||
            (al_equal(argc, int64_t{3}) && al_equal(idx, int64_t{2}) && al_equal(hn, "map-fold"))) {
            return "map";
          } else {
            return xa_typ_mut_bytes_arg_type(hn, argc, idx);
          }
        }
        case int64_t{112}:
        {
          if ((al_equal(argc, int64_t{1}) && al_equal(hn, "pvec-len")) ||
            (al_equal(argc, int64_t{2}) &&
              al_equal(idx, int64_t{0}) &&
              al_truthy(xa_str_in(hn, "pvec-ref", "pvec-push"))) ||
            (al_equal(argc, int64_t{3}) &&
              al_equal(idx, int64_t{0}) &&
              al_truthy(xa_str_in(hn, "pvec-set", "pvec-get-or")))) {
            return "pvec";
          } else if ((al_equal(argc, int64_t{2}) && al_equal(idx, int64_t{1}) && al_equal(hn, "pvec-ref")) ||
            (al_equal(argc, int64_t{3}) &&
              al_equal(idx, int64_t{1}) &&
              al_truthy(xa_str_in(hn, "pvec-set", "pvec-get-or")))) {
            return int64_t{1};
          } else if (al_equal(argc, int64_t{2}) && al_equal(idx, int64_t{1}) && al_equal(hn, "pmap-vec")) {
            return "vec";
          } else {
            return int64_t{0};
          }
        }
        case int64_t{118}:
        {
          if (al_equal(argc, int64_t{3}) && al_equal(hn, "vec-get-or")) {
            if (al_equal(idx, int64_t{0})) {
              return "vec";
            } else if (al_equal(idx, int64_t{1})) {
              return int64_t{1};
            } else {
              return int64_t{0};
            }
          } else {
            return xa_word_arg_type(hn, argc, idx);
          }
        }
        case int64_t{97}:
        {
          if (al_equal(argc, int64_t{2}) && al_equal(idx, int64_t{1}) && al_equal(hn, "at")) {
            return int64_t{1};
          } else {
            return xa_word_arg_type(hn, argc, idx);
          }
        }
        default: break;
      }
    }
    return int64_t{0};
  }
}

/// Pushes a sequence of body expressions onto the bidirectional typecheck stack, passing `exp` only to the
/// final tail expression.
[[nodiscard]] AlVal xa_typ_chk_push_seq(auto exprs, auto env, auto exp_, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else if (al_is_null(al_tail(exprs))) {
    return al_cons(al_list(al_head(exprs), env, exp_), stk);
  } else {
    return xa_typ_chk_push_seq(
      al_tail(exprs),
      env,
      exp_,
      al_cons(al_list(al_head(exprs), env, int64_t{0}), stk)
    );
  }
}

/// Checks `let` initializers in outer scope and extends the type environment with inferred types of unmutated bindings.
[[nodiscard]] AlVal xa_typ_chk_let_bnds(auto bnds, auto oenv, auto cenv, auto state, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(cenv, stk);
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_str(xa_mac_bnd_var(b));
    const auto rhs = al_nth(int64_t{1}, b);
    const auto tb = xa_typ_infer_val(rhs, oenv, state);
    const auto tbind = al_if(al_is_null(xa_sb_has_p(vn, al_nth(int64_t{3}, state))), [&]() { return tb; }, [&]() { return int64_t{0}; });
    return xa_typ_chk_let_bnds(
      al_tail(bnds),
      oenv,
      xa_avl_put(vn, tbind, cenv),
      state,
      al_cons(al_list(rhs, oenv, int64_t{0}), stk)
    );
  }
}

/// Checks `let*` initializers sequentially while threading each unmutated binding's inferred type into
/// subsequent bindings.
[[nodiscard]] AlVal xa_typ_chk_letstar_bnds(auto bnds, auto cenv, auto state, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(cenv, stk);
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_str(xa_mac_bnd_var(b));
    const auto rhs = al_nth(int64_t{1}, b);
    const auto tb = xa_typ_infer_val(rhs, cenv, state);
    const auto tbind = al_if(al_is_null(xa_sb_has_p(vn, al_nth(int64_t{3}, state))), [&]() { return tb; }, [&]() { return int64_t{0}; });
    return xa_typ_chk_letstar_bnds(
      al_tail(bnds),
      xa_avl_put(vn, tbind, cenv),
      state,
      al_cons(al_list(rhs, cenv, int64_t{0}), stk)
    );
  }
}

/// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
/// test's mono type minus `opt:` must be compatible with `exp`; a `nil`-typed test never takes the clause.
[[nodiscard]] AlVal xa_typ_chk_test_only(auto test, auto env, auto exp_, auto state) {
  if (al_equal(exp_, int64_t{0})) {
    return true;
  } else {
    const auto tr = al_if(al_truthy(xa_typ_cond_catch_all_p(test, env, al_nth(int64_t{5}, state))), [&]() { return "bool"; }, [&]() { return xa_typ_eval(test, env, nullptr, state); });
    const auto vt = al_if(al_truthy(xa_typ_is_opt_p(tr)), [&]() { return xa_typ_opt_inner(tr); }, [&]() { return tr; });
    if (al_equal(tr, "nil") || al_equal(tr, "__err__")) {
      return true;
    } else if (al_truthy(xa_typ_compat_p(vt, exp_))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": return expected ", al_cat(xa_typ_name(exp_), al_cat(", got ", xa_typ_name(vt))))))));
    }
  }
}

/// Checks each reachable `cond` test and body with facts from preceding tests and its own guard, stopping after a
/// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
[[nodiscard]] AlVal xa_typ_chk_cond_cls(auto cls, auto env, auto exp_, auto stk, auto state, auto exh) {
  if (al_is_null(cls)) {
    if (al_truthy(exh) || al_equal(exp_, int64_t{0})) {
      return stk;
    } else {
      return al_cons(al_list(nullptr, env, exp_), stk);
    }
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_typ_chk_cond_cls(al_tail(cls), env, exp_, stk, state, exh);
    } else {
      const auto test = al_head(cl);
      const auto test_stk = al_cons(al_list(test, env, int64_t{0}), stk);
      const auto branch = xa_typ_f64_test_env(test, true, env, state);
      const auto next = xa_typ_f64_test_env(test, nullptr, env, state);
      const auto body_stk = [&]() -> AlVal {
        if (al_truthy(branch)) {
          if (al_is_null(al_tail(cl))) {
            [[maybe_unused]] const auto _ok = xa_typ_chk_test_only(test, env, exp_, state);
            return test_stk;
          } else {
            return xa_typ_chk_push_seq(al_tail(cl), al_tail(branch), exp_, test_stk);
          }
        } else {
          return test_stk;
        }
      }();
      if (al_is_null(next) ||
        al_truthy(xa_typ_cond_catch_all_p(test, env, al_nth(int64_t{5}, state)))) {
        return body_stk;
      } else {
        return xa_typ_chk_cond_cls(
          al_tail(cls),
          al_tail(next),
          exp_,
          body_stk,
          state,
          al_or(exh, [&]() -> AlVal { return xa_typ_cond_local_never_nil_p(test, env, state, true); })
        );
      }
    }
  }
}

/// Pushes all `case` clause body sequences checked against `exp` onto the typecheck stack,
/// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
[[nodiscard]] AlVal xa_typ_chk_case_cls(auto cls, auto hasdef, auto env, auto exp_, auto stk) {
  if (al_is_null(cls)) {
    if (al_truthy(hasdef) || al_equal(exp_, int64_t{0})) {
      return stk;
    } else {
      return al_cons(al_list(nullptr, env, exp_), stk);
    }
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_typ_chk_case_cls(al_tail(cls), hasdef, env, exp_, stk);
    } else {
      const auto nd = al_or(
        hasdef,
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(cl)),
            [&]() -> AlVal {
              return xa_case_is_def_head_p(al_head(cl));
            }
          );
        }
      );
      const auto s1 = [&]() -> AlVal {
        if (al_is_null(al_tail(cl))) {
          if (al_equal(exp_, int64_t{0})) {
            return stk;
          } else {
            return al_cons(al_list(nullptr, env, exp_), stk);
          }
        } else {
          return xa_typ_chk_push_seq(al_tail(cl), env, exp_, stk);
        }
      }();
      return xa_typ_chk_case_cls(al_tail(cls), nd, env, exp_, s1);
    }
  }
}

/// Pushes a list of expressions onto the typecheck stack with unconstrained (`0`) expected return type.
[[nodiscard]] AlVal xa_typ_chk_push_all0(auto exprs, auto env, auto stk) {
  if (al_is_null(exprs)) {
    return stk;
  } else {
    return xa_typ_chk_push_all0(
      al_tail(exprs),
      env,
      al_cons(al_list(al_head(exprs), env, int64_t{0}), stk)
    );
  }
}

/// Defers an `opt:*` mismatch against a nil-accepting target to `xa-gtyp-check-mod-lim` when `?has_gen` is set,
/// because flow-sensitive nullable narrowing runs in `xa-gtyp-check-mod-lim` rather than the legacy mono pass.
[[nodiscard]] AlVal xa_typ_opt_defer_p(auto ta, auto exp_, auto stypes) {
  return al_and(
    xa_typ_opt_like_p(ta),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xa_typ_opt_like_p(exp_),
          [&]() -> AlVal {
            return (al_equal(exp_, "nil") || al_equal(exp_, "bool") || al_equal(exp_, "list"));
          }
        ),
        [&]() -> AlVal {
          return al_and((!al_is_null(stypes)), [&]() -> AlVal { return xa_sb_has_p(" ?has_gen", stypes); });
        }
      );
    }
  );
}

/// Recognizes both nullable runtime descriptor forms: the `"opt:<inner>"` string and the `(opt . inner)` pair.
[[nodiscard]] AlVal xa_typ_opt_like_p(auto tp) {
  return al_or(
    xa_typ_is_opt_p(tp),
    [&]() -> AlVal {
      return (al_is_pair(tp) && al_eq(al_head(tp), al_sym("opt")));
    }
  );
}

/// Verifies every call argument's inferred gradual type is compatible with the callee's declared parameter type.
[[nodiscard]] AlVal xa_typ_chk_fn_args(auto hn, auto args, auto ptypes, auto env, auto state) {
  if (al_is_null(args) || al_is_null(ptypes)) {
    return true;
  } else {
    const auto tk = al_head(ptypes);
    if (al_equal(tk, int64_t{0})) {
      return xa_typ_chk_fn_args(hn, al_tail(args), al_tail(ptypes), env, state);
    } else {
      const auto ta = xa_typ_infer_val(al_head(args), env, state);
      if (al_truthy(xa_typ_compat_p(ta, tk)) ||
        al_truthy(xa_typ_opt_defer_p(ta, tk, al_nth(int64_t{2}, state)))) {
        return xa_typ_chk_fn_args(hn, al_tail(args), al_tail(ptypes), env, state);
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_typ_name(tk), al_cat(", got ", xa_typ_name(ta))))))))));
      }
    }
  }
}

/// Tests whether a non-generic gradual type is statically known to be non-numeric (unwrapping `opt:` for coarse legacy checking).
[[nodiscard]] AlVal xa_typ_non_num_p(auto ta0) {
  const auto ta = al_if(al_truthy(xa_typ_is_opt_p(ta0)), [&]() { return xa_typ_opt_inner(ta0); }, [&]() { return ta0; });
  if (al_truthy(xa_norm_or_desc_p(ta))) {
    return xa_typ_non_num_all_p(al_tail(ta));
  } else if (al_is_pair(ta) && al_eq(al_head(ta), al_sym("opt"))) {
    return xa_typ_non_num_p(al_tail(ta));
  } else {
    return ((!(al_equal(ta, int64_t{0}))) &&
      (!(al_equal(ta, int64_t{1}))) &&
      (!(al_equal(ta, "i64b"))) &&
      (!(al_equal(ta, "int"))) &&
      (!(al_equal(ta, "num"))) &&
      (!(al_equal(ta, "f64"))) &&
      (!(al_equal(ta, "__err__"))));
  }
}

/// Tests whether EVERY member of a closed-union descriptor is non-numeric. The legacy mono pass stays
/// permissive on a union that still has a numeric member, because flow-sensitive narrowing
/// (`(if (numberp x) (+ x 1) 0)`) is proved by `xa-gtyp-check-mod-lim`, which rejects the un-narrowed call.
[[nodiscard]] AlVal xa_typ_non_num_all_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_null(xa_typ_non_num_p(al_head(ms)))) {
    return nullptr;
  } else if (al_is_null(al_tail(ms))) {
    return true;
  } else {
    return xa_typ_non_num_all_p(al_tail(ms));
  }
}

/// Tests whether a non-generic gradual type is statically known not to be a pair or list (unwrapping `opt:` for coarse legacy
/// checking); `"nil"` is the empty list, so `(car nil)` / `(cdr nil)` stay legal and return `nil`.
[[nodiscard]] AlVal xa_typ_non_pair_p(auto ta0) {
  const auto ta = al_if(al_truthy(xa_typ_is_opt_p(ta0)), [&]() { return xa_typ_opt_inner(ta0); }, [&]() { return ta0; });
  if (al_truthy(xa_norm_or_desc_p(ta))) {
    return xa_typ_non_pair_all_p(al_tail(ta));
  } else if (al_is_pair(ta) && al_eq(al_head(ta), al_sym("opt"))) {
    return xa_typ_non_pair_p(al_tail(ta));
  } else {
    return ((!(al_equal(ta, int64_t{0}))) &&
      (!(al_equal(ta, "__err__"))) &&
      (!(al_equal(ta, "nil"))) &&
      (!(al_equal(ta, "pair"))) &&
      (!(al_equal(ta, "list"))));
  }
}

/// Tests whether EVERY member of a closed-union descriptor is a non-pair type. The legacy mono pass stays
/// permissive on a union that still has a pair/list member; `xa-gtyp-check-mod-lim` rejects the
/// un-narrowed `car` / `cdr` call and accepts the `pairp`-narrowed one.
[[nodiscard]] AlVal xa_typ_non_pair_all_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_null(xa_typ_non_pair_p(al_head(ms)))) {
    return nullptr;
  } else if (al_is_null(al_tail(ms))) {
    return true;
  } else {
    return xa_typ_non_pair_all_p(al_tail(ms));
  }
}

/// Strips one or more leading `"opt:"` prefixes from a mono-pass type string, mapping `"i64"` back to `1`.
[[nodiscard]] AlVal xa_typ_unwrap_opt_str(auto t0) {
  if (al_is_str(t0) &&
    (al_len(t0) >= int64_t{5}) &&
    al_equal(al_sub(t0, int64_t{0}, int64_t{4}), "opt:")) {
    const auto inner = al_sub(t0, int64_t{4}, al_len(t0));
    if (al_equal(inner, "i64")) {
      return int64_t{1};
    } else {
      return xa_typ_unwrap_opt_str(inner);
    }
  } else {
    return t0;
  }
}

/// Unwraps `"opt:..."` on a non-mutated local variable in the else branch of an unshadowed `(null v)` / `(__xa_b_null v)` test.
[[nodiscard]] AlVal xa_typ_null_else_env(auto test, auto env, auto state) {
  if (al_is_pair(test) &&
    al_is_sym(al_head(test)) &&
    al_is_pair(al_tail(test)) &&
    al_is_null(al_tail(al_tail(test))) &&
    al_is_sym(al_nth(int64_t{1}, test))) {
    const auto rhn = al_str(al_head(test));
    const auto bn = xa_bi_name(rhn);
    const auto unshad = al_or(
      xa_bi_alias_p(rhn),
      [&]() -> AlVal {
        return (al_is_null(xa_sb_has_p(rhn, env)) &&
          al_is_null(xa_sb_has_p(rhn, al_nth(int64_t{5}, state))));
      }
    );
    if (al_equal(bn, "null") && al_truthy(unshad)) {
      const auto vn = al_str(al_nth(int64_t{1}, test));
      const auto mset = al_nth(int64_t{4}, state);
      const auto cur = al_if(al_truthy(xa_sb_has_p(vn, mset)), [&]() { return int64_t{0}; }, [&]() { return xa_typ_env_get(vn, env); });
      if (al_is_str(cur) &&
        (al_len(cur) >= int64_t{5}) &&
        al_equal(al_sub(cur, int64_t{0}, int64_t{4}), "opt:")) {
        return xa_avl_put(vn, xa_typ_unwrap_opt_str(cur), env);
      } else {
        return env;
      }
    } else {
      return env;
    }
  } else {
    return env;
  }
}

/// Refines local variable types to `"pair"` inside truthy branches guarded by unshadowed `(pairp v)` (including `and` conjunctions).
[[nodiscard]] AlVal xa_typ_pairp_env_loop(auto stk, auto env, auto state) {
  if (al_is_null(stk)) {
    return env;
  } else {
    const auto c = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(c) && al_is_sym(al_head(c)) && al_equal(al_str(al_head(c)), "and")) {
      return xa_typ_pairp_env_loop(xa_rev_prepend(al_tail(c), rem), env, state);
    } else if (al_is_pair(c) &&
      al_is_sym(al_head(c)) &&
      al_equal(xa_bi_name(al_str(al_head(c))), "pairp") &&
      al_is_pair(al_tail(c)) &&
      al_is_null(al_tail(al_tail(c))) &&
      al_is_sym(al_nth(int64_t{1}, c))) {
      const auto rhn = al_str(al_head(c));
      const auto unshad = al_or(
        xa_bi_alias_p(rhn),
        [&]() -> AlVal {
          return (al_is_null(xa_sb_has_p(rhn, env)) &&
            al_is_null(xa_sb_has_p(rhn, al_nth(int64_t{5}, state))));
        }
      );
      const auto vn = al_str(al_nth(int64_t{1}, c));
      const auto mset = al_nth(int64_t{4}, state);
      const auto cur = xa_typ_env_get(vn, env);
      return xa_typ_pairp_env_loop(
        rem,
        [&]() -> AlVal {
          if (al_is_null(unshad) ||
            al_truthy(xa_sb_has_p(vn, mset)) ||
            al_equal(cur, "pair") ||
            al_equal(cur, "list")) {
            return env;
          } else {
            return xa_avl_put(vn, "pair", env);
          }
        }(),
        state
      );
    } else {
      return xa_typ_pairp_env_loop(rem, env, state);
    }
  }
}

/// Verifies every builtin call argument's inferred gradual type matches `xa-typ-bi-argk` (allowing
/// `"bool"` for `symbol-to-string` and rejecting known non-numeric / non-pair arguments).
[[nodiscard]] AlVal xa_typ_chk_bi_args(auto hn, auto argc, auto args, auto idx, auto env, auto state) {
  if (al_equal(idx, int64_t{0}) && al_truthy(xa_vlu_bi_p(hn, argc))) {
    return xa_vlu_mono_chk_bi(hn, argc, args, env, state);
  } else if (al_is_null(args)) {
    return true;
  } else {
    const auto tk = xa_typ_bi_argk(hn, argc, args, idx, env, state);
    if (!(al_equal(tk, int64_t{0}))) {
      const auto ta = xa_typ_infer_val(al_head(args), env, state);
      const auto ok = al_if((al_equal(hn, "symbol-to-string") && al_equal(argc, int64_t{1})), [&]() { return al_or(xa_typ_compat_p(ta, "sym"), [&]() -> AlVal { return xa_typ_compat_p(ta, "bool"); }); }, [&]() { return xa_typ_compat_p(ta, tk); });
      if (al_truthy(ok)) {
        return xa_typ_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), env, state);
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_typ_name(tk), al_cat(", got ", xa_typ_name(ta))))))))));
      }
    } else if (al_truthy(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">="))) {
      const auto ta = xa_typ_infer_val(al_head(args), env, state);
      if (al_truthy(xa_typ_non_num_p(ta))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected numeric, got ", xa_typ_name(ta))))))));
      } else {
        return xa_typ_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), env, state);
      }
    } else if ((al_equal(hn, "car") || al_equal(hn, "cdr")) &&
      al_equal(argc, int64_t{1}) &&
      (!al_is_int(al_head(args)))) {
      const auto ta = xa_typ_infer_val(al_head(args), env, state);
      if (al_truthy(xa_typ_non_pair_p(ta))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected pair/list, got ", xa_typ_name(ta))))))));
      } else {
        return xa_typ_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), env, state);
      }
    } else {
      return xa_typ_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), env, state);
    }
  }
}

/// Verifies an expression's inferred gradual type is compatible with its expected return type `exp`
/// (skipping `"__err__"` and deferring `opt:*` narrowing mismatches to `xa-gtyp-check-mod-lim`).
[[nodiscard]] AlVal xa_typ_chk_ret(auto expr, auto env, auto exp_, auto state) {
  if (al_equal(exp_, int64_t{0})) {
    return true;
  } else {
    const auto tr = xa_typ_eval(expr, env, nullptr, state);
    if (al_equal(tr, "__err__")) {
      return true;
    } else if (al_truthy(xa_typ_compat_p(tr, exp_))) {
      return true;
    } else if (al_truthy(xa_typ_opt_defer_p(tr, exp_, al_nth(int64_t{2}, state)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": return expected ", al_cat(xa_typ_name(exp_), al_cat(", got ", xa_typ_name(tr))))))));
    }
  }
}

/// Bidirectional call-site checker validating return compatibility, callee/builtin argument types, and
/// recursively checking arguments.
[[nodiscard]] AlVal xa_typ_chk_call(auto hn, auto args, auto expr, auto env, auto exp_, auto rem, auto state) {
  [[maybe_unused]] const auto _nt = xa_nt_chk_mono_call(hn, args, expr, env, exp_, state);
  const auto ok1 = al_if(al_equal(exp_, int64_t{0}), [&]() { return true; }, [&]() { return xa_typ_chk_ret(expr, env, exp_, state); });
  const auto ok2 = [&]() -> AlVal {
    if (al_is_null(xa_sb_has_p(hn, env))) {
      const auto fhit = xa_sb_get_val(hn, al_nth(int64_t{1}, state));
      if (!al_is_null(fhit)) {
        const auto ptypes = al_head(fhit);
        if (al_equal(xa_list_len(args), xa_list_len(ptypes)) &&
          al_is_null(al_and(
            xa_rest_any_p(al_nth(int64_t{2}, state)),
            [&]() -> AlVal {
              return xa_sb_get(al_cat(" ?rest:", hn), al_nth(int64_t{2}, state));
            }
          ))) {
          return xa_typ_chk_fn_args(hn, args, ptypes, env, state);
        } else {
          return true;
        }
      } else if (al_is_null(xa_sb_has_p(hn, al_nth(int64_t{5}, state)))) {
        return xa_typ_chk_bi_args(xa_bi_name(hn), xa_list_len(args), args, int64_t{0}, env, state);
      } else {
        return true;
      }
    } else {
      return true;
    }
  }();
  if (al_truthy(ok1) && al_truthy(ok2)) {
    return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state);
  } else {
    return nullptr;
  }
}

/// Type-checks `__xa_setq` RHS compatibility against both the target variable's declared type and the
/// enclosing expected type.
[[nodiscard]] AlVal xa_typ_chk_setq(auto args, auto env, auto exp_, auto rem, auto state) {
  const auto rhs = al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; });
  const auto trhs = xa_typ_infer_val(rhs, env, state);
  const auto tv = al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return xa_typ_env_get(al_str(al_head(args)), env); }, [&]() { return int64_t{0}; });
  if ((!(al_equal(tv, int64_t{0}))) && (!(al_truthy(xa_typ_compat_p(trhs, tv))))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": setq expected ", al_cat(xa_typ_name(tv), al_cat(", got ", xa_typ_name(trhs))))))));
  } else if ((!(al_equal(exp_, int64_t{0}))) && (!(al_truthy(xa_typ_compat_p(trhs, exp_))))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_head(state), al_cat(": return expected ", al_cat(xa_typ_name(exp_), al_cat(", got ", xa_typ_name(trhs))))))));
  } else {
    return xa_typ_chk_loop(
      al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_list(rhs, env, int64_t{0}), rem); }, [&]() { return rem; }),
      state
    );
  }
}

/// Checks short-circuit operands with `f64p` and `(pairp v)` refinements from preceding tests.
[[nodiscard]] AlVal xa_typ_chk_short_circuit(auto args, auto truth, auto env, auto stk, auto state) {
  if (al_is_null(args)) {
    return stk;
  } else {
    const auto test = al_head(args);
    const auto next = xa_typ_f64_test_env(test, truth, env, state);
    const auto s1 = al_cons(al_list(test, env, int64_t{0}), stk);
    if (al_truthy(next)) {
      const auto nenv = al_if(al_truthy(truth), [&]() { return xa_typ_pairp_env_loop(al_list(test), al_tail(next), state); }, [&]() { return al_tail(next); });
      return xa_typ_chk_short_circuit(al_tail(args), truth, nenv, s1, state);
    } else {
      return s1;
    }
  }
}

/// Explicit-stack bidirectional gradual typechecker enforcing declared parameter, builtin, `setq`, and return types.
[[nodiscard]] AlVal xa_typ_chk_loop(auto stk, auto state) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(item);
    const auto env = al_nth(int64_t{1}, item);
    const auto exp_ = al_nth(int64_t{2}, item);
    if (al_is_null(al_is_pair(expr))) {
      if (al_truthy(xa_nt_chk_sym_val(expr, env, al_nth(int64_t{2}, state))) &&
        (al_equal(exp_, int64_t{0}) || al_truthy(xa_typ_chk_ret(expr, env, exp_, state)))) {
        return xa_typ_chk_loop(rem, state);
      } else {
        return nullptr;
      }
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_typ_chk_loop(xa_typ_chk_push_all0(expr, env, rem), state);
      } else {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("quote"))) {
          if (al_equal(exp_, int64_t{0}) || al_truthy(xa_typ_chk_ret(expr, env, exp_, state))) {
            return xa_typ_chk_loop(rem, state);
          } else {
            return nullptr;
          }
        } else if (al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("with-arena"))) {
          return xa_typ_chk_loop(xa_typ_chk_push_seq(args, env, exp_, rem), state);
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          const auto res = xa_typ_chk_let_bnds(al_head(args), env, env, state, rem);
          return xa_typ_chk_loop(
            xa_typ_chk_push_seq(al_tail(args), al_head(res), exp_, al_tail(res)),
            state
          );
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          const auto res = xa_typ_chk_letstar_bnds(al_head(args), env, state, rem);
          return xa_typ_chk_loop(
            xa_typ_chk_push_seq(al_tail(args), al_head(res), exp_, al_tail(res)),
            state
          );
        } else if (al_equal(xar_case_k, al_sym("mv-let"))) {
          const auto s1 = al_cons(al_list(al_nth(int64_t{1}, args), env, int64_t{0}), rem);
          const auto nenv = xa_typ_env_shadow(al_head(args), env);
          return xa_typ_chk_loop(xa_typ_chk_push_seq(al_tail(al_tail(args)), nenv, exp_, s1), state);
        } else if (al_equal(xar_case_k, al_sym("lambda"))) {
          if (al_truthy(xa_typ_chk_ret(expr, env, exp_, state))) {
            const auto lh = xa_parse_lambda_hdr(args);
            const auto nenv = xa_typ_env_shadow(al_nth(int64_t{1}, lh), env);
            return xa_typ_chk_loop(xa_typ_chk_push_all0(al_nth(int64_t{4}, lh), nenv, rem), state);
          } else {
            return nullptr;
          }
        } else if (al_equal(xar_case_k, al_sym("if"))) {
          const auto yes = al_if(al_is_pair(args), [&]() { return xa_typ_f64_test_env(al_head(args), true, env, state); }, [&]() { return al_cons(true, env); });
          const auto no = al_if(al_is_pair(args), [&]() { return xa_typ_f64_test_env(al_head(args), nullptr, env, state); }, [&]() { return al_cons(true, env); });
          const auto tenv = [&]() -> AlVal {
            if (al_truthy(yes) && al_is_pair(args)) {
              return xa_typ_pairp_env_loop(al_list(al_head(args)), al_tail(yes), state);
            } else if (al_truthy(yes)) {
              return al_tail(yes);
            } else {
              return env;
            }
          }();
          const auto eenv = [&]() -> AlVal {
            if (al_truthy(no) && al_is_pair(args)) {
              return xa_typ_null_else_env(al_head(args), al_tail(no), state);
            } else if (al_truthy(no)) {
              return al_tail(no);
            } else {
              return env;
            }
          }();
          const auto s1 = [&]() -> AlVal {
            if (al_truthy(no)) {
              return al_cons(al_list(
                al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
                eenv,
                exp_
              ), rem);
            } else {
              return rem;
            }
          }();
          const auto s2 = al_if((al_truthy(yes) && al_is_pair(al_tail(args))), [&]() { return al_cons(al_list(al_nth(int64_t{1}, args), tenv, exp_), s1); }, [&]() { return s1; });
          const auto s3 = al_if(al_is_pair(args), [&]() { return al_cons(al_list(al_head(args), env, int64_t{0}), s2); }, [&]() { return s2; });
          return xa_typ_chk_loop(s3, state);
        } else if (al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or"))) {
          if (al_truthy(xa_typ_chk_ret(expr, env, exp_, state))) {
            return xa_typ_chk_loop(
              xa_typ_chk_short_circuit(args, al_eq(hd, al_sym("and")), env, rem, state),
              state
            );
          } else {
            return nullptr;
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          return xa_typ_chk_loop(xa_typ_chk_cond_cls(args, env, exp_, rem, state, nullptr), state);
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          const auto s1 = al_if(al_is_pair(args), [&]() { return al_cons(al_list(al_head(args), env, int64_t{0}), rem); }, [&]() { return rem; });
          const auto s2 = [&]() -> AlVal {
            if (al_is_pair(al_tail(args))) {
              return xa_typ_chk_case_cls(
                al_tail(args),
                xa_nt_chk_case_mono(
                  al_head(args),
                  al_tail(args),
                  env,
                  state,
                  xa_sym_case_exh_mono(al_head(args), al_tail(args), env, state)
                ),
                env,
                exp_,
                s1
              );
            } else if (al_equal(exp_, int64_t{0})) {
              return s1;
            } else {
              return al_cons(al_list(nullptr, env, exp_), s1);
            }
          }();
          return xa_typ_chk_loop(s2, state);
        } else if (al_equal(xar_case_k, al_sym("error"))) {
          if (al_is_null(xa_sb_has_p("error", env)) &&
            al_is_null(xa_sb_has_p("error", al_nth(int64_t{5}, state)))) {
            return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state);
          } else {
            return xa_typ_chk_call("error", args, expr, env, exp_, rem, state);
          }
        } else {
          const auto hn = al_str(hd);
          if ((al_len(hn) > int64_t{0}) && (al_at_c<0>(hn) == int64_t{95})) {
            if (al_equal(hn, "__xa_vec_lit")) {
              if (al_truthy(xa_typ_chk_ret(expr, env, exp_, state))) {
                return xa_typ_chk_loop(rem, state);
              } else {
                return nullptr;
              }
            } else if (al_equal(hn, "__xa_contract_fail")) {
              return xa_typ_chk_loop(xa_typ_chk_push_all0(args, env, rem), state);
            } else if (al_equal(hn, "__xa_uniq")) {
              if (al_truthy(xa_mty_marker_spec(args))) {
                if (al_truthy(xa_mty_legacy_inner_p(args))) {
                  return xa_typ_chk_loop(al_cons(al_list(al_nth(int64_t{1}, args), env, exp_), rem), state);
                } else {
                  return xa_typ_chk_loop(rem, state);
                }
              } else if (al_truthy(xa_trdyn_mspec(args))) {
                return xa_typ_chk_loop(rem, state);
              } else if (!al_is_null(xa_gtyp_mfld_spec(args))) {
                if (al_truthy(xa_typ_chk_ret(expr, env, exp_, state))) {
                  return xa_typ_chk_loop(rem, state);
                } else {
                  return nullptr;
                }
              } else if (al_is_pair(al_tail(args)) &&
                al_is_pair(al_tail(al_tail(args))) &&
                al_truthy(xa_cc_copy_tag_p(al_nth(int64_t{2}, args)))) {
                return xa_typ_chk_loop(
                  al_cons(al_list(al_nth(int64_t{1}, al_nth(int64_t{2}, args)), env, exp_), rem),
                  state
                );
              } else if (al_is_pair(al_tail(args))) {
                return xa_typ_chk_loop(al_cons(al_list(al_nth(int64_t{1}, args), env, exp_), rem), state);
              } else {
                return xa_typ_chk_loop(rem, state);
              }
            } else if (al_equal(hn, "__xa_setq")) {
              return xa_typ_chk_setq(args, env, exp_, rem, state);
            } else {
              return xa_typ_chk_call(hn, args, expr, env, exp_, rem, state);
            }
          } else {
            return xa_typ_chk_call(hn, args, expr, env, exp_, rem, state);
          }
        }
      }
    }
  }
}

/// Normalizes a gradual base type to the generic unifier's representation (`nil` for any,
/// `"i64"`/`"f64"`/canonical string, or `("?" inner)` for `"opt:..."`).
[[nodiscard]] AlVal xa_gtyp_norm_base(auto t0) {
  if (al_is_null(t0) || al_equal(t0, int64_t{0})) {
    return nullptr;
  } else if (al_equal(t0, int64_t{1})) {
    return "i64";
  } else if (al_is_str(t0)) {
    if (al_equal(t0, "any")) {
      return nullptr;
    } else if (al_equal(t0, "i64") || al_equal(t0, "fixnum")) {
      return "i64";
    } else if (al_equal(t0, "int")) {
      return "int";
    } else if (al_equal(t0, "num") || al_equal(t0, "number")) {
      return "num";
    } else if (al_equal(t0, "float")) {
      return "f64";
    } else if (al_equal(t0, "boolean")) {
      return "bool";
    } else if (al_equal(t0, "string")) {
      return "str";
    } else if (al_equal(t0, "symbol")) {
      return "sym";
    } else if (al_equal(t0, "vector")) {
      return "vec";
    } else if (al_equal(t0, "pvec")) {
      return "pvec";
    } else if (al_equal(t0, "function")) {
      return "fn";
    } else if (al_truthy(xa_typ_is_vecn_p(t0))) {
      const auto vk = xa_typ_vecn_kind(t0);
      const auto vl = xa_typ_vecn_len(t0);
      if ((!al_is_null(vl)) && (!al_truthy(xa_vlin_desc_suffix_p(xa_vecn_desc_suffix(t0))))) {
        return xa_gtyp_mk_vn(
          vk,
          al_if(al_equal(vk, "vec"), [&]() { return nullptr; }, [&]() { return xa_vecn_packed_elem(vk); }),
          vl
        );
      } else {
        return vk;
      }
    } else if (al_truthy(xa_typ_is_tup_p(t0))) {
      return "vec";
    } else if (al_truthy(xa_typ_rec_code_p(t0))) {
      return xa_gtrec_from_code(t0);
    } else if (al_truthy(xa_typ_is_opt_p(t0))) {
      const auto in = xa_typ_opt_inner(t0);
      return xa_gtyp_mk_opt(
        [&]() -> AlVal {
          if (al_equal(in, int64_t{1})) {
            return "i64";
          } else if (al_truthy(xa_typ_rec_code_p(in))) {
            return xa_gtrec_from_code(in);
          } else {
            return in;
          }
        }()
      );
    } else {
      return t0;
    }
  } else if (al_truthy(xa_norm_or_desc_p(t0))) {
    return xa_gtyp_mk_or(xa_gtyp_norm_list(al_tail(t0), nullptr));
  } else if (al_is_pair(t0) &&
    al_eq(al_head(t0), al_sym("opt")) &&
    al_truthy(xa_norm_or_desc_p(al_tail(t0)))) {
    return xa_gtyp_mk_opt(xa_gtyp_mk_or(xa_gtyp_norm_list(al_tail(al_tail(t0)), nullptr)));
  } else {
    return nullptr;
  }
}

/// Static type of an integer literal in the generic checker: a 61-bit fixnum is `i64`; a BigInt inside the
/// signed 64-bit range is `"i64b"` (compatible with `i64`, `int`, and `num`, never with non-numeric types or
/// nominal newtypes); anything wider is the exact `int`.
[[nodiscard]] AlVal xa_gtyp_int_lit_type(auto x) {
  if (al_truthy(xa_fixnum_fits(x))) {
    return "i64";
  } else if ((x >= int64_t{-9223372036854775807LL-1}) && (x <= int64_t{9223372036854775807LL})) {
    return "i64b";
  } else {
    return "int";
  }
}

/// Constructs a normalized nullable generic type `("?" t0)` (or `("?" t0 'inf)` when `inf` is non-nil for
/// inferred branch-join nullability), collapsing `any`, `bool`, `list`, `(list T)`, heterogeneous lists, `nil`, and nested `(? ...)`.
[[nodiscard]] AlVal xa_gtyp_mk_opt_k(auto t0, auto inf) {
  if (al_is_null(t0)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_ea_p(t0))) {
    return al_list("ea");
  } else if (al_truthy(xa_gtyp_ja_p(t0))) {
    return xa_gtyp_mk_ja(al_list(t0, "nil"));
  } else if (al_equal(t0, "__err__")) {
    return "nil";
  } else if (al_equal(t0, "bool") || al_equal(t0, "list") || al_equal(t0, "nil")) {
    return t0;
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
    if (al_truthy(inf) && (!(al_is_null(xa_nth_safe(int64_t{2}, t0))))) {
      return t0;
    } else {
      return al_list("?", al_nth(int64_t{1}, t0));
    }
  } else if (al_is_pair(t0) &&
    (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "h")) &&
    al_equal(al_nth(int64_t{1}, t0), "list")) {
    return t0;
  } else {
    if (al_truthy(inf)) {
      return al_list("?", t0, al_sym("inf"));
    } else {
      return al_list("?", t0);
    }
  }
}

/// Constructs an explicit normalized nullable generic type `("?" t0)`.
[[nodiscard]] AlVal xa_gtyp_mk_opt(auto t0) {
  return xa_gtyp_mk_opt_k(t0, nullptr);
}

/// Tail-recursive structural membership test deduplicating closed-union members.
[[nodiscard]] AlVal xa_gtyp_or_member_p(auto m, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), m)) {
    return true;
  } else {
    return xa_gtyp_or_member_p(m, al_tail(xs));
  }
}

/// Adds one member to a closed-union accumulator `(reversed-members . nullable-flag)`, flattening nested
/// `("or" ...)` and join-synthesized `("ja" ...)`, extracting `"nil"` / `("?" T)` nullability, dropping bottom
/// and duplicates; explicit `("ea")` yields `'ea`, inferred `nil` yields `'any`, and an overflowing `"ja"` yields `'over`.
[[nodiscard]] AlVal xa_gtyp_or_add(auto m, auto acc) {
  if (al_eq(acc, al_sym("ea"))) {
    return acc;
  } else if (al_truthy(xa_gtyp_ea_p(m))) {
    return al_sym("ea");
  } else if (al_eq(acc, al_sym("any"))) {
    return acc;
  } else if (al_is_null(m)) {
    return al_sym("any");
  } else if (al_eq(acc, al_sym("over"))) {
    return acc;
  } else if (al_equal(m, "__err__")) {
    return acc;
  } else if (al_equal(m, "nil")) {
    return al_cons(al_head(acc), true);
  } else if (al_truthy(xa_gtyp_ja_p(m))) {
    if (al_eq(al_nth(int64_t{1}, m), al_sym("over"))) {
      return al_sym("over");
    } else {
      return xa_gtyp_or_add_list(al_nth(int64_t{1}, m), acc);
    }
  } else if (al_is_pair(m) && al_equal(al_head(m), "?")) {
    return xa_gtyp_or_add(al_nth(int64_t{1}, m), al_cons(al_head(acc), true));
  } else if (al_is_pair(m) && al_equal(al_head(m), "or")) {
    return xa_gtyp_or_add_list(al_nth(int64_t{1}, m), acc);
  } else if (al_truthy(xa_gtyp_or_member_p(m, al_head(acc)))) {
    return acc;
  } else {
    return al_cons(al_cons(m, al_head(acc)), al_tail(acc));
  }
}

/// Folds a member list into a closed-union accumulator.
[[nodiscard]] AlVal xa_gtyp_or_add_list(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_gtyp_or_add_list(al_tail(ms), xa_gtyp_or_add(al_head(ms), acc));
  }
}

/// Finalizes canonicalized union members into `T`, `("or" ms)` (or `("or" ms 'inf)` when `inf` is non-nil),
/// or their nullable `("?" ...)` wrapper.
[[nodiscard]] AlVal xa_gtyp_mk_or_fin_k(auto rs, auto optp, auto inf) {
  if (al_is_null(rs)) {
    if (al_truthy(optp)) {
      return "nil";
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_tail(rs))) {
    if (al_truthy(optp)) {
      return xa_gtyp_mk_opt(al_head(rs));
    } else {
      return al_head(rs);
    }
  } else {
    const auto u = al_if(al_truthy(inf), [&]() { return al_list("or", rs, al_sym("inf")); }, [&]() { return al_list("or", rs); });
    if (al_truthy(optp)) {
      return xa_gtyp_mk_opt(u);
    } else {
      return u;
    }
  }
}

/// Finalizes canonicalized declared union members into `T`, `("or" ms)`, or their nullable `("?" ...)` wrapper.
[[nodiscard]] AlVal xa_gtyp_mk_or_fin(auto rs, auto optp) {
  return xa_gtyp_mk_or_fin_k(rs, optp, nullptr);
}

/// Maximum member count of one canonical closed union; it bounds the member-by-member search the unifier
/// runs for union subtyping.
[[nodiscard]] AlVal xa_gtyp_or_lim() {
  return int64_t{32};
}

/// Raises the closed-union member-budget diagnostic, naming the enclosing function when `subst` records `" ?fn"`.
[[nodiscard]] AlVal xa_gtyp_or_budget_err(auto subst) {
  const auto fn = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?fn"); });
  throw std::runtime_error(al_str(al_if(al_is_str(fn), [&]() { return al_cat("Type error in ", al_cat(fn, ": closed union exceeds the member type budget")); }, [&]() { return "Type error: closed union exceeds the member type budget"; })));
}

/// Constructs the canonical closed-union type of `ms` under `subst`, carrying optional `'inf` provenance and naming
/// the enclosing function on member-budget overflow.
[[nodiscard]] AlVal xa_gtyp_mk_or_k_in(auto ms, auto inf, auto subst) {
  const auto acc = xa_gtyp_or_add_list(ms, al_cons(nullptr, nullptr));
  if (al_eq(acc, al_sym("ea"))) {
    return al_list("ea");
  } else if (al_eq(acc, al_sym("any"))) {
    return nullptr;
  } else if (al_eq(acc, al_sym("over"))) {
    return xa_gtyp_or_budget_err(subst);
  } else {
    const auto rs = al_reverse(al_head(acc));
    if (xa_list_len(rs) > xa_gtyp_or_lim()) {
      return xa_gtyp_or_budget_err(subst);
    } else {
      return xa_gtyp_mk_or_fin_k(rs, al_tail(acc), inf);
    }
  }
}

/// Constructs the canonical closed-union type of `ms` under `subst` (naming the enclosing function on budget overflow).
[[nodiscard]] AlVal xa_gtyp_mk_or_in(auto ms, auto subst) {
  return xa_gtyp_mk_or_k_in(ms, nullptr, subst);
}

/// Constructs the canonical closed-union type of `ms`, carrying the optional `'inf` provenance marker when
/// `inf` is non-nil (for inferred branch joins and narrowed symbol unions).
[[nodiscard]] AlVal xa_gtyp_mk_or_k(auto ms, auto inf) {
  return xa_gtyp_mk_or_k_in(ms, inf, nullptr);
}

/// Constructs the canonical closed-union type of `ms`: flattened, deduplicated, `any`-absorbing, with
/// `"nil"` members hoisted into a surrounding `("?" ...)`.
[[nodiscard]] AlVal xa_gtyp_mk_or(auto ms) {
  return xa_gtyp_mk_or_k_in(ms, nullptr, nullptr);
}

/// Tests whether `nil` is a value of some member of a closed union (`"nil"`, `"bool"`, a `list` of any
/// shape, or a nullable `(? T)` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
[[nodiscard]] AlVal xa_gtyp_or_nil_ok_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_head(ms), "nil") ||
    al_equal(al_head(ms), "bool") ||
    al_equal(al_head(ms), "list") ||
    (al_is_pair(al_head(ms)) && al_equal(al_head(al_head(ms)), "?")) ||
    (al_is_pair(al_head(ms)) &&
      (al_equal(al_head(al_head(ms)), "g") || al_equal(al_head(al_head(ms)), "h")) &&
      al_equal(al_nth(int64_t{1}, al_head(ms)), "list"))) {
    return true;
  } else {
    return xa_gtyp_or_nil_ok_p(al_tail(ms));
  }
}

/// Tests whether any member of a closed union is statically known not to be a vector-like value (including an
/// unrefined or non-vec rigid `("tp" ...)` parameter), so an un-narrowed union never reaches `vec-ref` / `vec-set`.
[[nodiscard]] AlVal xa_gtyp_or_non_vec_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_equal(al_head(al_head(ms)), "tp") &&
    (!al_truthy(xa_gtyp_vec_tp_p(al_head(ms)))) &&
    (!(al_is_str(xa_gtyp_tp_ref_kind(al_head(ms))) &&
      al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(al_head(ms))))))) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = xa_gtyp_member_kind(al_head(ms));
    return ((!al_is_null(k)) && al_is_null(xa_str_in(k, "vec", "tuple", "struct")));
  }())) {
    return true;
  } else {
    return xa_gtyp_or_non_vec_p(al_tail(ms));
  }
}

/// Tests whether a dereferenced type term carries no length or index at all (`pid`, `future`, `strbuf`, a function
/// value), so `len` / `vec-len` / `at` never silently report `i64` for a value that traps at runtime.
[[nodiscard]] AlVal xa_gtyp_no_len_p(auto t0) {
  return al_or(
    al_equal(t0, "pid"),
    [&]() -> AlVal {
      return al_or(
        al_equal(t0, "future"),
        [&]() -> AlVal {
          return al_or(
            al_equal(t0, "strbuf"),
            [&]() -> AlVal {
              return al_or(
                (al_is_pair(t0) && al_equal(al_head(t0), "fn")),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(t0),
                    [&]() -> AlVal {
                      return al_and(
                        (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")),
                        [&]() -> AlVal {
                          return xa_str_in(al_nth(int64_t{1}, t0), "pid", "future");
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Tests whether any member of a closed union carries no length or index, so an un-narrowed union never
/// reaches `len` / `at`.
[[nodiscard]] AlVal xa_gtyp_or_non_len_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = xa_gtyp_member_kind(al_head(ms));
    return ((!al_is_null(k)) &&
      al_is_null(xa_str_in(
        k,
        "str",
        "vec",
        "tuple",
        "struct",
        "map",
        "pvec",
        "list",
        "pair",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "nil"
      )));
  }())) {
    return true;
  } else {
    return xa_gtyp_or_non_len_p(al_tail(ms));
  }
}

/// Tests whether any member of a closed union is a value the runtime `at` never indexes: besides the members
/// `xa-gtyp-or-non-len-p` rejects, a map (`at` traps; use `get`) or a persistent vector (use `pvec-ref`).
[[nodiscard]] AlVal xa_gtyp_or_non_idx_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_equal(al_head(al_head(ms)), "tp") &&
    (!(al_truthy(xa_str_in(
      xa_gtyp_tp_ref_kind(al_head(ms)),
      "vec",
      "str",
      "pair",
      "nil",
      "slice",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    )))) &&
    (!(al_is_str(xa_gtyp_tp_ref_kind(al_head(ms))) &&
      al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(al_head(ms))))))) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto k = xa_gtyp_member_kind(al_head(ms));
    return ((!al_is_null(k)) &&
      al_is_null(xa_str_in(
        k,
        "str",
        "vec",
        "tuple",
        "struct",
        "list",
        "pair",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "nil"
      )));
  }())) {
    return true;
  } else {
    return xa_gtyp_or_non_idx_p(al_tail(ms));
  }
}

/// Recognizes the canonical closed-union generic type term `("or" (m1 m2 ...))`.
[[nodiscard]] AlVal xa_gtyp_or_p(auto tp) {
  return (al_is_pair(tp) && al_equal(al_head(tp), "or") && al_is_pair(al_nth(int64_t{1}, tp)));
}

/// Constructs a 3-elem `("fn" ps r)` when effect is unconstrained (`nil`) or a 4-elem `("fn" ps r eff)` otherwise.
[[nodiscard]] AlVal xa_gtyp_mk_fn(auto fps, auto fret, auto eff) {
  if (al_is_null(eff)) {
    return al_list("fn", fps, fret);
  } else {
    return al_list("fn", fps, fret, eff);
  }
}

/// Returns the optional 4th effect slot `("eff" mask evars)` of a function type term, or `nil` if unconstrained.
[[nodiscard]] AlVal xa_gtyp_fn_eff(auto ft) {
  if (al_is_pair(ft) && al_equal(al_head(ft), "fn")) {
    return xa_nth_safe(int64_t{3}, ft);
  } else {
    return nullptr;
  }
}

/// Formats a parsed effect `("eff" mask evars)` into readable surface syntax (`()`, `!io`, `!e`, `(!io !e)`).
[[nodiscard]] AlVal xa_gtyp_fmt_eff_items(auto cs, auto evs, auto acc) {
  if (!al_is_null(cs)) {
    return xa_gtyp_fmt_eff_items(al_tail(cs), evs, al_cons(al_cat("!", al_head(cs)), acc));
  } else if (!al_is_null(evs)) {
    const auto ev = al_head(evs);
    return xa_gtyp_fmt_eff_items(
      nullptr,
      al_tail(evs),
      al_cons(al_if(al_is_str(ev), [&]() { return al_cat("!", ev); }, [&]() { return "!e?"; }), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// Joins a non-empty list of formatted effect tokens with spaces inside parentheses.
[[nodiscard]] AlVal xa_gtyp_fmt_eff_join(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_cat(acc, ")");
  } else {
    const auto sep = (al_equal(al_len(acc), int64_t{1}) ? "" : " ");
    return xa_gtyp_fmt_eff_join(al_tail(xs), al_cat(acc, al_cat(sep, al_head(xs))));
  }
}

/// Pretty-prints an effect term `("eff" mask evars)` for type and capability diagnostics (formatting `nil` as `"dynamic"`).
[[nodiscard]] AlVal xa_gtyp_fmt_eff(auto eff) {
  if (al_is_null(eff)) {
    return "dynamic";
  } else {
    const auto mask = al_nth(int64_t{1}, eff);
    const auto evs = al_nth(int64_t{2}, eff);
    const auto cs = al_if(al_equal(mask, int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_mask_to_caps(mask); });
    const auto items = xa_gtyp_fmt_eff_items(cs, evs, nullptr);
    if (al_is_null(items)) {
      return "()";
    } else if (al_is_null(al_tail(items))) {
      return al_head(items);
    } else {
      return xa_gtyp_fmt_eff_join(items, "(");
    }
  }
}

/// Generic-unifier term of an effect used as a type argument: a concrete capability (or `!pure`) becomes a
/// closed `("eff" mask ())`, and an effect variable resolves through `tmap` so an instantiated
/// effect-parameterized type substitutes the effect its use site supplied, else it stays rigid.
[[nodiscard]] AlVal xa_gtyp_eff_term(auto x, auto tmap) {
  if (al_truthy(xa_eff_list_targ_p(x))) {
    const auto eff = xa_parse_fn_type_eff(x, nullptr, nullptr);
    [[maybe_unused]] const auto _chk = xa_gtyp_chk_eff_var_names(al_nth(int64_t{2}, eff));
    return xa_gtyp_subst_eff(eff, tmap);
  } else {
    const auto nm = xa_eff_token_name(x);
    if (al_eq(nm, al_sym("cap"))) {
      return xa_parse_fn_type_eff(x, nullptr, nullptr);
    } else {
      const auto hit = xa_avl_get(al_cat("!", nm), tmap);
      if ((!al_is_null(hit)) && al_is_pair(al_tail(hit)) && al_equal(al_head(al_tail(hit)), "eff")) {
        return al_tail(hit);
      } else {
        return al_list("eff", int64_t{0}, al_list(nm));
      }
    }
  }
}

/// Tests whether an effect variable token (string or `("euv" id)`) already appears in `xs`.
[[nodiscard]] AlVal xa_gtyp_eff_var_mem_p(auto v, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(v, al_head(xs))) {
    return true;
  } else {
    return xa_gtyp_eff_var_mem_p(v, al_tail(xs));
  }
}

/// Prepends each effect variable of `xs` not already present in `acc`, keeping substituted effect sets duplicate-free.
[[nodiscard]] AlVal xa_gtyp_eff_add_uniq(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_truthy(xa_gtyp_eff_var_mem_p(al_head(xs), acc))) {
    return xa_gtyp_eff_add_uniq(al_tail(xs), acc);
  } else {
    return xa_gtyp_eff_add_uniq(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Substitutes effect parameters bound in `tmap` into a parsed `("eff" mask evars)` term, so a field such as
/// `(fn (A) R !e)` of `(Router !io)` is read back with `!io` instead of the formal `!e`.
[[nodiscard]] AlVal xa_gtyp_subst_eff(auto eff, auto tmap) {
  if (al_is_null(eff) || al_is_null(tmap) || al_is_null(al_nth(int64_t{2}, eff))) {
    return eff;
  } else {
    return xa_gtyp_subst_eff_loop(al_nth(int64_t{2}, eff), tmap, al_nth(int64_t{1}, eff), nullptr);
  }
}

/// Tail-recursive worker of `xa-gtyp-subst-eff` folding each formal effect variable into the substituted
/// capability mask and deduplicated residual effect-variable list.
[[nodiscard]] AlVal xa_gtyp_subst_eff_loop(auto evs, auto tmap, auto mask, auto acc) {
  if (al_is_null(evs)) {
    return al_list("eff", mask, al_reverse(acc));
  } else {
    const auto ev = al_head(evs);
    const auto hit = al_if(al_is_str(ev), [&]() { return xa_avl_get(al_cat("!", ev), tmap); }, [&]() { return nullptr; });
    if ((!al_is_null(hit)) && al_is_pair(al_tail(hit)) && al_equal(al_head(al_tail(hit)), "eff")) {
      return xa_gtyp_subst_eff_loop(
        al_tail(evs),
        tmap,
        (mask | al_nth(int64_t{1}, al_tail(hit))),
        xa_gtyp_eff_add_uniq(al_nth(int64_t{2}, al_tail(hit)), acc)
      );
    } else {
      return xa_gtyp_subst_eff_loop(
        al_tail(evs),
        tmap,
        mask,
        al_if(al_truthy(xa_gtyp_eff_var_mem_p(ev, acc)), [&]() { return acc; }, [&]() { return al_cons(ev, acc); })
      );
    }
  }
}

/// Rejects `!unique` and any other reserved word used as an effect VARIABLE. `!unique` reads as a
/// uniqueness annotation everywhere else in the surface syntax, so binding it as an effect parameter
/// would make `(Bad !unique)` mean two different things in two different passes.
[[nodiscard]] AlVal xa_gtyp_chk_eff_var_name(auto nm) {
  if (al_equal(nm, "unique")) {
    throw std::runtime_error(al_str("Type error: !unique is not a valid effect variable"));
  } else {
    return true;
  }
}

/// Validates every effect variable name in an effect-list type argument against `xa-gtyp-chk-eff-var-name`.
[[nodiscard]] AlVal xa_gtyp_chk_eff_var_names(auto evs) {
  if (al_is_null(evs)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_chk_eff_var_name(al_head(evs));
    return xa_gtyp_chk_eff_var_names(al_tail(evs));
  }
}

/// Raises the kind mismatch between a declared type parameter and the argument written at a use site:
/// an effect parameter (`!e`) demands an effect argument (`!io`, `!pure`, `!e2`) and a type parameter
/// demands a type, because the two live in different kinds and are substituted by different machinery.
[[nodiscard]] AlVal xa_gtyp_kind_err(auto hs, auto param, auto arg, auto want_eff) {
  throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat((al_truthy(want_eff) ? " expects an effect argument for " : " expects a type argument for "), al_cat(param, al_cat(", got ", al_str(arg))))))));
}

/// Checks every written type argument of a parameterized nominal type against its declared parameter's
/// kind. `params` keeps declaration order with effect parameters marked by their `!` prefix; a `nil`
/// `params` (a builtin container, or a type whose header is not recorded) admits no effect argument at all.
[[nodiscard]] AlVal xa_gtyp_chk_targ_kinds(auto hs, auto params, auto args) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto p = al_if(al_is_pair(params), [&]() { return al_head(params); }, [&]() { return nullptr; });
    const auto pstr = al_if(al_is_str(p), [&]() { return p; }, [&]() { return ""; });
    const auto want_eff = ((al_len(pstr) > int64_t{0}) && al_equal(al_at_c<0>(pstr), int64_t{33}));
    const auto got = al_if(al_truthy(xa_eff_list_targ_p(al_head(args))), [&]() { return al_sym("cap"); }, [&]() { return xa_eff_token_name(al_head(args)); });
    if (al_truthy(want_eff) && al_is_null(got)) {
      return xa_gtyp_kind_err(hs, pstr, al_head(args), true);
    } else if (al_is_null(want_eff) && (!al_is_null(got))) {
      return xa_gtyp_kind_err(
        hs,
        al_if(al_equal(pstr, ""), [&]() { return "this position"; }, [&]() { return pstr; }),
        al_head(args),
        nullptr
      );
    } else {
      return xa_gtyp_chk_targ_kinds(
        hs,
        al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; }),
        al_tail(args)
      );
    }
  }
}

/// Primitive or declared type a bare type symbol names in the generic pass. A `num` or `number` the program
/// declares a struct, ADT or alias for resolves to that declaration; every other name keeps `xa-norm-sym-type`.
[[nodiscard]] AlVal xa_gtyp_sym_type(auto low, auto st0) {
  if (!(al_is_null(xa_nt_code_of_raw(al_sym(low), st0)))) {
    return xa_nt_norm_code(al_sym(low), st0);
  } else if (al_truthy(xa_num_prim_name_p(low)) && al_truthy(xa_tdecl_any_p(low, st0))) {
    return al_cat("struct:", low);
  } else {
    return xa_norm_sym_type(low);
  }
}

/// Explicit-stack evaluator instantiating a raw surface type expression into a generic-unifier term (`"tp"`,
/// `"uv"`, `"g"`, `"?"`, `"values"`, `"fn"`, or base string). A bare name resolves to its `tmap` binding, else
/// to a declared nullary type, else to an implicit module-wide type parameter, else to a builtin or struct name; in
/// a type argument slot its generic type uses as a vector length or row, a shadowed implicit parameter stays itself.
[[nodiscard]] AlVal xa_gtyp_raw_eval(auto rawt, auto tmap, auto st0, auto kstk) {
  if (al_is_null(rawt) || al_equal(rawt, int64_t{0})) {
    return xa_gtyp_raw_cont(nullptr, tmap, st0, kstk);
  } else if (al_equal(rawt, int64_t{1})) {
    return xa_gtyp_raw_cont("i64", tmap, st0, kstk);
  } else if (!al_is_null(xa_eff_token_name(rawt))) {
    [[maybe_unused]] const auto _evn = xa_gtyp_chk_eff_var_name(xa_eff_token_name(rawt));
    return xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk);
  } else if (al_truthy(xa_eff_list_targ_p(rawt))) {
    return xa_gtyp_raw_cont(xa_gtyp_eff_term(rawt, tmap), tmap, st0, kstk);
  } else if (!al_is_null(xa_vecn_parse(rawt))) {
    const auto pr = xa_vecn_parse(rawt);
    const auto vn = xa_vecn_raw_len(pr, rawt, tmap, st0);
    const auto vk = al_nth(int64_t{0}, pr);
    if (al_equal(vk, "vec")) {
      return xa_gtyp_raw_eval(
        al_nth(int64_t{1}, pr),
        tmap,
        st0,
        al_cons(al_list(int64_t{10}, vk, vn), kstk)
      );
    } else {
      return xa_gtyp_raw_cont(xa_gtyp_mk_vn(vk, xa_vecn_packed_elem(vk), vn), tmap, st0, kstk);
    }
  } else if (al_truthy(xa_nt_ntu_p(rawt)) || al_truthy(xa_nt_ntb_p(rawt))) {
    return xa_gtyp_raw_eval(al_nth(int64_t{1}, rawt), tmap, st0, kstk);
  } else if (al_truthy(xa_bor_type_p(rawt))) {
    return xa_gtyp_raw_eval(xa_bor_erase(rawt), tmap, st0, kstk);
  } else if (al_truthy(xa_rec_type_p(rawt))) {
    return xa_gtrec_raw_start(rawt, tmap, st0, kstk);
  } else if (al_truthy(xa_type_is_unique_p(rawt))) {
    const auto ubase = xa_type_unique_base(rawt);
    if (al_is_pair(rawt) && al_is_pair(al_tail(rawt))) {
      const auto args = al_tail(rawt);
      return xa_gtyp_raw_eval(
        al_head(args),
        tmap,
        st0,
        al_cons(al_list(int64_t{0}, ubase, nullptr, al_tail(args)), kstk)
      );
    } else {
      return xa_gtyp_raw_cont(xa_gtyp_norm_base(ubase), tmap, st0, kstk);
    }
  } else if (al_is_str(rawt)) {
    return xa_gtyp_raw_cont(
      al_if(al_equal(rawt, "any"), [&]() { return al_list("ea"); }, [&]() { return xa_gtyp_norm_base(rawt); }),
      tmap,
      st0,
      kstk
    );
  } else if (al_is_sym(rawt)) {
    const auto low = al_string_downcase(al_str(rawt));
    const auto thit = xa_avl_get(low, tmap);
    if (!al_is_null(thit)) {
      return xa_gtyp_raw_cont(al_tail(thit), tmap, st0, kstk);
    } else if (al_equal(low, "any")) {
      return xa_gtyp_raw_cont(al_list("ea"), tmap, st0, kstk);
    } else {
      const auto alltp = xa_sb_get_val(" ?all_tparams", st0);
      if (al_is_null(xa_sb_has_p(low, alltp))) {
        return xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk);
      } else if (al_is_null(xa_tparam_shadowed_p(low, st0, true))) {
        return xa_gtyp_raw_cont(al_list("tp", low), tmap, st0, kstk);
      } else if (al_truthy(xa_gtyp_lr_slot_p(kstk, st0))) {
        return xa_gtyp_raw_cont(xa_gtyp_lr_term(low, tmap), tmap, st0, kstk);
      } else {
        return xa_gtyp_raw_cont(xa_gtyp_norm_base(xa_gtyp_sym_type(low, st0)), tmap, st0, kstk);
      }
    }
  } else if (al_is_pair(rawt) && al_is_sym(al_head(rawt))) {
    const auto hs = al_string_downcase(al_str(al_head(rawt)));
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", hs), st0);
    if ((!al_is_null(tm)) && (al_nth(int64_t{0}, tm) > int64_t{0})) {
      const auto args = al_tail(rawt);
      if (al_is_null(args)) {
        return xa_gtyp_raw_cont(al_cat("struct:", hs), tmap, st0, kstk);
      } else {
        [[maybe_unused]] const auto _kc = xa_gtyp_chk_targ_kinds(hs, al_nth(int64_t{1}, tm), args);
        return xa_gtyp_raw_eval(
          al_head(args),
          tmap,
          st0,
          al_cons(al_list(int64_t{0}, hs, nullptr, al_tail(args)), kstk)
        );
      }
    } else if (al_equal(hs, "vec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "pvec") ||
      al_equal(hs, "map") ||
      al_equal(hs, "pair") ||
      al_equal(hs, "tuple") ||
      al_equal(hs, "pid") ||
      al_equal(hs, "future")) {
      const auto args = al_tail(rawt);
      if (al_is_null(args)) {
        return xa_gtyp_raw_cont(hs, tmap, st0, kstk);
      } else {
        [[maybe_unused]] const auto _kc = xa_gtyp_chk_targ_kinds(hs, nullptr, args);
        return xa_gtyp_raw_eval(
          al_head(args),
          tmap,
          st0,
          al_cons(al_list(int64_t{0}, hs, nullptr, al_tail(args)), kstk)
        );
      }
    } else if (al_equal(hs, "or")) {
      const auto args = xa_or_nil_members_as_type(al_tail(rawt), nullptr);
      if (al_is_null(args)) {
        return xa_gtyp_raw_cont(nullptr, tmap, st0, kstk);
      } else if (al_is_null(al_tail(args))) {
        return xa_gtyp_raw_eval(al_head(args), tmap, st0, kstk);
      } else {
        return xa_gtyp_raw_eval(
          al_head(args),
          tmap,
          st0,
          al_cons(al_list(int64_t{5}, nullptr, al_tail(args)), kstk)
        );
      }
    } else if (al_truthy(xa_sym_type_quote_p(rawt))) {
      return xa_gtyp_raw_cont(xa_sym_type_quote_norm(rawt), tmap, st0, kstk);
    } else if (al_equal(hs, "?")) {
      if (al_is_pair(al_tail(rawt))) {
        return xa_gtyp_raw_eval(
          al_nth(int64_t{1}, rawt),
          tmap,
          st0,
          al_cons(al_list(int64_t{4}), kstk)
        );
      } else {
        return xa_gtyp_raw_cont(nullptr, tmap, st0, kstk);
      }
    } else if (al_equal(hs, "fn")) {
      const auto args = al_tail(rawt);
      const auto alen = xa_list_len(args);
      if ((al_equal(alen, int64_t{2}) || al_equal(alen, int64_t{3})) &&
        al_truthy(xa_proper_list_p(al_head(args)))) {
        const auto fps = al_head(args);
        const auto fret = al_nth(int64_t{1}, args);
        const auto feff = [&]() -> AlVal {
          if (al_equal(alen, int64_t{3})) {
            return xa_gtyp_subst_eff(
              xa_parse_fn_type_eff(al_nth(int64_t{2}, args), nullptr, nullptr),
              tmap
            );
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(fps)) {
          return xa_gtyp_raw_eval(fret, tmap, st0, al_cons(al_list(int64_t{2}, nullptr, feff), kstk));
        } else {
          return xa_gtyp_raw_eval(
            al_head(fps),
            tmap,
            st0,
            al_cons(al_list(int64_t{1}, nullptr, al_tail(fps), fret, feff), kstk)
          );
        }
      } else {
        return xa_gtyp_raw_cont("fn", tmap, st0, kstk);
      }
    } else if (al_equal(hs, "values")) {
      const auto args = al_tail(rawt);
      if (al_is_null(args)) {
        return xa_gtyp_raw_cont(nullptr, tmap, st0, kstk);
      } else if (al_is_null(al_tail(args))) {
        return xa_gtyp_raw_eval(al_head(args), tmap, st0, kstk);
      } else {
        return xa_gtyp_raw_eval(
          al_head(args),
          tmap,
          st0,
          al_cons(al_list(int64_t{3}, nullptr, al_tail(args)), kstk)
        );
      }
    } else if (al_equal(hs, "struct") && al_is_pair(al_tail(rawt)) && al_is_sym(al_nth(int64_t{1}, rawt))) {
      return xa_gtyp_raw_cont(
        al_cat("struct:", al_string_downcase(al_str(al_nth(int64_t{1}, rawt)))),
        tmap,
        st0,
        kstk
      );
    } else {
      const auto args = al_tail(rawt);
      if (al_is_null(args)) {
        return xa_gtyp_raw_cont(al_cat("struct:", hs), tmap, st0, kstk);
      } else {
        return xa_gtyp_raw_eval(
          al_head(args),
          tmap,
          st0,
          al_cons(al_list(int64_t{0}, hs, nullptr, al_tail(args)), kstk)
        );
      }
    }
  } else {
    return xa_gtyp_raw_cont(nullptr, tmap, st0, kstk);
  }
}

/// Continuation step of `xa-gtyp-raw-eval` assembling `("g" ...)`, `("fn" ...)`, `("values" ...)`, and `("?" ...)` terms.
[[nodiscard]] AlVal xa_gtyp_raw_cont(auto val, auto tmap, auto st0, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_raw_cont(
          al_list("g", al_nth(int64_t{1}, fr), al_reverse(ndone)),
          tmap,
          st0,
          rem
        );
      } else {
        return xa_gtyp_raw_eval(
          al_head(todo),
          tmap,
          st0,
          al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, fr), ndone, al_tail(todo)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_raw_eval(
          al_nth(int64_t{3}, fr),
          tmap,
          st0,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_gtyp_raw_eval(
          al_head(todo),
          tmap,
          st0,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_raw_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        tmap,
        st0,
        rem
      );
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_raw_cont(al_list("values", al_reverse(ndone), true), tmap, st0, rem);
      } else {
        return xa_gtyp_raw_eval(
          al_head(todo),
          tmap,
          st0,
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_raw_cont(xa_gtyp_mk_or(al_reverse(ndone)), tmap, st0, rem);
      } else {
        return xa_gtyp_raw_eval(
          al_head(todo),
          tmap,
          st0,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo)), rem)
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_raw_cont(
        xa_gtyp_mk_vn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        tmap,
        st0,
        rem
      );
    } else if (al_equal(kind, int64_t{11})) {
      return xa_gtrec_raw_cont(val, tmap, st0, fr, rem);
    } else {
      return xa_gtyp_raw_cont(xa_gtyp_mk_opt(val), tmap, st0, rem);
    }
  }
}

/// Builds a rigid skolem substitution map (`tp -> ("tp" tp)`) for checking a generic function's own body.
[[nodiscard]] AlVal xa_gtyp_skolem_tmap(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    return xa_gtyp_skolem_tmap(
      al_tail(tps),
      xa_avl_put(al_head(tps), al_list("tp", al_head(tps)), acc)
    );
  }
}

/// Rigid map of the plain (non-effect) parameters of type metadata `tm` (` ?typmeta:<n>`) for reading the raw field
/// types of an instance whose arguments are unknown: each stays the declaration's own parameter even where a declared
/// nullary type shares its name. Nil for a non-generic declaration.
[[nodiscard]] AlVal xa_gtyp_tm_own_tmap(auto tm) {
  const auto tps = al_if((al_is_null(tm) || al_is_null(al_is_pair(al_nth(int64_t{1}, tm)))), [&]() { return nullptr; }, [&]() { return xa_nt_plain_tps(al_nth(int64_t{1}, tm), nullptr); });
  if (al_is_null(tps)) {
    return nullptr;
  } else {
    return xa_gtyp_skolem_tmap(tps, nullptr);
  }
}

/// Instantiates a list of raw surface type expressions under a type-parameter substitution map `tmap`.
[[nodiscard]] AlVal xa_gtyp_raw_list(auto xs, auto tmap, auto st0, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_raw_list(
      al_tail(xs),
      tmap,
      st0,
      al_cons(xa_gtyp_raw_eval(al_head(xs), tmap, st0, nullptr), acc)
    );
  }
}

/// Zips formal generic type-parameter names with concrete type arguments into an AVL substitution map.
[[nodiscard]] AlVal xa_gtyp_bind_tmap(auto tps, auto targs, auto tmap) {
  if (al_is_null(tps) || al_is_null(targs)) {
    return tmap;
  } else {
    return xa_gtyp_bind_tmap(
      al_tail(tps),
      al_tail(targs),
      xa_avl_put(al_head(tps), al_head(targs), tmap)
    );
  }
}

/// Allocates fresh unification variables `("uv" id)` for every generic type parameter referenced in a signature.
/// With the module's `st0` (an implicit module-wide parameter set), a name a declared nullary type shadows stays
/// that type in a type-name position (`xa-tparam-shadowed-p`), but a vector length or record row variable spelled
/// with it is still the implicit parameter and gets its variable under `xa-gtyp-lr-key`; `stk` is then the signature
/// `(rawps rawret)`. A nil `st0` marks `alltp` as the signature's own header scope.
[[nodiscard]] AlVal xa_gtyp_fresh_tmap_loop(auto stk, auto alltp, auto tmap, auto gid, auto st0) {
  return xa_gtyp_fresh_tmap_walk(stk, alltp, tmap, gid, st0, stk, nullptr);
}

/// Worker of `xa-gtyp-fresh-tmap-loop`: `shd` collects the shadowed names met in `sig`, which then binds those it uses
/// as lengths or rows (`xa-gtyp-fresh-lr-loop`).
[[nodiscard]] AlVal xa_gtyp_fresh_tmap_walk(auto stk, auto alltp, auto tmap, auto gid, auto st0, auto sig, auto shd) {
  if (al_is_null(alltp) || al_is_null(stk)) {
    if (al_is_null(shd)) {
      return al_cons(tmap, gid);
    } else {
      return xa_gtyp_fresh_lr_loop(xa_gtyp_lr_roots(sig), shd, tmap, gid, st0);
    }
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto low = al_string_downcase(al_str(x));
      if (al_is_null(xa_sb_has_p(low, alltp)) || (!(al_is_null(xa_sb_has_p(low, tmap))))) {
        return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd);
      } else if (al_is_null(st0) || al_is_null(xa_tparam_shadowed_p(low, st0, true))) {
        return xa_gtyp_fresh_tmap_walk(
          rem,
          alltp,
          xa_avl_put(low, al_list("uv", gid), tmap),
          (gid + int64_t{1}),
          st0,
          sig,
          shd
        );
      } else {
        return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, xa_avl_put(low, true, shd));
      }
    } else if (al_is_pair(x)) {
      return xa_gtyp_fresh_tmap_walk(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        alltp,
        tmap,
        gid,
        st0,
        sig,
        shd
      );
    } else {
      return xa_gtyp_fresh_tmap_walk(rem, alltp, tmap, gid, st0, sig, shd);
    }
  }
}

/// `tmap` key of an implicit parameter used as a vector length or record row variable while a declared nullary type
/// of the same name shadows it in type-name positions, so the two meanings of one spelling never share an entry.
[[nodiscard]] AlVal xa_gtyp_lr_key(auto nm) {
  return al_cat(" ?lr:", nm);
}

/// Name a `tmap` key spells: the parameter inside an `xa-gtyp-lr-key`, else the key itself.
[[nodiscard]] AlVal xa_gtyp_lr_plain(auto k) {
  if (al_is_str(k) && (al_len(k) > int64_t{5}) && al_string_eq_at(k, int64_t{0}, " ?lr:")) {
    return al_sub(k, int64_t{5}, al_len(k));
  } else {
    return k;
  }
}

/// Binding `(t . term)` of length or row variable `nm` in `tmap`: its own entry (a header parameter, or an implicit
/// one no declared type shadows), else its `xa-gtyp-lr-key` entry, else nil.
[[nodiscard]] AlVal xa_gtyp_lr_get(auto nm, auto tmap) {
  const auto hit = xa_avl_get(nm, tmap);
  if ((!al_is_null(hit)) || al_is_null(tmap) || al_is_null(al_is_str(nm))) {
    return hit;
  } else {
    return xa_avl_get(xa_gtyp_lr_key(nm), tmap);
  }
}

/// `xa-gtyp-lr-plain` of every key in `ks`, in order.
[[nodiscard]] AlVal xa_gtyp_lr_plain_list(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_lr_plain_list(al_tail(ks), al_cons(xa_gtyp_lr_plain(al_head(ks)), acc));
  }
}

/// Role-scan worklist (`xa-vecn-roles-push`) of a signature `(rawps rawret)`: each parameter type, then the result.
[[nodiscard]] AlVal xa_gtyp_lr_roots(auto sig) {
  return xa_vecn_roles_push_args(
    al_head(sig),
    al_if(al_is_pair(al_tail(sig)), [&]() { return al_list(al_cons(al_nth(int64_t{1}, sig), nullptr)); }, [&]() { return nullptr; })
  );
}

/// Gives each name of `shd` that the role-scan worklist `stk` meets as a vector length or a record row variable a
/// fresh variable under its `xa-gtyp-lr-key`. Returns `(tmap . gid)`.
[[nodiscard]] AlVal xa_gtyp_fresh_lr_loop(auto stk, auto shd, auto tmap, auto gid, auto st0) {
  if (al_is_null(stk)) {
    return al_cons(tmap, gid);
  } else {
    const auto it = al_head(stk);
    const auto typ = al_head(it);
    const auto rem = al_tail(stk);
    if ((!al_is_null(al_tail(it))) && al_is_sym(typ) && (!al_is_null(typ))) {
      const auto low = al_string_downcase(al_str(typ));
      const auto k = xa_gtyp_lr_key(low);
      if ((!(al_is_null(xa_sb_has_p(low, shd)))) && al_is_null(xa_sb_has_p(k, tmap))) {
        return xa_gtyp_fresh_lr_loop(
          rem,
          shd,
          xa_avl_put(k, al_list("uv", gid), tmap),
          (gid + int64_t{1}),
          st0
        );
      } else {
        return xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0);
      }
    } else if (al_is_pair(typ) && al_truthy(xa_proper_list_p(typ))) {
      return xa_gtyp_fresh_lr_loop(xa_gtyp_lr_push(typ, rem, st0), shd, tmap, gid, st0);
    } else {
      return xa_gtyp_fresh_lr_loop(rem, shd, tmap, gid, st0);
    }
  }
}

/// `xa-vecn-roles-push` of `typ`, except that each argument of a generic declared type application is pushed in the
/// role its parameter has inside that declaration (`xa-gtyp-tparam-role`).
[[nodiscard]] AlVal xa_gtyp_lr_push(auto typ, auto rem, auto st0) {
  if (al_is_null(xa_gtyp_gen_app_tm(typ, st0))) {
    return xa_vecn_roles_push(typ, rem);
  } else {
    return xa_gtyp_lr_push_targs(
      al_string_downcase(al_str(al_head(typ))),
      al_tail(typ),
      int64_t{0},
      st0,
      rem
    );
  }
}

/// Type metadata (` ?typmeta:<name>`) of `typ` when it applies a declared generic struct, ADT or newtype, else nil
/// (a length-indexed vector, a record, a builtin container, or a non-generic head).
[[nodiscard]] AlVal xa_gtyp_gen_app_tm(auto typ, auto st0) {
  const auto h = al_head(typ);
  const auto hs = al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_string_downcase(al_str(h)); }, [&]() { return nullptr; });
  const auto tm = al_if(al_is_null(hs), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", hs), st0); });
  if (al_is_null(tm) ||
    (!(al_nth(int64_t{0}, tm) > int64_t{0})) ||
    (!al_is_null(xa_vecn_parse(typ))) ||
    al_truthy(xa_rec_type_p(typ))) {
    return nullptr;
  } else {
    return tm;
  }
}

/// Pushes the type arguments `args` of generic type `hs`, from parameter index `idx` on, each in its parameter's role.
[[nodiscard]] AlVal xa_gtyp_lr_push_targs(auto hs, auto args, auto idx, auto st0, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return rem;
  } else {
    return xa_gtyp_lr_push_targs(
      hs,
      al_tail(args),
      (idx + int64_t{1}),
      st0,
      al_cons(al_cons(al_head(args), xa_gtyp_tparam_role(hs, idx, st0)), rem)
    );
  }
}

/// Role of the `idx`-th parameter of declared generic type `hs` inside its own definition: t when it only names vector
/// lengths, `row` when it only names record row variables, else nil (a value type, or no such parameter). Passing it
/// as an argument of a declared generic type counts as that type's own parameter's uses, followed transitively
/// (`xa-gtyp-trole-loop`), so nested and self- or mutually recursive length- or row-indexed types keep the role.
[[nodiscard]] AlVal xa_gtyp_tparam_role(auto hs, auto idx, auto st0) {
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", hs), st0);
  const auto p = al_if((al_is_null(tm) || (!(al_nth(int64_t{0}, tm) > int64_t{0}))), [&]() { return nullptr; }, [&]() { return xa_nth_safe(idx, al_nth(int64_t{1}, tm)); });
  if (al_is_null(al_is_str(p))) {
    return nullptr;
  } else {
    return xa_gtyp_trole_loop(
      al_list(al_cons(p, xa_gtyp_tm_role_items(tm))),
      xa_avl_put(xa_gtyp_trole_key(hs, idx), true, nullptr),
      st0,
      nullptr,
      nullptr,
      nullptr
    );
  }
}

/// Role-scan items (`xa-vecn-roles-push`) of the raw field types of type metadata `tm`, every variant's for an ADT.
[[nodiscard]] AlVal xa_gtyp_tm_role_items(auto tm) {
  return xa_vecn_roles_push_args(
    al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); }),
    nullptr
  );
}

/// Visited-set key of the `idx`-th parameter of declared generic type `hs` in `xa-gtyp-trole-loop`.
[[nodiscard]] AlVal xa_gtyp_trole_key(auto hs, auto idx) {
  return al_cat(hs, al_cat(" ", al_str(idx)));
}

/// Explicit-stack worker of `xa-gtyp-tparam-role`. Each frame `(p . items)` scans role-scan items `(typ . role)` of one
/// declaration for uses of its parameter `p`, accumulating length (`ln`), row (`rw`) and value (`vl`) uses; `vis` holds
/// the `(type, index)` parameters already opened, so a recursive type ends. A value use settles the role at nil.
[[nodiscard]] AlVal xa_gtyp_trole_loop(auto frs, auto vis, auto st0, auto ln, auto rw, auto vl) {
  if (al_is_null(frs) || al_truthy(vl)) {
    if (al_truthy(vl)) {
      return nullptr;
    } else if (al_truthy(ln)) {
      return true;
    } else if (al_truthy(rw)) {
      return al_sym("row");
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_tail(al_head(frs)))) {
    return xa_gtyp_trole_loop(al_tail(frs), vis, st0, ln, rw, vl);
  } else {
    const auto p = al_head(al_head(frs));
    const auto it = al_head(al_tail(al_head(frs)));
    const auto typ = al_head(it);
    const auto role = al_tail(it);
    const auto frs1 = al_cons(al_cons(p, al_tail(al_tail(al_head(frs)))), al_tail(frs));
    if (al_eq(role, al_sym("row")) && al_is_sym(typ)) {
      return xa_gtyp_trole_loop(
        frs1,
        vis,
        st0,
        ln,
        al_or(rw, [&]() -> AlVal { return al_equal(al_string_downcase(al_str(typ)), p); }),
        vl
      );
    } else if (al_truthy(role) && al_is_sym(typ)) {
      return xa_gtyp_trole_loop(
        frs1,
        vis,
        st0,
        al_or(ln, [&]() -> AlVal { return al_equal(xa_vecn_len_sym_name(typ), p); }),
        rw,
        vl
      );
    } else if (al_is_sym(typ)) {
      return xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, al_equal(al_string_downcase(al_str(typ)), p));
    } else if (al_is_pair(typ) && al_truthy(xa_proper_list_p(typ))) {
      const auto tm = xa_gtyp_gen_app_tm(typ, st0);
      if (al_is_null(tm)) {
        return xa_gtyp_trole_loop(
          al_cons(al_cons(p, xa_vecn_roles_push(typ, al_tail(al_head(frs1)))), al_tail(frs1)),
          vis,
          st0,
          ln,
          rw,
          vl
        );
      } else {
        return xa_gtyp_trole_targs(
          al_string_downcase(al_str(al_head(typ))),
          tm,
          al_tail(typ),
          int64_t{0},
          frs1,
          vis,
          st0,
          ln,
          rw,
          vl
        );
      }
    } else {
      return xa_gtyp_trole_loop(frs1, vis, st0, ln, rw, vl);
    }
  }
}

/// Scans the arguments `args` of a declared generic application `hs` (metadata `tm`) from parameter index `idx` on, for
/// the parameter `p` of the top frame of `frs`. An argument spelling exactly `p` opens a frame below the top one for
/// `hs`'s own parameter at that index, once per `vis` entry; every other argument is pushed in value position.
[[nodiscard]] AlVal xa_gtyp_trole_targs(auto hs, auto tm, auto args, auto idx, auto frs, auto vis, auto st0, auto ln, auto rw, auto vl) {
  if (al_is_null(al_is_pair(args))) {
    return xa_gtyp_trole_loop(frs, vis, st0, ln, rw, vl);
  } else {
    const auto a = al_head(args);
    const auto top = al_head(frs);
    const auto q = xa_nth_safe(idx, al_nth(int64_t{1}, tm));
    const auto k = xa_gtyp_trole_key(hs, idx);
    if (al_is_null(a) ||
      al_is_null(al_is_sym(a)) ||
      al_is_null(al_is_str(q)) ||
      al_is_null(al_equal(al_string_downcase(al_str(a)), al_head(top)))) {
      return xa_gtyp_trole_targs(
        hs,
        tm,
        al_tail(args),
        (idx + int64_t{1}),
        al_cons(al_cons(al_head(top), al_cons(al_cons(a, nullptr), al_tail(top))), al_tail(frs)),
        vis,
        st0,
        ln,
        rw,
        vl
      );
    } else if (!(al_is_null(xa_sb_has_p(k, vis)))) {
      return xa_gtyp_trole_targs(
        hs,
        tm,
        al_tail(args),
        (idx + int64_t{1}),
        frs,
        vis,
        st0,
        ln,
        rw,
        vl
      );
    } else {
      return xa_gtyp_trole_targs(
        hs,
        tm,
        al_tail(args),
        (idx + int64_t{1}),
        al_cons(top, al_cons(al_cons(q, xa_gtyp_tm_role_items(tm)), al_tail(frs))),
        xa_avl_put(k, true, vis),
        st0,
        ln,
        rw,
        vl
      );
    }
  }
}

/// True when the innermost frame of `xa-gtyp-raw-eval`'s stack `kstk` is a type argument slot that its declared
/// generic type uses as a vector length or record row variable (`xa-gtyp-tparam-role`).
[[nodiscard]] AlVal xa_gtyp_lr_slot_p(auto kstk, auto st0) {
  const auto fr = al_if(al_is_pair(kstk), [&]() { return al_head(kstk); }, [&]() { return nullptr; });
  return (al_is_pair(fr) &&
    al_equal(al_head(fr), int64_t{0}) &&
    al_is_str(al_nth(int64_t{1}, fr)) &&
    (!(al_is_null(xa_gtyp_tparam_role(al_nth(int64_t{1}, fr), xa_list_len(al_nth(int64_t{2}, fr)), st0)))));
}

/// Term of implicit length or row variable `low` in `tmap` (`xa-gtyp-lr-get`), else its rigid `("tp" low)`.
[[nodiscard]] AlVal xa_gtyp_lr_term(auto low, auto tmap) {
  const auto h = xa_gtyp_lr_get(low, tmap);
  if (al_is_null(h)) {
    return al_list("tp", low);
  } else {
    return al_tail(h);
  }
}

/// Marks type parameters absent from a variant's fields as bottom, so joins can use the other variant's payload type.
[[nodiscard]] AlVal xa_gtyp_variant_bottom(auto params, auto used, auto tmap) {
  if (al_is_null(params)) {
    return tmap;
  } else {
    return xa_gtyp_variant_bottom(
      al_tail(params),
      used,
      al_if(al_truthy(xa_sb_has_p(al_head(params), used)), [&]() { return tmap; }, [&]() { return xa_avl_put(al_head(params), "__err__", tmap); })
    );
  }
}

/// Refines a variant's return type without constraining any type parameter that its fields actually use.
[[nodiscard]] AlVal xa_gtyp_variant_tmap(auto params, auto fields, auto tmap) {
  return xa_gtyp_variant_bottom(
    params,
    al_head(xa_gtyp_fresh_tmap_loop(
      al_list(fields),
      xa_str_list_to_avl(params, nullptr),
      nullptr,
      int64_t{0},
      nullptr
    )),
    tmap
  );
}

/// Allocates fresh unification variables for an explicit list of generic type-parameter names.
[[nodiscard]] AlVal xa_gtyp_fresh_from_list(auto tps, auto tmap, auto gid) {
  if (al_is_null(tps)) {
    return al_cons(tmap, gid);
  } else {
    const auto tp = al_head(tps);
    if (al_is_null(xa_sb_has_p(tp, tmap))) {
      return xa_gtyp_fresh_from_list(
        al_tail(tps),
        xa_avl_put(tp, al_list("uv", gid), tmap),
        (gid + int64_t{1})
      );
    } else {
      return xa_gtyp_fresh_from_list(al_tail(tps), tmap, gid);
    }
  }
}

/// Extracts the ordered list of allocated unification variables corresponding to a type's formal `tps`.
[[nodiscard]] AlVal xa_gtyp_uvs_from_tmap(auto tps, auto tmap, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto hit = xa_avl_get(al_head(tps), tmap);
    return xa_gtyp_uvs_from_tmap(
      al_tail(tps),
      tmap,
      al_cons(al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); }), acc)
    );
  }
}

/// Substitution key of unification variable id `id`: the fixnum itself (hashed and compared without building a
/// string), else its printed form as before.
[[nodiscard]] AlVal xa_gtyp_uv_key(auto id) {
  if (al_is_int(id) && (!al_is_f64(id))) {
    return id;
  } else {
    return al_str(id);
  }
}

/// Follows unification-variable chains without stripping join-synthesized `("ja" ...)` provenance; stored nil is `any`.
[[nodiscard]] AlVal xa_gtyp_deref_raw(auto tp, auto subst) {
  if (al_truthy(subst) && al_is_pair(tp) && al_equal(al_head(tp), "uv")) {
    const auto key = xa_gtyp_uv_key(al_nth(int64_t{1}, tp));
    const auto val = al_get(subst, key);
    if (al_truthy(val)) {
      return xa_gtyp_deref_raw(val, subst);
    } else if (al_has(subst, key)) {
      return nullptr;
    } else {
      return tp;
    }
  } else {
    return tp;
  }
}

/// Follows unification-variable chains without a presence pair; stored nil, explicit `("ea")`, and join-synthesized
/// `("ja" ...)` all mean `any`.
[[nodiscard]] AlVal xa_gtyp_deref(auto tp, auto subst) {
  if (al_is_pair(tp)) {
    if (al_equal(al_head(tp), "ja") || al_equal(al_head(tp), "ea")) {
      return nullptr;
    } else if (al_truthy(subst) && al_equal(al_head(tp), "uv")) {
      const auto key = xa_gtyp_uv_key(al_nth(int64_t{1}, tp));
      const auto val = al_get(subst, key);
      if (al_truthy(val)) {
        return xa_gtyp_deref(val, subst);
      } else if (al_has(subst, key)) {
        return nullptr;
      } else {
        return tp;
      }
    } else {
      return tp;
    }
  } else {
    return tp;
  }
}

/// Size budget (term nodes) for one resolved/unified generic type: resolution copies shared sub-terms per occurrence,
/// so `(cons v v)` chains and nested generic calls (`(dup (dup ...))`) would otherwise grow exponentially.
[[nodiscard]] AlVal xa_gtyp_size_lim() {
  return int64_t{4096};
}

/// Rejects a generic type operation whose node count `n` passed `lim`, naming the enclosing function recorded in `subst`.
[[nodiscard]] AlVal xa_gtyp_size_chk_in(auto n, auto lim, auto subst) {
  if (n > lim) {
    const auto fn = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?fn"); });
    throw std::runtime_error(al_str(al_if(al_is_str(fn), [&]() { return al_cat("Type error: inferred type exceeds the type size budget (in ", al_cat(fn, ")")); }, [&]() { return "Type error: inferred type exceeds the type size budget"; })));
  } else {
    return true;
  }
}

/// Rejects a generic type operation whose node count `n` passed the budget with a clean compile-time error.
[[nodiscard]] AlVal xa_gtyp_size_chk(auto n, auto lim) {
  return xa_gtyp_size_chk_in(n, lim, nullptr);
}

/// Module-wide generic inference work budget: 200000 charged type nodes in untrusted Tier-1 sandbox compiles (a
/// 32,768-node sandbox snippet plus stdlib uses about 20000-60000), else unbounded (`nil`) for trusted AOT/JIT builds
/// and the unforgeable compiler-internal defmacro scratch sandbox (`xa-macro-scratch`), which still enforces every
/// per-operation F1 alias/size/unify/join/fmt DoS budget.
[[nodiscard]] AlVal xa_gtyp_work_lim(auto mod) {
  if (al_truthy(xa_cmod_sandbox_p(mod))) {
    const auto cspec = xa_cmod_caps(mod);
    if (al_is_pair(cspec) && al_eq(al_head(cspec), al_sym("xa-macro-scratch"))) {
      return nullptr;
    } else {
      return int64_t{200000};
    }
  } else {
    return nullptr;
  }
}

/// Counts the nodes of generic type terms (dereferencing bound unification variables), stopping once past `lim`.
[[nodiscard]] AlVal xa_gtyp_size_n(auto stk, auto subst, auto n, auto lim) {
  if (al_is_null(stk) || (n > lim)) {
    return n;
  } else {
    const auto t0 = xa_gtyp_deref_raw(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, t0), rem);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_size_n(s2, subst, (n + int64_t{1}), lim);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_size_n(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst,
        (n + int64_t{1}),
        lim
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "values")) {
      return xa_gtyp_size_n(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst,
        (n + int64_t{1}),
        lim
      );
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_size_n(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst,
        (n + int64_t{1}),
        lim
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      return xa_gtyp_size_n(al_cons(al_nth(int64_t{1}, t0), rem), subst, (n + int64_t{1}), lim);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return xa_gtyp_size_n(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        (n + int64_t{1}),
        lim
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_size_n(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        (n + int64_t{1}),
        lim
      );
    } else if (al_truthy(xa_gtyp_vn_p(t0))) {
      return xa_gtyp_size_n(al_cons(al_nth(int64_t{2}, t0), rem), subst, (n + int64_t{1}), lim);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "poly")) {
      return xa_gtyp_size_n(al_cons(al_nth(int64_t{2}, t0), rem), subst, (n + int64_t{1}), lim);
    } else {
      return xa_gtyp_size_n(rem, subst, (n + int64_t{1}), lim);
    }
  }
}

/// Checker state slots: fn, funs, ft2, st0, mset, grtbl, isinf, skolem map, wlim, raw-signature index,
/// `" ?strict_tc"`, precomputed monomorphic signature index, pre-normalized `ft2` index, `" ?has-user-std"`, and `" ?has-struct-data"`.
[[nodiscard]] AlVal xa_gtyp_make_state(auto fn, auto funs, auto ft2, auto st0, auto mset, auto grtbl, auto isinf, auto sktmap, auto wlim) {
  return std::vector<AlVal>{
    fn,
    funs,
    ft2,
    st0,
    mset,
    grtbl,
    isinf,
    sktmap,
    wlim,
    xa_sb_get_val(" ?gfn-index", st0),
    ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?strict_tc", st0))))),
    xa_sb_get_val(" ?gfn-mono", st0),
    xa_sb_get_val(" ?ft2-norm", st0),
    ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?has-user-std", st0))))),
    ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?has-struct-data", st0))))),
  };
}

/// Charges a sub-expression's type size (capped by `xa-gtyp-size-lim`) to the work clock kept in the fresh-id counter
/// of `dyn` whenever `state` carries a budget, failing once the clock passes it.
[[nodiscard]] AlVal xa_gtyp_charge(auto val, auto wlim, auto dyn) {
  const auto w = (al_tail(dyn) + xa_gtyp_size_n(al_list(val), al_head(dyn), int64_t{0}, xa_gtyp_size_lim()));
  if (w > wlim) {
    throw std::runtime_error(al_str("Type error: type inference exceeds the sandbox work budget"));
  } else {
    return al_cons(al_head(dyn), w);
  }
}

/// Explicit-stack deep substitution replacing all bound unification variables inside `"g"`, `"m"`, `"h"`,
/// `"values"`, `"?"`, `"fn"`, and `"u"` types; every visited node counts toward `xa-gtyp-size-lim`.
[[nodiscard]] AlVal xa_gtyp_resolve_eval(auto tp, auto subst, auto kstk) {
  if (al_is_null(kstk) && (!al_is_pair(tp))) {
    return tp;
  } else {
    return xa_gtyp_resolve_ev(tp, subst, kstk, int64_t{0});
  }
}

/// Worker of `xa-gtyp-resolve-eval` threading the visited-node count `n`; `"ja"` leaves resolve their members under an
/// independent local budget so join provenance never inflates an enclosing type's size budget.
[[nodiscard]] AlVal xa_gtyp_resolve_ev(auto tp, auto subst, auto kstk, auto n) {
  const auto d = xa_gtyp_deref_raw(tp, subst);
  [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n, xa_gtyp_size_lim(), subst);
  if (al_is_pair(d) &&
    (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) &&
    al_is_pair(al_nth(int64_t{2}, d))) {
    const auto args = al_nth(int64_t{2}, d);
    const auto lits = xa_nth_safe(int64_t{3}, d);
    return xa_gtyp_resolve_ev(
      al_head(args),
      subst,
      al_cons(al_list(int64_t{0}, al_head(d), al_nth(int64_t{1}, d), nullptr, al_tail(args), lits), kstk),
      (n + int64_t{1})
    );
  } else if (al_is_pair(d) && al_equal(al_head(d), "h") && al_is_pair(xa_nth_safe(int64_t{2}, d))) {
    const auto lits = al_nth(int64_t{2}, d);
    return xa_gtyp_resolve_ev(
      al_head(lits),
      subst,
      al_cons(al_list(int64_t{8}, al_nth(int64_t{1}, d), nullptr, al_tail(lits), xa_gtyp_het_obl(d)), kstk),
      (n + int64_t{1})
    );
  } else if (al_is_pair(d) && al_equal(al_head(d), "values") && al_is_pair(al_nth(int64_t{1}, d))) {
    const auto ts = al_nth(int64_t{1}, d);
    const auto expl = xa_nth_safe(int64_t{2}, d);
    return xa_gtyp_resolve_ev(
      al_head(ts),
      subst,
      al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), expl), kstk),
      (n + int64_t{1})
    );
  } else if (al_truthy(xa_gtyp_or_p(d))) {
    const auto ms = al_nth(int64_t{1}, d);
    return xa_gtyp_resolve_ev(
      al_head(ms),
      subst,
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, d)), kstk),
      (n + int64_t{1})
    );
  } else if (al_truthy(xa_gtyp_ja_p(d)) && al_is_pair(al_nth(int64_t{1}, d))) {
    const auto ms = al_nth(int64_t{1}, d);
    return xa_gtyp_resolve_ev(
      al_head(ms),
      subst,
      al_cons(al_list(int64_t{11}, nullptr, al_tail(ms), (n + int64_t{1})), kstk),
      int64_t{0}
    );
  } else if (al_is_pair(d) && al_equal(al_head(d), "?")) {
    return xa_gtyp_resolve_ev(
      al_nth(int64_t{1}, d),
      subst,
      al_cons(al_list(int64_t{6}, xa_nth_safe(int64_t{2}, d)), kstk),
      (n + int64_t{1})
    );
  } else if (al_is_pair(d) && al_equal(al_head(d), "fn")) {
    const auto fps = al_nth(int64_t{1}, d);
    const auto fret = al_nth(int64_t{2}, d);
    const auto feff = xa_gtyp_fn_eff(d);
    if (al_is_null(fps)) {
      return xa_gtyp_resolve_ev(
        fret,
        subst,
        al_cons(al_list(int64_t{2}, nullptr, feff), kstk),
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_resolve_ev(
        al_head(fps),
        subst,
        al_cons(al_list(int64_t{1}, nullptr, al_tail(fps), fret, feff), kstk),
        (n + int64_t{1})
      );
    }
  } else if (al_is_pair(d) && al_equal(al_head(d), "u")) {
    return xa_gtyp_resolve_ev(
      al_nth(int64_t{1}, d),
      subst,
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, d)), kstk),
      (n + int64_t{1})
    );
  } else if (al_truthy(xa_gtyp_vn_p(d))) {
    return xa_gtyp_resolve_ev(
      al_nth(int64_t{2}, d),
      subst,
      al_cons(al_list(
        int64_t{10},
        al_nth(int64_t{1}, d),
        xa_vecn_resolve_len(al_nth(int64_t{3}, d), subst),
        xa_nth_safe(int64_t{4}, d)
      ), kstk),
      (n + int64_t{1})
    );
  } else {
    return xa_gtyp_resolve_cont(d, subst, kstk, (n + int64_t{1}));
  }
}

/// Continuation step of `xa-gtyp-resolve-eval` rebuilding resolved `"g"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
[[nodiscard]] AlVal xa_gtyp_resolve_cont(auto val, auto subst, auto kstk, auto n) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      const auto lits = al_nth(int64_t{5}, fr);
      if (al_is_null(todo)) {
        const auto rargs = al_reverse(ndone);
        if (al_is_pair(lits)) {
          return xa_gtyp_resolve_ev(
            al_head(lits),
            subst,
            al_cons(al_list(
              int64_t{7},
              al_nth(int64_t{1}, fr),
              al_nth(int64_t{2}, fr),
              rargs,
              nullptr,
              al_tail(lits)
            ), rem),
            n
          );
        } else if (!al_is_null(lits)) {
          return xa_gtyp_resolve_cont(
            al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), rargs, lits),
            subst,
            rem,
            n
          );
        } else {
          return xa_gtyp_resolve_cont(
            xa_gtrec_resolved_fix(al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), rargs)),
            subst,
            rem,
            n
          );
        }
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo),
            lits
          ), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_ev(
          al_nth(int64_t{3}, fr),
          subst,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem),
          n
        );
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_resolve_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        subst,
        rem,
        n
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_resolve_ev(
        al_nth(int64_t{1}, fr),
        subst,
        al_cons(al_list(int64_t{4}, val), rem),
        n
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_resolve_cont(al_list("u", al_nth(int64_t{1}, fr), val), subst, rem, n);
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          subst,
          rem,
          n
        );
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo), expl), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{6})) {
      return xa_gtyp_resolve_cont(xa_gtyp_mk_opt_k(val, al_nth(int64_t{1}, fr)), subst, rem, n);
    } else if (al_equal(kind, int64_t{7})) {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto todo = al_nth(int64_t{5}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_cont(
          al_list(
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_reverse(ndone)
          ),
          subst,
          rem,
          n
        );
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(
            int64_t{7},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(todo)
          ), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_cont(xa_gtyp_mk_or_k_in(al_reverse(ndone), inf, subst), subst, rem, n);
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(int64_t{9}, ndone, al_tail(todo), inf), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_resolve_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{2}, fr))) {
            if (al_equal(al_nth(int64_t{1}, fr), "vec")) {
              return al_list("g", "vec", al_list(val));
            } else {
              return al_nth(int64_t{1}, fr);
            }
          } else {
            return xa_gtyp_mk_vn_k(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr)
            );
          }
        }(),
        subst,
        rem,
        n
      );
    } else if (al_equal(kind, int64_t{11})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_cont(
          xa_gtyp_mk_ja(al_reverse(ndone)),
          subst,
          rem,
          al_nth(int64_t{3}, fr)
        );
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(int64_t{11}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          n
        );
      }
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_resolve_cont(
          xa_gtyp_mk_h(al_nth(int64_t{1}, fr), al_reverse(ndone), al_nth(int64_t{4}, fr)),
          subst,
          rem,
          n
        );
      } else {
        return xa_gtyp_resolve_ev(
          al_head(todo),
          subst,
          al_cons(al_list(
            int64_t{8},
            al_nth(int64_t{1}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{4}, fr)
          ), rem),
          n
        );
      }
    }
  }
}

/// Deeply resolves every type term in a list under `subst`.
[[nodiscard]] AlVal xa_gtyp_resolve_list(auto xs, auto subst, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_resolve_list(
      al_tail(xs),
      subst,
      al_cons(xa_gtyp_resolve_eval(al_head(xs), subst, nullptr), acc)
    );
  }
}

/// Explicit-stack pretty-printer formatting a generic/unifier/function/nullable/values/union type for diagnostics (bounded at 256 visited nodes).
[[nodiscard]] AlVal xa_gtyp_fmt_eval(auto tp, auto subst, auto kstk) {
  return xa_gtyp_fmt_eval_n(tp, subst, kstk, int64_t{0});
}

/// Worker of `xa-gtyp-fmt-eval` threading visited-node budget `n`, truncating huge DAGs to `"..."` once `n > 256`.
[[nodiscard]] AlVal xa_gtyp_fmt_eval_n(auto tp, auto subst, auto kstk, auto n) {
  if (n > int64_t{256}) {
    return xa_gtyp_fmt_cont_n("...", subst, kstk, n);
  } else {
    const auto d = xa_gtyp_deref(tp, subst);
    const auto n1 = al_fx_add(n, int64_t{1});
    if (al_is_null(d)) {
      return xa_gtyp_fmt_cont_n("any", subst, kstk, n1);
    } else if (al_equal(d, "__unk__")) {
      return xa_gtyp_fmt_cont_n("unknown", subst, kstk, n1);
    } else if (al_equal(d, "__het__")) {
      return xa_gtyp_fmt_cont_n("mixed", subst, kstk, n1);
    } else if (al_equal(d, "__err__")) {
      return xa_gtyp_fmt_cont_n("?", subst, kstk, n1);
    } else if (al_equal(d, "i64b")) {
      return xa_gtyp_fmt_cont_n("int", subst, kstk, n1);
    } else if (al_truthy(xa_nt_code_p(d))) {
      return xa_gtyp_fmt_cont_n(xa_nt_code_name(d), subst, kstk, n1);
    } else if (al_is_str(d)) {
      return xa_gtyp_fmt_cont_n(
        al_if(al_truthy(xa_sym_lit_p(d)), [&]() { return xa_sym_disp(d); }, [&]() { return d; }),
        subst,
        kstk,
        n1
      );
    } else if (al_is_pair(d) && al_equal(al_head(d), "uv")) {
      return xa_gtyp_fmt_cont_n("?", subst, kstk, n1);
    } else if (al_is_pair(d) && al_equal(al_head(d), "tp")) {
      return xa_gtyp_fmt_cont_n(xa_gtyp_tp_fmt_name(al_nth(int64_t{1}, d)), subst, kstk, n1);
    } else if (al_is_pair(d) && al_equal(al_head(d), "h")) {
      return xa_gtyp_fmt_cont_n(al_cat(al_nth(int64_t{1}, d), " (heterogeneous)"), subst, kstk, n1);
    } else if (al_is_pair(d) && al_equal(al_head(d), "values")) {
      const auto ts = al_nth(int64_t{1}, d);
      if (al_is_pair(ts)) {
        return xa_gtyp_fmt_eval_n(
          al_head(ts),
          subst,
          al_cons(al_list(int64_t{0}, "values", "", al_tail(ts)), kstk),
          n1
        );
      } else {
        return xa_gtyp_fmt_cont_n("(values)", subst, kstk, n1);
      }
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      const auto ms = al_nth(int64_t{1}, d);
      return xa_gtyp_fmt_eval_n(
        al_head(ms),
        subst,
        al_cons(al_list(int64_t{0}, "or", "", al_tail(ms)), kstk),
        n1
      );
    } else if (al_is_pair(d) && al_equal(al_head(d), "?")) {
      return xa_gtyp_fmt_eval_n(al_nth(int64_t{1}, d), subst, al_cons(al_list(int64_t{5}), kstk), n1);
    } else if (al_truthy(xa_gtrec_term_p(d))) {
      return xa_gtyp_fmt_cont_n(xa_gtrec_fmt(d, subst), subst, kstk, n1);
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "vec") &&
      al_is_pair(al_nth(int64_t{2}, d)) &&
      al_is_null(xa_gtyp_deref(al_head(al_nth(int64_t{2}, d)), subst)) &&
      (!(al_is_null(xa_nth_safe(int64_t{3}, d))))) {
      return xa_gtyp_fmt_cont_n("vec", subst, kstk, n1);
    } else if (al_is_pair(d) &&
      (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) &&
      al_is_pair(al_nth(int64_t{2}, d))) {
      const auto args = al_nth(int64_t{2}, d);
      return xa_gtyp_fmt_eval_n(
        al_head(args),
        subst,
        al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, d), "", al_tail(args)), kstk),
        n1
      );
    } else if (al_is_pair(d) && al_equal(al_head(d), "fn")) {
      const auto fps = al_nth(int64_t{1}, d);
      const auto fret = al_nth(int64_t{2}, d);
      const auto feff = xa_gtyp_fn_eff(d);
      if (al_is_null(fps)) {
        return xa_gtyp_fmt_eval_n(fret, subst, al_cons(al_list(int64_t{2}, "", feff), kstk), n1);
      } else {
        return xa_gtyp_fmt_eval_n(
          al_head(fps),
          subst,
          al_cons(al_list(int64_t{1}, "", al_tail(fps), fret, feff), kstk),
          n1
        );
      }
    } else if (al_is_pair(d) && al_equal(al_head(d), "u")) {
      return xa_gtyp_fmt_eval_n(
        al_nth(int64_t{1}, d),
        subst,
        al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, d)), kstk),
        n1
      );
    } else if (al_is_pair(d) && al_equal(al_head(d), "eff")) {
      return xa_gtyp_fmt_cont_n(xa_gtyp_fmt_eff(d), subst, kstk, n1);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      if (al_equal(al_nth(int64_t{1}, d), "vec")) {
        return xa_gtyp_fmt_eval_n(
          al_nth(int64_t{2}, d),
          subst,
          al_cons(al_list(int64_t{6}, "vec", xa_vecn_fmt_len(al_nth(int64_t{3}, d), subst)), kstk),
          n1
        );
      } else {
        return xa_gtyp_fmt_cont_n(
          al_cat("(", al_cat(al_nth(int64_t{1}, d), al_cat(" ", al_cat(xa_vecn_fmt_len(al_nth(int64_t{3}, d), subst), ")")))),
          subst,
          kstk,
          n1
        );
      }
    } else {
      return xa_gtyp_fmt_cont_n("any", subst, kstk, n1);
    }
  }
}

/// Continuation step of `xa-gtyp-fmt-eval-n` formatting `(Name Arg1 Arg2)`, `(? T)`, `(fn (A B) R [eff])`, and `(union A B)`.
[[nodiscard]] AlVal xa_gtyp_fmt_cont_n(auto val, auto subst, auto kstk, auto n) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (n > int64_t{256}) {
      return xa_gtyp_fmt_cont_n("...", subst, rem, n);
    } else if (al_equal(kind, int64_t{0})) {
      const auto nacc = al_cat(al_nth(int64_t{2}, fr), al_cat(" ", val));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fmt_cont_n(
          al_cat("(", al_cat(al_nth(int64_t{1}, fr), al_cat(nacc, ")"))),
          subst,
          rem,
          n
        );
      } else {
        return xa_gtyp_fmt_eval_n(
          al_head(todo),
          subst,
          al_cons(al_list(int64_t{0}, al_nth(int64_t{1}, fr), nacc, al_tail(todo)), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto cur = al_nth(int64_t{1}, fr);
      const auto nacc = al_if(al_equal(al_len(cur), int64_t{0}), [&]() { return val; }, [&]() { return al_cat(cur, al_cat(" ", val)); });
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fmt_eval_n(
          al_nth(int64_t{3}, fr),
          subst,
          al_cons(al_list(int64_t{2}, nacc, al_nth(int64_t{4}, fr)), rem),
          n
        );
      } else {
        return xa_gtyp_fmt_eval_n(
          al_head(todo),
          subst,
          al_cons(al_list(int64_t{1}, nacc, al_tail(todo), al_nth(int64_t{3}, fr), al_nth(int64_t{4}, fr)), rem),
          n
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      const auto feff = al_nth(int64_t{2}, fr);
      if (al_is_null(feff) ||
        (al_equal(al_nth(int64_t{1}, feff), int64_t{0}) && al_is_null(al_nth(int64_t{2}, feff)))) {
        return xa_gtyp_fmt_cont_n(
          al_cat("(fn (", al_cat(al_nth(int64_t{1}, fr), al_cat(") ", al_cat(val, ")")))),
          subst,
          rem,
          n
        );
      } else {
        return xa_gtyp_fmt_cont_n(
          al_cat("(fn (", al_cat(al_nth(int64_t{1}, fr), al_cat(") ", al_cat(val, al_cat(" ", al_cat(xa_gtyp_fmt_eff(feff), ")")))))),
          subst,
          rem,
          n
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_fmt_eval_n(
        al_nth(int64_t{1}, fr),
        subst,
        al_cons(al_list(int64_t{4}, val), rem),
        n
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_fmt_cont_n(
        al_cat("(union ", al_cat(al_nth(int64_t{1}, fr), al_cat(" ", al_cat(val, ")")))),
        subst,
        rem,
        n
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_gtyp_fmt_cont_n(
        al_cat("(", al_cat(al_nth(int64_t{1}, fr), al_cat(" ", al_cat(val, al_cat(" ", al_cat(al_nth(int64_t{2}, fr), ")")))))),
        subst,
        rem,
        n
      );
    } else {
      return xa_gtyp_fmt_cont_n(al_cat("(? ", al_cat(val, ")")), subst, rem, n);
    }
  }
}

/// Explicit-stack occurs check preventing cyclic/infinite unification bindings (bounded by 4x `xa-gtyp-size-lim` nodes).
[[nodiscard]] AlVal xa_gtyp_occurs_p(auto uid, auto stk, auto subst) {
  return xa_gtyp_occurs_n(uid, stk, subst, int64_t{0});
}

/// Worker of `xa-gtyp-occurs-p` threading the visited-node count `n`.
[[nodiscard]] AlVal xa_gtyp_occurs_n(auto uid, auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    const auto n1 = (n + int64_t{1});
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n1, (int64_t{4} * xa_gtyp_size_lim()));
    if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      if (al_equal(al_nth(int64_t{1}, t0), uid)) {
        return true;
      } else {
        return xa_gtyp_occurs_n(uid, rem, subst, n1);
      }
    } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, t0), rem);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_occurs_n(uid, s2, subst, n1);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_occurs_n(
        uid,
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst,
        n1
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "values")) {
      return xa_gtyp_occurs_n(uid, xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, n1);
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_occurs_n(uid, xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, n1);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      return xa_gtyp_occurs_n(uid, al_cons(al_nth(int64_t{1}, t0), rem), subst, n1);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return xa_gtyp_occurs_n(
        uid,
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        n1
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_occurs_n(
        uid,
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        n1
      );
    } else if (al_truthy(xa_gtyp_vn_p(t0))) {
      return xa_gtyp_occurs_n(
        uid,
        al_cons(al_nth(int64_t{2}, t0), al_cons(al_nth(int64_t{3}, t0), rem)),
        subst,
        n1
      );
    } else if (al_truthy(xa_vlin_p(t0))) {
      return xa_gtyp_occurs_n(uid, xa_vlu_push_vars(al_nth(int64_t{2}, t0), rem), subst, n1);
    } else {
      return xa_gtyp_occurs_n(uid, rem, subst, n1);
    }
  }
}

/// Zips two parallel type-argument lists onto the unification constraint stack.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] XaCompAnaPairList<A, B> xa_gtyp_push_pairs(std::vector<A> xs, std::vector<B> ys, XaCompAnaPairList<A, B> stk) {
  if (al_list_empty(xs) || al_list_empty(ys)) {
    return stk;
  } else {
    return xa_gtyp_push_pairs(
      al_tail(xs),
      al_tail(ys),
      al_cons(al_cons(al_head(xs), al_head(ys)), stk)
    );
  }
}

/// Tests gradual compatibility between a parameterized container `("g"|"m" ctor args)` and a bare
/// container base name (`vec`, `list`/`pair`, `map`, `pvec`, `future`, `tuple`).
[[nodiscard]] bool xa_gtyp_gradual_compat_p(auto g, std::string s) {
  const auto c = al_nth(int64_t{1}, g);
  if (al_equal(c, "vec")) {
    return al_equal(s, "vec");
  } else if (al_equal(c, "tuple")) {
    return al_equal(s, "vec");
  } else if (al_equal(c, "list")) {
    return (al_equal(s, "list") || al_equal(s, "pair"));
  } else if (al_equal(c, "map")) {
    return al_equal(s, "map");
  } else if (al_equal(c, "pair")) {
    return (al_equal(s, "pair") || al_equal(s, "list"));
  } else if (al_equal(c, "pvec")) {
    return al_equal(s, "pvec");
  } else if (al_equal(c, "future")) {
    return al_equal(s, "future");
  } else if (al_equal(c, "pid")) {
    return al_equal(s, "pid");
  } else {
    return false;
  }
}

/// Tests gradual compatibility between a statically heterogeneous container `("h" ctor)` and a bare
/// container base string (allowing `"pair"` for `"list"`).
[[nodiscard]] bool xa_gtyp_het_compat_str_p(auto h, std::string s) {
  const auto c = al_nth(int64_t{1}, h);
  return (al_equal(c, s) || (al_equal(c, "list") && al_equal(s, "pair")));
}

/// Tests whether a statically heterogeneous container `("h" ctor)` may unify with a parameterized type
/// `("g" ctor args)`, permitting only unconstrained `any` (`nil`) element slots.
[[nodiscard]] AlVal xa_gtyp_het_compat_g_p(auto h, auto g, auto subst) {
  const auto hc = al_nth(int64_t{1}, h);
  const auto gc = al_nth(int64_t{1}, g);
  const auto gargs = al_nth(int64_t{2}, g);
  if (al_equal(hc, gc) && al_equal(xa_list_len(gargs), int64_t{1})) {
    return al_is_null(xa_gtyp_deref(al_head(gargs), subst));
  } else if (al_equal(hc, "list") && al_equal(gc, "pair") && al_equal(xa_list_len(gargs), int64_t{2})) {
    return (al_is_null(xa_gtyp_deref(al_nth(int64_t{0}, gargs), subst)) &&
      al_is_null(xa_gtyp_deref(al_nth(int64_t{1}, gargs), subst)));
  } else {
    return nullptr;
  }
}

/// Type of a heterogeneous `(list ...)` literal: `("h" "list" ds)` records its distinct element types `ds` so
/// the literal can still flow into a closed-union element type such as `(list (or i64 str))`. It stays
/// element-less past `xa-gtyp-or-lim` distinct types or when an element type is not closed
/// (`xa-gtyp-het-closed-p`), so `ds` never holds a variable, skolem or function type that the instantiation,
/// generalization, erasure and effect-binding walkers would have to rewrite. An element-less literal still records
/// the resolved element types owing a negative effect claim as `("h" "list" nil obl)`, so the list owes them too.
[[nodiscard]] AlVal xa_gtyp_mk_het_list(auto ts, auto subst) {
  const auto ds = xa_gtyp_het_distinct(ts, subst, nullptr, int64_t{0});
  if (al_is_null(ds)) {
    return xa_gtyp_mk_h("list", nullptr, xa_gtyp_het_obl_collect(ts, subst, nullptr));
  } else {
    return al_list("h", "list", ds);
  }
}

/// Heterogeneous container type `("h" ctor ds obl)` with recorded element types `ds` and obligated element types
/// `obl` (`xa-gtyp-mk-het-list`), dropping empty trailing slots so a list owing nothing keeps its old shape.
[[nodiscard]] AlVal xa_gtyp_mk_h(auto ctor, auto ds, auto obl) {
  if (al_is_pair(obl)) {
    return al_list(
      "h",
      ctor,
      al_if(al_is_pair(ds), [&]() { return ds; }, [&]() { return nullptr; }),
      obl
    );
  } else if (al_is_pair(ds)) {
    return al_list("h", ctor, ds);
  } else {
    return al_list("h", ctor);
  }
}

/// Obligation slot (slot 3) of a heterogeneous type: the element types owing a negative effect claim, else nil.
[[nodiscard]] AlVal xa_gtyp_het_obl(auto h) {
  const auto o = xa_nth_safe(int64_t{3}, h);
  if (al_is_pair(o)) {
    return o;
  } else {
    return nullptr;
  }
}

/// Distinct resolved element types of `ts` that owe a negative effect claim at any depth (`xa-gtyp-eff-claim-neg-p`,
/// which reads a nested obligated list through its slot 3), appended to `acc`.
[[nodiscard]] AlVal xa_gtyp_het_obl_collect(auto ts, auto subst, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_gtyp_deref(al_head(ts), subst);
    if (al_truthy(xa_gtyp_eff_claim_neg_p(d, subst))) {
      const auto r = xa_gtyp_resolve_eval(d, subst, nullptr);
      return xa_gtyp_het_obl_collect(
        al_tail(ts),
        subst,
        al_if(al_truthy(xa_gtyp_or_member_p(r, acc)), [&]() { return acc; }, [&]() { return al_cons(r, acc); })
      );
    } else {
      return xa_gtyp_het_obl_collect(al_tail(ts), subst, acc);
    }
  }
}

/// Union of two obligation slots (`xa-gtyp-het-obl`), keeping the order of `a` then the new members of `b`.
[[nodiscard]] AlVal xa_gtyp_het_obl_union(auto a, auto b) {
  if (al_is_null(b)) {
    return a;
  } else if (al_truthy(xa_gtyp_or_member_p(al_head(b), a))) {
    return xa_gtyp_het_obl_union(a, al_tail(b));
  } else {
    return xa_gtyp_het_obl_union(xa_append_fast(a, al_list(al_head(b))), al_tail(b));
  }
}

/// Collects the distinct (`equal`) dereferenced element types of a heterogeneous list literal, or `nil` once
/// more than `xa-gtyp-or-lim` of them turn up or one of them is not closed.
[[nodiscard]] AlVal xa_gtyp_het_distinct(auto ts, auto subst, auto acc, auto n) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_gtyp_deref(al_head(ts), subst);
    if (al_truthy(xa_gtyp_or_member_p(d, acc))) {
      return xa_gtyp_het_distinct(al_tail(ts), subst, acc, n);
    } else if (n >= xa_gtyp_or_lim()) {
      return nullptr;
    } else if (al_is_null(xa_gtyp_het_closed_p(al_list(d), subst, int64_t{0}))) {
      return nullptr;
    } else {
      return xa_gtyp_het_distinct(al_tail(ts), subst, al_cons(d, acc), (n + int64_t{1}));
    }
  }
}

/// Explicit-stack test that a type term is closed and first-order within a 64-node budget: no gradual `any`,
/// unbound unification variable, rigid skolem, generalized binding or function type (whose effects an
/// effect-polymorphic callee would have to bind) at any depth. Bound variables are followed through `subst`.
[[nodiscard]] AlVal xa_gtyp_het_closed_p(auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (n > int64_t{64}) {
      return nullptr;
    } else if (al_is_null(t0)) {
      return nullptr;
    } else if (al_is_str(t0)) {
      if (al_equal(t0, "fn") || al_equal(t0, "__het__")) {
        return nullptr;
      } else {
        return xa_gtyp_het_closed_p(rem, subst, (n + int64_t{1}));
      }
    } else if (al_is_null(al_is_pair(t0))) {
      return nullptr;
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, t0), rem);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_het_closed_p(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; }),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "h") && al_is_pair(xa_gtyp_het_obl(t0))) {
      return nullptr;
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_het_closed_p(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_het_closed_p(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_het_closed_p(al_cons(al_nth(int64_t{1}, t0), rem), subst, (n + int64_t{1}));
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_het_closed_p(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        (n + int64_t{1})
      );
    } else {
      return nullptr;
    }
  }
}

/// True when a heterogeneous list type records its element types. Only a literal (`xa-gtyp-mk-het-list`) or a
/// branch join of two literals records them; a type-variable binding or a container-literal element join
/// strips them (`xa-gtyp-strip-vec-tp`), so a recorded list always covers every element the value can hold.
[[nodiscard]] AlVal xa_gtyp_het_list_elems_p(auto h) {
  return (al_equal(al_nth(int64_t{1}, h), "list") && al_is_pair(xa_nth_safe(int64_t{2}, h)));
}

/// Tests whether a dereferenced element type is a closed union or a nullable closed union.
[[nodiscard]] AlVal xa_gtyp_or_elem_type_p(auto d, auto subst) {
  return al_or(
    xa_gtyp_or_p(d),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(d),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_head(d), "?"),
            [&]() -> AlVal {
              return xa_gtyp_or_p(xa_gtyp_deref(al_nth(int64_t{1}, d), subst));
            }
          );
        }
      );
    }
  );
}

/// True when a heterogeneous list literal type meets `(list E)` with a closed-union element `E`: the unifier
/// then checks every recorded element type against `E` on its own (`(list 1 "a")` into `(list (or i64 str))`).
[[nodiscard]] AlVal xa_gtyp_het_or_elem_p(auto h, auto g, auto subst) {
  return al_and(
    xa_gtyp_het_list_elems_p(h),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, g), "list"),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(al_nth(int64_t{2}, g)), int64_t{1}),
            [&]() -> AlVal {
              return xa_gtyp_or_elem_type_p(xa_gtyp_deref(al_head(al_nth(int64_t{2}, g)), subst), subst);
            }
          );
        }
      );
    }
  );
}

/// Branch join of two heterogeneous list types: the result records the element types of both sides, or none
/// when either side records none; then it owes the obligations of both sides (slot 3, or a side's own recorded
/// obligated element types).
[[nodiscard]] AlVal xa_gtyp_het_list_join(auto h1, auto h2, auto subst) {
  if (al_truthy(xa_gtyp_het_list_elems_p(h1)) && al_truthy(xa_gtyp_het_list_elems_p(h2))) {
    return xa_gtyp_mk_het_list(
      xa_append_fast(al_nth(int64_t{2}, h1), al_nth(int64_t{2}, h2)),
      subst
    );
  } else {
    return xa_gtyp_mk_h(
      "list",
      nullptr,
      xa_gtyp_het_obl_union(xa_gtyp_het_own_obl(h1, subst), xa_gtyp_het_own_obl(h2, subst))
    );
  }
}

/// Obligations a heterogeneous type owes: its slot 3, or the obligated members of its recorded element types.
[[nodiscard]] AlVal xa_gtyp_het_own_obl(auto h, auto subst) {
  return xa_gtyp_het_obl_union(
    xa_gtyp_het_obl(h),
    xa_gtyp_het_obl_collect(xa_gtyp_het_elems(h), subst, nullptr)
  );
}

/// Element types a heterogeneous literal type `("h" ctor elems)` carries (one per literal slot or distinct closed
/// set from `xa-gtyp-mk-het-list`), or `nil` when it carries none (an `append` result or non-closed element).
[[nodiscard]] AlVal xa_gtyp_het_elems(auto h) {
  const auto es = xa_nth_safe(int64_t{2}, h);
  if (al_is_pair(es)) {
    return es;
  } else {
    return nullptr;
  }
}

/// Tests whether every rigid effect variable string in `evs1` appears in `evs2`.
[[nodiscard]] AlVal xa_gtyp_evars_subset_p(auto evs1, auto evs2) {
  if (al_is_null(evs1)) {
    return true;
  } else if (al_is_pair(al_head(evs1))) {
    return xa_gtyp_evars_subset_p(al_tail(evs1), evs2);
  } else if (al_truthy(xa_str_in_list_p(al_head(evs1), evs2))) {
    return xa_gtyp_evars_subset_p(al_tail(evs1), evs2);
  } else {
    return nullptr;
  }
}

/// Tests whether an effect variable list contains an instantiated call-site effect unification variable `("euv" ...)`.
[[nodiscard]] AlVal xa_gtyp_evars_has_euv_p(auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_is_pair(al_head(evs)) && al_equal(al_head(al_head(evs)), "euv")) {
    return true;
  } else {
    return xa_gtyp_evars_has_euv_p(al_tail(evs));
  }
}

