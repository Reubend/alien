// [Alien pure view (cpp) | 37 fns, 0 structs | 13 effectful]
// effects: sys-exec=1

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }

namespace acr_qos_affinity {

// export: qos-parse-uint, qos-environ-get, qos-read-proc, qos-parse-cpu-list, qos-format-cpu-list, qos-affinity-syscall-nr, qos-get-affinity, qos-thread-affinity, qos-cpu-count, qos-threads, qos-thread-cpu, qos-set-thread-affinity, qos-pin-worker, qos-pin-workers, qos-pin-tool

// namespace res = result  (import result)
// namespace _cu = common_util  (import common_util)

/// Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
/// oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
// local
[[nodiscard]] int64_t qos_parse_uint_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (i >= n) {
    return acc;
  } else if ((al_at(s, i) >= int64_t{48}) &&
    (al_at(s, i) <= int64_t{57}) &&
    (acc < int64_t{100000000000LL})) {
    return qos_parse_uint_loop(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(al_fx_mul(((acc < int64_t{0}) ? int64_t{0} : acc), int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48}))
    );
  } else {
    return int64_t{-1};
  }
}

/// Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty.
[[nodiscard]] int64_t qos_parse_uint(std::optional<std::string> s) {
  if (al_is_null(s) || (al_len(s) == int64_t{0})) {
    return int64_t{-1};
  } else {
    return qos_parse_uint_loop((*s), int64_t{0}, al_len(s), int64_t{-1});
  }
}

/// Index of the first NUL byte at or after i in s, or n when none remains.
// local
[[nodiscard]] int64_t qos_nul_at(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) == int64_t{0}) {
    return i;
  } else {
    return qos_nul_at(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx.
// local
[[nodiscard]] std::optional<std::string> qos_environ_scan(std::string env, std::string pfx, int64_t i, int64_t n) {
  if (i >= n) {
    return std::nullopt;
  } else {
    const auto e = qos_nul_at(env, i, n);
    if (al_string_eq_at(env, i, pfx)) {
      return al_sub(env, al_fx_add(i, al_len(pfx)), e);
    } else {
      return qos_environ_scan(env, pfx, al_fx_add(e, int64_t{1}), n);
    }
  }
}

/// Look up one variable in a raw /proc/self/environ image (exact name match), or nil.
[[nodiscard]] std::optional<std::string> qos_environ_get(std::string env, std::string name) {
  return qos_environ_scan(env, al_cat(name, "="), int64_t{0}, al_len(env));
}

/// Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below).
// local
[[nodiscard]] int64_t qos_cpu_id_max() {
  return int64_t{65535};
}

/// Push lo..hi (inclusive, ascending) onto a reversed accumulator.
// local
[[nodiscard]] std::vector<int64_t> qos_add_range(int64_t lo, int64_t hi, std::vector<int64_t> acc) {
  if (lo > hi) {
    return acc;
  } else {
    return qos_add_range(al_fx_add(lo, int64_t{1}), hi, al_cons(lo, acc));
  }
}

/// Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
/// exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
// local
[[nodiscard]] std::pair<int64_t, int64_t> qos_cpu_num(std::string s, int64_t i, int64_t n, int64_t acc, bool any) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    const auto v = al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(al_at(s, i), int64_t{48}));
    if (v > qos_cpu_id_max()) {
      return std::pair<int64_t, int64_t>{int64_t{-1}, i};
    } else {
      return qos_cpu_num(s, al_fx_add(i, int64_t{1}), n, v, true);
    }
  } else {
    return std::pair<int64_t, int64_t>{(any ? acc : int64_t{-1}), i};
  }
}

/// Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
/// stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
// local
[[nodiscard]] std::optional<std::vector<int64_t>> qos_cpu_tokens(std::string s, int64_t i, int64_t n, std::vector<int64_t> acc, int64_t cnt) {
  const auto a = qos_cpu_num(s, i, n, int64_t{0}, false);
  const auto lo = al_head(a);
  const auto j = al_tail(a);
  if (lo < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto rng = ((j < n) && (al_at(s, j) == int64_t{45}));
    const auto b = al_if(al_truthy(rng), [&]() { return qos_cpu_num(s, al_fx_add(j, int64_t{1}), n, int64_t{0}, false); }, [&]() { return al_cons(lo, j); });
    const auto hi = al_head(b);
    const auto k = al_tail(b);
    const auto cnt1 = al_fx_add(cnt, al_fx_add(al_fx_sub(hi, lo), int64_t{1}));
    if ((hi < int64_t{0}) || (lo > hi) || (cnt1 > al_fx_add(qos_cpu_id_max(), int64_t{1}))) {
      return std::nullopt;
    } else if (k == n) {
      return qos_add_range(lo, hi, acc);
    } else if ((al_at(s, k) == int64_t{44}) && (al_fx_add(k, int64_t{1}) < n)) {
      return qos_cpu_tokens(s, al_fx_add(k, int64_t{1}), n, qos_add_range(lo, hi, acc), cnt1);
    } else {
      return std::nullopt;
    }
  }
}

/// End of s with trailing newline, carriage return, space, and tab bytes trimmed.
// local
[[nodiscard]] int64_t qos_trim_end(std::string s, int64_t n) {
  if ((n > int64_t{0}) &&
    ((al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) ||
      (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{13}) ||
      (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{32}) ||
      (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{9}))) {
    return qos_trim_end(s, al_fx_sub(n, int64_t{1}));
  } else {
    return n;
  }
}

/// Deal a list alternately into two halves.
// local
[[nodiscard]] std::pair<std::vector<int64_t>, std::vector<int64_t>> qos_split(std::vector<int64_t> xs, std::vector<int64_t> a, std::vector<int64_t> b) {
  if (al_list_empty(xs)) {
    return std::pair<std::vector<int64_t>, std::vector<int64_t>>{a, b};
  } else {
    return qos_split(al_tail(xs), al_cons(al_head(xs), b), a);
  }
}

/// O(n log n) merge sort of an id list (recursion depth is log2 n).
// local
[[nodiscard]] std::vector<int64_t> qos_msort(std::vector<int64_t> xs) {
  if (al_list_empty(xs) || al_list_empty(al_tail(xs))) {
    return xs;
  } else {
    const auto p = qos_split(xs, {}, {});
    return _cu::qos_merge(qos_msort(al_head(p)), qos_msort(al_tail(p)), nullptr);
  }
}

