// [Alien pure view (cpp) | 108 fns, 0 structs | 6 effectful]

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

[[nodiscard]] std::string xae_t12e_join(auto xs, std::string acc);
[[nodiscard]] AlVal xae_t12e_cap_parts(std::string cn, int64_t start, int64_t i, auto acc);
[[nodiscard]] AlVal xae_t12e_push_all(auto xs, auto env, auto rem);
[[nodiscard]] AlVal xae_t12e_scan(auto stk, auto cx, auto acc);
[[nodiscard]] bool xae_t12e_claim_app_p(auto et, std::string hd, auto tps, auto cx, int64_t depth);
[[nodiscard]] bool xae_t12e_pos_eff_arg_p(std::string sn, auto args, int64_t idx, auto smap);
[[nodiscard]] AlVal xae_t12e_param_pol(std::string sn, int64_t idx, auto smap, int64_t depth);
[[nodiscard]] AlVal xae_t12e_push_pol(auto xs, bool pol, auto rem);
[[nodiscard]] AlVal xae_t12e_occ(auto stk, auto target, auto smap, int64_t depth, auto acc);
[[nodiscard]] bool xae_t12e_struct_claim_p(auto nm, auto cx, int64_t depth);
[[nodiscard]] AlVal xae_t12e_tpset(auto ps, auto acc);
[[nodiscard]] bool xae_t12e_fields_claim_p(auto ftys, auto tps, auto cx, int64_t depth);
[[nodiscard]] AlVal xae_t12e_under_map(auto ks, auto acc);
[[nodiscard]] AlVal xae_t12e_pseudo_params(auto ftys, auto acc);
[[nodiscard]] AlVal xae_t12e_butlast(auto xs, auto acc);
[[nodiscard]] AlVal xae_t12e_ctr_preds_for(auto texpr, auto smap, auto tpset, auto to, auto seen);
[[nodiscard]] AlVal xae_t12e_pat_slots_rec(auto its, auto rem, auto acc);
[[nodiscard]] AlVal xae_t12e_fv_push_slots(auto slots, auto sc, auto smap, auto stk);
[[nodiscard]] AlVal xae_t12e_sc_push_slots(auto slots, auto env, auto smap, auto stk);
[[nodiscard]] AlVal xae_t12e_wr_shadow_stk(auto stk, auto env);
[[nodiscard]] AlVal xae_t12e_wr_pat_list(auto ps, auto env, auto smap, auto tpset, auto acc);
[[nodiscard]] AlVal xae_t12e_wr_pat_rec(auto its, auto env, auto smap, auto tpset, auto acc);
[[nodiscard]] AlVal xae_t12e_wr_expr(auto e, auto env, auto smap, auto tpset);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_wr_split_ctrs(auto xs, auto acc);
[[nodiscard]] AlVal xae_t12e_wr_program(auto forms, auto smap);

/// Capability names a definite effect clause may carry (`!dyn` admits every effect, so it is never definite).
[[nodiscard]] bool xae_t12e_cap_name_p(auto s) {
  return (al_is_str(s) &&
    (al_equal(s, "!io") ||
      al_equal(s, "!fs-ro") ||
      al_equal(s, "!fs-rw") ||
      al_equal(s, "!fs") ||
      al_equal(s, "!net") ||
      al_equal(s, "!exec") ||
      al_equal(s, "!actors") ||
      al_equal(s, "!jit") ||
      al_equal(s, "!try") ||
      al_equal(s, "!ffi")));
}

/// True when every element of a proper list is a capability name.
[[nodiscard]] bool xae_t12e_all_caps_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t12e_cap_name_p(xae_t12s_nm(al_head(xs)))) {
    return xae_t12e_all_caps_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Lowercase capability names of a capability list.
[[nodiscard]] AlVal xae_t12e_cap_names(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return xae_t12s_uniq(al_reverse(acc), nullptr);
  } else {
    return xae_t12e_cap_names(al_tail(xs), al_cons(xae_t12s_nm(al_head(xs)), acc));
  }
}

/// Definite effect set of an effect clause or effect type argument: `!pure` is the empty set (nil), a capability
/// or a non-empty capability list is its names; an effect variable, `!dyn`, `()` or anything else is `unk`.
[[nodiscard]] AlVal xae_t12e_eff_of(auto x) {
  const auto nm = xae_t12s_nm(x);
  if (al_equal(nm, "!pure")) {
    return nullptr;
  } else if (xae_t12e_cap_name_p(nm)) {
    return al_list(nm);
  } else if (al_is_pair(x) && al_truthy(xae_proper_list_p(x)) && xae_t12e_all_caps_p(x)) {
    return xae_t12e_cap_names(x, nullptr);
  } else {
    return al_sym("unk");
  }
}

/// Union of two effect name lists.
[[nodiscard]] AlVal xae_t12e_union(auto a, auto b) {
  return xae_t12s_uniq(al_append(a, b), nullptr);
}

/// Compiler-style display of an effect set: `()` when empty, the single name, or a parenthesized list.
[[nodiscard]] std::string xae_t12e_eff_disp(auto effs) {
  if (al_is_null(effs)) {
    return "()";
  } else if (al_is_null(al_tail(effs))) {
    return al_head(effs);
  } else {
    return al_cat("(", xae_t12e_join(effs, ""), ")");
  }
}

/// Space-separated join of effect names in O(N) time.
[[nodiscard]] std::string xae_t12e_join(auto xs, std::string acc) {
  const auto joined = al_string_join(xs, " ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return al_cat(acc, " ", joined);
  }
}

/// Key under which the audit stores its struct table in its private copy of the declaration map.
[[nodiscard]] AlVal xae_t12e_skey() {
  return al_sym("__xa_t12s_structs");
}

/// Struct table entry #(params fields) of a lowercase struct name, or nil (params are lowercase strings, `!e` kept).
[[nodiscard]] AlVal xae_t12e_struct(auto nm, auto smap) {
  const auto tbl = al_get(smap, xae_t12e_skey());
  if (al_is_null(tbl)) {
    return nullptr;
  } else {
    return al_get(tbl, nm);
  }
}

/// Field type expressions of a struct form's field list, or `bad` when a field is not a plain `(name T ...)` spec.
[[nodiscard]] AlVal xae_t12e_field_tys(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (al_is_pair(fs) &&
    al_is_pair(al_head(fs)) &&
    al_truthy(xae_t12s_nm(al_head(al_head(fs)))) &&
    al_is_pair(al_tail(al_head(fs))) &&
    al_truthy(xae_proper_list_p(al_head(fs)))) {
    return xae_t12e_field_tys(al_tail(fs), al_cons(al_head(al_tail(al_head(fs))), acc));
  } else {
    return al_sym("bad");
  }
}

/// Lowercase names of a struct header's parameters.
[[nodiscard]] AlVal xae_t12e_hdr_params(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_t12e_hdr_params(al_tail(ps), al_cons(xae_t12s_nm(al_head(ps)), acc));
  }
}

/// Records one `struct` / `defstruct` form in the struct table; a malformed one, or a name declared twice, is
/// recorded as `bad` so no check relies on it.
[[nodiscard]] AlVal xae_t12e_add_struct(auto f, auto acc) {
  const auto hdr = al_head(al_tail(f));
  const auto nm = al_if(al_is_pair(hdr), [&]() { return xae_t12s_nm(al_head(hdr)); }, [&]() { return xae_t12s_nm(hdr); });
  const auto ps = al_if(al_is_pair(hdr), [&]() { return xae_t12e_hdr_params(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
  const auto fs = xae_t12e_field_tys(al_tail(al_tail(f)), nullptr);
  if (al_is_null(nm)) {
    return acc;
  } else if (al_has(acc, nm) || al_eq(fs, al_sym("bad")) || (!al_truthy(xae_proper_list_p(f)))) {
    return al_put(acc, nm, al_sym("bad"));
  } else {
    return al_put(acc, nm, std::vector<AlVal>{ps, fs});
  }
}

/// Collects every top-level struct declaration (inside `progn`, `module` and `__xa_mod_top` wrappers).
[[nodiscard]] AlVal xae_t12e_collect_structs(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xae_t12s_hd(f);
    if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_proper_list_p(f))) {
      return xae_t12e_collect_structs(al_tail(forms), xae_t12e_collect_structs(al_tail(f), acc));
    } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
      return xae_t12e_collect_structs(
        al_tail(forms),
        xae_t12e_collect_structs(al_list(al_nth(int64_t{2}, f)), acc)
      );
    } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) && al_is_pair(al_tail(f))) {
      return xae_t12e_collect_structs(al_tail(forms), xae_t12e_add_struct(f, acc));
    } else {
      return xae_t12e_collect_structs(al_tail(forms), acc);
    }
  }
}

/// The one effect parameter of a struct whose header declares exactly that (`(struct (Router !e) ...)`), or nil.
[[nodiscard]] AlVal xae_t12e_sole_eff_param(auto st) {
  if (al_is_vec(st) &&
    al_is_pair(al_at_c<0>(st)) &&
    al_is_null(al_tail(al_at_c<0>(st))) &&
    al_is_str(al_head(al_at_c<0>(st))) &&
    (al_len(al_head(al_at_c<0>(st))) > int64_t{1}) &&
    (al_at_c<0>(al_head(al_at_c<0>(st))) == int64_t{33})) {
    return al_head(al_at_c<0>(st));
  } else {
    return nullptr;
  }
}

/// Static type of an annotation the T12 table does not cover: `(S E)` on a struct whose only parameter is an effect
/// parameter, with a definite effect argument, is `#(nom s effs)`; a `fn` type with a definite effect clause is
/// `#(fnref effs)`; anything else is unknown.
[[nodiscard]] AlVal xae_t12e_app_sty(auto et, std::string hd, auto smap, auto tpset) {
  const auto n = xae_proper_list_len_loop(al_tail(et), int64_t{0});
  if (al_has(tpset, hd)) {
    return nullptr;
  } else if ((al_equal(hd, "fn") || al_equal(hd, "function")) && (n == int64_t{3})) {
    const auto ef = xae_t12e_eff_of(al_nth(int64_t{3}, et));
    if (al_eq(ef, al_sym("unk"))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("fnref"), ef};
    }
  } else if ((n == int64_t{1}) && (!(al_is_null(xae_t12e_sole_eff_param(xae_t12e_struct(hd, smap)))))) {
    const auto ef = xae_t12e_eff_of(al_head(al_tail(et)));
    if (al_eq(ef, al_sym("unk"))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("nom"), hd, ef};
    }
  } else {
    return nullptr;
  }
}

/// Display of a nominal effect type, `(router !io)`.
[[nodiscard]] std::string xae_t12e_nom_disp(auto s) {
  return al_cat("(", al_at_c<1>(s), " ", xae_t12e_eff_disp(al_at_c<2>(s)), ")");
}

/// Lower bound on the effects a reference to top-level function `nm` carries (nil when none is known).
[[nodiscard]] AlVal xae_t12e_fn_effs(std::string nm, auto cx) {
  return al_map_get_or(xae_t12s_cx_effmap(cx), nm, nullptr);
}

/// Static type of a free symbol naming a top-level function with a known non-empty effect, or nil.
[[nodiscard]] AlVal xae_t12e_sym_sty(std::string nm, auto cx) {
  const auto ef = xae_t12e_fn_effs(nm, cx);
  if (al_is_null(ef)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{al_sym("fnref"), ef};
  }
}

/// Static type of a `lambda` literal whose body definitely performs an effect, or nil.
[[nodiscard]] AlVal xae_t12e_lambda_sty(auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto ef = xae_t12e_scan(
      xae_t12e_push_all(
        xae_t12s_body(al_tail(args)),
        xae_t12s_bind_params(al_head(args), env, cx),
        nullptr
      ),
      cx,
      nullptr
    );
    if (al_is_null(ef)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("fnref"), ef};
    }
  }
}

/// Effects one constructor argument lends the struct's effect parameter `ep` through field type `fty`: a `fn`
/// field whose effect clause is `ep` takes the argument's function effects, a `(S2 ep)` field its nominal effects.
[[nodiscard]] AlVal xae_t12e_field_effs(auto fty, std::string ep, auto s) {
  if (!(al_is_pair(fty) && al_truthy(xae_proper_list_p(fty)))) {
    return nullptr;
  } else if ((al_equal(xae_t12s_hd(fty), "fn") || al_equal(xae_t12s_hd(fty), "function")) &&
    (xae_proper_list_len_loop(fty, int64_t{0}) == int64_t{4}) &&
    al_equal(xae_t12s_nm(al_nth(int64_t{3}, fty)), ep) &&
    al_eq(xae_t12s_tag(s), al_sym("fnref"))) {
    return al_at_c<1>(s);
  } else if ((xae_proper_list_len_loop(fty, int64_t{0}) == int64_t{2}) &&
    al_equal(xae_t12s_nm(al_head(al_tail(fty))), ep) &&
    al_eq(xae_t12s_tag(s), al_sym("nom")) &&
    al_equal(xae_t12s_hd(fty), al_at_c<1>(s))) {
    return al_at_c<2>(s);
  } else {
    return nullptr;
  }
}

