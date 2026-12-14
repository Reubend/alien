// [Alien pure view (cpp) | 158 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_o2_inline_shadow_idx(auto bnds, auto fname, int64_t i);
[[nodiscard]] AlVal xa_o2_inline_ast_shadow(auto seq, auto args, auto rem, auto fname, auto funs, auto nn, auto selfcnt, auto ucnt);
[[nodiscard]] AlVal xa_o2_sc_eval(auto expr, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn);
[[nodiscard]] AlVal xa_o2_sc_form(auto hn, auto args, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn);
[[nodiscard]] AlVal xa_o2_sc_cont(auto val, auto kstk, auto slname, auto sn, auto in, auto jn);
[[nodiscard]] AlVal xa_o2_srw_eval(auto expr, auto shads, auto kstk, auto slname, auto s, auto i, auto j);
[[nodiscard]] AlVal xa_o2_srw_consumer(auto hn, auto args, auto shads, auto kstk, auto slname, auto s, auto i, auto j);
[[nodiscard]] AlVal xa_o2_srw_form(auto hd, auto hn, auto args, auto shads, auto kstk, auto slname, auto s, auto i, auto j);
[[nodiscard]] AlVal xa_o2_srw_cont(auto val, auto kstk, auto slname, auto s, auto i, auto j);
[[nodiscard]] AlVal xa_o2_shadowed_p(auto hn, auto shad);
[[nodiscard]] AlVal xa_o2_simplify_call_core(auto hd, auto args, auto shad);
[[nodiscard]] AlVal xa_o2_trapfree_op_p(auto hn, auto argc);
[[nodiscard]] AlVal xa_o2_trapfree_pure_p(auto expr, auto lex);
[[nodiscard]] AlVal xa_o2_sf_cont(auto val, auto kstk, auto sfctx);
[[nodiscard]] AlVal xa_o2_tf_len_typ_p(auto hn, auto ty);
[[nodiscard]] AlVal xa_o2_tf_all_fixnum_p(auto args, auto sfenv, auto lex, auto tenv, auto tstate, auto totalset, auto globs);
[[nodiscard]] AlVal xa_o2_tf_cond_kw_p(auto tst, auto lex, auto funs, auto globs);
[[nodiscard]] AlVal xa_o2_cse_rw_eval(auto expr, auto shad, auto kstk, auto rhs, auto repl, auto watched);
[[nodiscard]] AlVal xa_o2_cse_rw_form(auto hd, auto hn, auto args, auto shad, auto kstk, auto rhs, auto repl, auto watched);
[[nodiscard]] AlVal xa_o2_cse_rw_cont(auto val, auto kstk, auto rhs, auto repl, auto watched);
[[nodiscard]] AlVal xa_o2_special_head_p(auto hn);
[[nodiscard]] AlVal xa_o2_uniq_param_names(auto params, auto pu, auto acc);
[[nodiscard]] AlVal xa_o2_uniq_binders_loop(auto stk, auto acc);
[[nodiscard]] AlVal xa_o2_subst_eval(auto expr, auto shad, auto kstk, auto vname, auto repl);
[[nodiscard]] AlVal xa_o2_noncall_head_p(auto hn);
[[nodiscard]] AlVal xa_o2_subst_form(auto hd, auto hn, auto args, auto shad, auto kstk, auto vname, auto repl);
[[nodiscard]] AlVal xa_o2_subst_cont(auto val, auto kstk, auto vname, auto repl);
[[nodiscard]] AlVal xa_gtyp_narrow_canon(auto cur, auto opt);

/// Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search.
[[nodiscard]] AlVal xa_euv_sym_in_list_p(auto syms, auto vname) {
  if (al_is_null(syms)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(syms)), vname)) {
    return true;
  } else {
    return xa_euv_sym_in_list_p(al_tail(syms), vname);
  }
}

/// Checks whether a `let` binding list shadows `vname` in its body.
[[nodiscard]] AlVal xa_euv_bnds_has_p(auto bnds, auto vname) {
  if (al_is_null(bnds)) {
    return nullptr;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_equal(al_str(xa_mac_bnd_var(b)), vname)) {
      return true;
    } else {
      return xa_euv_bnds_has_p(al_tail(bnds), vname);
    }
  }
}

/// Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`.
[[nodiscard]] AlVal xa_euv_push_letstar(auto bnds, auto body, auto stk, auto vname) {
  if (al_is_null(bnds)) {
    return xa_rev_prepend(body, stk);
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_cons(al_nth(int64_t{1}, b), stk);
    if (al_is_pair(b) && al_equal(al_str(xa_mac_bnd_var(b)), vname)) {
      return s1;
    } else {
      return xa_euv_push_letstar(al_tail(bnds), body, s1, vname);
    }
  }
}

/// Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression.
[[nodiscard]] AlVal xa_euv_loop(auto stk, auto vname) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      if (al_equal(al_str(expr), vname)) {
        return true;
      } else {
        return xa_euv_loop(rem, vname);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_euv_loop(rem, vname);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_euv_loop(xa_rev_prepend(expr, rem), vname);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_euv_loop(rem, vname);
        } else if (al_equal(hn, "let")) {
          const auto bnds = al_head(args);
          const auto s1 = xa_push_mc_rhss(bnds, rem);
          if (al_truthy(xa_euv_bnds_has_p(bnds, vname))) {
            return xa_euv_loop(s1, vname);
          } else {
            return xa_euv_loop(xa_rev_prepend(al_tail(args), s1), vname);
          }
        } else if (al_equal(hn, "let*")) {
          return xa_euv_loop(xa_euv_push_letstar(al_head(args), al_tail(args), rem, vname), vname);
        } else if (al_equal(hn, "mv-let")) {
          const auto s1 = al_cons(al_nth(int64_t{1}, args), rem);
          if (al_truthy(xa_euv_sym_in_list_p(al_head(args), vname))) {
            return xa_euv_loop(s1, vname);
          } else {
            return xa_euv_loop(xa_rev_prepend(al_tail(al_tail(args)), s1), vname);
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_truthy(xa_euv_sym_in_list_p(al_head(args), vname))) {
            return xa_euv_loop(rem, vname);
          } else {
            return xa_euv_loop(xa_rev_prepend(al_tail(args), rem), vname);
          }
        } else if (al_equal(hn, "case")) {
          return xa_euv_loop(al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)), vname);
        } else if (al_equal(hn, "cond")) {
          return xa_euv_loop(xa_leaf_cond_push(args, rem), vname);
        } else if (al_equal(hn, "__xa_setq")) {
          if (al_equal(al_str(al_head(args)), vname)) {
            return true;
          } else {
            return xa_euv_loop(al_cons(al_nth(int64_t{1}, args), rem), vname);
          }
        } else if (al_equal(hn, "__xa_uniq")) {
          return xa_euv_loop(
            al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }),
            vname
          );
        } else if (al_equal(hn, "if") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "__xa_while") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "values") ||
          al_equal(hn, "with-arena")) {
          return xa_euv_loop(xa_rev_prepend(args, rem), vname);
        } else if (al_equal(hn, vname)) {
          return true;
        } else {
          return xa_euv_loop(xa_rev_prepend(args, rem), vname);
        }
      }
    }
  }
}

/// Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing).
[[nodiscard]] AlVal xa_exprs_use_var_p(auto exprs, auto vname) {
  return xa_euv_loop(exprs, vname);
}

/// Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting.
[[nodiscard]] AlVal xa_o2_ord_push_letstar(auto bnds, auto shad, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(shad, stk);
  } else {
    const auto b = al_head(bnds);
    const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b), shad), stk);
    const auto nshad = al_if(al_is_pair(b), [&]() { return xa_avl_put(al_str(xa_mac_bnd_var(b)), true, shad); }, [&]() { return shad; });
    return xa_o2_ord_push_letstar(al_tail(bnds), nshad, s1);
  }
}

/// Extracts the ordered list of initializer RHS expressions from a `let` binding list.
[[nodiscard]] AlVal xa_o2_collect_rhss(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    return xa_o2_collect_rhss(al_tail(bnds), al_cons(al_nth(int64_t{1}, al_head(bnds)), acc));
  }
}

/// Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
/// `funcall`) barred from `-O2` inlining.
[[nodiscard]] AlVal xa_o2_inline_banned_head_p(auto hname) {
  if (al_equal(hname, "lambda") ||
    al_equal(hname, "__xa_setq") ||
    al_equal(hname, "__xa_while") ||
    al_equal(hname, "with-arena")) {
    return true;
  } else {
    return (al_equal(hname, "catch-return") ||
      al_equal(hname, "return-val") ||
      al_equal(hname, "funcall"));
  }
}

/// Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics.
[[nodiscard]] AlVal xa_o2_inline_ast_loop(auto stk, auto fname, auto funs, auto nodes, auto selfcnt, auto ucnt) {
  if (nodes > int64_t{95}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_list(nodes, selfcnt, ucnt);
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto nn = (nodes + int64_t{1});
    if (nn > int64_t{95}) {
      return nullptr;
    } else if (al_is_sym(expr)) {
      if (al_truthy(fname) && al_equal(al_str(expr), fname)) {
        return nullptr;
      } else {
        return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_inline_ast_loop(xa_rev_prepend(expr, rem), fname, funs, nn, selfcnt, ucnt);
      } else {
        const auto hname = al_str(hd);
        if (al_truthy(fname) && al_equal(hname, fname)) {
          return xa_o2_inline_ast_loop(
            xa_rev_prepend(args, rem),
            fname,
            funs,
            nn,
            (selfcnt + int64_t{1}),
            ucnt
          );
        } else if (al_equal(hname, "__xa_vec_lit")) {
          return nullptr;
        } else if (al_equal(hname, "quote")) {
          if (al_truthy(xa_inline_compound_quote_p(args))) {
            return nullptr;
          } else {
            return xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt);
          }
        } else if (al_truthy(xa_o2_inline_banned_head_p(hname))) {
          return nullptr;
        } else if ((al_equal(hname, "let") || al_equal(hname, "let*")) &&
          (xa_o2_inline_shadow_idx(al_head(args), fname, int64_t{0}) >= int64_t{0})) {
          return xa_o2_inline_ast_shadow(
            al_equal(hname, "let*"),
            args,
            rem,
            fname,
            funs,
            nn,
            selfcnt,
            ucnt
          );
        } else if (al_equal(hname, "let") || al_equal(hname, "let*")) {
          const auto s1 = xa_push_mc_rhss(al_head(args), rem);
          return xa_o2_inline_ast_loop(xa_rev_prepend(al_tail(args), s1), fname, funs, nn, selfcnt, ucnt);
        } else if (al_equal(hname, "case")) {
          return xa_o2_inline_ast_loop(
            al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)),
            fname,
            funs,
            nn,
            selfcnt,
            ucnt
          );
        } else if (al_equal(hname, "mv-let")) {
          return xa_o2_inline_ast_loop(
            xa_rev_prepend(al_tail(args), rem),
            fname,
            funs,
            nn,
            selfcnt,
            ucnt
          );
        } else if (al_equal(hname, "cond")) {
          return xa_o2_inline_ast_loop(xa_leaf_cond_push(args, rem), fname, funs, nn, selfcnt, ucnt);
        } else {
          const auto nuc = al_if(al_is_null(xa_sb_get(hname, funs)), [&]() { return ucnt; }, [&]() { return (ucnt + int64_t{1}); });
          return xa_o2_inline_ast_loop(xa_rev_prepend(args, rem), fname, funs, nn, selfcnt, nuc);
        }
      }
    }
  }
}

/// Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
/// shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
[[nodiscard]] AlVal xa_o2_inline_shadow_idx(auto bnds, auto fname, int64_t i) {
  if (!al_is_pair(bnds)) {
    return int64_t{-1};
  } else if (al_truthy(fname) &&
    al_is_pair(al_head(bnds)) &&
    al_is_sym(xa_mac_bnd_var(al_head(bnds))) &&
    al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), fname)) {
    return i;
  } else {
    return xa_o2_inline_shadow_idx(al_tail(bnds), fname, al_fx_add(i, int64_t{1}));
  }
}

/// xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
/// initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
/// against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
/// with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
[[nodiscard]] AlVal xa_o2_inline_ast_shadow(auto seq, auto args, auto rem, auto fname, auto funs, auto nn, auto selfcnt, auto ucnt) {
  const auto bnds = al_head(args);
  const auto sp = [&]() -> AlVal {
    if (al_truthy(seq)) {
      return xa_be_a64_par_take_drop(
        bnds,
        al_fx_add(xa_o2_inline_shadow_idx(bnds, fname, int64_t{0}), int64_t{1}),
        nullptr
      );
    } else {
      return al_cons(bnds, nullptr);
    }
  }();
  const auto r = xa_o2_inline_ast_loop(
    xa_push_mc_rhss(al_tail(sp), al_tail(args)),
    nullptr,
    funs,
    nn,
    selfcnt,
    ucnt
  );
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return xa_o2_inline_ast_loop(
      xa_push_mc_rhss(al_head(sp), rem),
      fname,
      funs,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Increments a function's external (non-self) call-site count in the `-O2` inline cost table.
[[nodiscard]] AlVal xa_o2_cc_inc(auto nm, auto cnts) {
  const auto hit = xa_sb_get_val(nm, cnts);
  return xa_sb_put(
    nm,
    al_if(al_is_null(hit), [&]() { return int64_t{1}; }, [&]() { return (hit + int64_t{1}); }),
    cnts
  );
}

/// Reads a function's tallied external call-site count (defaulting to 0).
[[nodiscard]] AlVal xa_o2_cc_get(auto nm, auto cnts) {
  const auto hit = xa_sb_get_val(nm, cnts);
  if (al_is_null(hit)) {
    return int64_t{0};
  } else {
    return hit;
  }
}

/// Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting.
[[nodiscard]] AlVal xa_o2_cc_scan(auto stk, auto curfn, auto funs, auto cnts) {
  if (al_is_null(stk)) {
    return cnts;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(expr))) {
      return xa_o2_cc_scan(rem, curfn, funs, cnts);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_cc_scan(xa_rev_prepend(expr, rem), curfn, funs, cnts);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_o2_cc_scan(rem, curfn, funs, cnts);
        } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
          const auto s1 = xa_push_mc_rhss(al_head(args), rem);
          return xa_o2_cc_scan(xa_rev_prepend(al_tail(args), s1), curfn, funs, cnts);
        } else if (al_equal(hn, "case")) {
          return xa_o2_cc_scan(
            al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)),
            curfn,
            funs,
            cnts
          );
        } else if (al_equal(hn, "mv-let")) {
          return xa_o2_cc_scan(xa_rev_prepend(al_tail(args), rem), curfn, funs, cnts);
        } else if (al_equal(hn, "cond")) {
          return xa_o2_cc_scan(xa_leaf_cond_push(args, rem), curfn, funs, cnts);
        } else if (al_equal(hn, "lambda")) {
          return xa_o2_cc_scan(xa_rev_prepend(al_tail(args), rem), curfn, funs, cnts);
        } else {
          const auto ncnts = al_if(((!(al_equal(hn, curfn))) && al_truthy(xa_sb_has_p(hn, funs))), [&]() { return xa_o2_cc_inc(hn, cnts); }, [&]() { return cnts; });
          return xa_o2_cc_scan(xa_rev_prepend(args, rem), curfn, funs, ncnts);
        }
      }
    }
  }
}

/// Aggregates external call-site counts across all functions in the module.
[[nodiscard]] AlVal xa_o2_cc_defuns(auto names, auto funs, auto cnts) {
  if (al_is_null(names)) {
    return cnts;
  } else {
    const auto fn = al_head(names);
    const auto frec = xa_sb_get_val(fn, funs);
    const auto ncnts = xa_o2_cc_scan(al_nth(int64_t{3}, frec), fn, funs, cnts);
    return xa_o2_cc_defuns(al_tail(names), funs, ncnts);
  }
}

/// Predicate checking whether an AST node is a symbol matching `vname`.
[[nodiscard]] AlVal xa_o2_is_var_p(auto expr, auto vname) {
  return (al_is_sym(expr) && al_equal(al_str(expr), vname));
}

/// Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis.
[[nodiscard]] AlVal xa_o2_slice_call_p(auto expr) {
  if (al_is_null(al_is_pair(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    if (al_is_sym(hd) &&
      al_equal(al_str(hd), "slice") &&
      al_equal(xa_list_len(al_tail(expr)), int64_t{3})) {
      return al_tail(expr);
    } else {
      return nullptr;
    }
  }
}

/// Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code.
[[nodiscard]] AlVal xa_o2_simple_imm_p(auto x, auto slname, auto mset, auto globs, auto lex) {
  if (al_is_int(x)) {
    return true;
  } else if (al_is_sym(x)) {
    const auto nm = al_str(x);
    if (al_equal(nm, slname) || al_equal(nm, "t") || al_equal(nm, "nil")) {
      return nullptr;
    } else {
      return (al_is_null(al_is_null(xa_sb_has_p(nm, lex))) &&
        al_is_null(xa_sb_has_p(nm, mset)) &&
        al_is_null(xa_sb_has_p(al_string_downcase(nm), globs)));
    }
  } else {
    return nullptr;
  }
}

/// Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks.
[[nodiscard]] AlVal xa_o2_imm_name(auto x) {
  if (al_is_sym(x)) {
    return al_str(x);
  } else {
    return nullptr;
  }
}

/// Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`.
[[nodiscard]] AlVal xa_o2_any_shad_p(auto shad, auto sn, auto in, auto jn) {
  if (al_truthy(sn) && (!(al_is_null(xa_sb_has_p(sn, shad))))) {
    return true;
  } else if (al_truthy(in) && (!(al_is_null(xa_sb_has_p(in, shad))))) {
    return true;
  } else {
    return al_and(jn, [&]() -> AlVal { return (!(al_is_null(xa_sb_has_p(jn, shad)))); });
  }
}

/// Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis.
[[nodiscard]] AlVal xa_o2_sc_add_one(auto nm, auto shads) {
  return al_cons(xa_avl_put(nm, true, al_head(shads)), xa_avl_put(nm, true, al_tail(shads)));
}

/// Adds a list of bound variable symbols to both shadow sets of slice escape analysis.
[[nodiscard]] AlVal xa_o2_sc_add_list(auto syms, auto shads) {
  return al_cons(xa_sym_set_add_list(syms, al_head(shads)), xa_sym_set_add_list(syms, al_tail(shads)));
}

/// Verifies all elements of a binder list are bare symbols before slice escape traversal.
[[nodiscard]] AlVal xa_o2_sc_all_syms_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs))) {
    return xa_o2_sc_all_syms_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis.
[[nodiscard]] AlVal xa_o2_sc_let_bnds_ok_p(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_sym(xa_mac_bnd_var(b))) {
      return xa_o2_sc_let_bnds_ok_p(al_tail(bnds));
    } else {
      return nullptr;
    }
  }
}

/// Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1.
[[nodiscard]] AlVal xa_o2_sc_seq_comb(auto r1, auto r2) {
  if (al_is_null(r1) || al_is_null(r2)) {
    return nullptr;
  } else {
    const auto cnt = (al_head(r1) + al_head(r2));
    if (cnt > int64_t{1}) {
      return nullptr;
    } else {
      const auto m1 = al_tail(r1);
      return al_cons(cnt, [&]() -> AlVal {
        if (al_equal(m1, int64_t{2})) {
          return int64_t{2};
        } else if (al_equal(m1, int64_t{1})) {
          return al_tail(r2);
        } else {
          return int64_t{0};
        }
      }());
    }
  }
}

/// Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
/// `1`=not-checked, `2`=must-check).
[[nodiscard]] AlVal xa_o2_sc_br_comb(auto r1, auto r2) {
  if (al_is_null(r1) || al_is_null(r2)) {
    return nullptr;
  } else {
    const auto c1 = al_head(r1);
    const auto c2 = al_head(r2);
    const auto m1 = al_tail(r1);
    const auto m2 = al_tail(r2);
    return al_cons(al_if((c1 > c2), [&]() { return c1; }, [&]() { return c2; }), al_if((m1 < m2), [&]() { return m1; }, [&]() { return m2; }));
  }
}

/// Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls.
[[nodiscard]] AlVal xa_o2_sc_seq(auto xs, auto acc, auto shads, auto in_lam, auto is_call, auto is_tf, auto kstk, auto slname, auto sn, auto in, auto jn) {
  if (al_is_null(xs)) {
    const auto res = [&]() -> AlVal {
      if (al_truthy(is_call)) {
        return al_cons(al_head(acc), [&]() -> AlVal {
          if (al_equal(al_tail(acc), int64_t{2})) {
            return int64_t{2};
          } else if (al_equal(al_tail(acc), int64_t{1}) && al_truthy(is_tf)) {
            return int64_t{1};
          } else {
            return int64_t{0};
          }
        }());
      } else {
        return acc;
      }
    }();
    return xa_o2_sc_cont(res, kstk, slname, sn, in, jn);
  } else {
    return xa_o2_sc_eval(
      al_head(xs),
      shads,
      in_lam,
      al_cons(al_list(int64_t{0}, acc, al_tail(xs), shads, in_lam, is_call, is_tf), kstk),
      slname,
      sn,
      in,
      jn
    );
  }
}

/// Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness.
[[nodiscard]] AlVal xa_o2_sc_cond(auto cls, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  if (al_is_null(cls)) {
    return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{1}), kstk, slname, sn, in, jn);
  } else {
    const auto cl0 = al_head(cls);
    if (al_is_null(al_is_pair(cl0))) {
      return nullptr;
    } else {
      const auto isdef = al_and(
        al_is_null(al_tail(cls)),
        [&]() -> AlVal {
          return xa_cond_is_default_p(al_head(cl0), xa_avl_get("t", al_tail(shads)));
        }
      );
      return xa_o2_sc_eval(
        al_head(cl0),
        shads,
        in_lam,
        al_cons(al_list(int64_t{7}, al_tail(cl0), al_tail(cls), isdef, shads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  }
}

/// Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage.
[[nodiscard]] AlVal xa_o2_sc_case_cls(auto cls, auto acc, auto hasdef, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  if (al_is_null(cls)) {
    const auto res = [&]() -> AlVal {
      if (al_is_null(acc)) {
        return al_cons(int64_t{0}, int64_t{1});
      } else if (al_truthy(hasdef)) {
        return acc;
      } else {
        return xa_o2_sc_br_comb(acc, al_cons(int64_t{0}, int64_t{1}));
      }
    }();
    return xa_o2_sc_cont(res, kstk, slname, sn, in, jn);
  } else {
    const auto cl0 = al_head(cls);
    if (al_is_null(al_is_pair(cl0)) || al_is_null(al_is_pair(al_tail(cl0)))) {
      return nullptr;
    } else {
      const auto nd = al_or(hasdef, [&]() -> AlVal { return xa_case_is_def_head_p(al_head(cl0)); });
      return xa_o2_sc_seq(
        al_tail(cl0),
        al_cons(int64_t{0}, int64_t{1}),
        shads,
        in_lam,
        nullptr,
        nullptr,
        al_cons(al_list(int64_t{10}, acc, al_tail(cls), nd, shads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  }
}

/// Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis.
[[nodiscard]] AlVal xa_o2_sc_letstar(auto acc, auto bnds, auto body, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  if (al_is_null(bnds)) {
    return xa_o2_sc_seq(
      body,
      al_cons(int64_t{0}, int64_t{1}),
      shads,
      in_lam,
      nullptr,
      nullptr,
      al_cons(al_list(int64_t{4}, acc), kstk),
      slname,
      sn,
      in,
      jn
    );
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) ||
      al_is_null(al_is_pair(al_tail(b0))) ||
      al_is_null(al_is_sym(xa_mac_bnd_var(b0)))) {
      return nullptr;
    } else {
      const auto nshads = xa_o2_sc_add_one(al_str(xa_mac_bnd_var(b0)), shads);
      return xa_o2_sc_eval(
        al_nth(int64_t{1}, b0),
        shads,
        in_lam,
        al_cons(al_list(int64_t{11}, acc, al_tail(bnds), body, nshads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  }
}

/// Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
/// `map-get`/`get` key, `slice-eq`).
[[nodiscard]] AlVal xa_o2_sc_consumer_p(auto hn, auto args, auto slname, auto imm_shad, auto op_shad) {
  if ((!(al_is_null(xa_o2_shadowed_p(hn, op_shad)))) ||
    (!(al_is_null(xa_sb_has_p(slname, imm_shad))))) {
    return nullptr;
  } else {
    const auto argc = xa_list_len(args);
    if (al_equal(argc, int64_t{1}) &&
      (al_equal(hn, "slice-to-symbol") ||
        al_equal(hn, "slice-to-string") ||
        al_equal(hn, "sym") ||
        al_equal(hn, "str"))) {
      return xa_o2_is_var_p(al_head(args), slname);
    } else if (al_equal(argc, int64_t{2}) && (al_equal(hn, "map-get") || al_equal(hn, "get"))) {
      return xa_o2_is_var_p(al_nth(int64_t{1}, args), slname);
    } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "slice-eq")) {
      return al_or(
        xa_o2_is_var_p(al_head(args), slname),
        [&]() -> AlVal {
          return xa_o2_is_var_p(al_nth(int64_t{1}, args), slname);
        }
      );
    } else {
      return nullptr;
    }
  }
}

/// Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
/// bounds-check (`mode=2`).
[[nodiscard]] AlVal xa_o2_sc_consumer(auto hn, auto args, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  const auto imm_shad = al_head(shads);
  if (al_truthy(in_lam) || al_truthy(xa_o2_any_shad_p(imm_shad, sn, in, jn))) {
    return nullptr;
  } else if (al_equal(hn, "slice-to-symbol") ||
    al_equal(hn, "slice-to-string") ||
    al_equal(hn, "sym") ||
    al_equal(hn, "str")) {
    return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{2}), kstk, slname, sn, in, jn);
  } else if (al_equal(hn, "map-get") || al_equal(hn, "get")) {
    return xa_o2_sc_eval(
      al_head(args),
      shads,
      in_lam,
      al_cons(al_list(int64_t{12}), kstk),
      slname,
      sn,
      in,
      jn
    );
  } else if (al_truthy(xa_o2_is_var_p(al_head(args), slname))) {
    return xa_o2_sc_eval(
      al_nth(int64_t{1}, args),
      shads,
      in_lam,
      al_cons(al_list(int64_t{12}), kstk),
      slname,
      sn,
      in,
      jn
    );
  } else {
    return xa_o2_sc_eval(
      al_head(args),
      shads,
      in_lam,
      al_cons(al_list(int64_t{12}), kstk),
      slname,
      sn,
      in,
      jn
    );
  }
}

/// Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
/// sunk to <=1 escaping use.
[[nodiscard]] AlVal xa_o2_sc_eval(auto expr, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  const auto imm_shad = al_head(shads);
  const auto op_shad = al_tail(shads);
  if (al_is_sym(expr)) {
    if (al_equal(al_str(expr), slname) && al_is_null(xa_sb_has_p(slname, imm_shad))) {
      if (al_truthy(in_lam) ||
        al_truthy(xa_o2_any_shad_p(imm_shad, sn, in, jn)) ||
        (!(al_is_null(xa_o2_shadowed_p("slice", op_shad))))) {
        return nullptr;
      } else {
        return xa_o2_sc_cont(al_cons(int64_t{1}, int64_t{2}), kstk, slname, sn, in, jn);
      }
    } else {
      return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{1}), kstk, slname, sn, in, jn);
    }
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{1}), kstk, slname, sn, in, jn);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_o2_sc_seq(
        expr,
        al_cons(int64_t{0}, int64_t{1}),
        shads,
        in_lam,
        true,
        nullptr,
        kstk,
        slname,
        sn,
        in,
        jn
      );
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{1}), kstk, slname, sn, in, jn);
      } else if (al_equal(hn, slname) && al_is_null(xa_sb_has_p(slname, imm_shad))) {
        return nullptr;
      } else if (al_truthy(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad))) {
        return xa_o2_sc_consumer(hn, args, shads, in_lam, kstk, slname, sn, in, jn);
      } else {
        return xa_o2_sc_form(hn, args, shads, in_lam, kstk, slname, sn, in, jn);
      }
    }
  }
}

/// Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls.
[[nodiscard]] AlVal xa_o2_sc_form(auto hn, auto args, auto shads, auto in_lam, auto kstk, auto slname, auto sn, auto in, auto jn) {
  const auto imm_shad = al_head(shads);
  const auto op_shad = al_tail(shads);
  if (al_equal(hn, "if")) {
    const auto argc = xa_list_len(args);
    if (al_equal(argc, int64_t{2})) {
      return xa_o2_sc_eval(
        al_head(args),
        shads,
        in_lam,
        al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, args), nullptr, nullptr, shads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(argc, int64_t{3})) {
      return xa_o2_sc_eval(
        al_head(args),
        shads,
        in_lam,
        al_cons(al_list(
          int64_t{1},
          al_nth(int64_t{1}, args),
          al_nth(int64_t{2}, args),
          true,
          shads,
          in_lam
        ), kstk),
        slname,
        sn,
        in,
        jn
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "progn")) {
    return xa_o2_sc_seq(
      args,
      al_cons(int64_t{0}, int64_t{1}),
      shads,
      in_lam,
      nullptr,
      nullptr,
      kstk,
      slname,
      sn,
      in,
      jn
    );
  } else if (al_equal(hn, "and") || al_equal(hn, "or")) {
    if (al_is_null(args)) {
      return xa_o2_sc_cont(al_cons(int64_t{0}, int64_t{1}), kstk, slname, sn, in, jn);
    } else if (al_is_null(al_tail(args))) {
      return xa_o2_sc_eval(al_head(args), shads, in_lam, kstk, slname, sn, in, jn);
    } else {
      return xa_o2_sc_eval(
        al_head(args),
        shads,
        in_lam,
        al_cons(al_list(int64_t{6}, al_cons(al_sym(hn), al_tail(args)), shads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "cond")) {
    return xa_o2_sc_cond(args, shads, in_lam, kstk, slname, sn, in, jn);
  } else if (al_equal(hn, "case")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
      return nullptr;
    } else {
      return xa_o2_sc_eval(
        al_head(args),
        shads,
        in_lam,
        al_cons(al_list(int64_t{9}, al_tail(args), shads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "let")) {
    if (al_is_null(al_is_pair(args)) ||
      al_is_null(al_is_pair(al_tail(args))) ||
      al_is_null(xa_o2_sc_let_bnds_ok_p(al_head(args)))) {
      return nullptr;
    } else {
      const auto bnds = al_head(args);
      const auto nshads = xa_o2_sc_add_list(xa_cap_let_names(bnds, nullptr), shads);
      return xa_o2_sc_seq(
        xa_o2_collect_rhss(bnds, nullptr),
        al_cons(int64_t{0}, int64_t{1}),
        shads,
        in_lam,
        nullptr,
        nullptr,
        al_cons(al_list(int64_t{5}, al_tail(args), nshads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "let*")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
      return nullptr;
    } else {
      return xa_o2_sc_letstar(
        al_cons(int64_t{0}, int64_t{1}),
        al_head(args),
        al_tail(args),
        shads,
        in_lam,
        kstk,
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "mv-let")) {
    if (al_is_null(al_is_pair(args)) ||
      al_is_null(al_is_pair(al_tail(args))) ||
      al_is_null(al_is_pair(al_tail(al_tail(args)))) ||
      al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
      return nullptr;
    } else {
      const auto nshads = xa_o2_sc_add_list(al_head(args), shads);
      return xa_o2_sc_eval(
        al_nth(int64_t{1}, args),
        shads,
        in_lam,
        al_cons(al_list(int64_t{5}, al_tail(al_tail(args)), nshads, in_lam), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
      return nullptr;
    } else {
      const auto nshads = xa_o2_sc_add_list(al_head(args), shads);
      return xa_o2_sc_seq(
        al_tail(args),
        al_cons(int64_t{0}, int64_t{1}),
        nshads,
        true,
        nullptr,
        nullptr,
        al_cons(al_list(int64_t{13}), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "__xa_while") || al_equal(hn, "with-arena")) {
    return nullptr;
  } else if (al_equal(hn, "__xa_uniq")) {
    if (al_is_pair(al_tail(args))) {
      return xa_o2_sc_eval(al_nth(int64_t{1}, args), shads, in_lam, kstk, slname, sn, in, jn);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "catch-return") || al_equal(hn, "return-val")) {
    if (al_is_null(al_is_pair(args))) {
      return nullptr;
    } else {
      return xa_o2_sc_seq(
        al_tail(args),
        al_cons(int64_t{0}, int64_t{1}),
        shads,
        true,
        nullptr,
        nullptr,
        al_cons(al_list(int64_t{14}), kstk),
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "__xa_setq")) {
    if (al_is_null(al_is_pair(args)) ||
      al_is_null(al_is_sym(al_head(args))) ||
      al_is_null(al_is_pair(al_tail(args)))) {
      return nullptr;
    } else if (al_equal(al_str(al_head(args)), slname) && al_is_null(xa_sb_has_p(slname, imm_shad))) {
      return nullptr;
    } else {
      return xa_o2_sc_seq(
        al_tail(args),
        al_cons(int64_t{0}, int64_t{1}),
        shads,
        in_lam,
        true,
        nullptr,
        kstk,
        slname,
        sn,
        in,
        jn
      );
    }
  } else if (al_equal(hn, "values")) {
    return xa_o2_sc_seq(
      args,
      al_cons(int64_t{0}, int64_t{1}),
      shads,
      in_lam,
      true,
      true,
      kstk,
      slname,
      sn,
      in,
      jn
    );
  } else {
    const auto istf = al_and(
      al_is_null(xa_o2_shadowed_p(hn, op_shad)),
      [&]() -> AlVal {
        return xa_o2_trapfree_op_p(hn, xa_list_len(args));
      }
    );
    return xa_o2_sc_seq(
      args,
      al_cons(int64_t{0}, int64_t{1}),
      shads,
      in_lam,
      true,
      istf,
      kstk,
      slname,
      sn,
      in,
      jn
    );
  }
}

/// Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries.
[[nodiscard]] AlVal xa_o2_sc_cont(auto val, auto kstk, auto slname, auto sn, auto in, auto jn) {
  if (al_is_null(val)) {
    return nullptr;
  } else if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto nacc = xa_o2_sc_seq_comb(al_nth(int64_t{1}, fr), val);
      if (al_is_null(nacc)) {
        return nullptr;
      } else {
        const auto todo = al_nth(int64_t{2}, fr);
        if (al_is_null(todo)) {
          const auto res = [&]() -> AlVal {
            if (al_truthy(al_nth(int64_t{5}, fr))) {
              return al_cons(al_head(nacc), [&]() -> AlVal {
                if (al_equal(al_tail(nacc), int64_t{2})) {
                  return int64_t{2};
                } else if (al_equal(al_tail(nacc), int64_t{1}) && al_truthy(al_nth(int64_t{6}, fr))) {
                  return int64_t{1};
                } else {
                  return int64_t{0};
                }
              }());
            } else {
              return nacc;
            }
          }();
          return xa_o2_sc_cont(res, rem, slname, sn, in, jn);
        } else {
          return xa_o2_sc_eval(
            al_head(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr),
            al_cons(al_list(
              int64_t{0},
              nacc,
              al_tail(todo),
              al_nth(int64_t{3}, fr),
              al_nth(int64_t{4}, fr),
              al_nth(int64_t{5}, fr),
              al_nth(int64_t{6}, fr)
            ), rem),
            slname,
            sn,
            in,
            jn
          );
        }
      }
    } else if (al_equal(kind, int64_t{1})) {
      if (al_is_null(al_nth(int64_t{3}, fr))) {
        return xa_o2_sc_eval(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_cons(al_list(int64_t{15}, val), rem),
          slname,
          sn,
          in,
          jn
        );
      } else {
        return xa_o2_sc_eval(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_cons(al_list(
            int64_t{2},
            val,
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr)
          ), rem),
          slname,
          sn,
          in,
          jn
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_o2_sc_eval(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{3}, al_nth(int64_t{1}, fr), val), rem),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_o2_sc_cont(
        xa_o2_sc_seq_comb(al_nth(int64_t{1}, fr), xa_o2_sc_br_comb(al_nth(int64_t{2}, fr), val)),
        rem,
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_o2_sc_cont(xa_o2_sc_seq_comb(al_nth(int64_t{1}, fr), val), rem, slname, sn, in, jn);
    } else if (al_equal(kind, int64_t{5})) {
      return xa_o2_sc_seq(
        al_nth(int64_t{1}, fr),
        al_cons(int64_t{0}, int64_t{1}),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        nullptr,
        nullptr,
        al_cons(al_list(int64_t{4}, val), rem),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_o2_sc_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{15}, val), rem),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{7})) {
      if (al_truthy(al_nth(int64_t{3}, fr))) {
        return xa_o2_sc_seq(
          al_nth(int64_t{1}, fr),
          al_cons(int64_t{0}, int64_t{1}),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          nullptr,
          nullptr,
          al_cons(al_list(int64_t{4}, val), rem),
          slname,
          sn,
          in,
          jn
        );
      } else {
        return xa_o2_sc_seq(
          al_nth(int64_t{1}, fr),
          al_cons(int64_t{0}, int64_t{1}),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          nullptr,
          nullptr,
          al_cons(al_list(
            int64_t{8},
            val,
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr)
          ), rem),
          slname,
          sn,
          in,
          jn
        );
      }
    } else if (al_equal(kind, int64_t{8})) {
      return xa_o2_sc_cond(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{3}, al_nth(int64_t{1}, fr), val), rem),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{9})) {
      return xa_o2_sc_case_cls(
        al_nth(int64_t{1}, fr),
        nullptr,
        nullptr,
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{4}, val), rem),
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{10})) {
      const auto nacc = al_if(al_is_null(al_nth(int64_t{1}, fr)), [&]() { return val; }, [&]() { return xa_o2_sc_br_comb(al_nth(int64_t{1}, fr), val); });
      if (al_is_null(nacc)) {
        return nullptr;
      } else {
        return xa_o2_sc_case_cls(
          al_nth(int64_t{2}, fr),
          nacc,
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          rem,
          slname,
          sn,
          in,
          jn
        );
      }
    } else if (al_equal(kind, int64_t{11})) {
      const auto nacc = xa_o2_sc_seq_comb(al_nth(int64_t{1}, fr), val);
      if (al_is_null(nacc)) {
        return nullptr;
      } else {
        return xa_o2_sc_letstar(
          nacc,
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          rem,
          slname,
          sn,
          in,
          jn
        );
      }
    } else if (al_equal(kind, int64_t{12})) {
      return xa_o2_sc_cont(
        xa_o2_sc_seq_comb(val, al_cons(int64_t{0}, int64_t{2})),
        rem,
        slname,
        sn,
        in,
        jn
      );
    } else if (al_equal(kind, int64_t{13})) {
      return xa_o2_sc_cont(al_cons(al_head(val), int64_t{1}), rem, slname, sn, in, jn);
    } else if (al_equal(kind, int64_t{14})) {
      return xa_o2_sc_cont(al_cons(al_head(val), int64_t{0}), rem, slname, sn, in, jn);
    } else {
      return xa_o2_sc_cont(
        xa_o2_sc_seq_comb(
          al_nth(int64_t{1}, fr),
          xa_o2_sc_br_comb(val, al_cons(int64_t{0}, int64_t{1}))
        ),
        rem,
        slname,
        sn,
        in,
        jn
      );
    }
  }
}

/// Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking.
[[nodiscard]] AlVal xa_o2_srw_list(auto xs, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_is_null(xs)) {
    return xa_o2_srw_cont(nullptr, kstk, slname, s, i, j);
  } else {
    return xa_o2_srw_eval(
      al_head(xs),
      shads,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), shads), kstk),
      slname,
      s,
      i,
      j
    );
  }
}

/// Explicit-stack rewriter substituting slice consumers across `case` clause bodies.
[[nodiscard]] AlVal xa_o2_srw_clauses(auto cls, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_is_null(cls)) {
    return xa_o2_srw_cont(nullptr, kstk, slname, s, i, j);
  } else {
    const auto cl0 = al_head(cls);
    return xa_o2_srw_list(
      al_tail(cl0),
      shads,
      al_cons(al_list(int64_t{4}, nullptr, al_tail(cls), al_head(cl0), shads), kstk),
      slname,
      s,
      i,
      j
    );
  }
}

/// Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body.
[[nodiscard]] AlVal xa_o2_srw_letstar(auto bnds, auto body, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_is_null(bnds)) {
    return xa_o2_srw_list(
      body,
      shads,
      al_cons(al_list(int64_t{1}, al_list(al_sym("let*"), nullptr)), kstk),
      slname,
      s,
      i,
      j
    );
  } else {
    const auto b0 = al_head(bnds);
    return xa_o2_srw_eval(
      al_nth(int64_t{1}, b0),
      shads,
      al_cons(al_list(
        int64_t{2},
        al_sym("let*"),
        nullptr,
        al_tail(bnds),
        body,
        al_head(b0),
        shads,
        true
      ), kstk),
      slname,
      s,
      i,
      j
    );
  }
}

/// Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
/// zero-alloc range ops.
[[nodiscard]] AlVal xa_o2_srw_eval(auto expr, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  const auto imm_shad = al_head(shads);
  const auto op_shad = al_tail(shads);
  if (al_is_sym(expr)) {
    if (al_equal(al_str(expr), slname) && al_is_null(xa_sb_has_p(slname, imm_shad))) {
      return xa_o2_srw_cont(al_list(al_sym("slice"), s, i, j), kstk, slname, s, i, j);
    } else {
      return xa_o2_srw_cont(expr, kstk, slname, s, i, j);
    }
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_o2_srw_cont(expr, kstk, slname, s, i, j);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_o2_srw_list(expr, shads, kstk, slname, s, i, j);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_o2_srw_cont(expr, kstk, slname, s, i, j);
      } else if (al_truthy(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad))) {
        return xa_o2_srw_consumer(hn, args, shads, kstk, slname, s, i, j);
      } else {
        return xa_o2_srw_form(hd, hn, args, shads, kstk, slname, s, i, j);
      }
    }
  }
}

/// Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
/// `__xa_map_get_str_range`, or `__xa_str_range_eq`.
[[nodiscard]] AlVal xa_o2_srw_consumer(auto hn, auto args, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_equal(hn, "slice-to-symbol") || al_equal(hn, "sym")) {
    return xa_o2_srw_cont(al_list(al_sym("__xa_str_range_to_sym"), s, i, j), kstk, slname, s, i, j);
  } else if (al_equal(hn, "slice-to-string") || al_equal(hn, "str")) {
    return xa_o2_srw_cont(al_list(al_sym("__xa_str_range_to_str"), s, i, j), kstk, slname, s, i, j);
  } else if (al_equal(hn, "map-get") || al_equal(hn, "get")) {
    return xa_o2_srw_eval(
      al_head(args),
      shads,
      al_cons(al_list(int64_t{6}, s, i, j), kstk),
      slname,
      s,
      i,
      j
    );
  } else if (al_truthy(xa_o2_is_var_p(al_head(args), slname))) {
    return xa_o2_srw_eval(
      al_nth(int64_t{1}, args),
      shads,
      al_cons(al_list(int64_t{7}, s, i, j), kstk),
      slname,
      s,
      i,
      j
    );
  } else {
    return xa_o2_srw_eval(
      al_head(args),
      shads,
      al_cons(al_list(int64_t{7}, s, i, j), kstk),
      slname,
      s,
      i,
      j
    );
  }
}

/// Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
/// `mv-let`, and `lambda`.
[[nodiscard]] AlVal xa_o2_srw_form(auto hd, auto hn, auto args, auto shads, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_equal(hn, "let")) {
    const auto bnds = al_head(args);
    if (al_is_null(bnds)) {
      return xa_o2_srw_list(
        al_tail(args),
        shads,
        al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk),
        slname,
        s,
        i,
        j
      );
    } else {
      const auto b0 = al_head(bnds);
      return xa_o2_srw_eval(
        al_nth(int64_t{1}, b0),
        shads,
        al_cons(al_list(
          int64_t{2},
          hd,
          nullptr,
          al_tail(bnds),
          al_tail(args),
          al_head(b0),
          shads,
          nullptr
        ), kstk),
        slname,
        s,
        i,
        j
      );
    }
  } else if (al_equal(hn, "let*")) {
    return xa_o2_srw_letstar(al_head(args), al_tail(args), shads, kstk, slname, s, i, j);
  } else if (al_equal(hn, "cond")) {
    if (al_is_null(args)) {
      return xa_o2_srw_cont(al_list(hd), kstk, slname, s, i, j);
    } else {
      return xa_o2_srw_list(
        al_head(args),
        shads,
        al_cons(al_list(int64_t{3}, nullptr, al_tail(args), shads), al_cons(al_list(int64_t{1}, al_list(hd)), kstk)),
        slname,
        s,
        i,
        j
      );
    }
  } else if (al_equal(hn, "case")) {
    return xa_o2_srw_eval(
      al_head(args),
      shads,
      al_cons(al_list(int64_t{5}, hd, al_tail(args), shads), kstk),
      slname,
      s,
      i,
      j
    );
  } else if (al_equal(hn, "mv-let")) {
    const auto vars = al_head(args);
    const auto nshads = xa_o2_sc_add_list(vars, shads);
    return xa_o2_srw_eval(
      al_nth(int64_t{1}, args),
      shads,
      al_cons(al_list(int64_t{8}, vars, al_tail(al_tail(args)), nshads), kstk),
      slname,
      s,
      i,
      j
    );
  } else if (al_equal(hn, "lambda")) {
    const auto nshads = xa_o2_sc_add_list(al_head(args), shads);
    return xa_o2_srw_list(
      al_tail(args),
      nshads,
      al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
      slname,
      s,
      i,
      j
    );
  } else if (al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq")) {
    return xa_o2_srw_list(
      al_tail(args),
      shads,
      al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
      slname,
      s,
      i,
      j
    );
  } else {
    return xa_o2_srw_list(
      args,
      shads,
      al_cons(al_list(int64_t{1}, al_list(hd)), kstk),
      slname,
      s,
      i,
      j
    );
  }
}

/// Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
/// `map-get`/`slice-eq` calls.
[[nodiscard]] AlVal xa_o2_srw_cont(auto val, auto kstk, auto slname, auto s, auto i, auto j) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_srw_cont(al_reverse(ndone), rem, slname, s, i, j);
      } else {
        return xa_o2_srw_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          slname,
          s,
          i,
          j
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_o2_srw_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem, slname, s, i, j);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto vsym = al_nth(int64_t{5}, fr);
      const auto ndone = al_cons(al_list(vsym, val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto cshads = al_nth(int64_t{6}, fr);
      const auto isstar = al_nth(int64_t{7}, fr);
      const auto bname = al_str(xa_mac_bnd_var(al_list(vsym, nullptr)));
      const auto nshads = al_if(al_truthy(isstar), [&]() { return xa_o2_sc_add_one(bname, cshads); }, [&]() { return cshads; });
      if (al_is_null(btodo)) {
        const auto rbnds = al_reverse(ndone);
        const auto fshads = al_if(al_truthy(isstar), [&]() { return nshads; }, [&]() { return xa_o2_sc_add_list(xa_cap_let_names(rbnds, nullptr), cshads); });
        return xa_o2_srw_list(
          body,
          fshads,
          al_cons(al_list(int64_t{1}, al_list(hd, rbnds)), rem),
          slname,
          s,
          i,
          j
        );
      } else {
        const auto bn = al_head(btodo);
        return xa_o2_srw_eval(
          al_nth(int64_t{1}, bn),
          nshads,
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, al_head(bn), nshads, isstar), rem),
          slname,
          s,
          i,
          j
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_srw_cont(al_reverse(ndone), rem, slname, s, i, j);
      } else {
        return xa_o2_srw_list(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          slname,
          s,
          i,
          j
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_srw_cont(al_reverse(ndone), rem, slname, s, i, j);
      } else {
        const auto nxt = al_head(todo);
        return xa_o2_srw_list(
          al_tail(nxt),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{4}, ndone, al_tail(todo), al_head(nxt), al_nth(int64_t{4}, fr)), rem),
          slname,
          s,
          i,
          j
        );
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_o2_srw_clauses(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem),
        slname,
        s,
        i,
        j
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_o2_srw_cont(
        al_list(
          al_sym("__xa_map_get_str_range"),
          val,
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr)
        ),
        rem,
        slname,
        s,
        i,
        j
      );
    } else if (al_equal(kind, int64_t{7})) {
      return xa_o2_srw_cont(
        al_list(
          al_sym("__xa_str_range_eq"),
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          val
        ),
        rem,
        slname,
        s,
        i,
        j
      );
    } else {
      return xa_o2_srw_list(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_sym("mv-let"), al_nth(int64_t{1}, fr), val)), rem),
        slname,
        s,
        i,
        j
      );
    }
  }
}

/// Tests whether an AST expression is statically falsy (`nil` or `'nil`).
[[nodiscard]] AlVal xa_o2_is_false_lit_p(auto x) {
  if (al_is_null(x)) {
    return true;
  } else {
    return (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      al_equal(al_str(al_head(x)), "quote") &&
      al_is_null(al_nth(int64_t{1}, x)));
  }
}

/// Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`).
[[nodiscard]] AlVal xa_o2_pure_atom_p(auto e) {
  return (al_is_null(e) ||
    al_is_int(e) ||
    al_is_str(e) ||
    al_is_sym(e) ||
    (al_is_pair(e) &&
      al_is_sym(al_head(e)) &&
      (al_equal(al_str(al_head(e)), "quote") || al_equal(al_str(al_head(e)), "__xa_vec_lit"))));
}

/// Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps.
[[nodiscard]] AlVal xa_o2_pure_atom_lex_p(auto e, auto lex) {
  if (al_is_sym(e)) {
    const auto nm = al_str(e);
    return (al_equal(nm, "t") || (!(al_is_null(xa_sb_has_p(nm, lex)))));
  } else {
    return xa_o2_pure_atom_p(e);
  }
}

/// Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`.
[[nodiscard]] AlVal xa_o2_all_pure_lex_p(auto xs, auto lex) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_o2_pure_atom_lex_p(al_head(xs), lex))) {
    return xa_o2_all_pure_lex_p(al_tail(xs), lex);
  } else {
    return nullptr;
  }
}

/// Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range.
[[nodiscard]] AlVal xa_o2_fixnum_lit_p(auto x) {
  return al_and(al_is_int(x), [&]() -> AlVal { return xa_fixnum_fits(x); });
}

/// Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion.
[[nodiscard]] AlVal xa_o2_not_call_arg(auto c, auto shad) {
  if (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    al_is_pair(al_tail(c)) &&
    al_is_null(al_tail(al_tail(c)))) {
    const auto hn = al_str(al_head(c));
    if ((al_equal(hn, "not") || al_equal(hn, "null")) && al_is_null(xa_o2_shadowed_p(hn, shad))) {
      return al_tail(c);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote).
[[nodiscard]] AlVal xa_o2_is_true_lit_p(auto x, auto shad) {
  if ((al_is_null(xa_sb_has_p("t", shad)) && al_eq(x, true)) || al_is_int(x) || al_is_str(x)) {
    return true;
  } else {
    return (al_is_pair(x) &&
      al_is_sym(al_head(x)) &&
      (al_equal(al_str(al_head(x)), "__xa_vec_lit") ||
        (al_equal(al_str(al_head(x)), "quote") && (!(al_is_null(al_nth(int64_t{1}, x)))))));
  }
}

/// Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
/// swapping branches.
[[nodiscard]] AlVal xa_o2_simplify_if(auto hd, auto args, auto argc, auto shad) {
  if (al_equal(argc, int64_t{2})) {
    const auto tst = al_head(args);
    const auto thn = al_nth(int64_t{1}, args);
    if (al_truthy(xa_o2_is_true_lit_p(tst, shad))) {
      return thn;
    } else if (al_truthy(xa_o2_is_false_lit_p(tst))) {
      return nullptr;
    } else {
      const auto na = xa_o2_not_call_arg(tst, shad);
      if (al_is_null(na)) {
        return al_cons(hd, args);
      } else {
        const auto x = al_head(na);
        if (al_truthy(xa_o2_is_true_lit_p(x, shad))) {
          return nullptr;
        } else if (al_truthy(xa_o2_is_false_lit_p(x))) {
          return thn;
        } else {
          return al_list(al_sym("if"), x, nullptr, thn);
        }
      }
    }
  } else if (al_equal(argc, int64_t{3})) {
    const auto tst = al_head(args);
    const auto thn = al_nth(int64_t{1}, args);
    const auto els = al_nth(int64_t{2}, args);
    if (al_truthy(xa_o2_is_true_lit_p(tst, shad))) {
      return thn;
    } else if (al_truthy(xa_o2_is_false_lit_p(tst))) {
      return els;
    } else {
      const auto na = xa_o2_not_call_arg(tst, shad);
      if (al_is_null(na)) {
        return al_cons(hd, args);
      } else {
        const auto x = al_head(na);
        if (al_truthy(xa_o2_is_true_lit_p(x, shad))) {
          return els;
        } else if (al_truthy(xa_o2_is_false_lit_p(x))) {
          return thn;
        } else {
          return al_list(al_sym("if"), x, els, thn);
        }
      }
    }
  } else {
    return al_cons(hd, args);
  }
}

/// Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts.
[[nodiscard]] AlVal xa_o2_simplify_fx2(auto hd, auto hn, auto a, auto b, [[maybe_unused]] auto shad) {
  if (al_equal(hn, "fx+") || al_equal(hn, "fx-") || al_equal(hn, "fx*")) {
    if (al_truthy(xa_o2_fixnum_lit_p(a)) && al_truthy(xa_o2_fixnum_lit_p(b))) {
      const auto r = [&]() -> AlVal {
        if (al_equal(hn, "fx+")) {
          return (a + b);
        } else if (al_equal(hn, "fx-")) {
          return (a - b);
        } else {
          return (a * b);
        }
      }();
      if (al_truthy(xa_fixnum_fits(r))) {
        return r;
      } else {
        return al_list(hd, a, b);
      }
    } else {
      return al_list(hd, a, b);
    }
  } else if (al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx=")) {
    if (al_truthy(xa_o2_fixnum_lit_p(a)) && al_truthy(xa_o2_fixnum_lit_p(b))) {
      if (al_equal(hn, "fx<")) {
        if (a < b) {
          return al_list(al_sym("quote"), true);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx>")) {
        if (a > b) {
          return al_list(al_sym("quote"), true);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx<=")) {
        if (a <= b) {
          return al_list(al_sym("quote"), true);
        } else {
          return nullptr;
        }
      } else if (al_equal(hn, "fx>=")) {
        if (a >= b) {
          return al_list(al_sym("quote"), true);
        } else {
          return nullptr;
        }
      } else if (a == b) {
        return al_list(al_sym("quote"), true);
      } else {
        return nullptr;
      }
    } else {
      return al_list(hd, a, b);
    }
  } else if (al_equal(hn, "fxand") || al_equal(hn, "fxor") || al_equal(hn, "fxxor")) {
    if (al_truthy(xa_o2_fixnum_lit_p(a)) && al_truthy(xa_o2_fixnum_lit_p(b))) {
      const auto r = [&]() -> AlVal {
        if (al_equal(hn, "fxand")) {
          return (a & b);
        } else if (al_equal(hn, "fxor")) {
          return (a | b);
        } else {
          return (a ^ b);
        }
      }();
      if (al_truthy(xa_fixnum_fits(r))) {
        return r;
      } else {
        return al_list(hd, a, b);
      }
    } else {
      return al_list(hd, a, b);
    }
  } else if (al_equal(hn, "fxshl") || al_equal(hn, "fxshr")) {
    if (al_truthy(xa_o2_fixnum_lit_p(a)) &&
      al_truthy(xa_o2_fixnum_lit_p(b)) &&
      (b >= int64_t{0}) &&
      (b <= int64_t{60})) {
      if (al_equal(hn, "fxshl")) {
        const auto r = al_shl(a, b);
        if (al_truthy(xa_fixnum_fits(r)) && al_equal(al_shr(r, b), a)) {
          return r;
        } else {
          return al_list(hd, a, b);
        }
      } else {
        const auto r = al_shr(a, b);
        if (al_truthy(xa_fixnum_fits(r))) {
          return r;
        } else {
          return al_list(hd, a, b);
        }
      }
    } else {
      return al_list(hd, a, b);
    }
  } else {
    return al_list(hd, a, b);
  }
}

/// Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
/// constructors, and `vec-len`/`len` when discarded args are pure.
[[nodiscard]] AlVal xa_o2_simplify_sra(auto hd, auto hn, auto args, auto argc, auto shad) {
  if (al_equal(argc, int64_t{1}) && (al_equal(hn, "car") || al_equal(hn, "cdr"))) {
    const auto inner = al_head(args);
    if (al_is_pair(inner) &&
      al_is_sym(al_head(inner)) &&
      al_is_null(xa_o2_shadowed_p(al_str(al_head(inner)), shad)) &&
      al_equal(al_str(al_head(inner)), "cons") &&
      al_equal(xa_list_len(al_tail(inner)), int64_t{2})) {
      const auto a = al_nth(int64_t{1}, inner);
      const auto b = al_nth(int64_t{2}, inner);
      if (al_equal(hn, "car")) {
        if (al_truthy(xa_o2_pure_atom_lex_p(b, shad))) {
          return a;
        } else {
          return al_cons(hd, args);
        }
      } else if (al_truthy(xa_o2_pure_atom_lex_p(a, shad))) {
        return b;
      } else {
        return al_cons(hd, args);
      }
    } else {
      return al_cons(hd, args);
    }
  } else if (al_equal(argc, int64_t{2}) &&
    (al_equal(hn, "vec-ref") ||
      al_equal(hn, "at") ||
      al_equal(hn, "__xa_raw_f64_ref") ||
      al_equal(hn, "__xa_raw_i64_ref"))) {
    const auto varg = al_head(args);
    const auto idx = al_nth(int64_t{1}, args);
    if (al_is_pair(varg) &&
      al_is_sym(al_head(varg)) &&
      al_is_null(xa_o2_shadowed_p(al_str(al_head(varg)), shad)) &&
      al_truthy([&]() -> AlVal {
        if (al_equal(hn, "__xa_raw_f64_ref")) {
          return al_equal(al_str(al_head(varg)), "__xa_raw_f64_struct");
        } else if (al_equal(hn, "__xa_raw_i64_ref")) {
          return al_equal(al_str(al_head(varg)), "__xa_raw_i64_struct");
        } else {
          return al_equal(al_str(al_head(varg)), "vec");
        }
      }())) {
      const auto vargs = al_tail(varg);
      const auto minidx = ((al_equal(hn, "__xa_raw_f64_ref") || al_equal(hn, "__xa_raw_i64_ref")) ? int64_t{1} : int64_t{0});
      if (al_is_int(idx) &&
        (idx >= minidx) &&
        (idx < xa_list_len(vargs)) &&
        al_truthy(xa_o2_all_pure_lex_p(vargs, shad))) {
        return al_nth(idx, vargs);
      } else {
        return al_cons(hd, args);
      }
    } else {
      return al_cons(hd, args);
    }
  } else if (al_equal(argc, int64_t{1}) && (al_equal(hn, "vec-len") || al_equal(hn, "len"))) {
    const auto varg = al_head(args);
    if (al_is_pair(varg) &&
      al_is_sym(al_head(varg)) &&
      al_is_null(xa_o2_shadowed_p(al_str(al_head(varg)), shad)) &&
      (al_equal(al_str(al_head(varg)), "vec") ||
        al_equal(al_str(al_head(varg)), "__xa_raw_f64_struct") ||
        al_equal(al_str(al_head(varg)), "__xa_raw_i64_struct"))) {
      const auto vargs = al_tail(varg);
      if (al_truthy(xa_o2_all_pure_lex_p(vargs, shad))) {
        return xa_list_len(vargs);
      } else {
        return al_cons(hd, args);
      }
    } else {
      return al_cons(hd, args);
    }
  } else {
    return al_cons(hd, args);
  }
}

/// Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`).
[[nodiscard]] AlVal xa_o2_const_atom_p(auto e) {
  return (al_is_null(e) ||
    al_is_int(e) ||
    al_is_str(e) ||
    (al_is_pair(e) &&
      al_is_sym(al_head(e)) &&
      (al_equal(al_str(al_head(e)), "quote") || al_equal(al_str(al_head(e)), "__xa_vec_lit"))));
}

/// Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`).
[[nodiscard]] AlVal xa_o2_shadowed_p(auto hn, auto shad) {
  return ((!(al_is_null(xa_sb_has_p(hn, shad)))) ||
    (!(al_is_null(xa_sb_has_p(al_cat(" b:", hn), shad)))));
}

/// Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
/// named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
/// -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
/// Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
/// `xa-builtin-info`.
[[nodiscard]] AlVal xa_o2_bshad_put(auto nm, auto acc) {
  if (al_is_null(xa_builtin_info(nm))) {
    return acc;
  } else {
    return xa_avl_put(al_cat(" b:", nm), true, acc);
  }
}

/// Records any parameter or binder names that shadow builtins into the `" b:"` shadow set.
[[nodiscard]] AlVal xa_o2_bshad_names(auto nms, auto acc) {
  if (al_is_null(nms)) {
    return acc;
  } else {
    const auto p = al_head(nms);
    return xa_o2_bshad_names(
      al_tail(nms),
      xa_o2_bshad_put(
        al_str(al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; })),
        acc
      )
    );
  }
}

/// Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set.
[[nodiscard]] AlVal xa_o2_bshad_bnds(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return acc;
  } else {
    return xa_o2_bshad_bnds(
      al_tail(bnds),
      xa_o2_bshad_put(al_str(xa_mac_bnd_var(al_head(bnds))), acc)
    );
  }
}

/// Records all top-level user function names that shadow builtins into the `" b:"` shadow set.
[[nodiscard]] AlVal xa_o2_bshad_fns(auto fnames, auto acc) {
  if (al_is_null(fnames)) {
    return acc;
  } else {
    return xa_o2_bshad_fns(al_tail(fnames), xa_o2_bshad_put(al_str(al_head(fnames)), acc));
  }
}

/// Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene).
[[nodiscard]] AlVal xa_o2_bshad_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(expr))) {
      return xa_o2_bshad_loop(rem, acc);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_bshad_loop(xa_rev_prepend(expr, rem), acc);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_o2_bshad_loop(rem, acc);
        } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
          return xa_o2_bshad_loop(
            xa_rev_prepend(al_tail(args), xa_push_mc_rhss(al_head(args), rem)),
            xa_o2_bshad_bnds(al_head(args), acc)
          );
        } else if (al_equal(hn, "mv-let")) {
          return xa_o2_bshad_loop(
            al_cons(al_nth(int64_t{1}, args), xa_rev_prepend(al_tail(al_tail(args)), rem)),
            xa_o2_bshad_names(al_head(args), acc)
          );
        } else if (al_equal(hn, "lambda")) {
          return xa_o2_bshad_loop(
            xa_rev_prepend(al_tail(args), rem),
            xa_o2_bshad_names(al_head(args), acc)
          );
        } else if (al_equal(hn, "cond")) {
          return xa_o2_bshad_loop(xa_leaf_cond_push(args, rem), acc);
        } else if (al_equal(hn, "case")) {
          return xa_o2_bshad_loop(al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)), acc);
        } else {
          return xa_o2_bshad_loop(xa_rev_prepend(args, rem), acc);
        }
      }
    }
  }
}

/// Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed.
[[nodiscard]] AlVal xa_o2_slice_call_sh(auto expr, auto hn, auto shad) {
  if (al_truthy(xa_o2_shadowed_p(hn, shad)) || al_truthy(xa_o2_shadowed_p("slice", shad))) {
    return nullptr;
  } else {
    return xa_o2_slice_call_p(expr);
  }
}

/// Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
/// `__xa_map_get_str_range` ops.
[[nodiscard]] AlVal xa_o2_simplify_slice_call(auto hd, auto hn, auto args, auto argc, auto shad) {
  if (al_equal(argc, int64_t{1}) && (al_equal(hn, "slice-to-symbol") || al_equal(hn, "sym"))) {
    const auto sl = xa_o2_slice_call_sh(al_head(args), hn, shad);
    if (al_is_null(sl)) {
      return al_cons(hd, args);
    } else {
      return al_cons(al_sym("__xa_str_range_to_sym"), sl);
    }
  } else if (al_equal(argc, int64_t{1}) && (al_equal(hn, "slice-to-string") || al_equal(hn, "str"))) {
    const auto sl = xa_o2_slice_call_sh(al_head(args), hn, shad);
    if (al_is_null(sl)) {
      return al_cons(hd, args);
    } else {
      return al_cons(al_sym("__xa_str_range_to_str"), sl);
    }
  } else if (al_equal(argc, int64_t{2}) && (al_equal(hn, "map-get") || al_equal(hn, "get"))) {
    const auto sl = xa_o2_slice_call_sh(al_nth(int64_t{1}, args), hn, shad);
    if (al_is_null(sl)) {
      return al_cons(hd, args);
    } else {
      return al_cons(al_sym("__xa_map_get_str_range"), al_cons(al_head(args), sl));
    }
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "slice-eq")) {
    const auto sl1 = xa_o2_slice_call_sh(al_head(args), hn, shad);
    if (al_is_null(al_is_null(sl1)) &&
      al_truthy(xa_o2_trapfree_pure_p(al_nth(int64_t{1}, args), shad))) {
      return xa_append_fast(
        al_cons(al_sym("__xa_str_range_eq"), sl1),
        al_list(al_nth(int64_t{1}, args))
      );
    } else {
      const auto sl2 = xa_o2_slice_call_sh(al_nth(int64_t{1}, args), hn, shad);
      if (al_is_null(al_is_null(sl2)) && al_truthy(xa_o2_const_atom_p(al_head(args)))) {
        return xa_append_fast(al_cons(al_sym("__xa_str_range_eq"), sl2), al_list(al_head(args)));
      } else {
        return al_cons(hd, args);
      }
    }
  } else {
    return al_cons(hd, args);
  }
}

/// Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise.
[[nodiscard]] AlVal xa_o2_eq_sym_q(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_str(al_head(e)), "quote") &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))) &&
    al_is_sym(al_nth(int64_t{1}, e))) {
    return al_nth(int64_t{1}, e);
  } else {
    return nullptr;
  }
}

/// Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
/// a tagged key.
[[nodiscard]] AlVal xa_o2_const_eq_key(auto e, auto shad) {
  if (al_is_null(e)) {
    return al_cons(nullptr, int64_t{0});
  } else if (al_eq(e, true) && al_is_null(xa_sb_has_p("t", shad))) {
    return al_cons(al_sym("sym"), "t");
  } else if (al_is_int(e) && al_truthy(xa_fixnum_fits(e))) {
    return al_cons(al_sym("fix"), e);
  } else if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_str(al_head(e)), "quote") &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e)))) {
    const auto qv = al_nth(int64_t{1}, e);
    if (al_is_null(qv)) {
      return al_cons(nullptr, int64_t{0});
    } else if (al_is_sym(qv)) {
      return al_cons(al_sym("sym"), al_string_downcase(al_str(qv)));
    } else if (al_is_int(qv) && al_truthy(xa_fixnum_fits(qv))) {
      return al_cons(al_sym("fix"), qv);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys.
[[nodiscard]] AlVal xa_o2_simplify_eq(auto hd, auto args, auto argc, auto shad) {
  if (!(al_equal(argc, int64_t{2}))) {
    return al_cons(hd, args);
  } else {
    const auto k1 = xa_o2_const_eq_key(al_head(args), shad);
    if (al_is_null(k1)) {
      return al_cons(hd, args);
    } else {
      const auto k2 = xa_o2_const_eq_key(al_nth(int64_t{1}, args), shad);
      if (al_is_null(k2)) {
        return al_cons(hd, args);
      } else if (al_equal(k1, k2)) {
        return al_list(al_sym("quote"), true);
      } else {
        return nullptr;
      }
    }
  }
}

/// Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`.
[[nodiscard]] AlVal xa_o2_simplify_and_loop(auto xs, auto acc, auto shad) {
  if (al_is_null(xs)) {
    return al_list(al_sym("quote"), true);
  } else {
    const auto x = al_head(xs);
    if (al_is_null(al_tail(xs))) {
      if (al_is_null(acc)) {
        return x;
      } else {
        return al_cons(al_sym("and"), al_reverse(al_cons(x, acc)));
      }
    } else if (al_truthy(xa_o2_is_true_lit_p(x, shad))) {
      return xa_o2_simplify_and_loop(al_tail(xs), acc, shad);
    } else if (al_truthy(xa_o2_is_false_lit_p(x))) {
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        return al_cons(al_sym("and"), al_reverse(al_cons(nullptr, acc)));
      }
    } else {
      return xa_o2_simplify_and_loop(al_tail(xs), al_cons(x, acc), shad);
    }
  }
}

/// Bottom-up `-O2` short-circuit simplifier for `(and ...)`.
[[nodiscard]] AlVal xa_o2_simplify_and(auto args, auto shad) {
  return xa_o2_simplify_and_loop(args, nullptr, shad);
}

/// Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal.
[[nodiscard]] AlVal xa_o2_simplify_or_loop(auto xs, auto acc, auto shad) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    if (al_is_null(al_tail(xs))) {
      if (al_is_null(acc)) {
        return x;
      } else {
        return al_cons(al_sym("or"), al_reverse(al_cons(x, acc)));
      }
    } else if (al_truthy(xa_o2_is_false_lit_p(x))) {
      return xa_o2_simplify_or_loop(al_tail(xs), acc, shad);
    } else if (al_truthy(xa_o2_is_true_lit_p(x, shad))) {
      if (al_is_null(acc)) {
        return x;
      } else {
        return al_cons(al_sym("or"), al_reverse(al_cons(x, acc)));
      }
    } else {
      return xa_o2_simplify_or_loop(al_tail(xs), al_cons(x, acc), shad);
    }
  }
}

/// Bottom-up `-O2` short-circuit simplifier for `(or ...)`.
[[nodiscard]] AlVal xa_o2_simplify_or(auto args, auto shad) {
  return xa_o2_simplify_or_loop(args, nullptr, shad);
}

/// Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`.
[[nodiscard]] AlVal xa_o2_case_datum_key(auto d) {
  if (al_is_null(d)) {
    return al_cons(nullptr, int64_t{0});
  } else if (al_is_int(d) && al_truthy(xa_fixnum_fits(d))) {
    return al_cons(al_sym("fix"), d);
  } else if (al_is_sym(d)) {
    return al_cons(al_sym("sym"), al_string_downcase(al_str(d)));
  } else {
    return nullptr;
  }
}

/// Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys).
[[nodiscard]] AlVal xa_o2_case_datums_match(auto k, auto ds) {
  if (al_is_null(ds)) {
    return al_cons(true, nullptr);
  } else {
    const auto dk = xa_o2_case_datum_key(al_head(ds));
    if (al_is_null(dk)) {
      return nullptr;
    } else if (al_equal(k, dk)) {
      return al_cons(true, true);
    } else {
      return xa_o2_case_datums_match(k, al_tail(ds));
    }
  }
}

/// Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default.
[[nodiscard]] AlVal xa_o2_case_find_loop(auto k, auto cls) {
  if (al_is_null(cls)) {
    return al_cons(true, al_list(nullptr));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto hd = al_head(cl);
      const auto body = al_tail(cl);
      if (al_is_sym(hd) && (al_equal(al_str(hd), "else") || al_equal(al_str(hd), "t"))) {
        return al_cons(true, body);
      } else {
        const auto ds = [&]() -> AlVal {
          if (al_is_null(hd)) {
            return nullptr;
          } else if (al_is_pair(hd)) {
            return hd;
          } else {
            return al_list(hd);
          }
        }();
        const auto mr = xa_o2_case_datums_match(k, ds);
        if (al_is_null(mr)) {
          return nullptr;
        } else if (al_truthy(al_tail(mr))) {
          return al_cons(true, body);
        } else {
          return xa_o2_case_find_loop(k, al_tail(cls));
        }
      }
    }
  }
}

/// Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
/// are analyzable.
[[nodiscard]] AlVal xa_o2_simplify_case(auto hd, auto keye, auto cls, auto shad) {
  if (al_is_null(cls) || (!(al_is_null(xa_o2_shadowed_p("case", shad))))) {
    return al_cons(hd, al_cons(keye, cls));
  } else {
    const auto k = xa_o2_const_eq_key(keye, shad);
    if (al_is_null(k)) {
      return al_cons(hd, al_cons(keye, cls));
    } else {
      const auto hit = xa_o2_case_find_loop(k, cls);
      if (al_is_null(hit)) {
        return al_cons(hd, al_cons(keye, cls));
      } else {
        return xa_mac_mk_progn(al_tail(hit));
      }
    }
  }
}

/// Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed.
[[nodiscard]] AlVal xa_o2_simplify_call(auto hd, auto args, auto shad) {
  const auto hn = al_str(hd);
  if (al_is_null(al_equal(hn, "if")) &&
    al_is_null(al_equal(hn, "and")) &&
    al_is_null(al_equal(hn, "or")) &&
    al_truthy(xa_o2_shadowed_p(hn, shad))) {
    return al_cons(hd, args);
  } else {
    return xa_o2_simplify_call_core(hd, args, shad);
  }
}

/// Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion.
[[nodiscard]] AlVal xa_o2_simplify_call_core(auto hd, auto args, auto shad) {
  const auto hn = al_str(hd);
  const auto argc = xa_list_len(args);
  if (al_equal(hn, "if")) {
    return xa_o2_simplify_if(hd, args, argc, shad);
  } else if (al_equal(hn, "and")) {
    return xa_o2_simplify_and(args, shad);
  } else if (al_equal(hn, "or")) {
    return xa_o2_simplify_or(args, shad);
  } else if (al_truthy(xa_avl_get(hn, shad))) {
    return al_cons(hd, args);
  } else if (al_equal(hn, "eq")) {
    return xa_o2_simplify_eq(hd, args, argc, shad);
  } else if (al_equal(argc, int64_t{2}) &&
    (al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "fxand") ||
      al_equal(hn, "fxor") ||
      al_equal(hn, "fxxor") ||
      al_equal(hn, "fxshl") ||
      al_equal(hn, "fxshr"))) {
    return xa_o2_simplify_fx2(hd, hn, al_head(args), al_nth(int64_t{1}, args), shad);
  } else if (al_equal(hn, "car") ||
    al_equal(hn, "cdr") ||
    al_equal(hn, "vec-ref") ||
    al_equal(hn, "at") ||
    al_equal(hn, "vec-len") ||
    al_equal(hn, "len") ||
    al_equal(hn, "__xa_raw_f64_ref") ||
    al_equal(hn, "__xa_raw_i64_ref")) {
    return xa_o2_simplify_sra(hd, hn, args, argc, shad);
  } else {
    return xa_o2_simplify_slice_call(hd, hn, args, argc, shad);
  }
}

/// Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`.
[[nodiscard]] AlVal xa_o2_simplify_mvlet(auto vars, auto prod, auto body) {
  if (al_is_pair(prod) && al_is_sym(al_head(prod)) && al_equal(al_str(al_head(prod)), "values")) {
    if (al_equal(xa_list_len(vars), xa_list_len(al_tail(prod)))) {
      return al_cons(al_sym("let"), al_cons(xa_air_l_ap_binds(vars, al_tail(prod), nullptr), body));
    } else {
      return al_cons(al_sym("mv-let"), al_cons(vars, al_cons(prod, body)));
    }
  } else {
    return al_cons(al_sym("mv-let"), al_cons(vars, al_cons(prod, body)));
  }
}

/// Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
/// duplicate-binder hazards).
[[nodiscard]] AlVal xa_o2_let_other_binds_p(auto bnds, auto idx, auto cur, auto nm) {
  if (al_is_null(nm)) {
    return nullptr;
  } else if (al_is_null(bnds)) {
    return nullptr;
  } else if (al_equal(cur, idx)) {
    return xa_o2_let_other_binds_p(al_tail(bnds), idx, (cur + int64_t{1}), nm);
  } else if (al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), nm)) {
    return true;
  } else {
    return xa_o2_let_other_binds_p(al_tail(bnds), idx, (cur + int64_t{1}), nm);
  }
}

/// Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
/// regardless of operand values.
[[nodiscard]] AlVal xa_o2_trapfree_op_p(auto hn, auto argc) {
  if (al_truthy(xa_str_in(hn, "list", "vec"))) {
    return true;
  } else if (al_equal(argc, int64_t{1})) {
    return xa_str_in(
      hn,
      "null",
      "not",
      "pairp",
      "symbolp",
      "stringp",
      "numberp",
      "vecp",
      "__xa_plain_vec_p",
      "mapp",
      "f64p",
      "slicep",
      "pidp",
      "futurep"
    );
  } else if (al_equal(argc, int64_t{3})) {
    return xa_str_in(hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p");
  } else {
    return al_and(al_equal(argc, int64_t{2}), [&]() -> AlVal { return xa_str_in(hn, "cons", "eq"); });
  }
}

/// Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms.
[[nodiscard]] AlVal xa_o2_trapfree_pure_p(auto expr, auto lex) {
  if (al_truthy(xa_o2_pure_atom_lex_p(expr, lex))) {
    return true;
  } else if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    return al_and(
      al_is_null(xa_o2_shadowed_p(hn, lex)),
      [&]() -> AlVal {
        return al_and(
          xa_o2_trapfree_op_p(hn, xa_list_len(args)),
          [&]() -> AlVal {
            return xa_o2_all_pure_lex_p(args, lex);
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn).
[[nodiscard]] AlVal xa_o2_funs_pure_raw_p(auto fname, auto funs, auto fncaps, auto globs, auto tfn) {
  if (al_is_null(fname) || al_equal(al_len(fname), int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xa_trace_matches_p(tfn, fname))) {
    return nullptr;
  } else {
    const auto frec = xa_sb_get_val(fname, funs);
    if (al_is_null(frec)) {
      return nullptr;
    } else if ((al_head(frec) <= int64_t{0}) || al_is_null(al_nth(int64_t{3}, frec))) {
      return nullptr;
    } else {
      const auto chit = xa_sb_get(fname, fncaps);
      const auto cspec = al_if((al_is_null(chit) || al_is_null(al_tail(chit))), [&]() { return nullptr; }, [&]() { return al_tail(chit); });
      const auto dcaps = al_if(al_is_null(cspec), [&]() { return nullptr; }, [&]() { return al_head(cspec); });
      if (!al_is_null(dcaps)) {
        return nullptr;
      } else {
        const auto xhit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_cat(" ?xf ", al_string_downcase(fname)), globs); });
        if (al_is_null(xhit)) {
          return true;
        } else {
          return (al_is_int(al_tail(xhit)) && al_equal(al_tail(xhit), int64_t{0}));
        }
      }
    }
  }
}

/// Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap.
[[nodiscard]] AlVal xa_o2_tf_typ_match_p(auto arg, auto atyp, auto pt, auto stypes) {
  if (al_is_null(pt) || al_equal(pt, int64_t{0}) || al_equal(pt, "bool")) {
    return true;
  } else if (al_equal(atyp, pt)) {
    return true;
  } else if (al_equal(pt, "vec") &&
    al_truthy(xa_typ_is_struct_p(atyp)) &&
    (!(al_is_null(xa_typ_stypes_rec(atyp, stypes))))) {
    return true;
  } else {
    return (al_equal(pt, "list") && (al_equal(atyp, "pair") || al_is_null(arg)));
  }
}

/// Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
/// 64-bit ints, not just 61-bit fixnums).
[[nodiscard]] AlVal xa_o2_raw_i64_struct_p(auto tp, auto stypes) {
  if (al_is_null(al_is_str(tp)) ||
    al_is_null(stypes) ||
    al_truthy(xa_typ_stypes_generic_p(tp, stypes))) {
    return nullptr;
  } else {
    const auto rec = xa_typ_stypes_rec(tp, stypes);
    if (al_is_null(rec) || (al_head(rec) < int64_t{0})) {
      return nullptr;
    } else {
      const auto nf = al_head(rec);
      return al_and(
        (nf >= int64_t{1}),
        [&]() -> AlVal {
          return al_and((nf <= int64_t{6}), [&]() -> AlVal { return xa_typ_all_i64_fields_p(al_tail(rec)); });
        }
      );
    }
  }
}

/// Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
/// receive full 64-bit bigints.
[[nodiscard]] AlVal xa_o2_raw_i64_ctor_body_p(auto fname, auto body, auto typtbl) {
  if (al_is_null(typtbl) || al_equal(al_len(fname), int64_t{0})) {
    return nullptr;
  } else {
    const auto ftypes = al_head(typtbl);
    const auto stypes = al_head(al_tail(typtbl));
    const auto fhit = xa_sb_get_val(fname, ftypes);
    const auto rt = al_if(al_is_null(fhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(fhit); });
    return al_and(
      (!(al_is_null(xa_o2_raw_i64_struct_p(rt, stypes)))),
      [&]() -> AlVal {
        return xa_typ_stypes_has_ri64_ctor_p(fname, body, stypes);
      }
    );
  }
}

/// Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
/// raw-i64 struct ctors).
[[nodiscard]] AlVal xa_o2_sfenv_init_params(auto params, auto ptypes, auto allowbig, auto mset, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto pn = al_str(al_head(params));
    const auto pt = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ptypes); });
    const auto rpt = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
    const auto ok = (al_is_null(allowbig) && al_is_null(xa_sb_has_p(pn, mset)) && al_equal(pt, int64_t{1}));
    return xa_o2_sfenv_init_params(
      al_tail(params),
      rpt,
      allowbig,
      mset,
      xa_avl_put(
        pn,
        al_if(al_truthy(ok), [&]() { return true; }, [&]() { return nullptr; }),
        acc
      )
    );
  }
}

/// Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`.
[[nodiscard]] AlVal xa_o2_sfenv_shadow(auto syms, auto sfenv) {
  if (al_is_null(syms) || al_is_null(al_is_pair(syms))) {
    return sfenv;
  } else {
    const auto s = al_head(syms);
    const auto nsf = [&]() -> AlVal {
      if (al_is_sym(s)) {
        return xa_avl_put(al_str(s), nullptr, sfenv);
      } else if (al_is_str(s)) {
        return xa_avl_put(s, nullptr, sfenv);
      } else {
        return sfenv;
      }
    }();
    return xa_o2_sfenv_shadow(al_tail(syms), nsf);
  }
}

/// Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
/// matching container type.
[[nodiscard]] AlVal xa_o2_sf_len_op_p(auto hn) {
  return xa_str_in(
    hn,
    "len",
    "string-length",
    "vec-len",
    "map-len",
    "slice-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len"
  );
}

/// Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums.
[[nodiscard]] AlVal xa_o2_sf_fx_op_p(auto hn, auto argc) {
  if (al_equal(hn, "fx-")) {
    return (al_equal(argc, int64_t{1}) || al_equal(argc, int64_t{2}));
  } else {
    return al_and(
      al_equal(argc, int64_t{2}),
      [&]() -> AlVal {
        return xa_str_in(hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi");
      }
    );
  }
}

/// Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum.
[[nodiscard]] AlVal xa_o2_sf_small_int_bi_p(auto hn, auto argc) {
  return al_or(
    (al_equal(argc, int64_t{1}) && al_equal(hn, "char-code")),
    [&]() -> AlVal {
      return al_and(
        al_equal(argc, int64_t{2}),
        [&]() -> AlVal {
          return al_or(
            xa_word_pure2_p(hn),
            [&]() -> AlVal {
              return xa_str_in(hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte");
            }
          );
        }
      );
    }
  );
}

/// Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof.
[[nodiscard]] AlVal xa_o2_sf_cond_exprs(auto cls, auto lex, auto funs, auto globs, auto acc) {
  if (al_is_null(cls)) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) ||
      al_is_null(xa_asm_proper_list_p(cl)) ||
      al_is_null(al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      const auto tst = al_head(cl);
      const auto nacc = al_cons(xa_typ_last_expr(al_tail(cl)), acc);
      if (al_truthy(xa_cond_is_default_p(tst, xa_avl_get("t", lex))) ||
        al_truthy(xa_o2_tf_cond_kw_p(tst, lex, funs, globs))) {
        return al_reverse(nacc);
      } else {
        return xa_o2_sf_cond_exprs(al_tail(cls), lex, funs, globs, nacc);
      }
    }
  }
}

/// Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
/// `fx*` ops cannot trap.
[[nodiscard]] AlVal xa_o2_sf_eval(auto expr, auto sfenv, auto lex, auto tenv, auto kstk, auto sfctx) {
  if (al_is_int(expr)) {
    return xa_o2_sf_cont(xa_fixnum_fits(expr), kstk, sfctx);
  } else if (al_is_null(expr) || al_is_str(expr) || al_eq(expr, true)) {
    return xa_o2_sf_cont(nullptr, kstk, sfctx);
  } else if (al_is_sym(expr)) {
    const auto nm = al_str(expr);
    const auto mset = al_nth(int64_t{3}, al_nth(int64_t{1}, sfctx));
    return xa_o2_sf_cont(
      al_and(
        al_is_null(xa_sb_has_p(nm, mset)),
        [&]() -> AlVal {
          return xa_o2_bce_avl_true(nm, sfenv);
        }
      ),
      kstk,
      sfctx
    );
  } else if (al_is_null(al_is_pair(expr)) ||
    al_is_null(xa_asm_proper_list_p(expr)) ||
    al_is_null(al_is_sym(al_head(expr)))) {
    return xa_o2_sf_cont(nullptr, kstk, sfctx);
  } else {
    const auto hn = al_str(al_head(expr));
    const auto args = al_tail(expr);
    const auto argc = xa_list_len(args);
    if (al_equal(hn, "quote")) {
      return xa_o2_sf_cont(
        al_and(
          al_equal(argc, int64_t{1}),
          [&]() -> AlVal {
            return al_and(al_is_int(al_head(args)), [&]() -> AlVal { return xa_fixnum_fits(al_head(args)); });
          }
        ),
        kstk,
        sfctx
      );
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      if (al_is_null(args)) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        return xa_o2_sf_eval(xa_typ_last_expr(args), sfenv, lex, tenv, kstk, sfctx);
      }
    } else if (al_equal(hn, "__xa_uniq")) {
      if (al_is_pair(al_tail(args))) {
        return xa_o2_sf_eval(al_nth(int64_t{1}, args), sfenv, lex, tenv, kstk, sfctx);
      } else {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      }
    } else if (al_equal(hn, "if")) {
      if (al_equal(argc, int64_t{3})) {
        return xa_o2_sf_eval(
          al_nth(int64_t{1}, args),
          sfenv,
          lex,
          tenv,
          al_cons(al_list(int64_t{0}, al_list(al_nth(int64_t{2}, args)), sfenv, lex, tenv), kstk),
          sfctx
        );
      } else {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      }
    } else if (al_equal(hn, "cond")) {
      const auto tstate = al_nth(int64_t{1}, sfctx);
      const auto es = xa_o2_sf_cond_exprs(
        args,
        lex,
        al_nth(int64_t{5}, tstate),
        al_nth(int64_t{2}, sfctx),
        nullptr
      );
      if (al_is_null(es)) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        return xa_o2_sf_eval(
          al_head(es),
          sfenv,
          lex,
          tenv,
          al_cons(al_list(int64_t{0}, al_tail(es), sfenv, lex, tenv), kstk),
          sfctx
        );
      }
    } else if (al_equal(hn, "case")) {
      if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        const auto es = xa_typ_case_exprs(al_tail(args), nullptr, nullptr);
        if (al_is_null(es)) {
          return xa_o2_sf_cont(nullptr, kstk, sfctx);
        } else {
          return xa_o2_sf_eval(
            al_head(es),
            sfenv,
            lex,
            tenv,
            al_cons(al_list(int64_t{0}, al_tail(es), sfenv, lex, tenv), kstk),
            sfctx
          );
        }
      }
    } else if (al_equal(hn, "let")) {
      if (al_is_null(al_is_pair(args)) ||
        al_is_null(al_is_pair(al_tail(args))) ||
        al_is_null(xa_o2_sc_let_bnds_ok_p(al_head(args)))) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        const auto bnds = al_head(args);
        const auto lastb = xa_typ_last_expr(al_tail(args));
        if (al_is_null(bnds)) {
          return xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx);
        } else {
          const auto b0 = al_head(bnds);
          const auto v0 = al_str(xa_mac_bnd_var(b0));
          const auto rhs0 = al_nth(int64_t{1}, b0);
          return xa_o2_sf_eval(
            rhs0,
            sfenv,
            lex,
            tenv,
            al_cons(al_list(
              int64_t{1},
              v0,
              rhs0,
              al_tail(bnds),
              bnds,
              lastb,
              sfenv,
              lex,
              tenv,
              sfenv,
              lex,
              tenv
            ), kstk),
            sfctx
          );
        }
      }
    } else if (al_equal(hn, "let*")) {
      if (al_is_null(al_is_pair(args)) ||
        al_is_null(al_is_pair(al_tail(args))) ||
        al_is_null(xa_o2_sc_let_bnds_ok_p(al_head(args)))) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        const auto bnds = al_head(args);
        const auto lastb = xa_typ_last_expr(al_tail(args));
        if (al_is_null(bnds)) {
          return xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx);
        } else {
          const auto b0 = al_head(bnds);
          const auto v0 = al_str(xa_mac_bnd_var(b0));
          const auto rhs0 = al_nth(int64_t{1}, b0);
          return xa_o2_sf_eval(
            rhs0,
            sfenv,
            lex,
            tenv,
            al_cons(al_list(int64_t{2}, v0, rhs0, al_tail(bnds), lastb, sfenv, lex, tenv), kstk),
            sfctx
          );
        }
      }
    } else if (al_equal(hn, "mv-let")) {
      if (al_is_null(al_is_pair(args)) ||
        al_is_null(al_is_pair(al_tail(args))) ||
        al_is_null(al_is_pair(al_tail(al_tail(args)))) ||
        al_is_null(xa_asm_proper_list_p(al_head(args))) ||
        al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        const auto vars = al_head(args);
        const auto nsf = xa_o2_sfenv_shadow(vars, sfenv);
        const auto nlex = xa_sym_set_add_list(vars, lex);
        const auto ntenv = xa_typ_env_shadow(vars, tenv);
        return xa_o2_sf_eval(xa_typ_last_expr(al_tail(al_tail(args))), nsf, nlex, ntenv, kstk, sfctx);
      }
    } else if (al_equal(hn, "or") ||
      (al_truthy(xa_o2_sf_fx_op_p(hn, argc)) &&
        al_is_null(xa_sb_has_p(hn, lex)) &&
        al_is_null(xa_sb_has_p(hn, al_nth(int64_t{5}, al_nth(int64_t{1}, sfctx)))))) {
      if (al_is_null(args)) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else {
        return xa_o2_sf_eval(
          al_head(args),
          sfenv,
          lex,
          tenv,
          al_cons(al_list(int64_t{0}, al_tail(args), sfenv, lex, tenv), kstk),
          sfctx
        );
      }
    } else if (al_truthy(xa_o2_special_head_p(hn)) || (!(al_is_null(xa_sb_has_p(hn, lex))))) {
      return xa_o2_sf_cont(nullptr, kstk, sfctx);
    } else {
      const auto totalset = al_nth(int64_t{0}, sfctx);
      const auto tstate = al_nth(int64_t{1}, sfctx);
      const auto funs = al_nth(int64_t{5}, tstate);
      const auto frec = xa_sb_get_val(hn, funs);
      if (!al_is_null(frec)) {
        const auto ftypes = al_nth(int64_t{1}, tstate);
        const auto fthit = xa_sb_get_val(hn, ftypes);
        const auto okfn = al_and(
          (!al_is_null(totalset)),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(hn, al_head(tstate)))),
              [&]() -> AlVal {
                return al_and(
                  xa_sb_has_p(hn, totalset),
                  [&]() -> AlVal {
                    return (al_equal(argc, al_nth(int64_t{1}, frec)) &&
                      (!al_is_null(fthit)) &&
                      al_equal(al_tail(fthit), int64_t{1}));
                  }
                );
              }
            );
          }
        );
        return xa_o2_sf_cont(okfn, kstk, sfctx);
      } else if (al_truthy(xa_o2_shadowed_p(hn, lex))) {
        return xa_o2_sf_cont(nullptr, kstk, sfctx);
      } else if (al_equal(argc, int64_t{1}) && al_truthy(xa_o2_sf_len_op_p(hn))) {
        return xa_o2_sf_cont(
          xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(al_head(args), tenv, tstate)),
          kstk,
          sfctx
        );
      } else {
        return xa_o2_sf_cont(xa_o2_sf_small_int_bi_p(hn, argc), kstk, sfctx);
      }
    }
  }
}

/// Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings.
[[nodiscard]] AlVal xa_o2_sf_cont(auto val, auto kstk, auto sfctx) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      if (al_is_null(val)) {
        return xa_o2_sf_cont(nullptr, rem, sfctx);
      } else {
        const auto todo = al_nth(int64_t{1}, fr);
        if (al_is_null(todo)) {
          return xa_o2_sf_cont(true, rem, sfctx);
        } else {
          return xa_o2_sf_eval(
            al_head(todo),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr),
            al_cons(al_list(
              int64_t{0},
              al_tail(todo),
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr),
              al_nth(int64_t{4}, fr)
            ), rem),
            sfctx
          );
        }
      }
    } else {
      const auto tstate = al_nth(int64_t{1}, sfctx);
      const auto mset = al_nth(int64_t{3}, tstate);
      if (al_equal(kind, int64_t{1})) {
        const auto vn = al_nth(int64_t{1}, fr);
        const auto rhs = al_nth(int64_t{2}, fr);
        const auto btodo = al_nth(int64_t{3}, fr);
        const auto allb = al_nth(int64_t{4}, fr);
        const auto lastb = al_nth(int64_t{5}, fr);
        const auto osf = al_nth(int64_t{6}, fr);
        const auto olex = al_nth(int64_t{7}, fr);
        const auto otenv = al_nth(int64_t{8}, fr);
        const auto dupp = (xa_o2_bce_count_bnd(allb, vn, int64_t{0}) > int64_t{1});
        const auto ismut = (!(al_is_null(xa_sb_has_p(vn, mset))));
        const auto nsf = xa_avl_put(
          vn,
          al_if((al_is_null(dupp) && al_is_null(ismut) && al_truthy(val)), [&]() { return true; }, [&]() { return nullptr; }),
          al_nth(int64_t{9}, fr)
        );
        const auto nlex = xa_avl_put(vn, true, al_nth(int64_t{10}, fr));
        const auto ntenv = xa_avl_put(
          vn,
          al_if(al_truthy(ismut), [&]() { return int64_t{0}; }, [&]() { return xa_typ_infer_val(rhs, otenv, tstate); }),
          al_nth(int64_t{11}, fr)
        );
        if (al_is_null(btodo)) {
          return xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx);
        } else {
          const auto bn = al_head(btodo);
          const auto nvn = al_str(xa_mac_bnd_var(bn));
          const auto nrhs = al_nth(int64_t{1}, bn);
          return xa_o2_sf_eval(
            nrhs,
            osf,
            olex,
            otenv,
            al_cons(al_list(
              int64_t{1},
              nvn,
              nrhs,
              al_tail(btodo),
              allb,
              lastb,
              osf,
              olex,
              otenv,
              nsf,
              nlex,
              ntenv
            ), rem),
            sfctx
          );
        }
      } else {
        const auto vn = al_nth(int64_t{1}, fr);
        const auto rhs = al_nth(int64_t{2}, fr);
        const auto btodo = al_nth(int64_t{3}, fr);
        const auto lastb = al_nth(int64_t{4}, fr);
        const auto ismut = (!(al_is_null(xa_sb_has_p(vn, mset))));
        const auto nsf = xa_avl_put(
          vn,
          al_if((al_is_null(ismut) && al_truthy(val)), [&]() { return true; }, [&]() { return nullptr; }),
          al_nth(int64_t{5}, fr)
        );
        const auto nlex = xa_avl_put(vn, true, al_nth(int64_t{6}, fr));
        const auto ntenv = xa_avl_put(
          vn,
          al_if(al_truthy(ismut), [&]() { return int64_t{0}; }, [&]() { return xa_typ_infer_val(rhs, al_nth(int64_t{7}, fr), tstate); }),
          al_nth(int64_t{7}, fr)
        );
        if (al_is_null(btodo)) {
          return xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx);
        } else {
          const auto bn = al_head(btodo);
          const auto nvn = al_str(xa_mac_bnd_var(bn));
          const auto nrhs = al_nth(int64_t{1}, bn);
          return xa_o2_sf_eval(
            nrhs,
            nsf,
            nlex,
            ntenv,
            al_cons(al_list(int64_t{2}, nvn, nrhs, al_tail(btodo), lastb, nsf, nlex, ntenv), rem),
            sfctx
          );
        }
      }
    }
  }
}

/// Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`.
[[nodiscard]] AlVal xa_o2_strict_fixnum_p(auto expr, auto sfenv, auto lex, auto tenv, auto tstate, auto totalset, auto globs) {
  return xa_o2_sf_eval(expr, sfenv, lex, tenv, nullptr, al_list(totalset, tstate, globs));
}

/// Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
/// for `i64` params).
[[nodiscard]] AlVal xa_o2_tf_args_match_p(auto args, auto ptypes, auto sfenv, auto lex, auto tenv, auto tstate, auto totalset, auto globs) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto pt = al_if(al_is_null(ptypes), [&]() { return int64_t{0}; }, [&]() { return al_head(ptypes); });
    const auto rpt = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
    const auto a0 = al_head(args);
    const auto ok = [&]() -> AlVal {
      if (al_is_null(pt) || al_equal(pt, int64_t{0}) || al_equal(pt, "bool")) {
        return true;
      } else if (al_equal(pt, int64_t{1})) {
        return xa_o2_strict_fixnum_p(a0, sfenv, lex, tenv, tstate, totalset, globs);
      } else {
        return xa_o2_tf_typ_match_p(
          a0,
          xa_typ_infer_val(a0, tenv, tstate),
          pt,
          al_nth(int64_t{2}, tstate)
        );
      }
    }();
    if (al_truthy(ok)) {
      return xa_o2_tf_args_match_p(al_tail(args), rpt, sfenv, lex, tenv, tstate, totalset, globs);
    } else {
      return nullptr;
    }
  }
}

/// Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
/// 61-bit fixnum.
[[nodiscard]] AlVal xa_o2_tf_fx_op_p(auto hn, auto argc) {
  if (al_equal(hn, "fx-")) {
    return (al_equal(argc, int64_t{1}) || al_equal(argc, int64_t{2}));
  } else {
    return al_and(
      al_equal(argc, int64_t{2}),
      [&]() -> AlVal {
        return xa_str_in(
          hn,
          "fx+",
          "fx*",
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
        );
      }
    );
  }
}

/// Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error.
[[nodiscard]] AlVal xa_o2_tf_len_typ_p(auto hn, auto ty) {
  return xa_str_case(
    hn,
    "len"(xa_str_in(
      ty,
      "str",
      "vec",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec",
      "map",
      "slice"
    )),
    "string-length"(al_equal(ty, "str")),
    "vec-len"(al_equal(ty, "vec")),
    "map-len"(al_equal(ty, "map")),
    "slice-len"(al_equal(ty, "slice")),
    "i64-vec-len"(al_equal(ty, "i64-vec")),
    "f64-vec-len"(al_equal(ty, "f64-vec")),
    "f32-vec-len"(al_equal(ty, "f32-vec")),
    "i32-vec-len"(al_equal(ty, "i32-vec")),
    t((al_equal(hn, "u8-vec-len") && al_equal(ty, "u8-vec")))
  );
}

/// Structural equal may raise when it exceeds the comparison depth limit.
/// Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
/// (excluding `equal`).
[[nodiscard]] AlVal xa_o2_tf_safe_bi_p(auto hn, auto args, auto argc, auto sfenv, auto lex, auto tenv, auto tstate, auto totalset, auto globs) {
  if (al_truthy(xa_o2_trapfree_op_p(hn, argc))) {
    return true;
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp"))) {
    return true;
  } else if (al_equal(argc, int64_t{1}) &&
    al_truthy(xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(al_head(args), tenv, tstate)))) {
    return true;
  } else if (al_truthy(xa_o2_tf_fx_op_p(hn, argc))) {
    return xa_o2_tf_all_fixnum_p(args, sfenv, lex, tenv, tstate, totalset, globs);
  } else {
    return nullptr;
  }
}

/// Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`.
[[nodiscard]] AlVal xa_o2_tf_all_fixnum_p(auto args, auto sfenv, auto lex, auto tenv, auto tstate, auto totalset, auto globs) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xa_o2_strict_fixnum_p(al_head(args), sfenv, lex, tenv, tstate, totalset, globs))) {
    return xa_o2_tf_all_fixnum_p(al_tail(args), sfenv, lex, tenv, tstate, totalset, globs);
  } else {
    return nullptr;
  }
}

/// Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis.
[[nodiscard]] AlVal xa_o2_tf_cond_kw_p(auto tst, auto lex, auto funs, auto globs) {
  return al_and(
    al_is_sym(tst),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = al_str(tst);
        return ((al_equal(nm, "else") || al_equal(nm, "otherwise")) &&
          al_is_null(xa_sb_has_p(nm, lex)) &&
          al_is_null(xa_sb_has_p(nm, funs)) &&
          al_is_null(xa_sb_has_p(al_string_downcase(nm), globs)));
      }();
    }
  );
}

/// Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack.
[[nodiscard]] AlVal xa_o2_tf_push_xs(auto xs, auto lex, auto tenv, auto sfenv, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_o2_tf_push_xs(
      al_tail(xs),
      lex,
      tenv,
      sfenv,
      al_cons(al_list(al_head(xs), lex, tenv, sfenv), stk)
    );
  }
}

/// Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack.
[[nodiscard]] AlVal xa_o2_tf_push_cond(auto cls, auto lex, auto tenv, auto sfenv, auto funs, auto globs, auto stk) {
  if (al_is_null(cls)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(xa_asm_proper_list_p(cl))) {
      return nullptr;
    } else {
      const auto s1 = al_if(al_truthy(xa_o2_tf_cond_kw_p(al_head(cl), lex, funs, globs)), [&]() { return xa_o2_tf_push_xs(al_tail(cl), lex, tenv, sfenv, stk); }, [&]() { return xa_o2_tf_push_xs(cl, lex, tenv, sfenv, stk); });
      return xa_o2_tf_push_cond(al_tail(cls), lex, tenv, sfenv, funs, globs, s1);
    }
  }
}

/// Validates and pushes all `case` clause bodies onto the trap-free analysis stack.
[[nodiscard]] AlVal xa_o2_tf_push_case(auto cls, auto lex, auto tenv, auto sfenv, auto stk) {
  if (al_is_null(cls)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(xa_asm_proper_list_p(cl))) {
      return nullptr;
    } else {
      return xa_o2_tf_push_case(
        al_tail(cls),
        lex,
        tenv,
        sfenv,
        xa_o2_tf_push_xs(al_tail(cl), lex, tenv, sfenv, stk)
      );
    }
  }
}

/// Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification.
[[nodiscard]] AlVal xa_o2_tf_bind_let(auto bnds, auto allb, auto olex, auto otenv, auto osf, auto nlex, auto ntenv, auto nsf, auto tstate, auto mset, auto totalset, auto globs, auto stk) {
  if (al_is_null(bnds)) {
    return al_list(true, nlex, ntenv, nsf, stk);
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) ||
      al_is_null(xa_asm_proper_list_p(b0)) ||
      al_is_null(al_is_pair(al_tail(b0))) ||
      (!al_is_null(al_tail(al_tail(b0)))) ||
      al_is_null(al_is_sym(xa_mac_bnd_var(b0)))) {
      return nullptr;
    } else {
      const auto vn = al_str(xa_mac_bnd_var(b0));
      const auto rhs = al_nth(int64_t{1}, b0);
      const auto ismut = (!(al_is_null(xa_sb_has_p(vn, mset))));
      const auto isdup = (xa_o2_bce_count_bnd(allb, vn, int64_t{0}) > int64_t{1});
      const auto vt = al_if(al_truthy(ismut), [&]() { return int64_t{0}; }, [&]() { return xa_typ_infer_val(rhs, otenv, tstate); });
      const auto vsf = al_if((al_truthy(ismut) || al_truthy(isdup)), [&]() { return nullptr; }, [&]() { return xa_o2_strict_fixnum_p(rhs, osf, olex, otenv, tstate, totalset, globs); });
      return xa_o2_tf_bind_let(
        al_tail(bnds),
        allb,
        olex,
        otenv,
        osf,
        xa_avl_put(vn, true, nlex),
        xa_avl_put(vn, vt, ntenv),
        xa_avl_put(
          vn,
          al_if(al_truthy(vsf), [&]() { return true; }, [&]() { return nullptr; }),
          nsf
        ),
        tstate,
        mset,
        totalset,
        globs,
        al_cons(al_list(rhs, olex, otenv, osf), stk)
      );
    }
  }
}

/// Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
/// trap-free verification.
[[nodiscard]] AlVal xa_o2_tf_push_letstar(auto bnds, auto body, auto lex, auto tenv, auto sfenv, auto tstate, auto mset, auto totalset, auto globs, auto stk) {
  if (al_is_null(bnds)) {
    return al_cons(true, xa_o2_tf_push_xs(body, lex, tenv, sfenv, stk));
  } else {
    const auto b0 = al_head(bnds);
    if (al_is_null(al_is_pair(b0)) ||
      al_is_null(xa_asm_proper_list_p(b0)) ||
      al_is_null(al_is_pair(al_tail(b0))) ||
      (!al_is_null(al_tail(al_tail(b0)))) ||
      al_is_null(al_is_sym(xa_mac_bnd_var(b0)))) {
      return nullptr;
    } else {
      const auto vn = al_str(xa_mac_bnd_var(b0));
      const auto rhs = al_nth(int64_t{1}, b0);
      const auto ismut = (!(al_is_null(xa_sb_has_p(vn, mset))));
      const auto vt = al_if(al_truthy(ismut), [&]() { return int64_t{0}; }, [&]() { return xa_typ_infer_val(rhs, tenv, tstate); });
      const auto vsf = al_if(al_truthy(ismut), [&]() { return nullptr; }, [&]() { return xa_o2_strict_fixnum_p(rhs, sfenv, lex, tenv, tstate, totalset, globs); });
      return xa_o2_tf_push_letstar(
        al_tail(bnds),
        body,
        xa_avl_put(vn, true, lex),
        xa_avl_put(vn, vt, tenv),
        xa_avl_put(
          vn,
          al_if(al_truthy(vsf), [&]() { return true; }, [&]() { return nullptr; }),
          sfenv
        ),
        tstate,
        mset,
        totalset,
        globs,
        al_cons(al_list(rhs, lex, tenv, sfenv), stk)
      );
    }
  }
}

/// Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects.
[[nodiscard]] AlVal xa_o2_tf_loop(auto stk, auto totalset, auto tstate, auto funs, auto ftypes, auto stypes, auto globs, auto mset) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_nth(int64_t{0}, top);
    const auto lex = al_nth(int64_t{1}, top);
    const auto tenv = al_nth(int64_t{2}, top);
    const auto sfenv = al_nth(int64_t{3}, top);
    if (al_is_null(expr) || al_is_int(expr) || al_is_str(expr) || al_eq(expr, true)) {
      return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
    } else if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (al_equal(nm, "t") || al_equal(nm, "nil") || (!(al_is_null(xa_sb_has_p(nm, lex))))) {
        return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
      } else {
        return nullptr;
      }
    } else if (al_is_null(al_is_pair(expr)) ||
      al_is_null(xa_asm_proper_list_p(expr)) ||
      al_is_null(al_is_sym(al_head(expr)))) {
      return nullptr;
    } else {
      const auto hn = al_str(al_head(expr));
      const auto args = al_tail(expr);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        if (al_equal(hn, "quote") && (al_is_null(al_is_pair(args)) || (!al_is_null(al_tail(args))))) {
          return nullptr;
        } else {
          return xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if (al_equal(hn, "progn") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "values")) {
        return xa_o2_tf_loop(
          xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem),
          totalset,
          tstate,
          funs,
          ftypes,
          stypes,
          globs,
          mset
        );
      } else if (al_equal(hn, "if")) {
        const auto argc = xa_list_len(args);
        if ((argc < int64_t{2}) || (argc > int64_t{3})) {
          return nullptr;
        } else {
          return xa_o2_tf_loop(
            xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem),
            totalset,
            tstate,
            funs,
            ftypes,
            stypes,
            globs,
            mset
          );
        }
      } else if (al_equal(hn, "cond")) {
        const auto cr = xa_o2_tf_push_cond(args, lex, tenv, sfenv, funs, globs, rem);
        if (al_is_null(cr)) {
          return nullptr;
        } else {
          return xa_o2_tf_loop(al_tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset);
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_null(al_is_pair(args))) {
          return nullptr;
        } else {
          const auto cr = xa_o2_tf_push_case(
            al_tail(args),
            lex,
            tenv,
            sfenv,
            al_cons(al_list(al_head(args), lex, tenv, sfenv), rem)
          );
          if (al_is_null(cr)) {
            return nullptr;
          } else {
            return xa_o2_tf_loop(al_tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset);
          }
        }
      } else if (al_equal(hn, "let")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(xa_asm_proper_list_p(al_head(args)))) {
          return nullptr;
        } else {
          const auto lr = xa_o2_tf_bind_let(
            al_head(args),
            al_head(args),
            lex,
            tenv,
            sfenv,
            lex,
            tenv,
            sfenv,
            tstate,
            mset,
            totalset,
            globs,
            rem
          );
          if (al_is_null(lr)) {
            return nullptr;
          } else {
            return xa_o2_tf_loop(
              xa_o2_tf_push_xs(
                al_tail(args),
                al_nth(int64_t{1}, lr),
                al_nth(int64_t{2}, lr),
                al_nth(int64_t{3}, lr),
                al_nth(int64_t{4}, lr)
              ),
              totalset,
              tstate,
              funs,
              ftypes,
              stypes,
              globs,
              mset
            );
          }
        }
      } else if (al_equal(hn, "let*")) {
        if (al_is_null(al_is_pair(args)) || al_is_null(xa_asm_proper_list_p(al_head(args)))) {
          return nullptr;
        } else {
          const auto lr = xa_o2_tf_push_letstar(
            al_head(args),
            al_tail(args),
            lex,
            tenv,
            sfenv,
            tstate,
            mset,
            totalset,
            globs,
            rem
          );
          if (al_is_null(lr)) {
            return nullptr;
          } else {
            return xa_o2_tf_loop(al_tail(lr), totalset, tstate, funs, ftypes, stypes, globs, mset);
          }
        }
      } else if (al_equal(hn, "mv-let")) {
        if (al_is_null(al_is_pair(args)) ||
          al_is_null(al_is_pair(al_tail(args))) ||
          al_is_null(xa_asm_proper_list_p(al_head(args))) ||
          al_is_null(xa_o2_sc_all_syms_p(al_head(args)))) {
          return nullptr;
        } else {
          const auto vars = al_head(args);
          const auto nlex = xa_sym_set_add_list(vars, lex);
          const auto ntenv = xa_typ_env_shadow(vars, tenv);
          const auto nsf = xa_o2_sfenv_shadow(vars, sfenv);
          return xa_o2_tf_loop(
            al_cons(al_list(al_nth(int64_t{1}, args), lex, tenv, sfenv), xa_o2_tf_push_xs(al_tail(al_tail(args)), nlex, ntenv, nsf, rem)),
            totalset,
            tstate,
            funs,
            ftypes,
            stypes,
            globs,
            mset
          );
        }
      } else if (al_equal(hn, "lambda") ||
        al_equal(hn, "funcall") ||
        al_equal(hn, "apply") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_uniq") ||
        al_truthy(xa_internal_op_name_p(hn))) {
        return nullptr;
      } else if (!(al_is_null(xa_sb_has_p(hn, lex)))) {
        return nullptr;
      } else {
        const auto frec = xa_sb_get_val(hn, funs);
        const auto argc = xa_list_len(args);
        if (!al_is_null(frec)) {
          if (al_is_null(totalset) ||
            al_equal(hn, al_head(tstate)) ||
            al_is_null(xa_sb_has_p(hn, totalset)) ||
            (!(al_equal(argc, al_nth(int64_t{1}, frec))))) {
            return nullptr;
          } else {
            const auto fthit = xa_sb_get_val(hn, ftypes);
            const auto ptypes = al_if(al_is_null(fthit), [&]() { return nullptr; }, [&]() { return al_head(fthit); });
            if (al_truthy(xa_o2_tf_args_match_p(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs))) {
              return xa_o2_tf_loop(
                xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem),
                totalset,
                tstate,
                funs,
                ftypes,
                stypes,
                globs,
                mset
              );
            } else {
              return nullptr;
            }
          }
        } else if (al_is_null(xa_o2_shadowed_p(hn, lex)) &&
          al_truthy(xa_o2_tf_safe_bi_p(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs))) {
          return xa_o2_tf_loop(
            xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem),
            totalset,
            tstate,
            funs,
            ftypes,
            stypes,
            globs,
            mset
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting).
[[nodiscard]] AlVal xa_o2_tf_pure_in_p(auto expr, auto lex, auto tenv, auto sfenv, auto mset, auto ctxinfo) {
  if (al_is_null(ctxinfo)) {
    return xa_o2_trapfree_pure_p(expr, lex);
  } else {
    const auto curfn = al_nth(int64_t{0}, ctxinfo);
    const auto funs = al_nth(int64_t{1}, ctxinfo);
    const auto typtbl = al_nth(int64_t{3}, ctxinfo);
    const auto totalset = xa_nth_safe(int64_t{4}, ctxinfo);
    const auto globs = xa_nth_safe(int64_t{7}, ctxinfo);
    const auto ftypes = al_if(al_is_null(typtbl), [&]() { return nullptr; }, [&]() { return al_head(typtbl); });
    const auto stypes = al_if(al_is_null(typtbl), [&]() { return nullptr; }, [&]() { return al_head(al_tail(typtbl)); });
    const auto tstate = al_list(curfn, ftypes, stypes, mset, al_sym("sound"), funs);
    return xa_o2_tf_loop(
      al_list(al_list(expr, lex, tenv, sfenv)),
      totalset,
      tstate,
      funs,
      ftypes,
      stypes,
      globs,
      mset
    );
  }
}

/// Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
/// Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
/// generic `vec-ref` CSE).
[[nodiscard]] AlVal xa_o2_cse_raw_struct_p(auto tp, auto typtbl) {
  if (al_is_null(al_is_str(tp)) || al_is_null(typtbl)) {
    return nullptr;
  } else {
    const auto stypes = al_head(al_tail(typtbl));
    if (al_is_null(stypes) || al_truthy(xa_typ_stypes_generic_p(tp, stypes))) {
      return nullptr;
    } else {
      const auto rec = xa_typ_stypes_rec(tp, stypes);
      if (al_is_null(rec) || (al_head(rec) < int64_t{0})) {
        return nullptr;
      } else {
        return al_or(
          xa_typ_all_f64_fields_p(al_tail(rec)),
          [&]() -> AlVal {
            return xa_typ_all_i64_fields_p(al_tail(rec));
          }
        );
      }
    }
  }
}

/// Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE.
[[nodiscard]] AlVal xa_o2_cse_boxed_struct_or_adt_p(auto tp, auto typtbl) {
  if (al_is_null(al_is_str(tp)) || al_is_null(typtbl)) {
    return nullptr;
  } else {
    const auto stypes = al_head(al_tail(typtbl));
    if (al_is_null(stypes)) {
      return nullptr;
    } else {
      const auto rec = xa_typ_stypes_rec(tp, stypes);
      if (!al_is_null(rec)) {
        if (al_head(rec) < int64_t{0}) {
          return true;
        } else {
          return al_is_null(xa_o2_cse_raw_struct_p(tp, typtbl));
        }
      } else {
        const auto low = al_string_downcase(tp);
        const auto dkey = [&]() -> AlVal {
          if ((al_len(low) >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "data:")) {
            return low;
          } else if ((al_len(low) >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "struct:")) {
            return al_cat("data:", al_sub(low, int64_t{7}, al_len(low)));
          } else {
            return al_cat("data:", low);
          }
        }();
        return xa_sb_has_p(dkey, stypes);
      }
    }
  }
}

/// Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent).
[[nodiscard]] AlVal xa_o2_ctx_hasraw_p(auto ctxinfo) {
  if (xa_list_len(ctxinfo) < int64_t{9}) {
    return true;
  } else {
    return (!(al_is_null(xa_nth_safe(int64_t{8}, ctxinfo))));
  }
}

/// Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE.
[[nodiscard]] AlVal xa_o2_cse_bi1_p(auto hn) {
  return xa_str_in(
    hn,
    "len",
    "string-length",
    "vec-len",
    "i64-vec-len",
    "f64-vec-len",
    "f32-vec-len",
    "i32-vec-len",
    "u8-vec-len",
    "slice-len",
    "map-len",
    "car",
    "cdr",
    "cadr",
    "cddr",
    "caar",
    "cdar",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "vecp",
    "__xa_plain_vec_p",
    "mapp",
    "f64p",
    "slicep",
    "pidp",
    "fx-",
    "i64-vecp",
    "f64-vecp",
    "f32-vecp",
    "i32-vecp",
    "u8-vecp",
    "functionp",
    "futurep"
  );
}

/// Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
/// eligible for `-O2` CSE.
[[nodiscard]] AlVal xa_o2_cse_bi2_p(auto hn, auto args, auto rtenv, auto mset, auto ctxinfo) {
  if (al_equal(hn, "at")) {
    const auto t0 = xa_o2_rw_infer_typ(al_head(args), rtenv, mset, ctxinfo);
    const auto hasraw = xa_o2_ctx_hasraw_p(ctxinfo);
    return al_or(
      xa_str_in(t0, "str", "slice", "i32-vec", "u8-vec", "map"),
      [&]() -> AlVal {
        return al_or(
          (al_equal(t0, "vec") && al_is_null(hasraw)),
          [&]() -> AlVal {
            return xa_o2_cse_boxed_struct_or_adt_p(t0, al_nth(int64_t{3}, ctxinfo));
          }
        );
      }
    );
  } else if (al_equal(hn, "vec-ref")) {
    const auto t0 = xa_o2_rw_infer_typ(al_head(args), rtenv, mset, ctxinfo);
    const auto hasraw = xa_o2_ctx_hasraw_p(ctxinfo);
    return al_or(
      (al_equal(t0, "vec") && al_is_null(hasraw)),
      [&]() -> AlVal {
        return xa_o2_cse_boxed_struct_or_adt_p(t0, al_nth(int64_t{3}, ctxinfo));
      }
    );
  } else {
    return al_or(
      xa_word_pure2_p(hn),
      [&]() -> AlVal {
        return xa_str_in(
          hn,
          "char-code-at",
          "byte",
          "i32-vec-ref",
          "u8-vec-ref",
          "map-get",
          "get",
          "map-has",
          "has",
          "fx+",
          "fx-",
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
          "eq",
          "equal",
          "<",
          ">",
          "<=",
          ">=",
          "=",
          "bytes-skip-ws",
          "bytes-scan-atom",
          "bytes-u32-at",
          "bytes-crc32c",
          "bytes-find-html-special"
        );
      }
    );
  }
}

/// Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values.
[[nodiscard]] AlVal xa_o2_cse_op_ok_p(auto opname, auto args, auto argc, auto oshad, auto rtenv, auto mset, auto ctxinfo) {
  if (al_is_null(ctxinfo) ||
    al_truthy(xa_o2_special_head_p(opname)) ||
    al_truthy(xa_o2_noncall_head_p(opname)) ||
    (!(al_is_null(xa_sb_has_p(opname, oshad))))) {
    return nullptr;
  } else {
    const auto funs = al_nth(int64_t{1}, ctxinfo);
    const auto frec = xa_sb_get_val(opname, funs);
    if (!al_is_null(frec)) {
      if (!(al_equal(argc, al_nth(int64_t{1}, frec)))) {
        return nullptr;
      } else if (al_is_null(xa_o2_funs_pure_raw_p(
        opname,
        funs,
        xa_nth_safe(int64_t{6}, ctxinfo),
        xa_nth_safe(int64_t{7}, ctxinfo),
        al_nth(int64_t{2}, ctxinfo)
      ))) {
        return nullptr;
      } else {
        const auto noalloc0 = xa_nth_safe(int64_t{5}, ctxinfo);
        return al_and(
          xa_sb_has_p(opname, noalloc0),
          [&]() -> AlVal {
            return xa_o2_function_single_ret_p(
              opname,
              funs,
              al_nth(int64_t{7}, ctxinfo),
              xa_nth_safe(int64_t{9}, ctxinfo)
            );
          }
        );
      }
    } else if (al_truthy(xa_o2_shadowed_p(opname, oshad))) {
      return nullptr;
    } else {
      const auto binfo = xa_builtin_info(opname);
      if (al_is_null(binfo)) {
        return nullptr;
      } else {
        const auto rng = xa_builtin_arity_range(opname, al_head(binfo));
        if ((argc < al_head(rng)) || ((al_tail(rng) >= int64_t{0}) && (argc > al_tail(rng)))) {
          return nullptr;
        } else if (al_equal(argc, int64_t{1})) {
          return xa_o2_cse_bi1_p(opname);
        } else if (al_equal(argc, int64_t{2})) {
          return xa_o2_cse_bi2_p(opname, args, rtenv, mset, ctxinfo);
        } else {
          return (al_equal(argc, int64_t{3}) && al_equal(opname, "bytes-find-byte"));
        }
      }
    }
  }
}

/// Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
/// collects watched names.
[[nodiscard]] AlVal xa_o2_cse_args_info(auto args, auto vname, auto rtenv, auto oshad, auto mset, auto globs, auto watched) {
  if (al_is_null(args)) {
    return al_cons(true, watched);
  } else {
    const auto a = al_head(args);
    if (al_is_null(a) || al_is_str(a) || al_truthy(xa_o2_fixnum_lit_p(a))) {
      const auto nw = [&]() -> AlVal {
        if (al_is_null(a)) {
          if (al_is_null(xa_sb_has_p("nil", oshad))) {
            return al_cons("nil", watched);
          } else {
            return nullptr;
          }
        } else {
          return watched;
        }
      }();
      if (al_is_null(a) && (!(al_is_null(xa_sb_has_p("nil", oshad))))) {
        return nullptr;
      } else {
        return xa_o2_cse_args_info(al_tail(args), vname, rtenv, oshad, mset, globs, nw);
      }
    } else if (al_is_sym(a)) {
      const auto nm = al_str(a);
      if (al_equal(nm, "t")) {
        if (!(al_is_null(xa_sb_has_p("t", oshad)))) {
          return nullptr;
        } else {
          return xa_o2_cse_args_info(
            al_tail(args),
            vname,
            rtenv,
            oshad,
            mset,
            globs,
            al_cons("t", watched)
          );
        }
      } else if (al_equal(nm, "nil")) {
        if (!(al_is_null(xa_sb_has_p("nil", oshad)))) {
          return nullptr;
        } else {
          return xa_o2_cse_args_info(
            al_tail(args),
            vname,
            rtenv,
            oshad,
            mset,
            globs,
            al_cons("nil", watched)
          );
        }
      } else if (al_equal(nm, vname) ||
        al_truthy(xa_o2_special_head_p(nm)) ||
        al_truthy(xa_o2_noncall_head_p(nm)) ||
        (!(al_is_null(xa_sb_has_p(nm, mset))))) {
        return nullptr;
      } else if (al_is_null(xa_sb_has_p(nm, rtenv)) ||
        (!(al_is_null(xa_sb_get(al_string_downcase(nm), globs))))) {
        return nullptr;
      } else {
        return xa_o2_cse_args_info(
          al_tail(args),
          vname,
          rtenv,
          oshad,
          mset,
          globs,
          al_cons(nm, watched)
        );
      }
    } else if (al_is_pair(a) &&
      al_is_sym(al_head(a)) &&
      al_equal(al_str(al_head(a)), "quote") &&
      al_is_pair(al_tail(a)) &&
      al_is_null(al_tail(al_tail(a)))) {
      const auto qv = al_nth(int64_t{1}, a);
      if (al_is_null(qv) || al_is_sym(qv) || al_is_str(qv) || al_truthy(xa_o2_fixnum_lit_p(qv))) {
        return xa_o2_cse_args_info(al_tail(args), vname, rtenv, oshad, mset, globs, watched);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names.
[[nodiscard]] AlVal xa_o2_cse_other_binds_p(auto watched, auto allb, auto idx, auto cur) {
  if (al_is_null(watched)) {
    return nullptr;
  } else if (al_truthy(xa_o2_let_other_binds_p(allb, idx, cur, al_head(watched)))) {
    return true;
  } else {
    return xa_o2_cse_other_binds_p(al_tail(watched), allb, idx, cur);
  }
}

/// Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`.
[[nodiscard]] AlVal xa_o2_cse_any_shad_p(auto watched, auto shad) {
  if (al_is_null(watched)) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_has_p(al_head(watched), shad)))) {
    return true;
  } else {
    return xa_o2_cse_any_shad_p(al_tail(watched), shad);
  }
}

/// Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name.
[[nodiscard]] AlVal xa_o2_cse_push_letstar(auto bnds, auto body, auto shad, auto stk, auto watched) {
  if (al_is_null(bnds)) {
    return xa_push_exprs_with(shad, stk, body);
  } else {
    const auto b0 = al_head(bnds);
    const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, b0), shad), stk);
    const auto nshad = xa_avl_put(al_str(xa_mac_bnd_var(b0)), true, shad);
    if (al_truthy(xa_o2_cse_any_shad_p(watched, nshad))) {
      return s1;
    } else {
      return xa_o2_cse_push_letstar(al_tail(bnds), body, nshad, s1, watched);
    }
  }
}

/// Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope.
[[nodiscard]] AlVal xa_o2_cse_occurs_loop(auto stk, auto rhs, auto watched) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto shad = al_tail(top);
    if (al_is_null(al_is_pair(expr)) || al_truthy(xa_o2_cse_any_shad_p(watched, shad))) {
      return xa_o2_cse_occurs_loop(rem, rhs, watched);
    } else if (al_truthy(xa_ast_equal_p(expr, rhs))) {
      return true;
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, expr), rhs, watched);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_o2_cse_occurs_loop(rem, rhs, watched);
        } else if (al_equal(hn, "let")) {
          const auto bnds = al_head(args);
          const auto nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, nullptr), shad);
          const auto s1 = xa_push_let_rhss(bnds, shad, rem);
          const auto s2 = al_if(al_truthy(xa_o2_cse_any_shad_p(watched, nshad)), [&]() { return s1; }, [&]() { return xa_push_exprs_with(nshad, s1, al_tail(args)); });
          return xa_o2_cse_occurs_loop(s2, rhs, watched);
        } else if (al_equal(hn, "let*")) {
          return xa_o2_cse_occurs_loop(
            xa_o2_cse_push_letstar(al_head(args), al_tail(args), shad, rem, watched),
            rhs,
            watched
          );
        } else if (al_equal(hn, "mv-let")) {
          const auto nshad = xa_sym_set_add_list(al_head(args), shad);
          const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), shad), rem);
          const auto s2 = al_if(al_truthy(xa_o2_cse_any_shad_p(watched, nshad)), [&]() { return s1; }, [&]() { return xa_push_exprs_with(nshad, s1, al_tail(al_tail(args))); });
          return xa_o2_cse_occurs_loop(s2, rhs, watched);
        } else if (al_equal(hn, "lambda")) {
          const auto nshad = xa_sym_set_add_list(al_head(args), shad);
          const auto s1 = al_if(al_truthy(xa_o2_cse_any_shad_p(watched, nshad)), [&]() { return rem; }, [&]() { return xa_push_exprs_with(nshad, rem, al_tail(args)); });
          return xa_o2_cse_occurs_loop(s1, rhs, watched);
        } else if (al_equal(hn, "cond")) {
          return xa_o2_cse_occurs_loop(xa_push_cond_clauses(args, shad, rem), rhs, watched);
        } else if (al_equal(hn, "case")) {
          return xa_o2_cse_occurs_loop(
            al_cons(al_cons(al_head(args), shad), xa_push_case_clauses(al_tail(args), shad, rem)),
            rhs,
            watched
          );
        } else if (al_equal(hn, "__xa_setq")) {
          return xa_o2_cse_occurs_loop(
            al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), shad), rem); }, [&]() { return rem; }),
            rhs,
            watched
          );
        } else {
          return xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, args), rhs, watched);
        }
      }
    }
  }
}

/// Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable.
[[nodiscard]] AlVal xa_o2_cse_rw_list(auto xs, auto shad, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_is_null(xs)) {
    return xa_o2_cse_rw_cont(nullptr, kstk, rhs, repl, watched);
  } else {
    return xa_o2_cse_rw_eval(
      al_head(xs),
      shad,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), shad), kstk),
      rhs,
      repl,
      watched
    );
  }
}

/// Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys.
[[nodiscard]] AlVal xa_o2_cse_rw_clauses(auto cls, auto shad, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_is_null(cls)) {
    return xa_o2_cse_rw_cont(nullptr, kstk, rhs, repl, watched);
  } else {
    const auto cl0 = al_head(cls);
    return xa_o2_cse_rw_list(
      al_tail(cl0),
      shad,
      al_cons(al_list(int64_t{4}, nullptr, al_tail(cls), al_head(cl0), shad), kstk),
      rhs,
      repl,
      watched
    );
  }
}

/// Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed.
[[nodiscard]] AlVal xa_o2_cse_rw_letstar(auto bnds, auto body, auto shad, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_is_null(bnds)) {
    if (al_truthy(xa_o2_cse_any_shad_p(watched, shad))) {
      return xa_o2_cse_rw_cont(
        al_cons(al_sym("let*"), al_cons(nullptr, body)),
        kstk,
        rhs,
        repl,
        watched
      );
    } else {
      return xa_o2_cse_rw_list(
        body,
        shad,
        al_cons(al_list(int64_t{1}, al_list(al_sym("let*"), nullptr)), kstk),
        rhs,
        repl,
        watched
      );
    }
  } else {
    const auto b0 = al_head(bnds);
    return xa_o2_cse_rw_eval(
      al_nth(int64_t{1}, b0),
      shad,
      al_cons(al_list(
        int64_t{2},
        al_sym("let*"),
        nullptr,
        al_tail(bnds),
        body,
        al_head(b0),
        shad,
        true
      ), kstk),
      rhs,
      repl,
      watched
    );
  }
}

/// Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
/// variable `repl`.
[[nodiscard]] AlVal xa_o2_cse_rw_eval(auto expr, auto shad, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_is_null(al_is_pair(expr)) || al_truthy(xa_o2_cse_any_shad_p(watched, shad))) {
    return xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched);
  } else if (al_truthy(xa_ast_equal_p(expr, rhs))) {
    return xa_o2_cse_rw_cont(repl, kstk, rhs, repl, watched);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_o2_cse_rw_list(expr, shad, kstk, rhs, repl, watched);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched);
      } else {
        return xa_o2_cse_rw_form(hd, hn, args, shad, kstk, rhs, repl, watched);
      }
    }
  }
}

/// Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
/// `lambda`, and `case`.
[[nodiscard]] AlVal xa_o2_cse_rw_form(auto hd, auto hn, auto args, auto shad, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_equal(hn, "let")) {
    const auto bnds = al_head(args);
    if (al_is_null(bnds)) {
      return xa_o2_cse_rw_list(
        al_tail(args),
        shad,
        al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk),
        rhs,
        repl,
        watched
      );
    } else {
      const auto b0 = al_head(bnds);
      return xa_o2_cse_rw_eval(
        al_nth(int64_t{1}, b0),
        shad,
        al_cons(al_list(
          int64_t{2},
          hd,
          nullptr,
          al_tail(bnds),
          al_tail(args),
          al_head(b0),
          shad,
          nullptr
        ), kstk),
        rhs,
        repl,
        watched
      );
    }
  } else if (al_equal(hn, "let*")) {
    return xa_o2_cse_rw_letstar(al_head(args), al_tail(args), shad, kstk, rhs, repl, watched);
  } else if (al_equal(hn, "cond")) {
    if (al_is_null(args)) {
      return xa_o2_cse_rw_cont(al_list(hd), kstk, rhs, repl, watched);
    } else {
      return xa_o2_cse_rw_list(
        al_head(args),
        shad,
        al_cons(al_list(int64_t{3}, nullptr, al_tail(args), shad), al_cons(al_list(int64_t{1}, al_list(hd)), kstk)),
        rhs,
        repl,
        watched
      );
    }
  } else if (al_equal(hn, "case")) {
    return xa_o2_cse_rw_eval(
      al_head(args),
      shad,
      al_cons(al_list(int64_t{5}, hd, al_tail(args), shad), kstk),
      rhs,
      repl,
      watched
    );
  } else if (al_equal(hn, "mv-let")) {
    const auto vars = al_head(args);
    const auto nshad = xa_sym_set_add_list(vars, shad);
    return xa_o2_cse_rw_eval(
      al_nth(int64_t{1}, args),
      shad,
      al_cons(al_list(int64_t{8}, vars, al_tail(al_tail(args)), nshad), kstk),
      rhs,
      repl,
      watched
    );
  } else if (al_equal(hn, "lambda")) {
    const auto nshad = xa_sym_set_add_list(al_head(args), shad);
    if (al_truthy(xa_o2_cse_any_shad_p(watched, nshad))) {
      return xa_o2_cse_rw_cont(al_cons(hd, args), kstk, rhs, repl, watched);
    } else {
      return xa_o2_cse_rw_list(
        al_tail(args),
        nshad,
        al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
        rhs,
        repl,
        watched
      );
    }
  } else if (al_equal(hn, "__xa_setq")) {
    return xa_o2_cse_rw_list(
      al_tail(args),
      shad,
      al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
      rhs,
      repl,
      watched
    );
  } else {
    return xa_o2_cse_rw_list(
      args,
      shad,
      al_cons(al_list(int64_t{1}, al_list(hd)), kstk),
      rhs,
      repl,
      watched
    );
  }
}

/// Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution.
[[nodiscard]] AlVal xa_o2_cse_rw_cont(auto val, auto kstk, auto rhs, auto repl, auto watched) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_cse_rw_cont(al_reverse(ndone), rem, rhs, repl, watched);
      } else {
        return xa_o2_cse_rw_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          rhs,
          repl,
          watched
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_o2_cse_rw_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem, rhs, repl, watched);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto vsym = al_nth(int64_t{5}, fr);
      const auto ndone = al_cons(al_list(vsym, val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto cshad = al_nth(int64_t{6}, fr);
      const auto isstar = al_nth(int64_t{7}, fr);
      const auto nshad = al_if(al_truthy(isstar), [&]() { return xa_avl_put(al_str(xa_mac_bnd_var(al_list(vsym, nullptr))), true, cshad); }, [&]() { return cshad; });
      if (al_is_null(btodo)) {
        const auto rbnds = al_reverse(ndone);
        const auto fshad = al_if(al_truthy(isstar), [&]() { return nshad; }, [&]() { return xa_sym_set_add_list(xa_cap_let_names(rbnds, nullptr), cshad); });
        if (al_truthy(xa_o2_cse_any_shad_p(watched, fshad))) {
          return xa_o2_cse_rw_cont(al_cons(hd, al_cons(rbnds, body)), rem, rhs, repl, watched);
        } else {
          return xa_o2_cse_rw_list(
            body,
            fshad,
            al_cons(al_list(int64_t{1}, al_list(hd, rbnds)), rem),
            rhs,
            repl,
            watched
          );
        }
      } else {
        const auto bn = al_head(btodo);
        return xa_o2_cse_rw_eval(
          al_nth(int64_t{1}, bn),
          nshad,
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, al_head(bn), nshad, isstar), rem),
          rhs,
          repl,
          watched
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_cse_rw_cont(al_reverse(ndone), rem, rhs, repl, watched);
      } else {
        return xa_o2_cse_rw_list(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          rhs,
          repl,
          watched
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_cse_rw_cont(al_reverse(ndone), rem, rhs, repl, watched);
      } else {
        const auto nxt = al_head(todo);
        return xa_o2_cse_rw_list(
          al_tail(nxt),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{4}, ndone, al_tail(todo), al_head(nxt), al_nth(int64_t{4}, fr)), rem),
          rhs,
          repl,
          watched
        );
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_o2_cse_rw_clauses(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem),
        rhs,
        repl,
        watched
      );
    } else {
      const auto vars = al_nth(int64_t{1}, fr);
      const auto body = al_nth(int64_t{2}, fr);
      const auto nshad = al_nth(int64_t{3}, fr);
      if (al_truthy(xa_o2_cse_any_shad_p(watched, nshad))) {
        return xa_o2_cse_rw_cont(
          al_cons(al_sym("mv-let"), al_cons(vars, al_cons(val, body))),
          rem,
          rhs,
          repl,
          watched
        );
      } else {
        return xa_o2_cse_rw_list(
          body,
          nshad,
          al_cons(al_list(int64_t{1}, al_list(al_sym("mv-let"), vars, val)), rem),
          rhs,
          repl,
          watched
        );
      }
    }
  }
}

/// Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`.
// local
[[nodiscard]] AlVal xa_o2_cse_bnd_rhses(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xa_o2_cse_bnd_rhses(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_nth(int64_t{1}, b), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`.
// local
[[nodiscard]] AlVal xa_o2_cse_later_rhses(auto allb, auto idx, auto cur, auto acc) {
  if (al_is_null(allb)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(allb);
    return xa_o2_cse_later_rhses(
      al_tail(allb),
      idx,
      al_fx_add(cur, int64_t{1}),
      al_if(((cur > idx) && al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_nth(int64_t{1}, b), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols.
// local
[[nodiscard]] AlVal xa_o2_cse_cond_exprs(auto clauses, auto acc) {
  if (al_is_null(clauses)) {
    return acc;
  } else {
    const auto cl = al_head(clauses);
    return xa_o2_cse_cond_exprs(
      al_tail(clauses),
      al_if(al_is_pair(cl), [&]() { return xa_rev_prepend(cl, acc); }, [&]() { return acc; })
    );
  }
}

/// Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls.
// local
[[nodiscard]] AlVal xa_o2_cse_case_exprs(auto clauses, auto acc) {
  if (al_is_null(clauses)) {
    return acc;
  } else {
    const auto cl = al_head(clauses);
    return xa_o2_cse_case_exprs(
      al_tail(clauses),
      al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return xa_rev_prepend(al_tail(cl), acc); }, [&]() { return acc; })
    );
  }
}

/// Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
/// could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
// local
[[nodiscard]] AlVal xa_o2_cse_scope_has_ffi_p(auto stk, auto funs, auto ctxinfo) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(x))) {
      return xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo);
    } else if (al_is_sym(al_head(x)) &&
      (al_equal(al_str(al_head(x)), "quote") || al_equal(al_str(al_head(x)), "__xa_vec_lit"))) {
      return xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo);
    } else if (al_is_sym(al_head(x))) {
      const auto hn = al_str(al_head(x));
      const auto cap = xa_op_required_cap(hn);
      const auto frec = xa_sb_get_val(hn, funs);
      if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        const auto bnds = al_if(al_is_pair(al_tail(x)), [&]() { return al_nth(int64_t{1}, x); }, [&]() { return nullptr; });
        const auto body = al_if(al_is_pair(al_tail(x)), [&]() { return al_tail(al_tail(x)); }, [&]() { return nullptr; });
        return xa_o2_cse_scope_has_ffi_p(
          xa_o2_cse_bnd_rhses(bnds, xa_rev_prepend(body, rem)),
          funs,
          ctxinfo
        );
      } else if (al_equal(hn, "mv-let")) {
        const auto rhs = al_if((al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return nullptr; });
        const auto body = al_if((al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))), [&]() { return al_tail(al_tail(al_tail(x))); }, [&]() { return nullptr; });
        return xa_o2_cse_scope_has_ffi_p(al_cons(rhs, xa_rev_prepend(body, rem)), funs, ctxinfo);
      } else if (al_equal(hn, "cond")) {
        return xa_o2_cse_scope_has_ffi_p(xa_o2_cse_cond_exprs(al_tail(x), rem), funs, ctxinfo);
      } else if (al_equal(hn, "case")) {
        const auto scr = al_if(al_is_pair(al_tail(x)), [&]() { return al_nth(int64_t{1}, x); }, [&]() { return nullptr; });
        const auto cls = al_if(al_is_pair(al_tail(x)), [&]() { return al_tail(al_tail(x)); }, [&]() { return nullptr; });
        return xa_o2_cse_scope_has_ffi_p(al_cons(scr, xa_o2_cse_case_exprs(cls, rem)), funs, ctxinfo);
      } else if (al_equal(hn, "lambda") || al_equal(hn, "fn")) {
        const auto body = al_if(al_is_pair(al_tail(x)), [&]() { return al_tail(al_tail(x)); }, [&]() { return nullptr; });
        return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(body, rem), funs, ctxinfo);
      } else if (al_equal(hn, "set!")) {
        const auto val = al_if((al_is_pair(al_tail(x)) && al_is_pair(al_tail(al_tail(x)))), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return nullptr; });
        return xa_o2_cse_scope_has_ffi_p(al_cons(val, rem), funs, ctxinfo);
      } else if (al_equal(hn, "funcall") || al_equal(hn, "apply")) {
        return true;
      } else if (al_equal(cap, "ffi") || al_equal(cap, "io+ffi")) {
        return true;
      } else if ((!al_is_null(frec)) &&
        al_is_null(xa_o2_funs_pure_raw_p(
          hn,
          funs,
          xa_nth_safe(int64_t{6}, ctxinfo),
          xa_nth_safe(int64_t{7}, ctxinfo),
          al_nth(int64_t{2}, ctxinfo)
        ))) {
        return true;
      } else if (al_is_null(frec) &&
        al_is_null(xa_o2_special_head_p(hn)) &&
        al_is_null(xa_o2_noncall_head_p(hn)) &&
        al_is_null(xa_builtin_info(hn))) {
        return true;
      } else {
        return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(al_tail(x), rem), funs, ctxinfo);
      }
    } else {
      return xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(x, rem), funs, ctxinfo);
    }
  }
}

/// Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
/// rewrites the scope.
[[nodiscard]] AlVal xa_o2_try_cse_in(auto vname, auto rhs, auto scope, auto allb, auto idx, auto isstar, auto oshad, auto rtenv, auto mset, auto globs, auto ctxinfo) {
  if (al_equal(vname, "nil") ||
    al_equal(vname, "t") ||
    (!(al_is_null(xa_sb_has_p(vname, mset)))) ||
    (!(al_is_null(xa_sb_get(al_string_downcase(vname), globs))))) {
    return nullptr;
  } else if (al_is_null(al_is_pair(rhs)) || al_is_null(al_is_sym(al_head(rhs)))) {
    return nullptr;
  } else {
    const auto opname = al_str(al_head(rhs));
    const auto args = al_tail(rhs);
    const auto argc = xa_list_len(args);
    if (al_equal(opname, vname) ||
      al_is_null(xa_o2_cse_op_ok_p(opname, args, argc, oshad, rtenv, mset, ctxinfo))) {
      return nullptr;
    } else {
      const auto ai = xa_o2_cse_args_info(args, vname, rtenv, oshad, mset, globs, al_list(vname, opname));
      if (al_is_null(ai)) {
        return nullptr;
      } else {
        const auto watched = al_tail(ai);
        if (al_is_null(isstar) && al_truthy(xa_o2_cse_other_binds_p(watched, allb, idx, int64_t{0}))) {
          return nullptr;
        } else if ((!al_is_null(ctxinfo)) &&
          (!(al_is_null(xa_sb_get_val(opname, al_nth(int64_t{1}, ctxinfo))))) &&
          al_truthy([&]() -> AlVal {
            const auto chk = al_if(al_is_null(isstar), [&]() { return xa_append_fast(xa_o2_cse_later_rhses(allb, idx, int64_t{0}, nullptr), scope); }, [&]() { return scope; });
            return xa_o2_cse_scope_has_ffi_p(chk, al_nth(int64_t{1}, ctxinfo), ctxinfo);
          }())) {
          return nullptr;
        } else if (al_truthy(xa_o2_cse_occurs_loop(xa_push_exprs_with(nullptr, nullptr, scope), rhs, watched))) {
          return xa_o2_cse_rw_list(scope, nullptr, nullptr, rhs, al_sym(vname), watched);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
/// for copy propagation.
[[nodiscard]] AlVal xa_o2_copy_prop_rhs_p(auto rhs, auto vname, auto mset, auto globs, auto tshad, auto lex) {
  if (al_is_null(rhs)) {
    return true;
  } else if (al_truthy(xa_o2_fixnum_lit_p(rhs))) {
    return true;
  } else if (al_is_pair(rhs) &&
    al_is_sym(al_head(rhs)) &&
    al_equal(al_str(al_head(rhs)), "quote") &&
    al_is_pair(al_tail(rhs)) &&
    al_is_null(al_tail(al_tail(rhs))) &&
    al_is_sym(al_nth(int64_t{1}, rhs))) {
    return true;
  } else if (al_is_sym(rhs)) {
    const auto yn = al_str(rhs);
    if (al_equal(yn, "nil") || (al_equal(yn, "t") && al_is_null(tshad))) {
      return true;
    } else if (al_equal(yn, vname) || al_truthy(xa_o2_special_head_p(yn))) {
      return nullptr;
    } else {
      return (al_is_null(xa_sb_has_p(yn, mset)) &&
        al_is_null(xa_sb_get(al_string_downcase(yn), globs)) &&
        (!(al_is_null(xa_sb_has_p(yn, lex)))));
    }
  } else {
    return nullptr;
  }
}

/// Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites.
[[nodiscard]] AlVal xa_o2_special_head_p(auto hn) {
  return xa_str_in(
    hn,
    "if",
    "and",
    "or",
    "progn",
    "__xa_while",
    "catch-return",
    "return-val",
    "values",
    "with-arena",
    "let",
    "let*",
    "cond",
    "case",
    "mv-let",
    "lambda",
    "__xa_setq",
    "quote",
    "__xa_vec_lit",
    "__xa_uniq"
  );
}

/// Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking.
[[nodiscard]] AlVal xa_o2_copy_prop_sym_name(auto rhs) {
  if (al_is_sym(rhs)) {
    const auto yn = al_str(rhs);
    if (al_equal(yn, "nil")) {
      return nullptr;
    } else {
      return yn;
    }
  } else {
    return nullptr;
  }
}

/// Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
/// and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
[[nodiscard]] AlVal xa_o2_fn_uniq_names(auto fn, auto params, auto body, auto utbl) {
  const auto uhit = al_if(al_is_null(utbl), [&]() { return nullptr; }, [&]() { return xa_uq_utbl_get(fn, utbl); });
  const auto pu = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return nullptr; }, [&]() { return al_head(al_tail(uhit)); });
  return xa_o2_uniq_binders_loop(al_list(body), xa_o2_uniq_param_names(params, pu, nullptr));
}

/// Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set.
[[nodiscard]] AlVal xa_o2_uniq_param_names(auto params, auto pu, auto acc) {
  if (al_is_null(params) || al_is_null(pu)) {
    return acc;
  } else {
    return xa_o2_uniq_param_names(
      al_tail(params),
      al_tail(pu),
      al_if(al_is_null(al_head(pu)), [&]() { return acc; }, [&]() { return xa_avl_put(al_str(al_head(params)), true, acc); })
    );
  }
}

/// Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value.
[[nodiscard]] AlVal xa_uq_wrap_p(auto expr) {
  return (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_equal(al_str(al_head(expr)), "__xa_uniq") &&
    al_is_pair(al_tail(expr)) &&
    al_is_pair(al_tail(al_tail(expr))));
}

/// Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast.
[[nodiscard]] AlVal xa_o2_uniq_bnds_add(auto bnds, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xa_o2_uniq_bnds_add(
      al_tail(bnds),
      [&]() -> AlVal {
        if (al_is_pair(b) &&
          al_is_pair(al_tail(b)) &&
          al_truthy(xa_uq_wrap_p(al_nth(int64_t{1}, b))) &&
          (!(al_is_null(al_nth(int64_t{1}, al_nth(int64_t{1}, b)))))) {
          return xa_avl_put(al_str(xa_mac_bnd_var(b)), true, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body.
[[nodiscard]] AlVal xa_o2_uniq_binders_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(x))) {
      return xa_o2_uniq_binders_loop(rem, acc);
    } else if (al_is_sym(al_head(x)) &&
      (al_equal(al_str(al_head(x)), "quote") || al_equal(al_str(al_head(x)), "__xa_vec_lit"))) {
      return xa_o2_uniq_binders_loop(rem, acc);
    } else if (al_is_sym(al_head(x)) &&
      (al_equal(al_str(al_head(x)), "let") || al_equal(al_str(al_head(x)), "let*")) &&
      al_is_pair(al_tail(x))) {
      return xa_o2_uniq_binders_loop(
        al_cons(al_head(al_tail(x)), al_cons(al_tail(al_tail(x)), rem)),
        xa_o2_uniq_bnds_add(al_head(al_tail(x)), acc)
      );
    } else {
      return xa_o2_uniq_binders_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    }
  }
}

/// Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
/// value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
[[nodiscard]] AlVal xa_o2_uniq_sym_p(auto rhs, auto ctxinfo) {
  return al_and(
    al_is_sym(rhs),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto uset = xa_nth_safe(int64_t{10}, ctxinfo);
        return ((!al_is_null(uset)) && (!(al_is_null(xa_sb_has_p(al_str(rhs), uset)))));
      }();
    }
  );
}

/// Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope.
[[nodiscard]] AlVal xa_o2_var_not_bound_loop(auto stk, auto yn) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(expr))) {
      return xa_o2_var_not_bound_loop(rem, yn);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_o2_var_not_bound_loop(xa_rev_prepend(expr, rem), yn);
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_o2_var_not_bound_loop(rem, yn);
        } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
          if (al_truthy(xa_euv_bnds_has_p(al_head(args), yn))) {
            return nullptr;
          } else {
            return xa_o2_var_not_bound_loop(
              xa_rev_prepend(al_tail(args), xa_push_mc_rhss(al_head(args), rem)),
              yn
            );
          }
        } else if (al_equal(hn, "mv-let")) {
          if (al_truthy(xa_euv_sym_in_list_p(al_head(args), yn))) {
            return nullptr;
          } else {
            return xa_o2_var_not_bound_loop(
              al_cons(al_nth(int64_t{1}, args), xa_rev_prepend(al_tail(al_tail(args)), rem)),
              yn
            );
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_truthy(xa_euv_sym_in_list_p(al_head(args), yn))) {
            return nullptr;
          } else {
            return xa_o2_var_not_bound_loop(xa_rev_prepend(al_tail(args), rem), yn);
          }
        } else if (al_equal(hn, "cond")) {
          return xa_o2_var_not_bound_loop(xa_leaf_cond_push(args, rem), yn);
        } else if (al_equal(hn, "case")) {
          return xa_o2_var_not_bound_loop(
            al_cons(al_head(args), xa_ref_scan_push_case(al_tail(args), rem)),
            yn
          );
        } else if (al_equal(hn, "__xa_setq")) {
          if (al_is_pair(args) && al_is_sym(al_head(args)) && al_equal(al_str(al_head(args)), yn)) {
            return nullptr;
          } else {
            return xa_o2_var_not_bound_loop(
              al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }),
              yn
            );
          }
        } else {
          return xa_o2_var_not_bound_loop(xa_rev_prepend(args, rem), yn);
        }
      }
    }
  }
}

/// Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`.
[[nodiscard]] AlVal xa_o2_var_not_bound_in_p(auto exprs, auto yn) {
  return xa_o2_var_not_bound_loop(exprs, yn);
}

/// Explicit-stack list substitution helper for `-O2` copy propagation.
[[nodiscard]] AlVal xa_o2_subst_list(auto xs, auto shad, auto kstk, auto vname, auto repl) {
  if (al_is_null(xs)) {
    return xa_o2_subst_cont(nullptr, kstk, vname, repl);
  } else {
    return xa_o2_subst_eval(
      al_head(xs),
      shad,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), shad), kstk),
      vname,
      repl
    );
  }
}

/// Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation.
[[nodiscard]] AlVal xa_o2_subst_clauses(auto cls, auto shad, auto kstk, auto vname, auto repl) {
  if (al_is_null(cls)) {
    return xa_o2_subst_cont(nullptr, kstk, vname, repl);
  } else {
    const auto cl0 = al_head(cls);
    return xa_o2_subst_list(
      al_tail(cl0),
      shad,
      al_cons(al_list(int64_t{4}, nullptr, al_tail(cls), al_head(cl0), shad), kstk),
      vname,
      repl
    );
  }
}

/// Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation.
[[nodiscard]] AlVal xa_o2_subst_letstar(auto bnds, auto body, auto shad, auto kstk, auto vname, auto repl) {
  if (al_is_null(bnds)) {
    return xa_o2_subst_list(
      body,
      shad,
      al_cons(al_list(int64_t{1}, al_list(al_sym("let*"), nullptr)), kstk),
      vname,
      repl
    );
  } else {
    const auto b0 = al_head(bnds);
    return xa_o2_subst_eval(
      al_nth(int64_t{1}, b0),
      shad,
      al_cons(al_list(
        int64_t{2},
        al_sym("let*"),
        nullptr,
        al_tail(bnds),
        body,
        al_head(b0),
        shad,
        true
      ), kstk),
      vname,
      repl
    );
  }
}

/// Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`.
[[nodiscard]] AlVal xa_o2_subst_eval(auto expr, auto shad, auto kstk, auto vname, auto repl) {
  if (al_is_sym(expr)) {
    if (al_equal(al_str(expr), vname) && al_is_null(xa_sb_has_p(vname, shad))) {
      return xa_o2_subst_cont(repl, kstk, vname, repl);
    } else {
      return xa_o2_subst_cont(expr, kstk, vname, repl);
    }
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_o2_subst_cont(expr, kstk, vname, repl);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_o2_subst_list(expr, shad, kstk, vname, repl);
    } else {
      const auto hn = al_str(hd);
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_o2_subst_cont(expr, kstk, vname, repl);
      } else {
        return xa_o2_subst_form(hd, hn, args, shad, kstk, vname, repl);
      }
    }
  }
}

/// Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
/// call-position variables.
[[nodiscard]] AlVal xa_o2_noncall_head_p(auto hn) {
  return al_or(
    xa_str_in(
      hn,
      "if",
      "progn",
      "and",
      "or",
      "__xa_while",
      "values",
      "with-arena",
      "catch-return",
      "return-val"
    ),
    [&]() -> AlVal {
      return xa_internal_op_name_p(hn);
    }
  );
}

/// Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
/// to preserve call syntax.
[[nodiscard]] AlVal xa_o2_subst_form(auto hd, auto hn, auto args, auto shad, auto kstk, auto vname, auto repl) {
  if (al_equal(hn, "let")) {
    const auto bnds = al_head(args);
    if (al_is_null(bnds)) {
      return xa_o2_subst_list(
        al_tail(args),
        shad,
        al_cons(al_list(int64_t{1}, al_list(hd, nullptr)), kstk),
        vname,
        repl
      );
    } else {
      const auto b0 = al_head(bnds);
      return xa_o2_subst_eval(
        al_nth(int64_t{1}, b0),
        shad,
        al_cons(al_list(
          int64_t{2},
          hd,
          nullptr,
          al_tail(bnds),
          al_tail(args),
          al_head(b0),
          shad,
          nullptr
        ), kstk),
        vname,
        repl
      );
    }
  } else if (al_equal(hn, "let*")) {
    return xa_o2_subst_letstar(al_head(args), al_tail(args), shad, kstk, vname, repl);
  } else if (al_equal(hn, "cond")) {
    if (al_is_null(args)) {
      return xa_o2_subst_cont(al_list(hd), kstk, vname, repl);
    } else {
      return xa_o2_subst_list(
        al_head(args),
        shad,
        al_cons(al_list(int64_t{3}, nullptr, al_tail(args), shad), al_cons(al_list(int64_t{1}, al_list(hd)), kstk)),
        vname,
        repl
      );
    }
  } else if (al_equal(hn, "case")) {
    return xa_o2_subst_eval(
      al_head(args),
      shad,
      al_cons(al_list(int64_t{5}, hd, al_tail(args), shad), kstk),
      vname,
      repl
    );
  } else if (al_equal(hn, "mv-let")) {
    const auto vars = al_head(args);
    const auto nshad = xa_sym_set_add_list(vars, shad);
    return xa_o2_subst_eval(
      al_nth(int64_t{1}, args),
      shad,
      al_cons(al_list(int64_t{8}, vars, al_tail(al_tail(args)), nshad), kstk),
      vname,
      repl
    );
  } else if (al_equal(hn, "lambda")) {
    const auto nshad = xa_sym_set_add_list(al_head(args), shad);
    return xa_o2_subst_list(
      al_tail(args),
      nshad,
      al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
      vname,
      repl
    );
  } else if (al_equal(hn, "__xa_setq")) {
    return xa_o2_subst_list(
      al_tail(args),
      shad,
      al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
      vname,
      repl
    );
  } else {
    const auto operator_ = [&]() -> AlVal {
      if (al_equal(hn, vname) &&
        al_is_null(xa_sb_has_p(hn, shad)) &&
        al_is_null(xa_o2_special_head_p(hn)) &&
        al_is_null(xa_o2_noncall_head_p(hn))) {
        return al_list(al_sym("progn"), repl);
      } else {
        return hd;
      }
    }();
    return xa_o2_subst_list(
      args,
      shad,
      al_cons(al_list(int64_t{1}, al_list(operator_)), kstk),
      vname,
      repl
    );
  }
}

/// Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses.
[[nodiscard]] AlVal xa_o2_subst_cont(auto val, auto kstk, auto vname, auto repl) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_subst_cont(al_reverse(ndone), rem, vname, repl);
      } else {
        return xa_o2_subst_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          vname,
          repl
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_o2_subst_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem, vname, repl);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto vsym = al_nth(int64_t{5}, fr);
      const auto ndone = al_cons(al_list(vsym, val), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto cshad = al_nth(int64_t{6}, fr);
      const auto isstar = al_nth(int64_t{7}, fr);
      const auto nshad = al_if(al_truthy(isstar), [&]() { return xa_avl_put(al_str(vsym), true, cshad); }, [&]() { return cshad; });
      if (al_is_null(btodo)) {
        const auto rbnds = al_reverse(ndone);
        const auto fshad = al_if(al_truthy(isstar), [&]() { return nshad; }, [&]() { return xa_sym_set_add_list(xa_let_bind_names(rbnds, nullptr), cshad); });
        return xa_o2_subst_list(
          body,
          fshad,
          al_cons(al_list(int64_t{1}, al_list(hd, rbnds)), rem),
          vname,
          repl
        );
      } else {
        const auto bn = al_head(btodo);
        return xa_o2_subst_eval(
          al_nth(int64_t{1}, bn),
          nshad,
          al_cons(al_list(int64_t{2}, hd, ndone, al_tail(btodo), body, al_head(bn), nshad, isstar), rem),
          vname,
          repl
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_subst_cont(al_reverse(ndone), rem, vname, repl);
      } else {
        return xa_o2_subst_list(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem),
          vname,
          repl
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_o2_subst_cont(al_reverse(ndone), rem, vname, repl);
      } else {
        const auto nxt = al_head(todo);
        return xa_o2_subst_list(
          al_tail(nxt),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{4}, ndone, al_tail(todo), al_head(nxt), al_nth(int64_t{4}, fr)), rem),
          vname,
          repl
        );
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_o2_subst_clauses(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem),
        vname,
        repl
      );
    } else {
      return xa_o2_subst_list(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_sym("mv-let"), al_nth(int64_t{1}, fr), val)), rem),
        vname,
        repl
      );
    }
  }
}

/// Top-level entry point substituting `vname -> repl` across a list of expressions.
[[nodiscard]] AlVal xa_o2_subst_exprs(auto exprs, auto vname, auto repl) {
  return xa_o2_subst_list(exprs, nullptr, nullptr, vname, repl);
}

/// Tests whether a binding list introduces a binding for `nm`.
[[nodiscard]] AlVal xa_o2_bnd_names_has_p(auto bnds, auto nm) {
  if (al_is_null(bnds)) {
    return nullptr;
  } else if (al_equal(al_str(xa_mac_bnd_var(al_head(bnds))), nm)) {
    return true;
  } else {
    return xa_o2_bnd_names_has_p(al_tail(bnds), nm);
  }
}

/// Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation.
[[nodiscard]] AlVal xa_o2_try_copy_prop_let(auto vname, auto rhs, auto allb, auto idx, auto body, auto mset, auto globs, auto tshad, auto lex) {
  if ((!(al_is_null(xa_sb_has_p(vname, mset)))) ||
    al_truthy(xa_o2_let_other_binds_p(allb, idx, int64_t{0}, vname))) {
    return nullptr;
  } else if (al_is_null(xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex))) {
    return nullptr;
  } else {
    const auto yn = xa_o2_copy_prop_sym_name(rhs);
    if (al_is_null(yn) ||
      (al_is_null(xa_o2_let_other_binds_p(allb, idx, int64_t{0}, yn)) &&
        al_truthy(xa_o2_var_not_bound_in_p(body, yn)))) {
      return al_cons(true, xa_o2_subst_exprs(body, vname, rhs));
    } else {
      return nullptr;
    }
  }
}

/// Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body.
[[nodiscard]] AlVal xa_o2_try_copy_prop_letstar(auto vname, auto rhs, auto scope, auto mset, auto globs, auto tshad, auto lex) {
  if (!(al_is_null(xa_sb_has_p(vname, mset)))) {
    return nullptr;
  } else if (al_is_null(xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex))) {
    return nullptr;
  } else {
    const auto yn = xa_o2_copy_prop_sym_name(rhs);
    if (al_is_null(yn) || al_truthy(xa_o2_var_not_bound_in_p(scope, yn))) {
      return al_cons(true, xa_o2_subst_exprs(scope, vname, rhs));
    } else {
      return nullptr;
    }
  }
}

/// Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`.
[[nodiscard]] AlVal xa_o2_all_trapfree_pure_rhss_p(auto bnds, auto shad) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_is_pair(al_tail(b)) &&
      al_truthy(xa_o2_trapfree_pure_p(al_nth(int64_t{1}, b), shad))) {
      return xa_o2_all_trapfree_pure_rhss_p(al_tail(bnds), shad);
    } else {
      return nullptr;
    }
  }
}

/// Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
/// all paths check bounds.
[[nodiscard]] AlVal xa_o2_try_sink_slice(auto vname, auto rhs, auto scope, auto mset, auto globs, auto rhs_shad, auto body_shad) {
  if (!(al_is_null(xa_o2_shadowed_p("slice", rhs_shad)))) {
    return nullptr;
  } else {
    const auto sl = xa_o2_slice_call_p(rhs);
    if (al_is_null(sl)) {
      return nullptr;
    } else {
      const auto s = al_nth(int64_t{0}, sl);
      const auto i = al_nth(int64_t{1}, sl);
      const auto j = al_nth(int64_t{2}, sl);
      if (al_truthy(xa_o2_simple_imm_p(s, vname, mset, globs, rhs_shad)) &&
        al_truthy(xa_o2_simple_imm_p(i, vname, mset, globs, rhs_shad)) &&
        al_truthy(xa_o2_simple_imm_p(j, vname, mset, globs, rhs_shad))) {
        const auto sn = xa_o2_imm_name(s);
        const auto in = xa_o2_imm_name(i);
        const auto jn = xa_o2_imm_name(j);
        const auto shads = al_cons(nullptr, xa_avl_put(vname, true, body_shad));
        const auto sc = xa_o2_sc_seq(
          scope,
          al_cons(int64_t{0}, int64_t{1}),
          shads,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          vname,
          sn,
          in,
          jn
        );
        if ((!al_is_null(sc)) && (al_head(sc) <= int64_t{1})) {
          const auto rw = xa_o2_srw_list(scope, shads, nullptr, vname, s, i, j);
          if (al_equal(al_tail(sc), int64_t{2})) {
            return rw;
          } else {
            return al_cons(al_list(al_sym("__xa_slice_chk"), s, i, j), rw);
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one.
[[nodiscard]] AlVal xa_tr_bimpl_chead(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xa_asm_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    return al_string_downcase(al_str(al_head(ty)));
  } else {
    return nullptr;
  }
}

/// Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
/// target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
/// linker reject two units implementing one trait for one whole constructor.
[[nodiscard]] AlVal xa_tr_impl_any_meta(auto f, auto hdr) {
  if (al_truthy(xa_tr_pimpl_form_p(f))) {
    const auto th = al_nth(int64_t{2}, f);
    return xa_tr_impl_meta(
      f,
      al_string_downcase(al_str(al_head(th))),
      xa_tr_bimpl_chead(al_if(al_is_pair(al_tail(th)), [&]() { return al_nth(int64_t{1}, th); }, [&]() { return nullptr; })),
      al_nth(int64_t{1}, f)
    );
  } else if (al_is_pair(hdr) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    al_is_pair(al_tail(hdr))) {
    return xa_tr_impl_meta(
      f,
      al_string_downcase(al_str(al_head(hdr))),
      xa_tr_tyname(al_nth(int64_t{1}, hdr)),
      nullptr
    );
  } else {
    return nullptr;
  }
}

/// Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
/// holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
/// or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
[[nodiscard]] AlVal xa_typ_scalar_pred_fact(auto name, auto truth) {
  if (al_truthy(truth)) {
    if (al_equal(name, "numberp")) {
      return "#int";
    } else {
      return xa_typ_scalar_pred_target(name);
    }
  } else if (al_equal(name, "f64p")) {
    return "!f64";
  } else if (al_equal(name, "integerp") || al_equal(name, "numberp")) {
    return "!int";
  } else {
    return nullptr;
  }
}

/// Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
/// ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
[[nodiscard]] AlVal xa_typ_pred_refine_fact(auto tp, auto tgt) {
  if (al_equal(tgt, "!f64")) {
    if (al_equal(tp, "num")) {
      return "int";
    } else if (al_equal(tp, "opt:num")) {
      return "opt:int";
    } else {
      return tp;
    }
  } else if (al_equal(tgt, "!int")) {
    if (al_equal(tp, "num")) {
      return "f64";
    } else if (al_equal(tp, "opt:num")) {
      return "opt:f64";
    } else {
      return tp;
    }
  } else if (al_equal(tgt, "#int")) {
    if (al_equal(tp, "num") || al_equal(tp, "opt:num")) {
      return "int";
    } else {
      return tp;
    }
  } else {
    return xa_typ_pred_refine_one(tp, tgt);
  }
}

/// Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
/// denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
/// exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
/// their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
[[nodiscard]] AlVal xa_gtyp_narrow_pred_num(auto bn, auto cur0, auto truth, auto st0) {
  const auto cur = xa_gtyp_narrow_canon(cur0, nullptr);
  const auto isopt = (al_is_pair(cur) && al_equal(al_head(cur), "?"));
  const auto inner = al_if(al_truthy(isopt), [&]() { return al_nth(int64_t{1}, cur); }, [&]() { return cur; });
  if ((!(al_equal(inner, "num"))) || al_is_null(xa_gtyp_narrow_pred_bn_p(bn))) {
    return xa_gtyp_narrow_pred_type(bn, cur, truth, st0);
  } else if (al_is_null(truth)) {
    return xa_gtyp_narrow_or_pred(bn, al_list("int", "f64"), isopt, nullptr, st0);
  } else if (al_equal(bn, "numberp")) {
    return al_cons(true, "int");
  } else {
    return xa_gtyp_narrow_pred_type(bn, cur, truth, st0);
  }
}

/// Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
/// nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
[[nodiscard]] AlVal xa_gtyp_narrow_canon(auto cur, auto opt) {
  if (al_is_pair(cur) && al_equal(al_head(cur), "?") && al_is_pair(al_tail(cur))) {
    return xa_gtyp_narrow_canon(al_nth(int64_t{1}, cur), true);
  } else if (al_equal(cur, int64_t{0}) || al_equal(cur, "any")) {
    return nullptr;
  } else if (al_truthy(opt)) {
    return xa_gtyp_mk_opt(cur);
  } else {
    return cur;
  }
}

/// Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
/// `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
/// reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
/// an f64, so a nullable `(? T)` is dead exactly when `T` is.
[[nodiscard]] AlVal xa_gtyp_f64p_kind(auto tp0, auto subst) {
  const auto tp = xa_gtyp_deref(tp0, subst);
  const auto isopt = (al_is_pair(tp) && al_equal(al_head(tp), "?"));
  const auto in = al_if(al_truthy(isopt), [&]() { return xa_gtyp_deref(al_nth(int64_t{1}, tp), subst); }, [&]() { return tp; });
  if (al_truthy(isopt) && al_is_pair(in) && al_equal(al_head(in), "?")) {
    return xa_gtyp_f64p_kind(in, subst);
  } else if (al_truthy(xa_mty_nt_member_p(in, xa_sb_get_val(" ?st0", subst)))) {
    return al_sym("keep");
  } else if (al_is_null(in) ||
    al_equal(in, int64_t{0}) ||
    al_truthy(xa_str_in(in, "f64", "float", "any", "__err__", "__unk__", "num"))) {
    return al_sym("f64");
  } else if (al_is_pair(in) && al_equal(al_head(in), "uv")) {
    if (al_truthy(isopt)) {
      return al_sym("f64");
    } else {
      return al_sym("keep");
    }
  } else if (al_is_pair(in)) {
    if (al_truthy(xa_str_in(al_head(in), "g", "fn", "h", "values"))) {
      return al_sym("dead");
    } else {
      return al_sym("keep");
    }
  } else {
    return al_sym("dead");
  }
}