/// Drop adjacent duplicates of an ascending list.
// local
[[nodiscard]] std::vector<int64_t> qos_dedup(std::vector<int64_t> xs, std::vector<int64_t> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if ((!al_list_empty(acc)) && (al_head(xs) == al_head(acc))) {
    return qos_dedup(al_tail(xs), acc);
  } else {
    return qos_dedup(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly.
// local
[[nodiscard]] std::vector<int64_t> qos_cpu_set(std::vector<int64_t> xs) {
  return qos_dedup(qos_msort(xs), {});
}

/// Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
/// CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
[[nodiscard]] std::vector<int64_t> qos_parse_cpu_list(std::string s) {
  const auto n = qos_trim_end(s, al_len(s));
  if (n == int64_t{0}) {
    return {};
  } else {
    const auto r = qos_cpu_tokens(s, int64_t{0}, n, {}, int64_t{0});
    if (al_list_empty(r)) {
      return {};
    } else {
      return qos_cpu_set((*r));
    }
  }
}

/// Render a CPU id list as a comma-separated cpulist accepted by taskset -c.
[[nodiscard]] std::string qos_format_cpu_list(std::vector<int64_t> cpus) {
  return al_string_join(_cu::join_ints_loop(cpus, nullptr), ",");
}

/// Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
/// (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
[[nodiscard]] int64_t qos_affinity_syscall_nr(AlSym target, AlSym name) {
  if (al_eq(target, al_sym(":x86-64"))) {
    if (al_eq(name, al_sym(":sched_setaffinity"))) {
      return int64_t{203};
    } else if (al_eq(name, al_sym(":sched_getaffinity"))) {
      return int64_t{204};
    } else if (al_eq(name, al_sym(":getcpu"))) {
      return int64_t{309};
    } else {
      return int64_t{-1};
    }
  } else if (al_eq(target, al_sym(":aarch64"))) {
    if (al_eq(name, al_sym(":sched_setaffinity"))) {
      return int64_t{122};
    } else if (al_eq(name, al_sym(":sched_getaffinity"))) {
      return int64_t{123};
    } else if (al_eq(name, al_sym(":getcpu"))) {
      return int64_t{168};
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent.
// local
[[nodiscard]] std::optional<std::string> qos_status_field(std::string text, std::string key) {
  const auto pfx = al_cat(key, ":");
  const auto p0 = (al_string_eq_at(text, int64_t{0}, pfx) ? int64_t{0} : al_string_find(text, al_cat("\n", pfx), int64_t{0}));
  const auto start = [&]() -> AlVal {
    if (p0 < int64_t{0}) {
      return int64_t{-1};
    } else if (p0 == int64_t{0}) {
      return al_len(pfx);
    } else {
      return al_fx_add(p0, al_fx_add(int64_t{1}, al_len(pfx)));
    }
  }();
  if (start < int64_t{0}) {
    return std::nullopt;
  } else {
    const auto n = al_len(text);
    const auto v0 = _cu::md_left(text, start, n);
    const auto nl = al_string_find(text, "\n", v0);
    return al_sub(text, v0, al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; }));
  }
}

/// Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
/// exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
// effects: (!fs-ro !try)
[[nodiscard]] std::optional<std::string> qos_read_proc(std::string path) {
  const auto r = al_try([=]() -> std::string {
    return al_read_file(path);
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))) {
    return al_at_c<1>(r);
  } else {
    return std::nullopt;
  }
}

/// Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable.
// local
[[nodiscard]] res::Result<std::vector<int64_t>, AlSym> qos_affinity_of(std::optional<std::string> text) {
  const auto v = al_if(al_is_null(text), [&]() { return nullptr; }, [&]() { return qos_status_field((*text), "Cpus_allowed_list"); });
  if (al_is_null(v)) {
    return res::err(al_sym(":affinity_unavailable"));
  } else {
    const auto cpus = qos_parse_cpu_list(v);
    if (al_list_empty(cpus)) {
      return res::err(al_sym(":affinity_unavailable"));
    } else {
      return res::ok(cpus);
    }
  }
}

/// CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets).
// effects: (!fs-ro !try)
[[nodiscard]] res::Result<std::vector<int64_t>, AlSym> qos_get_affinity() {
  return qos_affinity_of(qos_read_proc("/proc/self/status"));
}

/// CPUs one OS thread of this process may run on, or Err :no_such_thread.
// effects: (!fs-ro !try)
[[nodiscard]] res::Result<std::vector<int64_t>, AlSym> qos_thread_affinity(int64_t tid) {
  const auto text = qos_read_proc(al_cat("/proc/self/task/", al_str(tid), "/status"));
  if (al_is_null(text)) {
    return res::err(al_sym(":no_such_thread"));
  } else {
    return qos_affinity_of(text);
  }
}

/// Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1).
// effects: (!fs-ro !try)
[[nodiscard]] int64_t qos_cpu_count() {
  (void)(qos_get_affinity());
  if (false) {
    return al_len(cpus);
  }
  if (false) {
    const auto on = qos_read_proc("/sys/devices/system/cpu/online");
    const auto n = (al_is_null(on) ? int64_t{0} : al_len(qos_parse_cpu_list((*on))));
    if (n > int64_t{0}) {
      return n;
    } else {
      return int64_t{1};
    }
  }
  return {};
}

/// Parse decimal directory names into thread ids, ignoring anything else.
// local
[[nodiscard]] std::vector<int64_t> qos_tids_of(std::vector<std::string> names, std::vector<int64_t> acc) {
  if (al_list_empty(names)) {
    return acc;
  } else {
    const auto v = qos_parse_uint(al_head(names));
    return qos_tids_of(
      al_tail(names),
      al_if((v > int64_t{0}), [&]() { return al_cons(v, acc); }, [&]() { return acc; })
    );
  }
}

/// Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor).
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<int64_t> qos_threads() {
  const auto r = al_try([=]() -> std::vector<std::string> {
    return sys_readdir("/proc/self/task");
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return qos_cpu_set(qos_tids_of(al_at_c<1>(r), {}));
  } else {
    return {};
  }
}

/// Index of the last ')' in s (end of the comm field of a stat line), or -1.
// local
[[nodiscard]] int64_t qos_last_paren(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{41}) {
    return i;
  } else {
    return qos_last_paren(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Return the k-th space-separated field of s starting at i, or nil.
// local
[[nodiscard]] std::optional<std::string> qos_nth_field(std::string s, int64_t i, int64_t n, int64_t k) {
  const auto b = _cu::md_left(s, i, n);
  const auto e = al_string_find(s, " ", b);
  const auto e1 = al_if((e < int64_t{0}), [&]() { return n; }, [&]() { return e; });
  if (b >= n) {
    return std::nullopt;
  } else if (k == int64_t{0}) {
    return al_sub(s, b, e1);
  } else {
    return qos_nth_field(s, e1, n, al_fx_sub(k, int64_t{1}));
  }
}

/// CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1.
// effects: (!fs-ro !try)
[[nodiscard]] int64_t qos_thread_cpu(int64_t tid) {
  const auto st = qos_read_proc(al_cat("/proc/self/task/", al_str(tid), "/stat"));
  if (al_is_null(st)) {
    return int64_t{-1};
  } else {
    const auto rp = qos_last_paren((*st), al_fx_sub(al_len(st), int64_t{1}));
    if (rp < int64_t{0}) {
      return int64_t{-1};
    } else {
      const auto f = qos_nth_field((*st), al_fx_add(rp, int64_t{1}), al_len(st), int64_t{36});
      return qos_parse_uint(f);
    }
  }
}

/// True when path is a regular file with at least one execute bit (directories never qualify).
// local
// effects: (!fs-ro !try)
[[nodiscard]] bool qos_exec_file_p(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    const auto mode = al_nth(int64_t{2}, al_at_c<1>(r));
    return (al_is_int(mode) &&
      ((mode & int64_t{61440}) == int64_t{32768}) &&
      (!((mode & int64_t{73}) == int64_t{0})));
  } else {
    return false;
  }
}

/// First executable regular taskset among the trusted system bin directories, or nil.
// effects: (!fs-ro !try)
[[nodiscard]] std::optional<std::string> qos_pin_tool() {
  if (qos_exec_file_p("/usr/bin/taskset")) {
    return "/usr/bin/taskset";
  } else if (qos_exec_file_p("/bin/taskset")) {
    return "/bin/taskset";
  } else if (qos_exec_file_p("/usr/local/bin/taskset")) {
    return "/usr/local/bin/taskset";
  } else {
    return std::nullopt;
  }
}

/// True when every element of xs is a member of allowed.
// local
[[nodiscard]] bool qos_all_member(std::vector<int64_t> xs, std::vector<int64_t> allowed) {
  if (al_list_empty(xs)) {
    return true;
  } else if (al_is_null(al_member(al_head(xs), allowed))) {
    return false;
  } else {
    return qos_all_member(al_tail(xs), allowed);
  }
}

/// Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
/// deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
/// :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
/// :pin_denied, :pin_unverified.
// effects: (!fs-ro !exec !try)
[[nodiscard]] res::Result<std::vector<int64_t>, AlSym> qos_set_thread_affinity(int64_t tid, std::vector<int64_t> cpus0) {
  const auto cpus = qos_cpu_set(cpus0);
  if (al_list_empty(cpus)) {
    return res::err(al_sym(":empty_cpu_set"));
  } else {
    (void)(qos_get_affinity());
    if (false) {
      return res::err(e);
    }
    if (false) {
      if (!(qos_all_member(cpus, allowed))) {
        return res::err(al_sym(":cpu_not_allowed"));
      } else if (al_truthy(res::err_p(qos_thread_affinity(tid)))) {
        return res::err(al_sym(":no_such_thread"));
      } else {
        const auto tool = qos_pin_tool();
        if (al_is_null(tool)) {
          return res::err(al_sym(":pin_tool_missing"));
        } else {
          const auto ex = al_sys_exec(al_list(tool, "-p", "-c", qos_format_cpu_list(cpus), al_str(tid)), "");
          if (!(al_nth(int64_t{0}, ex) == int64_t{0})) {
            if (al_truthy(res::err_p(qos_thread_affinity(tid)))) {
              return res::err(al_sym(":no_such_thread"));
            } else {
              return res::err(al_sym(":pin_denied"));
            }
          } else {
            (void)(qos_thread_affinity(tid));
            if (false) {
              if (al_equal(now, cpus)) {
                return res::ok(now);
              } else {
                return res::err(al_sym(":pin_unverified"));
              }
            }
            if (false) {
              return res::err(e);
            }
            return {};
          }
        }
      }
    }
    return {};
  }
}

/// Pin one OS thread (an ACR worker) to a single CPU.
// effects: (!fs-ro !exec !try)
[[nodiscard]] res::Result<int64_t, AlSym> qos_pin_worker(int64_t tid, int64_t cpu) {
  (void)(qos_set_thread_affinity(tid, std::vector<int64_t>{cpu}));
  if (false) {
    return res::ok(cpu);
  }
  if (false) {
    return res::err(e);
  }
  return {};
}

/// Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool qos_pin_rollback(std::vector<std::pair<int64_t, std::vector<int64_t>>> saved) {
  if (al_list_empty(saved)) {
    return true;
  } else {
    (void)(qos_set_thread_affinity(al_head(al_head(saved)), al_tail(al_head(saved))));
    return qos_pin_rollback(al_tail(saved));
  }
}

/// Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
/// any other error restores every thread already pinned to its original mask and is returned.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] res::Result<std::vector<std::pair<int64_t, int64_t>>, AlSym> qos_pin_loop(std::vector<int64_t> tids, std::vector<int64_t> cpus, std::vector<int64_t> all, std::vector<std::pair<int64_t, int64_t>> acc, std::vector<std::pair<int64_t, std::vector<int64_t>>> saved) {
  if (al_list_empty(tids)) {
    return res::ok(al_reverse(acc));
  } else {
    const auto tid = al_head(tids);
    const auto cpu = al_if(al_list_empty(cpus), [&]() { return al_head(all); }, [&]() { return al_head(cpus); });
    const auto rest = al_if(al_list_empty(cpus), [&]() { return al_tail(all); }, [&]() { return al_tail(cpus); });
    (void)(qos_thread_affinity(tid));
    if (false) {
      return qos_pin_loop(al_tail(tids), cpus, all, acc, saved);
    }
    if (false) {
      (void)(qos_pin_worker(tid, cpu));
      if (false) {
        return qos_pin_loop(
          al_tail(tids),
          rest,
          all,
          al_cons(al_cons(tid, cpu), acc),
          al_cons(al_cons(tid, orig), saved)
        );
      }
      if (false) {
        if (al_eq(e, al_sym(":no_such_thread"))) {
          return qos_pin_loop(al_tail(tids), cpus, all, acc, saved);
        } else {
          (void)(qos_pin_rollback(al_cons(al_cons(tid, orig), saved)));
          return res::err(e);
        }
      }
      return {};
    }
    return {};
  }
}

/// Remove one id from an ascending id list.
// local
[[nodiscard]] std::vector<int64_t> qos_drop_id(std::vector<int64_t> xs, int64_t id, std::vector<int64_t> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_head(xs) == id) {
    return qos_drop_id(al_tail(xs), id, acc);
  } else {
    return qos_drop_id(al_tail(xs), id, al_cons(al_head(xs), acc));
  }
}

/// Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
/// returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
// effects: (!fs-ro !exec !try)
[[nodiscard]] res::Result<std::vector<std::pair<int64_t, int64_t>>, AlSym> qos_pin_workers() {
  (void)(qos_get_affinity());
  if (false) {
    return res::err(e);
  }
  if (false) {
    const auto self_link = sys_readlink("/proc/self");
    const auto main_tid = al_if(al_is_null(self_link), [&]() { return int64_t{-1}; }, [&]() { return qos_parse_uint(self_link); });
    const auto all = qos_threads();
    const auto tids = [&]() -> AlVal {
      if (main_tid > int64_t{0}) {
        return qos_drop_id(all, main_tid, {});
      } else if (al_list_empty(all)) {
        return nullptr;
      } else {
        return al_tail(all);
      }
    }();
    if (al_list_empty(all)) {
      return res::err(al_sym(":no_such_thread"));
    } else {
      return qos_pin_loop(tids, allowed, allowed, {}, {});
    }
  }
  return {};
}

}  // namespace acr_qos_affinity