/// Union of the effects every constructor argument lends the effect parameter, a lower bound on the instance's.
[[nodiscard]] AlVal xae_t12e_ctor_effs(auto ftys, auto args, std::string ep, auto env, auto cx, auto acc) {
  if ((!al_is_pair(ftys)) || (!al_is_pair(args))) {
    return acc;
  } else {
    return xae_t12e_ctor_effs(
      al_tail(ftys),
      al_tail(args),
      ep,
      env,
      cx,
      xae_t12e_union(
        acc,
        xae_t12e_field_effs(al_head(ftys), ep, xae_t12s_sty(al_head(args), env, cx))
      )
    );
  }
}

/// Static type of `(make-S a ...)` for a struct whose only parameter is an effect parameter: `#(nom s effs)` with
/// the effects its arguments lend that parameter (a lower bound), or nil for any other call.
[[nodiscard]] AlVal xae_t12e_ctor_sty(std::string hn, auto args, auto env, auto cx) {
  if (!((al_len(hn) > int64_t{5}) && al_equal(al_sub(hn, int64_t{0}, int64_t{5}), "make-"))) {
    return nullptr;
  } else {
    const auto sn = al_sub(hn, int64_t{5}, al_len(hn));
    const auto st = xae_t12e_struct(sn, xae_t12s_cx_smap(cx));
    const auto ep = xae_t12e_sole_eff_param(st);
    if (al_is_null(ep) ||
      (al_map_get_or(xae_t12s_cx_counts(cx), hn, int64_t{0}) > int64_t{0}) ||
      (!(xae_proper_list_len_loop(args, int64_t{0}) == xae_proper_list_len_loop(al_at_c<1>(st), int64_t{0})))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_sym("nom"),
        sn,
        xae_t12e_ctor_effs(al_at_c<1>(st), args, ep, env, cx, nullptr),
      };
    }
  }
}

/// Nominal element type shared by every element of a container literal, effects unioned, or nil when an element
/// is not a nominal effect type of the same struct.
[[nodiscard]] AlVal xae_t12e_noms_join(auto xs, auto env, auto cx, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    const auto s = xae_t12s_sty(al_head(xs), env, cx);
    if (!(al_eq(xae_t12s_tag(s), al_sym("nom")))) {
      return nullptr;
    } else if (al_is_null(acc)) {
      return xae_t12e_noms_join(al_tail(xs), env, cx, s);
    } else if (al_equal(al_at_c<1>(s), al_at_c<1>(acc))) {
      return xae_t12e_noms_join(
        al_tail(xs),
        env,
        cx,
        std::vector<AlVal>{
          al_sym("nom"),
          al_at_c<1>(s),
          xae_t12e_union(al_at_c<2>(acc), al_at_c<2>(s)),
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Static type of a `(vec e ...)` / `(list e ...)` literal of nominal effect values: `#(vlit nom n)` or `#(llit nom)`
/// (flow checks only: `car` of a heterogeneous list keeps its first element's type, never this join).
[[nodiscard]] AlVal xae_t12e_lit_sty(std::string hn, auto args, auto env, auto cx) {
  const auto j = al_if(al_is_pair(args), [&]() { return xae_t12e_noms_join(args, env, cx, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(j)) {
    return nullptr;
  } else if (al_equal(hn, "vec")) {
    return std::vector<AlVal>{al_sym("vlit"), j, xae_proper_list_len_loop(args, int64_t{0})};
  } else {
    return std::vector<AlVal>{al_sym("llit"), j};
  }
}

/// Effects every call of a builtin performs, from the capability table the runtime check uses (`xae-bi-cap-name`,
/// mirroring the compiler's `xa-op-required-cap`): `!io`, `!fs-rw`, ... or the parts of a composite such as `io+fs-ro`.
[[nodiscard]] AlVal xae_t12e_bi_effs(std::string hn) {
  const auto cn = xae_bi_cap_name(hn);
  if (al_is_null(cn)) {
    return nullptr;
  } else {
    return xae_t12e_cap_parts(cn, int64_t{0}, int64_t{0}, nullptr);
  }
}

/// Splits a capability name on `+` into `!`-prefixed effect names.
[[nodiscard]] AlVal xae_t12e_cap_parts(std::string cn, int64_t start, int64_t i, auto acc) {
  if (i >= al_len(cn)) {
    return al_reverse(al_cons(al_cat("!", al_sub(cn, start, i)), acc));
  } else if (al_at(cn, i) == int64_t{43}) {
    return xae_t12e_cap_parts(
      cn,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat("!", al_sub(cn, start, i)), acc)
    );
  } else {
    return xae_t12e_cap_parts(cn, start, al_fx_add(i, int64_t{1}), acc);
  }
}

/// Pushes every expression of a body onto the effect-scan worklist under scope `env`.
[[nodiscard]] AlVal xae_t12e_push_all(auto xs, auto env, auto rem) {
  if (!al_is_pair(xs)) {
    return rem;
  } else {
    return xae_t12e_push_all(al_tail(xs), env, al_cons(al_cons(al_head(xs), env), rem));
  }
}

/// Scope with every symbol of a binder list or pattern bound as an unknown local (over-shadowing only hides calls).
[[nodiscard]] AlVal xae_t12e_shadow(auto x, auto env) {
  return xae_t12s_bind_all_syms(al_list(x), env);
}

/// Scope with the name of every `let` binding bound as an unknown local.
[[nodiscard]] AlVal xae_t12e_shadow_bnds(auto bnds, auto env) {
  if (!al_is_pair(bnds)) {
    return env;
  } else {
    const auto nm = xae_t12s_bnd_name(al_head(bnds));
    return xae_t12e_shadow_bnds(
      al_tail(bnds),
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return al_put(env, nm, nullptr); })
    );
  }
}

/// Pushes every `let` binding initializer onto the effect-scan worklist under scope `env`.
[[nodiscard]] AlVal xae_t12e_push_inits(auto bnds, auto env, auto rem) {
  if (!al_is_pair(bnds)) {
    return rem;
  } else {
    return xae_t12e_push_inits(
      al_tail(bnds),
      env,
      al_if((al_is_pair(al_head(bnds)) && al_is_pair(al_tail(al_head(bnds)))), [&]() { return al_cons(al_cons(al_head(al_tail(al_head(bnds))), env), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes the bodies of `case` clauses (never their unevaluated keys) onto the effect-scan worklist.
[[nodiscard]] AlVal xae_t12e_push_arms(auto cls, auto env, auto rem) {
  if (!al_is_pair(cls)) {
    return rem;
  } else {
    return xae_t12e_push_arms(
      al_tail(cls),
      env,
      al_if(al_is_pair(al_head(cls)), [&]() { return xae_t12e_push_all(al_tail(al_head(cls)), env, rem); }, [&]() { return rem; })
    );
  }
}

/// Effects the head call of one form performs itself: an unshadowed effectful builtin, a top-level function with a
/// known effect, or `funcall` / `apply` of a local whose declared `fn` type carries one.
[[nodiscard]] AlVal xae_t12e_head_effs(std::string hn, auto args, auto env, auto cx) {
  if (al_has(env, hn)) {
    return nullptr;
  } else if (al_truthy(xae_t12s_bi_p(hn, env, cx))) {
    if ((al_equal(hn, "funcall") || al_equal(hn, "apply")) &&
      al_is_pair(args) &&
      al_is_sym(al_head(args))) {
      const auto s = xae_t12s_sty(al_head(args), env, cx);
      if (al_eq(xae_t12s_tag(s), al_sym("fnref"))) {
        return al_at_c<1>(s);
      } else {
        return nullptr;
      }
    } else {
      return xae_t12e_bi_effs(hn);
    }
  } else {
    return xae_t12e_fn_effs(hn, cx);
  }
}

/// Worklist scan collecting a lower bound on the effects evaluating the queued `(expr . scope)` items performs.
/// Bodies of `lambda`s an expression merely creates are latent and skipped, except a `lambda` applied directly by
/// `funcall`; quoted data, `case` keys, nested definitions and pattern-binding forms are skipped too.
[[nodiscard]] AlVal xae_t12e_scan(auto stk, auto cx, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto e = al_head(al_head(stk));
    const auto env = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hn = xae_t12s_hd(e);
    if (!al_is_pair(e)) {
      return xae_t12e_scan(rem, cx, acc);
    } else if (al_is_null(hn)) {
      return xae_t12e_scan(xae_t12e_push_all(e, env, rem), cx, acc);
    } else if (al_has(env, hn)) {
      return xae_t12e_scan(xae_t12e_push_all(al_tail(e), env, rem), cx, acc);
    } else if (al_truthy(xae_t12s_opaque_p(hn)) ||
      al_truthy(xae_t12s_def_head_p(hn)) ||
      al_equal(hn, "lambda") ||
      al_equal(hn, "match") ||
      al_equal(hn, "recv-match")) {
      return xae_t12e_scan(rem, cx, acc);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(al_tail(e))) {
      const auto env2 = xae_t12e_shadow_bnds(al_head(al_tail(e)), env);
      return xae_t12e_scan(
        xae_t12e_push_inits(
          al_head(al_tail(e)),
          al_if(al_equal(hn, "let*"), [&]() { return env2; }, [&]() { return env; }),
          xae_t12e_push_all(al_tail(al_tail(e)), env2, rem)
        ),
        cx,
        acc
      );
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      return xae_t12e_scan(
        al_cons(al_cons(al_nth(int64_t{2}, e), env), xae_t12e_push_all(
          al_tail(al_tail(al_tail(e))),
          xae_t12e_shadow(al_head(al_tail(e)), env),
          rem
        )),
        cx,
        acc
      );
    } else if (al_equal(hn, "let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "mv-let")) {
      return xae_t12e_scan(rem, cx, acc);
    } else if (al_equal(hn, "case")) {
      return xae_t12e_scan(
        al_if(al_is_pair(al_tail(e)), [&]() { return al_cons(al_cons(al_head(al_tail(e)), env), xae_t12e_push_arms(al_tail(al_tail(e)), env, rem)); }, [&]() { return rem; }),
        cx,
        acc
      );
    } else if (al_equal(hn, "funcall") &&
      al_truthy(xae_t12s_bi_p(hn, env, cx)) &&
      al_is_pair(al_tail(e)) &&
      al_equal(xae_t12s_hd(al_head(al_tail(e))), "lambda") &&
      al_is_pair(al_tail(al_head(al_tail(e))))) {
      return xae_t12e_scan(
        xae_t12e_push_all(
          xae_t12s_body(al_tail(al_tail(al_head(al_tail(e))))),
          xae_t12s_bind_params(al_head(al_tail(al_head(al_tail(e)))), env, cx),
          xae_t12e_push_all(al_tail(al_tail(e)), env, rem)
        ),
        cx,
        acc
      );
    } else {
      return xae_t12e_scan(
        xae_t12e_push_all(al_tail(e), env, rem),
        cx,
        xae_t12e_union(acc, xae_t12e_head_effs(hn, al_tail(e), env, cx))
      );
    }
  }
}

/// Top-level definitions in program order (inside `progn`, `module` and `__xa_mod_top` wrappers).
[[nodiscard]] AlVal xae_t12e_top_defs(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xae_t12s_hd(f);
    if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_proper_list_p(f))) {
      return xae_t12e_top_defs(al_tail(forms), xae_t12e_top_defs(al_tail(f), acc));
    } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
      return xae_t12e_top_defs(
        al_tail(forms),
        xae_t12e_top_defs(al_list(al_nth(int64_t{2}, f)), acc)
      );
    } else if (al_truthy(xae_t12s_def_head_p(hn)) && (!al_is_null(xae_t12s_def_name(f)))) {
      return xae_t12e_top_defs(al_tail(forms), al_cons(f, acc));
    } else {
      return xae_t12e_top_defs(al_tail(forms), acc);
    }
  }
}

/// Effects one top-level definition's body definitely performs, under the current effect table; nil for a name
/// defined more than once or a header with effect parameters (its effect depends on the call).
[[nodiscard]] AlVal xae_t12e_def_effs(auto f, auto cx) {
  const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
  const auto nm = xae_t12s_def_name(f);
  if ((al_map_get_or(xae_t12s_cx_counts(cx), nm, int64_t{0}) > int64_t{1}) ||
    (!al_is_null(al_at_c<3>(hinfo)))) {
    return nullptr;
  } else {
    const auto cx2 = std::vector<AlVal>{
      al_str(al_at_c<0>(hinfo)),
      al_at_c<2>(hinfo),
      xae_t12s_cx_sigs(cx),
      xae_t12s_cx_smap(cx),
      xae_t12s_cx_counts(cx),
      xae_t12s_cx_effmap(cx),
    };
    return xae_t12e_scan(
      xae_t12e_push_all(
        xae_t12s_body(al_tail(al_tail(al_tail(f)))),
        xae_t12s_bind_params(al_nth(int64_t{2}, f), AlMap{}, cx2),
        nullptr
      ),
      cx2,
      nullptr
    );
  }
}

/// One round over the top-level definitions: returns (values effmap changed).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_effs_round(auto defs, auto cx, auto effmap, bool changed) {
  if (!al_is_pair(defs)) {
    return std::make_tuple(effmap, changed);
  } else {
    const auto cx1 = std::vector<AlVal>{
      nullptr,
      AlMap{},
      xae_t12s_cx_sigs(cx),
      xae_t12s_cx_smap(cx),
      xae_t12s_cx_counts(cx),
      effmap,
    };
    const auto nm = xae_t12s_def_name(al_head(defs));
    const auto old = al_map_get_or(effmap, nm, nullptr);
    const auto new_ = xae_t12e_union(old, xae_t12e_def_effs(al_head(defs), cx1));
    if (xae_proper_list_len_loop(new_, int64_t{0}) == xae_proper_list_len_loop(old, int64_t{0})) {
      return xae_t12e_effs_round(al_tail(defs), cx, effmap, changed);
    } else {
      return xae_t12e_effs_round(al_tail(defs), cx, al_put(effmap, nm, new_), true);
    }
  }
}

/// Least fixpoint of the per-definition effect lower bounds across the call graph (bounded rounds; stopping early
/// only leaves effects out, which never refuses a program).
[[nodiscard]] AlVal xae_t12e_effmap(auto defs, auto cx, auto effmap, int64_t rounds) {
  if (rounds <= int64_t{0}) {
    return effmap;
  } else {
    const auto [m2, changed] = xae_t12e_effs_round(defs, cx, effmap, false);
    if (al_truthy(changed)) {
      return xae_t12e_effmap(defs, cx, m2, al_fx_sub(rounds, int64_t{1}));
    } else {
      return m2;
    }
  }
}

/// True when an annotation makes a definite POSITIVE effect claim that the compiler's `xa-gtyp-eff-claim-p` also
/// sees: a definite effect argument of a declared struct, a `fn` type with a definite effect clause (or a claiming
/// result), a builtin container, nullable or handle wrapping one, or a declared struct whose fields claim one.
[[nodiscard]] bool xae_t12e_claim_p(auto te, auto tps, auto cx, int64_t depth) {
  const auto et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, int64_t{32});
  if ((depth <= int64_t{0}) || al_is_null(et)) {
    return false;
  } else if (al_is_sym(et)) {
    if (al_has(tps, xae_t12s_nm(et))) {
      return false;
    } else {
      return xae_t12e_struct_claim_p(xae_t12s_nm(et), cx, depth);
    }
  } else if (!(al_is_pair(et) && al_truthy(xae_proper_list_p(et)) && al_truthy(xae_t12s_nm(al_head(et))))) {
    return false;
  } else if (al_has(tps, xae_t12s_hd(et))) {
    return false;
  } else {
    return xae_t12e_claim_app_p(et, xae_t12s_hd(et), tps, cx, depth);
  }
}

/// `xae-t12e-claim-p` for a type constructor application.
[[nodiscard]] bool xae_t12e_claim_app_p(auto et, std::string hd, auto tps, auto cx, int64_t depth) {
  const auto n = xae_proper_list_len_loop(al_tail(et), int64_t{0});
  if (al_equal(hd, "fn") || al_equal(hd, "function")) {
    if (n == int64_t{3}) {
      return ((!(al_eq(xae_t12e_eff_of(al_nth(int64_t{3}, et)), al_sym("unk")))) ||
        xae_t12e_claim_p(al_nth(int64_t{2}, et), tps, cx, al_fx_sub(depth, int64_t{1})));
    } else if (n == int64_t{2}) {
      return xae_t12e_claim_p(al_nth(int64_t{2}, et), tps, cx, al_fx_sub(depth, int64_t{1}));
    } else {
      return false;
    }
  } else if (al_equal(hd, "vec") ||
    al_equal(hd, "list") ||
    al_equal(hd, "pvec") ||
    al_equal(hd, "?") ||
    al_equal(hd, "pid")) {
    return ((n >= int64_t{1}) &&
      xae_t12e_claim_p(al_head(al_tail(et)), tps, cx, al_fx_sub(depth, int64_t{1})));
  } else if (al_equal(hd, "map")) {
    return ((n == int64_t{2}) &&
      xae_t12e_claim_p(al_nth(int64_t{2}, et), tps, cx, al_fx_sub(depth, int64_t{1})));
  } else if (al_is_vec(xae_t12e_struct(hd, xae_t12s_cx_smap(cx)))) {
    return (xae_t12e_pos_eff_arg_p(hd, al_tail(et), int64_t{0}, xae_t12s_cx_smap(cx)) ||
      xae_t12e_struct_claim_p(hd, cx, depth));
  } else {
    return false;
  }
}

/// True when some definite effect argument (`!pure`, a capability or a capability list) of `(S a0 a1 ...)` sits at a
/// parameter of struct `S` that occurs in a positive position of its fields: an effect parameter used only where the
/// holder supplies values (a callback's parameter) makes no positive claim, as in the compiler's variance rule.
[[nodiscard]] bool xae_t12e_pos_eff_arg_p(std::string sn, auto args, int64_t idx, auto smap) {
  if (!al_is_pair(args)) {
    return false;
  } else if ((al_is_sym(al_head(args)) || al_is_pair(al_head(args))) &&
    (!(al_eq(xae_t12e_eff_of(al_head(args)), al_sym("unk")))) &&
    al_truthy(al_head(xae_t12e_param_pol(sn, idx, smap, int64_t{6})))) {
    return true;
  } else {
    return xae_t12e_pos_eff_arg_p(sn, al_tail(args), al_fx_add(idx, int64_t{1}), smap);
  }
}

/// Polarity of parameter `idx` of declared struct `sn` across its field types, as `(positive-p . negative-p)`: a field
/// reads positively, a function type's parameters flip, its result and effect keep the polarity, builtin containers
/// keep it, a nested declared struct applies its own parameter's polarity, and any other type constructor is not
/// looked into (no occurrence). Depth-bounded; an unknown struct or index is `(nil . nil)`.
[[nodiscard]] AlVal xae_t12e_param_pol(std::string sn, int64_t idx, auto smap, int64_t depth) {
  const auto st = xae_t12e_struct(sn, smap);
  if ((depth <= int64_t{0}) ||
    (!al_is_vec(st)) ||
    (idx >= xae_proper_list_len_loop(al_at_c<0>(st), int64_t{0}))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xae_t12e_occ(
      xae_t12e_push_pol(al_at_c<1>(st), true, nullptr),
      al_nth(idx, al_at_c<0>(st)),
      smap,
      depth,
      al_cons(nullptr, nullptr)
    );
  }
}

/// Pushes each type of a list onto the polarity worklist with polarity `pol`.
[[nodiscard]] AlVal xae_t12e_push_pol(auto xs, bool pol, auto rem) {
  if (!al_is_pair(xs)) {
    return rem;
  } else {
    return xae_t12e_push_pol(al_tail(xs), pol, al_cons(al_cons(al_head(xs), pol), rem));
  }
}

/// Pushes the arguments of a nested declared struct application, each with the polarity its parameter has there.
[[nodiscard]] AlVal xae_t12e_push_nested(std::string sn, auto args, int64_t idx, bool pol, auto smap, int64_t depth, auto rem) {
  if (!al_is_pair(args)) {
    return rem;
  } else {
    const auto pp = xae_t12e_param_pol(sn, idx, smap, al_fx_sub(depth, int64_t{1}));
    const auto r1 = al_if(al_truthy(al_head(pp)), [&]() { return al_cons(al_cons(al_head(args), pol), rem); }, [&]() { return rem; });
    const auto r2 = al_if(al_truthy(al_tail(pp)), [&]() { return al_cons(al_cons(al_head(args), (!pol)), r1); }, [&]() { return r1; });
    return xae_t12e_push_nested(
      sn,
      al_tail(args),
      al_fx_add(idx, int64_t{1}),
      pol,
      smap,
      depth,
      r2
    );
  }
}

/// Worklist of `(type . positive-p)` items accumulating whether parameter `target` occurs positively / negatively.
[[nodiscard]] AlVal xae_t12e_occ(auto stk, auto target, auto smap, int64_t depth, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto ty = al_head(al_head(stk));
    const auto pol = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hd = xae_t12s_hd(ty);
    if (al_is_sym(ty)) {
      return xae_t12e_occ(
        rem,
        target,
        smap,
        depth,
        [&]() -> AlVal {
          if (al_equal(xae_t12s_nm(ty), target)) {
            if (al_truthy(pol)) {
              return al_cons(true, al_tail(acc));
            } else {
              return al_cons(al_head(acc), true);
            }
          } else {
            return acc;
          }
        }()
      );
    } else if (!(al_is_pair(ty) && al_truthy(xae_proper_list_p(ty)))) {
      return xae_t12e_occ(rem, target, smap, depth, acc);
    } else if (al_is_null(hd)) {
      return xae_t12e_occ(xae_t12e_push_pol(ty, al_truthy(pol), rem), target, smap, depth, acc);
    } else if (al_equal(hd, "fn") || al_equal(hd, "function")) {
      return xae_t12e_occ(
        xae_t12e_push_pol(
          al_if(al_is_pair(al_tail(ty)), [&]() { return al_tail(al_tail(ty)); }, [&]() { return nullptr; }),
          al_truthy(pol),
          xae_t12e_push_pol(
            al_if(al_is_pair(al_tail(ty)), [&]() { return al_head(al_tail(ty)); }, [&]() { return nullptr; }),
            (!al_truthy(pol)),
            rem
          )
        ),
        target,
        smap,
        depth,
        acc
      );
    } else if (al_equal(hd, "vec") ||
      al_equal(hd, "list") ||
      al_equal(hd, "pvec") ||
      al_equal(hd, "?") ||
      al_equal(hd, "map") ||
      al_equal(hd, "or")) {
      return xae_t12e_occ(
        xae_t12e_push_pol(al_tail(ty), al_truthy(pol), rem),
        target,
        smap,
        depth,
        acc
      );
    } else if (al_is_vec(xae_t12e_struct(hd, smap))) {
      return xae_t12e_occ(
        xae_t12e_push_nested(hd, al_tail(ty), int64_t{0}, al_truthy(pol), smap, depth, rem),
        target,
        smap,
        depth,
        acc
      );
    } else {
      return xae_t12e_occ(rem, target, smap, depth, acc);
    }
  }
}

/// True when a declared struct's own field types make a definite positive claim (its own parameters claim nothing).
[[nodiscard]] bool xae_t12e_struct_claim_p(auto nm, auto cx, int64_t depth) {
  const auto st = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return xae_t12e_struct(nm, xae_t12s_cx_smap(cx)); });
  return (al_is_vec(st) &&
    xae_t12e_fields_claim_p(
      al_at_c<1>(st),
      xae_t12e_tpset(al_at_c<0>(st), AlMap{}),
      cx,
      al_fx_sub(depth, int64_t{1})
    ));
}

/// Set of a struct header's parameter names.
[[nodiscard]] AlVal xae_t12e_tpset(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xae_t12e_tpset(
      al_tail(ps),
      al_if(al_is_null(al_head(ps)), [&]() { return acc; }, [&]() { return al_put(acc, al_head(ps), true); })
    );
  }
}

/// True when some field type makes a definite positive claim.
[[nodiscard]] bool xae_t12e_fields_claim_p(auto ftys, auto tps, auto cx, int64_t depth) {
  if (!al_is_pair(ftys)) {
    return false;
  } else if (xae_t12e_claim_p(al_head(ftys), tps, cx, depth)) {
    return true;
  } else {
    return xae_t12e_fields_claim_p(al_tail(ftys), tps, cx, depth);
  }
}

/// True when nominal source `s` (`#(nom n effs)`) with a non-empty effect lower bound meets a target that resolves
/// to the same struct applied to `!pure`.
[[nodiscard]] bool xae_t12e_nom_pure_bad_p(auto te, auto tps, auto s, auto cx) {
  const auto et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, int64_t{32});
  return (al_eq(xae_t12s_tag(s), al_sym("nom")) &&
    (!al_is_null(al_at_c<2>(s))) &&
    al_is_pair(et) &&
    al_truthy(xae_proper_list_p(et)) &&
    (xae_proper_list_len_loop(et, int64_t{0}) == int64_t{2}) &&
    al_equal(xae_t12s_hd(et), al_at_c<1>(s)) &&
    (!(al_has(tps, al_at_c<1>(s)))) &&
    al_is_null(xae_t12e_eff_of(al_head(al_tail(et)))) &&
    (!(al_eq(xae_t12e_eff_of(al_head(al_tail(et))), al_sym("unk")))) &&
    al_truthy(al_head(xae_t12e_param_pol(al_at_c<1>(s), int64_t{0}, xae_t12s_cx_smap(cx), int64_t{6}))));
}

/// Element type of a resolved `(vec T ...)` / `(list T)` target with head `hd`, or nil.
[[nodiscard]] AlVal xae_t12e_elem_of(auto te, auto tps, auto cx, std::string hd) {
  const auto et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, int64_t{32});
  if (al_is_pair(et) &&
    al_truthy(xae_proper_list_p(et)) &&
    al_equal(xae_t12s_hd(et), hd) &&
    al_is_pair(al_tail(et)) &&
    (al_equal(hd, "vec") || al_is_null(al_tail(al_tail(et))))) {
    return al_head(al_tail(et));
  } else {
    return nullptr;
  }
}

/// Element type of a source container type: a vector or list literal's join, or a declared container's element.
[[nodiscard]] AlVal xae_t12e_src_elem(auto s) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("vlit")) || al_eq(tg, al_sym("llit")) || al_eq(tg, al_sym("lst"))) {
    return al_at_c<1>(s);
  } else if (al_eq(tg, al_sym("bare")) && (al_len(s) > int64_t{3})) {
    return al_at_c<3>(s);
  } else if (al_eq(tg, al_sym("vn")) && (al_len(s) > int64_t{4})) {
    return al_at_c<4>(s);
  } else {
    return nullptr;
  }
}

/// Display of a source type for an effect-flow diagnostic, `(vec (router !io))` style.
[[nodiscard]] std::string xae_t12e_src_disp(auto s) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("nom"))) {
    return xae_t12e_nom_disp(s);
  } else if (al_eq(tg, al_sym("vlit"))) {
    return al_cat("(vec ", xae_t12e_nom_disp(al_at_c<1>(s)), ")");
  } else if (al_eq(tg, al_sym("llit")) || al_eq(tg, al_sym("lst"))) {
    return al_cat("(list ", xae_t12e_src_disp(al_at_c<1>(s)), ")");
  } else if (al_eq(tg, al_sym("any"))) {
    return "any";
  } else {
    return xae_t12s_disp(s);
  }
}

/// True when a source value carrying a definite effect cannot flow into the target: a nominal effect value, or a
/// vector / list whose nominal elements carry one, against the same struct applied to `!pure`.
[[nodiscard]] bool xae_t12e_eff_src_bad_p(auto te, auto tps, auto s, auto cx) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("nom"))) {
    return xae_t12e_nom_pure_bad_p(te, tps, s, cx);
  } else if (al_eq(tg, al_sym("vlit")) || al_eq(tg, al_sym("bare")) || al_eq(tg, al_sym("vn"))) {
    const auto el = xae_t12e_elem_of(te, tps, cx, "vec");
    return ((!al_is_null(el)) && xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx));
  } else if (al_eq(tg, al_sym("llit")) || al_eq(tg, al_sym("lst"))) {
    const auto el = xae_t12e_elem_of(te, tps, cx, "list");
    return ((!al_is_null(el)) && xae_t12e_nom_pure_bad_p(el, tps, xae_t12e_src_elem(s), cx));
  } else {
    return false;
  }
}

/// Display of a target annotation: call-site length and type parameters print as `_`, and a bare declared struct
/// prints as `struct:<name>`, as in the compiler's diagnostics.
[[nodiscard]] std::string xae_t12e_tgt_disp(auto te, auto tps, auto cx, bool call) {
  const auto et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, int64_t{32});
  if (al_is_sym(et) &&
    (!(al_has(tps, xae_t12s_nm(et)))) &&
    al_is_vec(xae_t12e_struct(xae_t12s_nm(et), xae_t12s_cx_smap(cx)))) {
    return al_cat("struct:", xae_t12s_nm(et));
  } else if (al_is_null(et)) {
    return xae_t12s_fmt(te);
  } else if (call) {
    return xae_t12s_fmt(xae_t12s_subst(et, xae_t12e_under_map(al_map_keys(tps), AlMap{})));
  } else {
    return xae_t12s_fmt(et);
  }
}

/// Maps each type parameter name to the `_` placeholder.
[[nodiscard]] AlVal xae_t12e_under_map(auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    return xae_t12e_under_map(al_tail(ks), al_put(acc, al_head(ks), al_sym("_")));
  }
}

/// Error text when source type `s` cannot flow into target annotation `te` for an effect reason, else nil: a value
/// with a definite effect against a `!pure` claim, or a definitely-`any` value against any definite positive claim.
[[nodiscard]] AlVal xae_t12e_flow_bad(auto te, auto tps, auto s, auto cx, bool call) {
  if (al_is_null(te) || al_is_null(s)) {
    return nullptr;
  } else if (al_eq(xae_t12s_tag(s), al_sym("any"))) {
    if (xae_t12e_claim_p(te, tps, cx, int64_t{8})) {
      return al_cat("expected ", xae_t12e_tgt_disp(te, tps, cx, call), ", got any");
    } else {
      return nullptr;
    }
  } else if (xae_t12e_eff_src_bad_p(te, tps, s, cx)) {
    return al_cat("expected ", xae_t12e_tgt_disp(te, tps, cx, call), ", got ", xae_t12e_src_disp(s));
  } else {
    return nullptr;
  }
}

/// Definite effect set of a target that resolves to a `fn` type with a definite effect clause (nil for `!pure`),
/// or `unk` for every other target.
[[nodiscard]] AlVal xae_t12e_fn_eff(auto te, auto tps, auto cx) {
  const auto et = xae_t12s_resolve(te, xae_t12s_cx_smap(cx), tps, int64_t{32});
  if (al_is_pair(et) &&
    al_truthy(xae_proper_list_p(et)) &&
    (al_equal(xae_t12s_hd(et), "fn") || al_equal(xae_t12s_hd(et), "function")) &&
    (xae_proper_list_len_loop(et, int64_t{0}) == int64_t{4})) {
    return xae_t12e_eff_of(al_nth(int64_t{3}, et));
  } else {
    return al_sym("unk");
  }
}

/// Checks one call argument of static type `s` against parameter annotation `te`. A `fn` parameter with a definite
/// effect clause refuses a definitely-`any` value, and a pure one also a function with a definite effect, with the
/// compiler's capability diagnostics; every other target goes through `xae-t12e-flow-bad`.
[[nodiscard]] AlVal xae_t12e_chk_arg(std::string callee, auto te, auto tps, auto s, auto cx) {
  const auto fe = al_if(al_is_null(te), [&]() { return al_sym("unk"); }, [&]() { return xae_t12e_fn_eff(te, tps, cx); });
  if (al_is_null(te)) {
    return true;
  } else if (al_eq(fe, al_sym("unk"))) {
    const auto bad = xae_t12e_flow_bad(te, tps, s, cx, true);
    if (al_is_null(bad)) {
      return true;
    } else {
      return xae_t12s_fail(cx, al_cat("argument to ", callee, " ", bad));
    }
  } else if (al_eq(xae_t12s_tag(s), al_sym("any"))) {
    return xae_raise(al_cat("Capability error in ", xae_t12s_cx_fn(cx), ": polymorphic or dynamic effect argument to ", callee, " exceeds expected ", xae_t12e_eff_disp(fe)));
  } else if (al_is_null(fe) && al_eq(xae_t12s_tag(s), al_sym("fnref")) && (!al_is_null(al_at_c<1>(s)))) {
    return xae_raise(al_cat("Capability error in ", xae_t12s_cx_fn(cx), ": argument to ", callee, " has effect ", xae_t12e_eff_disp(al_at_c<1>(s)), " exceeding expected ()"));
  } else {
    return true;
  }
}

/// Constructor signatures for structs without parameters: `make-<s>` takes the declared field types in order
/// (a generic struct's fields mention its parameters, so its constructor is not checked this way).
[[nodiscard]] AlVal xae_t12e_ctor_sigs(auto ks, auto smap, auto counts, auto sigs) {
  if (!al_is_pair(ks)) {
    return sigs;
  } else {
    const auto st = xae_t12e_struct(al_head(ks), smap);
    const auto cn = al_cat("make-", al_head(ks));
    return xae_t12e_ctor_sigs(
      al_tail(ks),
      smap,
      counts,
      [&]() -> AlVal {
        if (al_is_vec(st) &&
          al_is_null(al_at_c<0>(st)) &&
          (!(al_has(sigs, cn))) &&
          (al_map_get_or(counts, cn, int64_t{0}) == int64_t{0})) {
          return al_put(sigs, cn, std::vector<AlVal>{
            AlMap{},
            xae_t12s_param_stys(
              xae_t12e_pseudo_params(al_at_c<1>(st), nullptr),
              smap,
              AlMap{},
              nullptr
            ),
            nullptr,
            xae_proper_list_len_loop(al_at_c<1>(st), int64_t{0}),
            al_at_c<1>(st),
          });
        } else {
          return sigs;
        }
      }()
    );
  }
}

/// Field types as `(f T)` pseudo parameter specs, for `xae-t12s-param-stys`.
[[nodiscard]] AlVal xae_t12e_pseudo_params(auto ftys, auto acc) {
  if (!al_is_pair(ftys)) {
    return al_reverse(acc);
  } else {
    return xae_t12e_pseudo_params(al_tail(ftys), al_cons(al_list(al_sym("f"), al_head(ftys)), acc));
  }
}

/// Raw parameter annotations and type-parameter set of a callee form whose signature is certain: an unshadowed
/// top-level definition (or generated constructor) name, or a `lambda` literal with a positional parameter list.
[[nodiscard]] AlVal xae_t12e_callee_ptes(auto f, auto env, auto cx) {
  if (al_is_sym(f)) {
    const auto nm = xae_t12s_nm(f);
    const auto sig = al_if((al_is_null(nm) || al_has(env, nm)), [&]() { return nullptr; }, [&]() { return al_get(xae_t12s_cx_sigs(cx), nm); });
    if (al_is_vec(sig)) {
      return al_cons(al_at_c<4>(sig), al_at_c<0>(sig));
    } else {
      return nullptr;
    }
  } else if (al_equal(xae_t12s_hd(f), "lambda") &&
    (!(al_has(env, "lambda"))) &&
    al_is_pair(al_tail(f)) &&
    (!al_truthy(xae_t12s_variadic_p(al_head(al_tail(f)))))) {
    return al_cons(xae_t12_raw_param_tys(al_head(al_tail(f)), nullptr), xae_t12s_cx_tps(cx));
  } else {
    return nullptr;
  }
}

/// Checks each argument against the matching parameter annotation for the effect-claim rules only.
[[nodiscard]] AlVal xae_t12e_chk_each(std::string callee, auto ptes, auto tps, auto args, auto env, auto cx) {
  if ((!al_is_pair(ptes)) || (!al_is_pair(args))) {
    return true;
  } else {
    (void)(xae_t12e_chk_arg(callee, al_head(ptes), tps, xae_t12s_sty(al_head(args), env, cx), cx));
    return xae_t12e_chk_each(callee, al_tail(ptes), tps, al_tail(args), env, cx);
  }
}

/// Checks `(funcall f a ...)` of a callee with a certain signature against its parameters' effect claims, reporting
/// the compiler's `argument to funcall` / `argument to apply` diagnostics.
[[nodiscard]] AlVal xae_t12e_chk_funcall(std::string callee, auto f, auto args, auto env, auto cx) {
  const auto pr = xae_t12e_callee_ptes(f, env, cx);
  if (al_is_null(pr) ||
    (!(xae_proper_list_len_loop(al_head(pr), int64_t{0}) == xae_proper_list_len_loop(args, int64_t{0})))) {
    return true;
  } else {
    return xae_t12e_chk_each(callee, al_head(pr), al_tail(pr), args, env, cx);
  }
}

/// Checks `(apply f a ... (list b ...))` whose spread argument is a literal list, as the call it spreads into.
[[nodiscard]] AlVal xae_t12e_chk_apply(auto f, auto rest, auto env, auto cx) {
  const auto lst = xae_t12s_last(rest);
  if (al_equal(xae_t12s_hd(lst), "list") &&
    (!(al_has(env, "list"))) &&
    al_truthy(xae_proper_list_p(lst))) {
    return xae_t12e_chk_funcall(
      "apply",
      f,
      al_append(xae_t12e_butlast(rest, nullptr), al_tail(lst)),
      env,
      cx
    );
  } else {
    return true;
  }
}

/// All but the last element of a non-empty proper list.
[[nodiscard]] AlVal xae_t12e_butlast(auto xs, auto acc) {
  if (!al_is_pair(al_tail(xs))) {
    return al_reverse(acc);
  } else {
    return xae_t12e_butlast(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Validates type annotations inside any 3-element `(x T pred)` inline predicate of a `lambda` parameter list.
[[nodiscard]] bool xae_t12e_validate_lam_preds(auto ps, auto smap, auto tpset, auto effset) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_pair(al_tail(p)) &&
      al_is_pair(al_tail(al_tail(p))) &&
      al_is_null(al_tail(al_tail(al_tail(p))))) {
      (void)(xae_validate_expr_types(al_nth(int64_t{2}, p), smap, tpset, effset));
    } else {
      (void)(true);
    }
    return xae_t12e_validate_lam_preds(al_tail(ps), smap, tpset, effset);
  }
}

/// Splits a `lambda` `-> rawret` annotation into `(base-ret . pred-over-__xa_lrr-or-nil)`, mirroring `xa-ref-lam-ret-pred`.
[[nodiscard]] AlVal xae_t12e_split_lam_ret(auto rawret, auto smap, auto tpset) {
  const auto ps = xae_t12_preds_for(rawret, smap, tpset, al_sym("__xa_lrr"));
  if (al_is_pair(ps)) {
    return al_cons(al_if(al_truthy(xae_t12_refine_p(rawret, smap, tpset)), [&]() { return al_head(rawret); }, [&]() { return rawret; }), xae_t12_conj(ps));
  } else if (al_is_pair(rawret) &&
    al_truthy(xae_proper_list_p(rawret)) &&
    (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2}) &&
    (!al_is_null(al_head(rawret))) &&
    al_truthy(xae_t12_ret_pred_form_p(al_head(al_tail(rawret)), smap, tpset))) {
    const auto ps2 = xae_t12_preds_for(al_head(rawret), smap, tpset, al_sym("__xa_lrr"));
    if (al_is_null(ps2)) {
      return al_cons(rawret, nullptr);
    } else {
      const auto p2 = xae_t12_rebind_pred(al_head(al_tail(rawret)), "result", al_sym("__xa_lrr"));
      return al_cons(al_if(al_truthy(xae_t12_refine_p(al_head(rawret), smap, tpset)), [&]() { return al_head(al_head(rawret)); }, [&]() { return al_head(rawret); }), xae_t12_conj(al_append(ps2, al_list(p2))));
    }
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Builds always-on entry guard forms for every refined parameter `(x T)` or `(x T pred)` of a `lambda`.
// local
[[nodiscard]] AlVal xae_t12e_lam_param_guards(auto ps, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xae_rest_marker_p(p))) {
      return al_reverse(acc);
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      const auto nm = al_head(p);
      const auto tps = xae_t12_preds_for(al_head(al_tail(p)), smap, tpset, nm);
      const auto preds = al_if((al_is_pair(al_tail(al_tail(p))) && al_is_null(al_tail(al_tail(al_tail(p))))), [&]() { return al_append(tps, al_list(al_nth(int64_t{2}, p))); }, [&]() { return tps; });
      const auto g = [&]() -> AlVal {
        if (al_is_null(preds)) {
          return nullptr;
        } else {
          return al_list(
            al_sym("if"),
            xae_t12_conj(preds),
            nullptr,
            al_list(
              al_sym("__xa_b_error"),
              al_cat("Type error: lambda parameter ", al_str(nm), " failed refinement check")
            )
          );
        }
      }();
      return xae_t12e_lam_param_guards(
        al_tail(ps),
        smap,
        tpset,
        al_if(al_list_empty(g), [&]() { return acc; }, [&]() { return al_cons(g, acc); })
      );
    } else {
      return xae_t12e_lam_param_guards(al_tail(ps), smap, tpset, acc);
    }
  }
}

/// Wraps a `lambda` body with its always-on parameter and return refinement checks, mirroring `xa-ref-rw-lam`.
[[nodiscard]] AlVal xae_t12e_wrap_lam_body(auto ps, auto ret_pred, auto body, auto smap, auto tpset) {
  const auto gs = xae_t12e_lam_param_guards(ps, smap, tpset, nullptr);
  const auto body1 = [&]() -> AlVal {
    if (al_is_null(ret_pred)) {
      return body;
    } else {
      const auto bexpr = al_if((al_is_pair(body) && al_is_null(al_tail(body))), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); });
      return al_list(
        al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xa_lrr"), bexpr)),
          al_list(
            al_sym("if"),
            ret_pred,
            al_sym("__xa_lrr"),
            al_list(al_sym("__xa_b_error"), "Type error: lambda return failed refinement check")
          )
        )
      );
    }
  }();
  if (al_is_null(gs)) {
    return body1;
  } else {
    return al_append(gs, body1);
  }
}

/// Splits a container type into `#(kind key-type elem-type)` (`kind` in `'list`, `'vec`, `'pvec`, `'map`, `'uniq`), or nil.
[[nodiscard]] AlVal xae_t12e_ctr_parts(auto u, auto smap) {
  if (!(al_is_pair(u) &&
    al_truthy(xae_proper_list_p(u)) &&
    al_is_sym(al_head(u)) &&
    (!al_is_null(al_head(u))))) {
    return nullptr;
  } else {
    const auto h = al_string_downcase(al_str(al_head(u)));
    const auto n = xae_proper_list_len_loop(u, int64_t{0});
    if (!(al_is_null(xae_lookup_tdecl_arity(h, smap)))) {
      return nullptr;
    } else if ((n == int64_t{2}) && al_equal(h, "list")) {
      return std::vector<AlVal>{al_sym("list"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{2}) && (al_equal(h, "vec") || al_equal(h, "vector"))) {
      return std::vector<AlVal>{al_sym("vec"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{2}) && al_equal(h, "pvec")) {
      return std::vector<AlVal>{al_sym("pvec"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{3}) &&
      (al_equal(h, "vec") || al_equal(h, "vector")) &&
      al_truthy(xae_t12_len_idx_p(al_nth(int64_t{2}, u)))) {
      return std::vector<AlVal>{al_sym("vec"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{3}) && al_equal(h, "map")) {
      return std::vector<AlVal>{al_sym("map"), al_head(al_tail(u)), al_nth(int64_t{2}, u)};
    } else if ((n == int64_t{2}) && al_equal(h, "!vec")) {
      return std::vector<AlVal>{al_sym("uniq"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{3}) &&
      al_equal(h, "!vec") &&
      al_truthy(xae_t12_len_idx_p(al_nth(int64_t{2}, u)))) {
      return std::vector<AlVal>{al_sym("uniq"), nullptr, al_head(al_tail(u))};
    } else if ((n == int64_t{3}) && al_equal(h, "!map")) {
      return std::vector<AlVal>{al_sym("uniq"), al_head(al_tail(u)), al_nth(int64_t{2}, u)};
    } else {
      return nullptr;
    }
  }
}

/// Cycle-safe wrapper around `xae-t12-preds-for` for container elements, keeping visited alias names in `seen`.
// local
[[nodiscard]] AlVal xae_t12e_el_preds(auto texpr, auto smap, auto tpset, auto to, auto seen) {
  if (al_truthy(xae_t12_opt_type_p(texpr))) {
    const auto inner = xae_t12e_el_preds(al_head(al_tail(texpr)), smap, tpset, to, seen);
    if (al_is_null(inner)) {
      return nullptr;
    } else {
      return al_list(al_list(al_sym("if"), al_list(al_sym("null"), to), true, xae_t12_conj(inner)));
    }
  } else if (al_is_sym(texpr) &&
    (!al_is_null(texpr)) &&
    al_has(seen, al_string_downcase(al_str(texpr)))) {
    return nullptr;
  } else {
    const auto r = xae_t12_refine_of(texpr, smap, tpset);
    if (!al_is_null(r)) {
      return xae_t12_lvl_preds(al_tail(r), al_head(r), to, nullptr);
    } else {
      const auto rnm = xae_t12_recal_name(texpr, smap, tpset);
      if ((!(al_equal(rnm, ""))) && al_has(seen, rnm)) {
        return nullptr;
      } else if (!(al_is_null(xae_t15_rec_refine_preds(texpr, smap, tpset, to)))) {
        return xae_t15_rec_refine_preds(texpr, smap, tpset, to);
      } else {
        return xae_t12e_ctr_preds_for(texpr, smap, tpset, to, seen);
      }
    }
  }
}

/// Builds the `__xae_b_ref_all` predicate list for a container type or container-alias name bound to `to`, or nil.
[[nodiscard]] AlVal xae_t12e_ctr_preds_for(auto texpr, auto smap, auto tpset, auto to, auto seen) {
  if (al_is_sym(texpr) && (!al_is_null(texpr)) && (!al_truthy(xae_sym_bang_p(texpr)))) {
    const auto nm = al_string_downcase(al_str(texpr));
    if (al_has(tpset, nm) || al_has(seen, nm)) {
      return nullptr;
    } else {
      const auto arec = xae_lookup_alias(nm, smap);
      if (al_is_null(arec) || (!al_is_null(al_at_c<0>(arec)))) {
        return nullptr;
      } else {
        const auto rhs = al_at_c<1>(arec);
        if (al_truthy(xae_t12_opt_type_p(rhs))) {
          const auto inner = xae_t12e_ctr_preds_for(al_head(al_tail(rhs)), smap, tpset, to, al_put(seen, nm, true));
          if (al_is_null(inner)) {
            return nullptr;
          } else {
            return al_list(al_list(al_sym("if"), al_list(al_sym("null"), to), true, xae_t12_conj(inner)));
          }
        } else {
          return xae_t12e_ctr_preds_for(rhs, smap, tpset, to, al_put(seen, nm, true));
        }
      }
    }
  } else if (al_truthy(xae_t12_opt_type_p(texpr))) {
    const auto inner = xae_t12e_ctr_preds_for(al_head(al_tail(texpr)), smap, tpset, to, seen);
    if (al_is_null(inner)) {
      return nullptr;
    } else {
      return al_list(al_list(al_sym("if"), al_list(al_sym("null"), to), true, xae_t12_conj(inner)));
    }
  } else {
    const auto parts = xae_t12e_ctr_parts(texpr, smap);
    if (al_is_null(parts)) {
      return nullptr;
    } else {
      const auto kind = al_at_c<0>(parts);
      const auto kt = al_at_c<1>(parts);
      const auto vt = al_at_c<2>(parts);
      const auto kps = al_if(al_is_null(kt), [&]() { return nullptr; }, [&]() { return xae_t12e_el_preds(kt, smap, tpset, al_sym("__xa_re"), seen); });
      const auto vps = al_if(al_is_null(vt), [&]() { return nullptr; }, [&]() { return xae_t12e_el_preds(vt, smap, tpset, al_sym("__xa_re"), seen); });
      if (al_eq(kind, al_sym("uniq"))) {
        if (al_is_pair(kps) || al_is_pair(vps)) {
          return xae_raise("Type error: refined element type in a unique container is not supported; use (vec T) / (map K V)");
        } else {
          return nullptr;
        }
      } else if (al_is_null(kps) && al_is_null(vps)) {
        return nullptr;
      } else {
        return al_list(
          al_list(
            al_sym("__xae_b_ref_all"),
            al_list(al_sym("quote"), kind),
            to,
            al_if(al_is_null(kps), [&]() { return nullptr; }, [&]() { return al_list(al_sym("lambda"), al_list(al_sym("__xa_re")), xae_t12_conj(kps)); }),
            al_if(al_is_null(vps), [&]() { return nullptr; }, [&]() { return al_list(al_sym("lambda"), al_list(al_sym("__xa_re")), xae_t12_conj(vps)); })
          )
        );
      }
    }
  }
}

/// Tail-recursive list element refinement loop for internal `__xae_b_ref_all`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_all_list_d(auto xs, auto vf, auto genv, int64_t d) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(true, genv);
  } else {
    const auto [r, ng] = xae_apply_tail_d(vf, al_list(al_head(xs)), genv, d);
    if (al_truthy(xae_single(r))) {
      return xae_t12e_all_list_d(al_tail(xs), vf, ng, d);
    } else {
      return std::make_tuple(nullptr, ng);
    }
  }
}

/// Tail-recursive vector element refinement loop for internal `__xae_b_ref_all`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_all_vec_d(auto v, auto vf, int64_t i, int64_t n, auto genv, int64_t d) {
  if (i >= n) {
    return std::make_tuple(true, genv);
  } else {
    const auto [r, ng] = xae_apply_tail_d(vf, al_list(al_at(v, i)), genv, d);
    if (al_truthy(xae_single(r))) {
      return xae_t12e_all_vec_d(v, vf, al_fx_add(i, int64_t{1}), n, ng, d);
    } else {
      return std::make_tuple(nullptr, ng);
    }
  }
}

/// Tail-recursive persistent-vector element refinement loop using unshadowable `xa-pvec-ref`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_all_pvec_d(auto v, auto vf, int64_t i, int64_t n, auto genv, int64_t d) {
  if (i >= n) {
    return std::make_tuple(true, genv);
  } else {
    const auto [r, ng] = xae_apply_tail_d(vf, al_list(al_vec_ref(v, i)), genv, d);
    if (al_truthy(xae_single(r))) {
      return xae_t12e_all_pvec_d(v, vf, al_fx_add(i, int64_t{1}), n, ng, d);
    } else {
      return std::make_tuple(nullptr, ng);
    }
  }
}

/// Tail-recursive map key/value refinement loop for internal `__xae_b_ref_all`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_all_map_d(auto m, auto ks, auto kf, auto vf, auto genv, int64_t d) {
  if (!al_is_pair(ks)) {
    return std::make_tuple(true, genv);
  } else {
    const auto k = al_head(ks);
    const auto [kok, ng1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_null(kf)) {
        return std::make_tuple(true, genv);
      } else {
        return xae_apply_tail_d(kf, al_list(k), genv, d);
      }
    }();
    if (!al_truthy(xae_single(kok))) {
      return std::make_tuple(nullptr, ng1);
    } else {
      const auto [vok, ng2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(vf)) {
          return std::make_tuple(true, ng1);
        } else {
          return xae_apply_tail_d(vf, al_list(al_get(m, k)), ng1, d);
        }
      }();
      if (!al_truthy(xae_single(vok))) {
        return std::make_tuple(nullptr, ng2);
      } else {
        return xae_t12e_all_map_d(m, al_tail(ks), kf, vf, ng2, d);
      }
    }
  }
}

/// Tail-recursive `(key . val)` pair refinement loop for wrapped nan-map entries.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_all_pairs_d(auto ps, auto kf, auto vf, auto genv, int64_t d) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(true, genv);
  } else {
    const auto p = al_head(ps);
    const auto [kok, ng1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_null(kf)) {
        return std::make_tuple(true, genv);
      } else {
        return xae_apply_tail_d(kf, al_list(al_head(p)), genv, d);
      }
    }();
    if (!al_truthy(xae_single(kok))) {
      return std::make_tuple(nullptr, ng1);
    } else {
      const auto [vok, ng2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(vf)) {
          return std::make_tuple(true, ng1);
        } else {
          return xae_apply_tail_d(vf, al_list(al_tail(p)), ng1, d);
        }
      }();
      if (!al_truthy(xae_single(vok))) {
        return std::make_tuple(nullptr, ng2);
      } else {
        return xae_t12e_all_pairs_d(al_tail(ps), kf, vf, ng2, d);
      }
    }
  }
}

/// Evaluates internal `(__xae_b_ref_all kind container key-fn val-fn)` shadow-proof element checks.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_eval_ref_all_d(auto args, auto lenv, auto genv, int64_t d) {
  const auto [vals, ng] = xae_eval_args_d(args, lenv, genv, d);
  const auto kind = al_head(vals);
  const auto ctr = al_head(al_tail(vals));
  const auto kf = al_nth(int64_t{2}, vals);
  const auto vf = al_nth(int64_t{3}, vals);
  if (al_eq(kind, al_sym("list"))) {
    return xae_t12e_all_list_d(ctr, vf, ng, d);
  } else if (al_eq(kind, al_sym("vec"))) {
    if (al_truthy(xae_vecp(ctr))) {
      const auto u = xae_vec_unwrap(ctr);
      return xae_t12e_all_vec_d(u, vf, int64_t{0}, al_len(u), ng, d);
    } else {
      return std::make_tuple(true, ng);
    }
  } else if (al_eq(kind, al_sym("pvec"))) {
    if (al_truthy(xa_pvec_ok_p(ctr))) {
      return xae_t12e_all_pvec_d(ctr, vf, int64_t{0}, al_len(ctr), ng, d);
    } else {
      return std::make_tuple(true, ng);
    }
  } else if (al_eq(kind, al_sym("map"))) {
    if (al_truthy(xae_nan_map_p(ctr))) {
      const auto bm = xae_nan_map_base(ctr);
      const auto [bok, ng1] = xae_t12e_all_map_d(bm, al_map_keys(bm), kf, vf, ng, d);
      if (al_truthy(bok)) {
        return xae_t12e_all_pairs_d(xae_nan_map_entries(ctr), kf, vf, ng1, d);
      } else {
        return std::make_tuple(nullptr, ng1);
      }
    } else if (al_truthy(xae_mapp(ctr))) {
      return xae_t12e_all_map_d(ctr, al_map_keys(ctr), kf, vf, ng, d);
    } else {
      return std::make_tuple(true, ng);
    }
  } else {
    return std::make_tuple(true, ng);
  }
}

/// Resolves a declared binder type (peeling `?` and following container-alias chains) to `#(kind kt vt)` or nil.
// local
[[nodiscard]] AlVal xae_t12e_wr_parts(auto rawt, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(rawt) || (depth > int64_t{16})) {
    return nullptr;
  } else {
    const auto u = xae_t12_unwrap_opt(rawt);
    if (al_is_sym(u) && (!al_is_null(u)) && (!(al_has(tpset, al_string_downcase(al_str(u)))))) {
      const auto arec = xae_lookup_alias(al_string_downcase(al_str(u)), smap);
      if ((!al_is_null(arec)) && al_is_null(al_at_c<0>(arec))) {
        return xae_t12e_wr_parts(al_at_c<1>(arec), smap, tpset, al_fx_add(depth, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return xae_t12e_ctr_parts(u, smap);
    }
  }
}

/// Peels `(progn ... last)` wrappers off a write receiver expression so `(vec-set (progn xs) 0 v)` stays tracked.
// local
[[nodiscard]] AlVal xae_t12e_wr_recv(auto c) {
  if (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    (!al_is_null(al_head(c))) &&
    al_equal(al_string_downcase(al_str(al_head(c))), "progn") &&
    al_is_pair(al_tail(c)) &&
    al_truthy(xae_proper_list_p(c))) {
    return xae_t12e_wr_recv(al_head(al_reverse(c)));
  } else {
    return c;
  }
}

/// Extends write-check scope `env` with a parameter or `bind` variable list.
// local
[[nodiscard]] AlVal xae_t12e_wr_env_params(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      return xae_t12e_wr_env_params(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(al_head(p))), al_head(al_tail(p)))
      );
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      return xae_t12e_wr_env_params(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(p)), al_sym("shadow"))
      );
    } else {
      return xae_t12e_wr_env_params(al_tail(ps), env);
    }
  }
}

/// Extends write-check scope `env` with one `let`/`let*` binding `(lhs init)`, propagating untyped aliases of tracked vars.
// local
[[nodiscard]] AlVal xae_t12e_wr_env_let1(auto b, auto oenv, auto env) {
  if (!(al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b))))) {
    return env;
  } else {
    const auto lhs = al_head(b);
    if (al_is_pair(lhs) &&
      al_is_sym(al_head(lhs)) &&
      (!al_is_null(al_head(lhs))) &&
      al_is_pair(al_tail(lhs))) {
      return al_put(env, al_string_downcase(al_str(al_head(lhs))), al_head(al_tail(lhs)));
    } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
      const auto rc = xae_t12e_wr_recv(al_head(al_tail(b)));
      const auto ty = al_if((al_is_sym(rc) && (!al_is_null(rc))), [&]() { return al_map_get_or(oenv, al_string_downcase(al_str(rc)), nullptr); }, [&]() { return nullptr; });
      return al_put(env, al_string_downcase(al_str(lhs)), al_if((al_is_null(ty) || al_eq(ty, al_sym("shadow"))), [&]() { return al_sym("shadow"); }, [&]() { return ty; }));
    } else {
      return env;
    }
  }
}

/// Wraps a written element or merged map expression in a runtime refinement check under `--check-contracts`.
// local
[[nodiscard]] AlVal xae_t12e_wr_wrap(auto expr, auto etype, auto smap, auto tpset, std::string hs, auto rc, std::string mid) {
  const auto ps = al_if(al_is_null(etype), [&]() { return nullptr; }, [&]() { return xae_t12_preds_for(etype, smap, tpset, al_sym("__xa_rv")); });
  if (al_is_null(ps)) {
    return expr;
  } else {
    return al_list(
      al_sym("let"),
      al_list(al_list(al_sym("__xa_rv"), expr)),
      al_list(
        al_sym("if"),
        xae_t12_conj(ps),
        al_sym("__xa_rv"),
        al_list(
          al_sym("__xa_b_error"),
          al_cat("Contract violation: ", hs, " ", mid, " ", al_str(rc), " failed refinement check")
        )
      )
    );
  }
}

/// Rewrites a direct container write node (`vec-set`, `put`, `map-put`, `pvec-set`, `pvec-push`, `map-merge`).
// local
[[nodiscard]] AlVal xae_t12e_wr_fix_direct(auto node, auto env, auto smap, auto tpset) {
  const auto hs = al_if((al_is_pair(node) && al_is_sym(al_head(node)) && (!al_is_null(al_head(node)))), [&]() { return al_string_downcase(al_str(al_head(node))); }, [&]() { return ""; });
  const auto is_wr = (al_equal(hs, "vec-set") ||
    al_equal(hs, "put") ||
    al_equal(hs, "map-put") ||
    al_equal(hs, "pvec-set") ||
    al_equal(hs, "pvec-push") ||
    al_equal(hs, "map-merge"));
  const auto n = al_if(al_truthy(is_wr), [&]() { return xae_proper_list_len_loop(node, int64_t{0}); }, [&]() { return int64_t{0}; });
  const auto c = al_if((n > int64_t{2}), [&]() { return al_head(al_tail(node)); }, [&]() { return nullptr; });
  const auto rc = xae_t12e_wr_recv(c);
  const auto ty = al_if((al_truthy(is_wr) && al_is_sym(rc) && (!al_is_null(rc)) && (!(al_has(env, hs)))), [&]() { return al_map_get_or(env, al_string_downcase(al_str(rc)), nullptr); }, [&]() { return nullptr; });
  const auto parts = al_if((al_is_null(ty) || al_eq(ty, al_sym("shadow"))), [&]() { return nullptr; }, [&]() { return xae_t12e_wr_parts(ty, smap, tpset, int64_t{0}); });
  const auto kind = al_if(al_is_null(parts), [&]() { return nullptr; }, [&]() { return al_at_c<0>(parts); });
  if ((n == int64_t{4}) &&
    al_eq(kind, al_sym("vec")) &&
    (al_equal(hs, "vec-set") || al_equal(hs, "put"))) {
    return al_list(
      al_head(node),
      c,
      al_nth(int64_t{2}, node),
      xae_t12e_wr_wrap(
        al_nth(int64_t{3}, node),
        al_at_c<2>(parts),
        smap,
        tpset,
        hs,
        rc,
        "element written into"
      )
    );
  } else if ((n == int64_t{4}) &&
    al_eq(kind, al_sym("map")) &&
    (al_equal(hs, "put") || al_equal(hs, "map-put"))) {
    return al_list(
      al_head(node),
      c,
      xae_t12e_wr_wrap(
        al_nth(int64_t{2}, node),
        al_at_c<1>(parts),
        smap,
        tpset,
        hs,
        rc,
        "element written into"
      ),
      xae_t12e_wr_wrap(
        al_nth(int64_t{3}, node),
        al_at_c<2>(parts),
        smap,
        tpset,
        hs,
        rc,
        "element written into"
      )
    );
  } else if ((n == int64_t{4}) && al_eq(kind, al_sym("pvec")) && al_equal(hs, "pvec-set")) {
    return al_list(
      al_head(node),
      c,
      al_nth(int64_t{2}, node),
      xae_t12e_wr_wrap(
        al_nth(int64_t{3}, node),
        al_at_c<2>(parts),
        smap,
        tpset,
        hs,
        rc,
        "element written into"
      )
    );
  } else if ((n == int64_t{3}) && al_eq(kind, al_sym("pvec")) && al_equal(hs, "pvec-push")) {
    return al_list(
      al_head(node),
      c,
      xae_t12e_wr_wrap(
        al_nth(int64_t{2}, node),
        al_at_c<2>(parts),
        smap,
        tpset,
        hs,
        rc,
        "element written into"
      )
    );
  } else if ((n == int64_t{3}) && al_eq(kind, al_sym("map")) && al_equal(hs, "map-merge")) {
    return al_list(
      al_head(node),
      c,
      xae_t12e_wr_wrap(
        al_nth(int64_t{2}, node),
        al_list(al_sym("map"), al_at_c<1>(parts), al_at_c<2>(parts)),
        smap,
        tpset,
        hs,
        rc,
        "entries merged into"
      )
    );
  } else {
    return node;
  }
}

/// Rewrites a rebuilt call node (direct or via unshadowed `funcall`) when it writes into a refined container binder.
// local
[[nodiscard]] AlVal xae_t12e_wr_fix(auto node, auto env, auto smap, auto tpset) {
  const auto hs = al_if((al_is_pair(node) && al_is_sym(al_head(node)) && (!al_is_null(al_head(node)))), [&]() { return al_string_downcase(al_str(al_head(node))); }, [&]() { return ""; });
  if (al_equal(hs, "funcall") &&
    al_is_pair(al_tail(node)) &&
    al_is_sym(al_head(al_tail(node))) &&
    (!al_is_null(al_head(al_tail(node)))) &&
    (!(al_has(env, "funcall")))) {
    return al_cons(al_head(node), xae_t12e_wr_fix_direct(al_tail(node), env, smap, tpset));
  } else {
    return xae_t12e_wr_fix_direct(node, env, smap, tpset);
  }
}

/// Shadows every variable symbol of a pattern in write-check scope `env`.
/// Extracts the keyword name `:k` of a record pattern key symbol, or nil.
// local
[[nodiscard]] AlVal xae_t12e_kw_name(auto x) {
  if (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true)))) {
    const auto s = al_str(x);
    if ((al_len(s) >= int64_t{2}) && (al_at_c<0>(s) == int64_t{58})) {
      return s;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping keys and defaults.
[[nodiscard]] AlVal xae_t12e_pat_rec_items(auto its, auto stk) {
  if (!al_is_pair(its)) {
    return stk;
  } else {
    const auto it = al_head(its);
    if (!(al_is_pair(it) && al_truthy(xae_proper_list_p(it)))) {
      return xae_t12e_pat_rec_items(al_tail(its), stk);
    } else {
      const auto n = xae_proper_list_len_loop(it, int64_t{0});
      if ((n == int64_t{1}) && al_truthy(xae_t12e_kw_name(al_head(it)))) {
        const auto kw = xae_t12e_kw_name(al_head(it));
        return xae_t12e_pat_rec_items(
          al_tail(its),
          al_cons(al_sym(al_sub(kw, int64_t{1}, al_len(kw))), stk)
        );
      } else if (n == int64_t{2}) {
        return xae_t12e_pat_rec_items(al_tail(its), al_cons(al_nth(int64_t{1}, it), stk));
      } else if ((n == int64_t{3}) || (n == int64_t{4})) {
        return xae_t12e_pat_rec_items(al_tail(its), al_cons(al_nth(int64_t{2}, it), stk));
      } else {
        return xae_t12e_pat_rec_items(al_tail(its), stk);
      }
    }
  }
}

/// Collects record default expressions `("D" expr)` and type pattern annotations `("T" texpr)` from a pattern stack.
// local
[[nodiscard]] AlVal xae_t12e_pat_slots_l(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (!(al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_truthy(xae_proper_list_p(p)))) {
      return xae_t12e_pat_slots_l(rem, acc);
    } else {
      const auto hs = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
        return xae_t12e_pat_slots_l(rem, acc);
      } else if (al_equal(hs, ":") && (xae_proper_list_len_loop(p, int64_t{0}) == int64_t{3})) {
        return xae_t12e_pat_slots_l(
          al_cons(al_nth(int64_t{1}, p), rem),
          al_cons(al_list("T", al_nth(int64_t{2}, p)), acc)
        );
      } else if (al_equal(hs, "record")) {
        return xae_t12e_pat_slots_rec(al_tail(p), rem, acc);
      } else {
        return xae_t12e_pat_slots_l(xae_t12_push_elems(al_tail(p), rem), acc);
      }
    }
  }
}

/// Steps through `(record ...)` items collecting default expressions and pushing nested sub-patterns for `xae-t12e-pat-slots-l`.
// local
[[nodiscard]] AlVal xae_t12e_pat_slots_rec(auto its, auto rem, auto acc) {
  if (!al_is_pair(its)) {
    return xae_t12e_pat_slots_l(rem, acc);
  } else {
    const auto it = al_head(its);
    if (!(al_is_pair(it) && al_truthy(xae_proper_list_p(it)))) {
      return xae_t12e_pat_slots_rec(al_tail(its), rem, acc);
    } else {
      const auto n = xae_proper_list_len_loop(it, int64_t{0});
      if (n == int64_t{4}) {
        return xae_t12e_pat_slots_rec(
          al_tail(its),
          rem,
          al_cons(al_list("D", al_nth(int64_t{3}, it)), acc)
        );
      } else if (n == int64_t{3}) {
        return xae_t12e_pat_slots_rec(al_tail(its), al_cons(al_nth(int64_t{2}, it), rem), acc);
      } else if (n == int64_t{2}) {
        return xae_t12e_pat_slots_rec(al_tail(its), al_cons(al_nth(int64_t{1}, it), rem), acc);
      } else {
        return xae_t12e_pat_slots_rec(al_tail(its), rem, acc);
      }
    }
  }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` onto the free-variable scan worklist under `sc`.
[[nodiscard]] AlVal xae_t12e_fv_push_pat_code(auto pat, auto sc, auto smap, auto stk) {
  return xae_t12e_fv_push_slots(xae_t12e_pat_slots_l(al_list(pat), nullptr), sc, smap, stk);
}

/// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-fv-push-pat-code`.
// local
[[nodiscard]] AlVal xae_t12e_fv_push_slots(auto slots, auto sc, auto smap, auto stk) {
  if (!al_is_pair(slots)) {
    return stk;
  } else {
    const auto s = al_head(slots);
    return xae_t12e_fv_push_slots(
      al_tail(slots),
      sc,
      smap,
      [&]() -> AlVal {
        if (al_equal(al_head(s), "D")) {
          return al_cons(al_cons(al_nth(int64_t{1}, s), sc), stk);
        } else if (al_equal(al_head(s), "T")) {
          return xae_t12_fv_push_spec(al_nth(int64_t{1}, s), sc, smap, stk);
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` onto the hygiene scan worklist under `env`.
[[nodiscard]] AlVal xae_t12e_sc_push_pat_code(auto pat, auto env, auto smap, auto stk) {
  return xae_t12e_sc_push_slots(xae_t12e_pat_slots_l(al_list(pat), nullptr), env, smap, stk);
}

/// Worker pushing `("D" expr)` and `("T" texpr)` pattern slots for `xae-t12e-sc-push-pat-code`.
// local
[[nodiscard]] AlVal xae_t12e_sc_push_slots(auto slots, auto env, auto smap, auto stk) {
  if (!al_is_pair(slots)) {
    return stk;
  } else {
    const auto s = al_head(slots);
    return xae_t12e_sc_push_slots(
      al_tail(slots),
      env,
      smap,
      [&]() -> AlVal {
        if (al_equal(al_head(s), "D")) {
          return al_cons(al_cons(al_nth(int64_t{1}, s), env), stk);
        } else if (al_equal(al_head(s), "T")) {
          return xae_t12_sc_push_spec(al_nth(int64_t{1}, s), env, stk, smap);
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Shadows every variable bound by a pattern (handling `record` puns/sub-patterns and `(: pat T)` without shadowing defaults).
// local
[[nodiscard]] AlVal xae_t12e_wr_shadow_pat(auto pat, auto env) {
  return xae_t12e_wr_shadow_stk(al_list(pat), env);
}

/// Explicit-stack worker for `xae-t12e-wr-shadow-pat`.
// local
[[nodiscard]] AlVal xae_t12e_wr_shadow_stk(auto stk, auto env) {
  if (!al_is_pair(stk)) {
    return env;
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto hs = al_if((al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))), [&]() { return al_string_downcase(al_str(al_head(p))); }, [&]() { return ""; });
    if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return xae_t12e_wr_shadow_stk(al_tail(stk), env);
    } else if (al_equal(hs, "record")) {
      return xae_t12e_wr_shadow_stk(xae_t12e_pat_rec_items(al_tail(p), al_tail(stk)), env);
    } else if (al_equal(hs, ":") &&
      al_truthy(xae_proper_list_p(p)) &&
      (xae_proper_list_len_loop(p, int64_t{0}) == int64_t{3})) {
      return xae_t12e_wr_shadow_stk(al_cons(al_nth(int64_t{1}, p), al_tail(stk)), env);
    } else {
      return xae_t12e_wr_shadow_stk(al_cons(al_head(p), al_cons(al_tail(p), al_tail(stk))), env);
    }
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xae_t12e_wr_shadow_stk(
      al_tail(stk),
      al_put(env, al_string_downcase(al_str(al_head(stk))), al_sym("shadow"))
    );
  } else {
    return xae_t12e_wr_shadow_stk(al_tail(stk), env);
  }
}

/// Rewrites record default expressions inside a pattern under outer scope `env`.
// local
[[nodiscard]] AlVal xae_t12e_wr_pat(auto pat, auto env, auto smap, auto tpset) {
  if (!(al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_truthy(xae_proper_list_p(pat)))) {
    return pat;
  } else {
    const auto hs = al_string_downcase(al_str(al_head(pat)));
    if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return pat;
    } else if (al_equal(hs, "record")) {
      return al_cons(al_head(pat), xae_t12e_wr_pat_rec(al_tail(pat), env, smap, tpset, nullptr));
    } else if (al_equal(hs, ":") && (xae_proper_list_len_loop(pat, int64_t{0}) == int64_t{3})) {
      return al_list(
        al_head(pat),
        xae_t12e_wr_pat(al_nth(int64_t{1}, pat), env, smap, tpset),
        al_nth(int64_t{2}, pat)
      );
    } else {
      return al_cons(al_head(pat), xae_t12e_wr_pat_list(al_tail(pat), env, smap, tpset, nullptr));
    }
  }
}

/// Rewrites sub-patterns of a compound pattern for `xae-t12e-wr-pat`.
// local
[[nodiscard]] AlVal xae_t12e_wr_pat_list(auto ps, auto env, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(ps)) {
    return xae_rev_onto(acc, ps);
  } else {
    return xae_t12e_wr_pat_list(
      al_tail(ps),
      env,
      smap,
      tpset,
      al_cons(xae_t12e_wr_pat(al_head(ps), env, smap, tpset), acc)
    );
  }
}

/// Rewrites record field items inside a pattern, applying write-checks to `(:k :opt b dflt)` default expressions.
// local
[[nodiscard]] AlVal xae_t12e_wr_pat_rec(auto its, auto env, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(its)) {
    return xae_rev_onto(acc, its);
  } else {
    const auto it = al_head(its);
    if (!(al_is_pair(it) && al_truthy(xae_proper_list_p(it)))) {
      return xae_t12e_wr_pat_rec(al_tail(its), env, smap, tpset, al_cons(it, acc));
    } else {
      const auto n = xae_proper_list_len_loop(it, int64_t{0});
      const auto nit = [&]() -> AlVal {
        if (n == int64_t{4}) {
          return al_list(
            al_nth(int64_t{0}, it),
            al_nth(int64_t{1}, it),
            al_nth(int64_t{2}, it),
            xae_t12e_wr_expr(al_nth(int64_t{3}, it), env, smap, tpset)
          );
        } else if (n == int64_t{3}) {
          return al_list(
            al_nth(int64_t{0}, it),
            al_nth(int64_t{1}, it),
            xae_t12e_wr_pat(al_nth(int64_t{2}, it), env, smap, tpset)
          );
        } else if (n == int64_t{2}) {
          return al_list(
            al_nth(int64_t{0}, it),
            xae_t12e_wr_pat(al_nth(int64_t{1}, it), env, smap, tpset)
          );
        } else {
          return it;
        }
      }();
      return xae_t12e_wr_pat_rec(al_tail(its), env, smap, tpset, al_cons(nit, acc));
    }
  }
}

/// Rewrites a list of expressions for element write checks under `env`.
// local
[[nodiscard]] AlVal xae_t12e_wr_exprs(auto xs, auto env, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(xs)) {
    return xae_rev_onto(acc, xs);
  } else {
    return xae_t12e_wr_exprs(
      al_tail(xs),
      env,
      smap,
      tpset,
      al_cons(xae_t12e_wr_expr(al_head(xs), env, smap, tpset), acc)
    );
  }
}

/// Rewrites parallel `let`/`par-let` bindings under outer `oenv` and returns `(nbnds . body-env)`.
// local
[[nodiscard]] AlVal xae_t12e_wr_let_bnds(auto bs, auto oenv, auto cur, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(bs)) {
    return al_cons(al_reverse(acc), cur);
  } else {
    const auto b = al_head(bs);
    const auto nb = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))), [&]() { return al_list(al_head(b), xae_t12e_wr_expr(al_head(al_tail(b)), oenv, smap, tpset)); }, [&]() { return b; });
    return xae_t12e_wr_let_bnds(
      al_tail(bs),
      oenv,
      xae_t12e_wr_env_let1(b, oenv, cur),
      smap,
      tpset,
      al_cons(nb, acc)
    );
  }
}

/// Rewrites sequential `let*` bindings and returns `(nbnds . body-env)`.
// local
[[nodiscard]] AlVal xae_t12e_wr_letstar_bnds(auto bs, auto env, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(bs)) {
    return al_cons(al_reverse(acc), env);
  } else {
    const auto b = al_head(bs);
    const auto nb = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))), [&]() { return al_list(al_head(b), xae_t12e_wr_expr(al_head(al_tail(b)), env, smap, tpset)); }, [&]() { return b; });
    return xae_t12e_wr_letstar_bnds(
      al_tail(bs),
      xae_t12e_wr_env_let1(b, env, env),
      smap,
      tpset,
      al_cons(nb, acc)
    );
  }
}

/// Rewrites `cond` clauses (each clause is an expression sequence, never a call form).
// local
[[nodiscard]] AlVal xae_t12e_wr_cond(auto cls, auto env, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_t12e_wr_cond(
      al_tail(cls),
      env,
      smap,
      tpset,
      al_cons(al_if(al_is_pair(cl), [&]() { return xae_t12e_wr_exprs(cl, env, smap, tpset, nullptr); }, [&]() { return cl; }), acc)
    );
  }
}

/// Rewrites `case`/`match`/`recv-match` clauses, rewriting record pattern defaults and shadowing pattern vars when `pat-p`.
// local
[[nodiscard]] AlVal xae_t12e_wr_cls(auto cls, auto env, bool pat_p, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      const auto npat = al_if(pat_p, [&]() { return xae_t12e_wr_pat(al_head(cl), env, smap, tpset); }, [&]() { return al_head(cl); });
      const auto cenv = al_if(pat_p, [&]() { return xae_t12e_wr_shadow_pat(al_head(cl), env); }, [&]() { return env; });
      return xae_t12e_wr_cls(
        al_tail(cls),
        env,
        pat_p,
        smap,
        tpset,
        al_cons(al_cons(npat, xae_t12e_wr_exprs(al_tail(cl), cenv, smap, tpset, nullptr)), acc)
      );
    } else {
      return xae_t12e_wr_cls(al_tail(cls), env, pat_p, smap, tpset, al_cons(cl, acc));
    }
  }
}

/// Rewrites one expression inserting element write checks for refined container binders under `--check-contracts`.
// local
[[nodiscard]] AlVal xae_t12e_wr_expr(auto e, auto env, auto smap, auto tpset) {
  if (!(al_is_pair(e) && al_truthy(xae_proper_list_p(e)))) {
    return e;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto hs = al_if((al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_string_downcase(al_str(al_head(e))); }, [&]() { return ""; });
    if (al_equal(hs, "quote") || al_equal(hs, "quasiquote") || al_equal(hs, "__xa_vec_lit")) {
      return e;
    } else if ((al_equal(hs, "let") || al_equal(hs, "par-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto r = xae_t12e_wr_let_bnds(al_head(args), env, env, smap, tpset, nullptr);
      return al_cons(hd, al_cons(al_head(r), xae_t12e_wr_exprs(al_tail(args), al_tail(r), smap, tpset, nullptr)));
    } else if (al_equal(hs, "let*") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto r = xae_t12e_wr_letstar_bnds(al_head(args), env, smap, tpset, nullptr);
      return al_cons(hd, al_cons(al_head(r), xae_t12e_wr_exprs(al_tail(args), al_tail(r), smap, tpset, nullptr)));
    } else if (al_equal(hs, "lambda") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto benv = xae_t12e_wr_env_params(al_head(args), env);
      const auto rest = al_tail(args);
      const auto has_ret = xae_return_arrow_p(rest);
      if (al_truthy(has_ret)) {
        return al_cons(hd, al_cons(al_head(args), al_cons(al_head(rest), al_cons(al_head(al_tail(rest)), xae_t12e_wr_exprs(al_tail(al_tail(rest)), benv, smap, tpset, nullptr)))));
      } else {
        return al_cons(hd, al_cons(al_head(args), xae_t12e_wr_exprs(rest, benv, smap, tpset, nullptr)));
      }
    } else if ((al_equal(hs, "bind") || al_equal(hs, "mv-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      const auto benv = xae_t12e_wr_env_params(al_head(args), env);
      return al_cons(hd, al_cons(al_head(args), al_cons(xae_t12e_wr_expr(al_head(al_tail(args)), env, smap, tpset), xae_t12e_wr_exprs(al_tail(al_tail(args)), benv, smap, tpset, nullptr))));
    } else if (al_equal(hs, "cond")) {
      return al_cons(hd, xae_t12e_wr_cond(args, env, smap, tpset, nullptr));
    } else if ((al_equal(hs, "match") || al_equal(hs, "case")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xae_t12e_wr_expr(al_head(args), env, smap, tpset), xae_t12e_wr_cls(al_tail(args), env, al_equal(hs, "match"), smap, tpset, nullptr)));
    } else if (al_equal(hs, "recv-match")) {
      return al_cons(hd, xae_t12e_wr_cls(args, env, true, smap, tpset, nullptr));
    } else if ((al_equal(hs, "if-some") || al_equal(hs, "when-some")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto bnds = al_head(args);
      if (al_is_pair(bnds) &&
        al_is_sym(al_head(bnds)) &&
        al_is_pair(al_tail(bnds)) &&
        al_is_null(al_tail(al_tail(bnds)))) {
        const auto ne = xae_t12e_wr_expr(al_head(al_tail(bnds)), env, smap, tpset);
        const auto benv = xae_t12e_wr_env_let1(bnds, env, env);
        if (al_equal(hs, "if-some")) {
          if (al_is_pair(al_tail(al_tail(args)))) {
            return al_list(
              hd,
              al_list(al_head(bnds), ne),
              xae_t12e_wr_expr(al_head(al_tail(args)), benv, smap, tpset),
              xae_t12e_wr_expr(al_nth(int64_t{2}, args), env, smap, tpset)
            );
          } else {
            return al_list(
              hd,
              al_list(al_head(bnds), ne),
              xae_t12e_wr_expr(al_head(al_tail(args)), benv, smap, tpset)
            );
          }
        } else {
          return al_cons(hd, al_cons(al_list(al_head(bnds), ne), xae_t12e_wr_exprs(al_tail(args), benv, smap, tpset, nullptr)));
        }
      } else {
        const auto r = xae_t12e_wr_letstar_bnds(bnds, env, smap, tpset, nullptr);
        if (al_equal(hs, "if-some")) {
          if (al_is_pair(al_tail(al_tail(args)))) {
            return al_list(
              hd,
              al_head(r),
              xae_t12e_wr_expr(al_head(al_tail(args)), al_tail(r), smap, tpset),
              xae_t12e_wr_expr(al_nth(int64_t{2}, args), env, smap, tpset)
            );
          } else {
            return al_list(
              hd,
              al_head(r),
              xae_t12e_wr_expr(al_head(al_tail(args)), al_tail(r), smap, tpset)
            );
          }
        } else {
          return al_cons(hd, al_cons(al_head(r), xae_t12e_wr_exprs(al_tail(args), al_tail(r), smap, tpset, nullptr)));
        }
      }
    } else if ((al_equal(hs, "if-match") || al_equal(hs, "when-match")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args)))) {
      const auto npat = xae_t12e_wr_pat(al_head(args), env, smap, tpset);
      const auto benv = xae_t12e_wr_shadow_pat(al_head(args), env);
      const auto ne = xae_t12e_wr_expr(al_head(al_tail(args)), env, smap, tpset);
      if (al_equal(hs, "if-match")) {
        if (al_is_pair(al_tail(al_tail(al_tail(args))))) {
          return al_list(
            hd,
            npat,
            ne,
            xae_t12e_wr_expr(al_nth(int64_t{2}, args), benv, smap, tpset),
            xae_t12e_wr_expr(al_nth(int64_t{3}, args), env, smap, tpset)
          );
        } else {
          return al_list(hd, npat, ne, xae_t12e_wr_expr(al_nth(int64_t{2}, args), benv, smap, tpset));
        }
      } else {
        return al_cons(hd, al_cons(npat, al_cons(ne, xae_t12e_wr_exprs(al_tail(al_tail(args)), benv, smap, tpset, nullptr))));
      }
    } else {
      return xae_t12e_wr_fix(xae_t12e_wr_exprs(e, env, smap, tpset, nullptr), env, smap, tpset);
    }
  }
}

/// Rewrites the body of a `def`/`def-`/`defun`/`defun-local` form while preserving signature, caps, and contracts.
// local
[[nodiscard]] AlVal xae_t12e_wr_def(auto f, auto smap) {
  if ((!al_is_pair(al_tail(f))) ||
    (!al_is_pair(al_tail(al_tail(f)))) ||
    (!al_is_pair(al_tail(al_tail(al_tail(f)))))) {
    return f;
  } else {
    const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
    const auto tpset = al_at_c<2>(hinfo);
    const auto ps = al_nth(int64_t{2}, f);
    const auto env0 = xae_t12e_wr_env_params(ps, AlMap{});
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
    const auto after2 = al_if(al_truthy(has_cap), [&]() { return al_tail(after1); }, [&]() { return after1; });
    const auto [ctrs, body] = xae_t12e_wr_split_ctrs(after2, nullptr);
    const auto nbody = xae_t12e_wr_exprs(body, env0, smap, tpset, nullptr);
    const auto t1 = al_append(ctrs, nbody);
    const auto t2 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(after1), t1); }, [&]() { return t1; });
    const auto t3 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(after), al_cons(al_head(al_tail(after)), t2)); }, [&]() { return t2; });
    return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps, t3)));
  }
}

/// Splits leading `requires`/`ensures`/`decreases` clauses from a definition body, leaving at least one body form.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12e_wr_split_ctrs(auto xs, auto acc) {
  if (al_is_pair(xs) &&
    al_is_pair(al_tail(xs)) &&
    al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs)))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(xs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return xae_t12e_wr_split_ctrs(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return std::make_tuple(al_reverse(acc), xs);
  }
}

/// Rewrites method definitions inside an `impl` block.
// local
[[nodiscard]] AlVal xae_t12e_wr_impl_items(auto xs, auto smap, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    return xae_t12e_wr_impl_items(
      al_tail(xs),
      smap,
      al_cons(al_if((al_is_pair(it) && al_truthy(xae_impl_def_head_p(al_head(it)))), [&]() { return xae_t12e_wr_def(it, smap); }, [&]() { return it; }), acc)
    );
  }
}

/// Rewrites one top-level form to enforce element write checks on refined containers under `--check-contracts`.
// local
[[nodiscard]] AlVal xae_t12e_wr_top(auto f, auto smap) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    return f;
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if (al_equal(h, "progn")) {
      return al_cons(al_head(f), xae_t12e_wr_program(al_tail(f), smap));
    } else if (al_equal(h, "__xa_mod_top") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      return al_list(al_head(f), al_head(al_tail(f)), xae_t12e_wr_top(al_nth(int64_t{2}, f), smap));
    } else if (al_truthy(xae_impl_def_head_p(al_head(f)))) {
      return xae_t12e_wr_def(f, smap);
    } else if (al_equal(h, "impl")) {
      return al_cons(al_head(f), xae_t12e_wr_impl_items(al_tail(f), smap, nullptr));
    } else if (al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "type") ||
      al_equal(h, "trait") ||
      al_equal(h, "export") ||
      al_equal(h, "extern-c") ||
      al_equal(h, "export-c") ||
      al_equal(h, "defmacro")) {
      return f;
    } else {
      return xae_t12e_wr_expr(f, AlMap{}, smap, AlMap{});
    }
  }
}

/// Rewrites every top-level form of an expanded program with element write checks (called only under `--check-contracts`).
[[nodiscard]] AlVal xae_t12e_wr_program(auto forms, auto smap) {
  if (!al_is_pair(forms)) {
    return nullptr;
  } else {
    return al_cons(xae_t12e_wr_top(al_head(forms), smap), xae_t12e_wr_program(al_tail(forms), smap));
  }
}

