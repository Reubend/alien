// [Alien pure view (cpp) | 102 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err);
[[nodiscard]] AlVal xa_be_x64_count_param_tys(auto params, auto ng, auto nf);
[[nodiscard]] AlVal xa_be_x64_tramp_catch_barrier_onto(auto c_sym, auto acc);
[[nodiscard]] AlVal xa_be_x64_tramp_clear_err_onto(auto l_skip, auto acc);

/// Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
[[nodiscard]] AlVal xa_be_x64_tramp_nil_slots(auto idx, auto m, auto acc) {
  if (idx >= m) {
    return acc;
  } else {
    return xa_be_x64_tramp_nil_slots(
      al_fx_add(idx, int64_t{1}),
      m,
      al_cons(al_list(
        int64_t{142},
        int64_t{5},
        al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8})),
        int64_t{7}
      ), acc)
    );
  }
}

/// Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc(auto offs, auto idx, auto base_off, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto tc_off = al_head(offs);
    const auto slot_off = al_fx_sub(base_off, al_fx_mul(idx, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, tc_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{5}, slot_off, int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_save_tc(al_tail(offs), al_fx_add(idx, int64_t{1}), base_off, _x_th_3);
  }
}

/// Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
[[nodiscard]] AlVal xa_be_x64_tramp_restore_tc(auto offs, auto idx, auto base_off, auto acc) {
  if (al_is_null(offs)) {
    return acc;
  } else {
    const auto tc_off = al_head(offs);
    const auto slot_off = al_fx_sub(base_off, al_fx_mul(idx, int64_t{8}));
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, slot_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, tc_off, int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_restore_tc(al_tail(offs), al_fx_add(idx, int64_t{1}), base_off, _x_th_3);
  }
}

/// Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
/// skips wrgsbase / arch_prctl when old_gs == tc (already installed).
[[nodiscard]] AlVal xa_be_x64_tramp_emit_gs_restore(auto lprctl, auto ldone, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{128}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{70032}, int64_t{11}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, int64_t{112}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{120}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{22}, int64_t{6}, int64_t{11}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "e", ldone), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{5}, "e", lprctl), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{178}, int64_t{6}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{7}, ldone), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{0}, lprctl), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{4}, int64_t{0}, int64_t{158}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{4}, int64_t{7}, int64_t{4097}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{53}), _x_th_15);
  return al_cons(al_list(int64_t{0}, ldone), _x_th_16);
}

/// Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
[[nodiscard]] AlVal xa_be_x64_tramp_save_gprs(auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto reg = al_nth(i, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
    return xa_be_x64_tramp_save_gprs(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(int64_t{3}, int64_t{4}, al_fx_mul(i, int64_t{8}), reg), acc)
    );
  }
}

/// Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
[[nodiscard]] AlVal xa_be_x64_tramp_save_fprs(auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_x64_tramp_save_fprs(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_list(int64_t{96}, int64_t{4}, al_fx_add(int64_t{48}, al_fx_mul(i, int64_t{8})), i), acc)
    );
  }
}

/// Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
[[nodiscard]] AlVal xa_be_x64_tramp_load_alien_args(auto idx, auto n, auto acc) {
  if (idx >= n) {
    if (n > int64_t{6}) {
      return al_cons(al_list(int64_t{150}, int64_t{200}, al_fx_sub(n, int64_t{6})), acc);
    } else {
      return acc;
    }
  } else {
    const auto slot_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    if (idx < int64_t{6}) {
      const auto reg = al_nth(idx, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      return xa_be_x64_tramp_load_alien_args(
        al_fx_add(idx, int64_t{1}),
        n,
        al_cons(al_list(int64_t{2}, reg, int64_t{5}, slot_off), acc)
      );
    } else {
      const auto ex_off = al_fx_add(int64_t{512}, al_fx_mul(al_fx_sub(idx, int64_t{6}), int64_t{8}));
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, slot_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, ex_off, int64_t{11}), _x_th_2);
      return xa_be_x64_tramp_load_alien_args(al_fx_add(idx, int64_t{1}), n, _x_th_3);
    }
  }
}

/// Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
/// inlining the fixnum fast path for i64/int/u64/c-ptr returns.
[[nodiscard]] AlVal xa_be_x64_tramp_unmarshal_ret(auto ret_ty, auto outer_off, auto c_sym, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    const auto l_sl = al_cat(".Ltramp_ri64s_", c_sym);
    const auto l_dn = al_cat(".Ltramp_ri64d_", c_sym);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{10}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{5}, "ne", l_sl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{7}, l_dn), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_sl), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i64"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_dn), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_12);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_13);
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    const auto l_sl = al_cat(".Ltramp_ru64s_", c_sym);
    const auto l_dn = al_cat(".Ltramp_ru64d_", c_sym);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{10}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{5}, "ne", l_sl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{10}, int64_t{7}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "l", l_sl), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{7}, l_dn), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_sl), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u64"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{0}, l_dn), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_14);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_15);
  } else if (al_equal(ret_ty, "i32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "bool")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_6);
  } else if (al_equal(ret_ty, "f64")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{96}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "f32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{117}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_4);
    return al_cons(al_list(int64_t{115}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_5);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty)));
  }
}

/// Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_opts(auto export_decl, [[maybe_unused]] auto lib_pfx, auto alien_fn_lbl) {
  return xa_be_x64_emit_export_c_tramp_sysv_v2_err(
    xa_ffi_exp_c_sym(export_decl),
    al_if(al_is_str(alien_fn_lbl), [&]() { return alien_fn_lbl; }, [&]() { return al_str(xa_ffi_exp_alien_fn(export_decl)); }),
    xa_ffi_exp_params(export_decl),
    al_str(xa_ffi_exp_ret(export_decl)),
    nullptr,
    xa_ffi_exp_on_error(export_decl)
  );
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl(auto export_decl, auto lib_pfx, auto alien_fn_lbl) {
  return xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, alien_fn_lbl);
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp(auto export_decl, auto lib_pfx) {
  return xa_be_x64_emit_export_c_tramp_lbl(
    export_decl,
    lib_pfx,
    al_str(xa_ffi_exp_alien_fn(export_decl))
  );
}

/// Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
[[nodiscard]] AlVal xa_be_x64_emit_eb_lifecycle_wrappers(auto pfx) {
  return al_list(
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_registry_init")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_registry_init"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_bind_registry")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_bind_registry"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_disable_host_reg")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_disable_host_reg"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_set_va_cap")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_set_va_cap"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_reserve")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_reserve"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_release")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_release"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_va_quarantine_raw")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_va_quarantine_raw"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_register")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_register"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_pin")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_pin"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_unpin")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_unpin"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_revoke")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_revoke"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_force_revoke_tag")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_force_revoke_tag"),
    al_list(int64_t{0}, al_cat(pfx, "alien_ext_bytes_force_revoke_thread")),
    al_list(int64_t{7}, "rt_lib_ext_bytes_force_revoke_thread")
  );
}

/// Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers_opt(auto lib_pfx, auto eb_p) {
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  return xa_append_fast(
    al_if(al_truthy(eb_p), [&]() { return xa_be_x64_emit_eb_lifecycle_wrappers(pfx); }, [&]() { return nullptr; }),
    al_list(
      al_list(int64_t{0}, al_cat(pfx, "alien_abi_version")),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_init")),
      al_list(int64_t{7}, "rt_lib_init"),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_thread_detach")),
      al_list(int64_t{7}, "rt_lib_thread_detach"),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_thread_trim")),
      al_list(int64_t{7}, "rt_lib_thread_trim"),
      al_list(int64_t{0}, al_cat(pfx, "alien_lib_shutdown")),
      al_list(int64_t{7}, "rt_lib_shutdown"),
      al_list(int64_t{0}, al_cat(pfx, "alien_last_error")),
      al_list(int64_t{7}, "rt_lib_last_error"),
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{7}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "pthread_getspecific"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{0}, ".Lrt_lib_enter_got"),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{28}, int64_t{11}, int64_t{11}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_prctl"),
      al_list(int64_t{177}, int64_t{2}),
      al_list(int64_t{22}, int64_t{0}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_gs_done"),
      al_list(int64_t{178}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_lib_enter_gs_done"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{9}, "rt_lib_attach_tc_slow"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_got"),
      al_list(int64_t{163}, int64_t{2}, int64_t{2}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_prctl"),
      al_list(int64_t{1}, int64_t{8}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
      al_list(int64_t{1}, int64_t{6}, int64_t{4}),
      al_list(int64_t{53}),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{22}, int64_t{8}, int64_t{2}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_prdone"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{1}, int64_t{6}, int64_t{8}),
      al_list(int64_t{53}),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_lib_enter_prdone"),
      al_list(int64_t{1}, int64_t{0}, int64_t{8}),
      al_list(int64_t{11}, int64_t{4}, int64_t{24}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, "rt_lib_run_init_on_tc"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_init_gs_prctl"),
      al_list(int64_t{177}, int64_t{2}),
      al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{2}),
      al_list(int64_t{178}, int64_t{7}),
      al_list(int64_t{7}, ".Lrt_init_gs_done"),
      al_list(int64_t{0}, ".Lrt_init_gs_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
      al_list(int64_t{1}, int64_t{6}, int64_t{4}),
      al_list(int64_t{53}),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{8}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_init_gs_done"),
      al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
      al_list(int64_t{71}, int64_t{70032}, int64_t{2}),
      al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
      al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
      al_list(int64_t{4}, int64_t{3}, int64_t{7}),
      al_list(int64_t{4}, int64_t{14}, int64_t{7}),
      al_list(int64_t{4}, int64_t{15}, int64_t{7}),
      al_list(int64_t{1}, int64_t{10}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
      al_list(int64_t{71}, int64_t{344}, int64_t{5}),
      al_list(int64_t{71}, int64_t{352}, int64_t{4}),
      al_list(int64_t{15}, int64_t{11}, ".Lrt_init_catch"),
      al_list(int64_t{71}, int64_t{360}, int64_t{11}),
      al_list(int64_t{150}, int64_t{320}, int64_t{3}),
      al_list(int64_t{9}, "rt_lib_init_globals_on_tc"),
      al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
      al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{4}, int64_t{3}, int64_t{0}),
      al_list(int64_t{7}, ".Lrt_init_restore_gs"),
      al_list(int64_t{0}, ".Lrt_init_catch"),
      al_list(int64_t{4}, int64_t{3}, int64_t{7}),
      al_list(int64_t{4}, int64_t{14}, int64_t{7}),
      al_list(int64_t{4}, int64_t{15}, int64_t{7}),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_ffi_set_last_err_val"),
      al_list(int64_t{4}, int64_t{7}, int64_t{0}),
      al_list(int64_t{9}, "rt_ffi_cleanup_unwind"),
      al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
      al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{10}),
      al_list(int64_t{4}, int64_t{3}, int64_t{-1}),
      al_list(int64_t{0}, ".Lrt_init_restore_gs"),
      al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_init_rs_prctl"),
      al_list(int64_t{178}, int64_t{6}),
      al_list(int64_t{7}, ".Lrt_init_done"),
      al_list(int64_t{0}, ".Lrt_init_rs_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_init_done"),
      al_list(int64_t{1}, int64_t{0}, int64_t{3}),
      al_list(int64_t{11}, int64_t{4}, int64_t{24}),
      al_list(int64_t{19}, int64_t{15}),
      al_list(int64_t{19}, int64_t{14}),
      al_list(int64_t{19}, int64_t{13}),
      al_list(int64_t{19}, int64_t{12}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{19}, int64_t{3}),
      al_list(int64_t{21})
    )
  );
}

/// Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
[[nodiscard]] AlVal xa_be_x64_emit_lib_lifecycle_wrappers(auto lib_pfx) {
  return xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true);
}

/// Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
[[nodiscard]] AlVal xa_be_x64_pthread_sa_link_ir() {
  return al_list(
    al_list(int64_t{3}, int64_t{3}, int64_t{70088}, int64_t{4}),
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_thr_sa_lk1"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_in"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_thr_sa_lk1"),
    al_list(int64_t{0}, ".Lrt_thr_sa_in"),
    al_list(int64_t{16}, int64_t{10}, "rt_sa_thr_head"),
    al_list(int64_t{3}, int64_t{3}, int64_t{70096}, int64_t{10}),
    al_list(int64_t{142}, int64_t{3}, int64_t{70104}, int64_t{0}),
    al_list(int64_t{28}, int64_t{10}, int64_t{10}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_h1"),
    al_list(int64_t{3}, int64_t{10}, int64_t{70104}, int64_t{3}),
    al_list(int64_t{0}, ".Lrt_thr_sa_h1"),
    al_list(int64_t{17}, "rt_sa_thr_head", int64_t{3}),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0})
  );
}

/// Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
[[nodiscard]] AlVal xa_be_x64_pthread_sa_unlink_ir() {
  return al_list(
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_thr_sa_lk2"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_out"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_thr_sa_lk2"),
    al_list(int64_t{0}, ".Lrt_thr_sa_out"),
    al_list(int64_t{2}, int64_t{10}, int64_t{3}, int64_t{70104}),
    al_list(int64_t{2}, int64_t{9}, int64_t{3}, int64_t{70096}),
    al_list(int64_t{28}, int64_t{10}, int64_t{10}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_unh"),
    al_list(int64_t{3}, int64_t{10}, int64_t{70096}, int64_t{9}),
    al_list(int64_t{7}, ".Lrt_thr_sa_unn"),
    al_list(int64_t{0}, ".Lrt_thr_sa_unh"),
    al_list(int64_t{17}, "rt_sa_thr_head", int64_t{9}),
    al_list(int64_t{0}, ".Lrt_thr_sa_unn"),
    al_list(int64_t{28}, int64_t{9}, int64_t{9}),
    al_list(int64_t{5}, "e", ".Lrt_thr_sa_done"),
    al_list(int64_t{3}, int64_t{9}, int64_t{70104}, int64_t{10}),
    al_list(int64_t{0}, ".Lrt_thr_sa_done"),
    al_list(int64_t{142}, int64_t{3}, int64_t{70096}, int64_t{0}),
    al_list(int64_t{142}, int64_t{3}, int64_t{70104}, int64_t{0}),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0})
  );
}

/// Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
/// `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
[[nodiscard]] AlVal xa_be_x64_emit_pthread_start_tramp(auto sa_p) {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_thr_pthread_start"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{2}, int64_t{3}, int64_t{7}, int64_t{16}),
      al_list(int64_t{3}, int64_t{3}, int64_t{0}, int64_t{3}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{24}),
      al_list(int64_t{3}, int64_t{3}, int64_t{70032}, int64_t{0}),
      al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_thr_start_prctl"),
      al_list(int64_t{178}, int64_t{3}),
      al_list(int64_t{7}, ".Lrt_thr_start_gs"),
      al_list(int64_t{0}, ".Lrt_thr_start_prctl"),
      al_list(int64_t{4}, int64_t{0}, int64_t{158}),
      al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
      al_list(int64_t{1}, int64_t{6}, int64_t{3}),
      al_list(int64_t{53}),
      al_list(int64_t{0}, ".Lrt_thr_start_gs"),
      al_list(int64_t{70}, int64_t{12}, int64_t{16}),
      al_list(int64_t{70}, int64_t{13}, int64_t{24}),
      al_list(int64_t{70}, int64_t{0}, int64_t{504}),
      al_list(int64_t{10}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_thr_start_slok"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{12}, int64_t{0}, int64_t{262144}),
      al_list(int64_t{71}, int64_t{504}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_thr_start_slok")
    ),
    xa_append_fast(
      al_if(al_truthy(sa_p), [&]() { return xa_be_x64_pthread_sa_link_ir(); }, [&]() { return nullptr; }),
      xa_append_fast(
        al_list(
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}),
          al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{8}),
          al_list(int64_t{4}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{3}, int64_t{7}),
          al_list(int64_t{4}, int64_t{14}, int64_t{7}),
          al_list(int64_t{4}, int64_t{15}, int64_t{7}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{70}, int64_t{3}, int64_t{0})
        ),
        xa_append_fast(
          al_if(al_truthy(sa_p), [&]() { return xa_be_x64_pthread_sa_unlink_ir(); }, [&]() { return nullptr; }),
          al_list(
            al_list(int64_t{2}, int64_t{6}, int64_t{3}, int64_t{70032}),
            al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
            al_list(int64_t{10}, int64_t{11}, int64_t{0}),
            al_list(int64_t{5}, "e", ".Lrt_thr_end_prctl"),
            al_list(int64_t{178}, int64_t{6}),
            al_list(int64_t{7}, ".Lrt_thr_end_gs"),
            al_list(int64_t{0}, ".Lrt_thr_end_prctl"),
            al_list(int64_t{4}, int64_t{0}, int64_t{158}),
            al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
            al_list(int64_t{53}),
            al_list(int64_t{0}, ".Lrt_thr_end_gs"),
            al_list(int64_t{11}, int64_t{4}, int64_t{24}),
            al_list(int64_t{19}, int64_t{15}),
            al_list(int64_t{19}, int64_t{14}),
            al_list(int64_t{19}, int64_t{13}),
            al_list(int64_t{19}, int64_t{12}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{19}, int64_t{3}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21})
          )
        )
      )
    )
  );
}

/// Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
/// rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
[[nodiscard]] AlVal xa_be_x64_emit_pthread_start_tramp_r15(auto sa_p) {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_thr_pthread_start"),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{7}),
      al_list(int64_t{2}, int64_t{15}, int64_t{7}, int64_t{16}),
      al_list(int64_t{3}, int64_t{15}, int64_t{0}, int64_t{15}),
      al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{24}),
      al_list(int64_t{3}, int64_t{15}, int64_t{70032}, int64_t{0}),
      al_list(int64_t{70}, int64_t{12}, int64_t{16}),
      al_list(int64_t{70}, int64_t{13}, int64_t{24}),
      al_list(int64_t{70}, int64_t{0}, int64_t{504}),
      al_list(int64_t{10}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "ne", ".Lrt_thr_start_slok"),
      al_list(int64_t{1}, int64_t{0}, int64_t{4}),
      al_list(int64_t{12}, int64_t{0}, int64_t{262144}),
      al_list(int64_t{71}, int64_t{504}, int64_t{0}),
      al_list(int64_t{0}, ".Lrt_thr_start_slok")
    ),
    xa_append_fast(
      al_if(al_truthy(sa_p), [&]() { return al_cons(al_list(int64_t{1}, int64_t{3}, int64_t{15}), xa_be_x64_pthread_sa_link_ir()); }, [&]() { return nullptr; }),
      xa_append_fast(
        al_list(
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}),
          al_list(int64_t{2}, int64_t{7}, int64_t{10}, int64_t{8}),
          al_list(int64_t{4}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{3}, int64_t{7}),
          al_list(int64_t{4}, int64_t{14}, int64_t{7}),
          al_list(int64_t{59}, int64_t{0})
        ),
        xa_append_fast(
          al_if(al_truthy(sa_p), [&]() { return al_cons(al_list(int64_t{1}, int64_t{3}, int64_t{15}), xa_be_x64_pthread_sa_unlink_ir()); }, [&]() { return nullptr; }),
          al_list(
            al_list(int64_t{11}, int64_t{4}, int64_t{24}),
            al_list(int64_t{19}, int64_t{15}),
            al_list(int64_t{19}, int64_t{14}),
            al_list(int64_t{19}, int64_t{13}),
            al_list(int64_t{19}, int64_t{12}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{19}, int64_t{3}),
            al_list(int64_t{163}, int64_t{0}, int64_t{0}),
            al_list(int64_t{21})
          )
        )
      )
    )
  );
}

/// Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
[[nodiscard]] AlVal xa_be_x64_emit_tc_r15_run_init() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_run_init_on_tc"),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{18}, int64_t{12}),
    al_list(int64_t{18}, int64_t{13}),
    al_list(int64_t{18}, int64_t{14}),
    al_list(int64_t{18}, int64_t{15}),
    al_list(int64_t{12}, int64_t{4}, int64_t{8}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{1}, int64_t{15}, int64_t{7}),
    al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
    al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{1}, int64_t{10}, int64_t{4}),
    al_list(int64_t{4}, int64_t{11}, int64_t{0}),
    al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{12}, int64_t{4}, int64_t{24}),
    al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
    al_list(int64_t{71}, int64_t{344}, int64_t{5}),
    al_list(int64_t{71}, int64_t{352}, int64_t{4}),
    al_list(int64_t{15}, int64_t{11}, ".Lrt_init_catch"),
    al_list(int64_t{71}, int64_t{360}, int64_t{11}),
    al_list(int64_t{150}, int64_t{320}, int64_t{3}),
    al_list(int64_t{9}, "rt_lib_init_globals_on_tc"),
    al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
    al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
    al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{10}),
    al_list(int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(int64_t{7}, ".Lrt_init_done"),
    al_list(int64_t{0}, ".Lrt_init_catch"),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{1}, int64_t{7}, int64_t{0}),
    al_list(int64_t{9}, "rt_ffi_set_last_err_val"),
    al_list(int64_t{4}, int64_t{7}, int64_t{0}),
    al_list(int64_t{9}, "rt_ffi_cleanup_unwind"),
    al_list(int64_t{71}, int64_t{70016}, int64_t{12}),
    al_list(int64_t{71}, int64_t{70024}, int64_t{13}),
    al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
    al_list(int64_t{1}, int64_t{4}, int64_t{10}),
    al_list(int64_t{4}, int64_t{0}, int64_t{-1}),
    al_list(int64_t{0}, ".Lrt_init_done"),
    al_list(int64_t{11}, int64_t{4}, int64_t{8}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21})
  );
}

/// Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
/// tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_posix_r15_lib_helpers() {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{7}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "pthread_getspecific"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{7}, "rt_lib_attach_tc_slow")
    ),
    xa_be_x64_emit_tc_r15_run_init()
  );
}

/// Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
/// + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
/// `rt_lib_run_init_on_tc`.
[[nodiscard]] AlVal xa_be_x64_emit_win64_lib_helpers() {
  return xa_append_fast(
    al_list(
      al_list(int64_t{0}, "rt_lib_enter"),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{16}, int64_t{0}, "rt_lib_init_state"),
      al_list(int64_t{10}, int64_t{0}, int64_t{1}),
      al_list(int64_t{5}, "ne", ".Lrt_lib_enter_slow"),
      al_list(int64_t{16}, int64_t{1}, "rt_lib_tc_key"),
      al_list(int64_t{9}, "TlsGetValue"),
      al_list(int64_t{28}, int64_t{0}, int64_t{0}),
      al_list(int64_t{5}, "e", ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{40}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lrt_lib_enter_slow"),
      al_list(int64_t{11}, int64_t{4}, int64_t{40}),
      al_list(int64_t{7}, "rt_lib_attach_tc_slow")
    ),
    xa_be_x64_emit_tc_r15_run_init()
  );
}

/// Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
/// lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
/// `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
[[nodiscard]] AlVal xa_be_x64_standalone_cb_enter_sysv_ir() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_enter"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_main_tc"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{16}, int64_t{1}, "rt_sa_main_sp_hi"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_thr"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_ok"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_ok"),
    al_list(int64_t{0}, ".Lrt_sa_enter_thr"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_thr_head"),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{15}, int64_t{11}, "rt_sa_thr_lock"),
    al_list(int64_t{0}, ".Lrt_sa_enter_lk"),
    al_list(int64_t{4}, int64_t{1}, int64_t{1}),
    al_list(int64_t{73}, int64_t{11}, int64_t{0}, int64_t{1}),
    al_list(int64_t{28}, int64_t{1}, int64_t{1}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_scan"),
    al_list(int64_t{75}),
    al_list(int64_t{7}, ".Lrt_sa_enter_lk"),
    al_list(int64_t{0}, ".Lrt_sa_enter_scan"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_thr_head"),
    al_list(int64_t{0}, ".Lrt_sa_enter_lp"),
    al_list(int64_t{28}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_unlk_fail"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{70088}),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_nxt"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_found"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_found"),
    al_list(int64_t{0}, ".Lrt_sa_enter_nxt"),
    al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{70096}),
    al_list(int64_t{7}, ".Lrt_sa_enter_lp"),
    al_list(int64_t{0}, ".Lrt_sa_enter_found"),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_ok"),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_prctl"),
    al_list(int64_t{177}, int64_t{2}),
    al_list(int64_t{22}, int64_t{2}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_ret"),
    al_list(int64_t{178}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_ret"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_prctl"),
    al_list(int64_t{1}, int64_t{8}, int64_t{0}),
    al_list(int64_t{12}, int64_t{4}, int64_t{16}),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
    al_list(int64_t{1}, int64_t{6}, int64_t{4}),
    al_list(int64_t{53}),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
    al_list(int64_t{22}, int64_t{2}, int64_t{8}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_prdone"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{1}, int64_t{6}, int64_t{8}),
    al_list(int64_t{53}),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_prdone"),
    al_list(int64_t{1}, int64_t{0}, int64_t{8}),
    al_list(int64_t{11}, int64_t{4}, int64_t{16}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_unlk_fail"),
    al_list(int64_t{142}, int64_t{11}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lrt_sa_enter_fail"),
    al_list(int64_t{163}, int64_t{0}, int64_t{0}),
    al_list(int64_t{163}, int64_t{2}, int64_t{2}),
    al_list(int64_t{21})
  );
}

/// Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
[[nodiscard]] AlVal xa_be_x64_standalone_cb_enter_tcr15_ir() {
  return al_list(
    al_list(int64_t{0}, "rt_lib_enter"),
    al_list(int64_t{16}, int64_t{0}, "rt_sa_main_tc"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lrt_sa_enter_fail"),
    al_list(int64_t{16}, int64_t{1}, "rt_sa_main_sp_hi"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "ae", ".Lrt_sa_enter_fail"),
    al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{504}),
    al_list(int64_t{12}, int64_t{1}, int64_t{65536}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_ok"),
    al_list(int64_t{22}, int64_t{4}, int64_t{1}),
    al_list(int64_t{5}, "b", ".Lrt_sa_enter_fail"),
    al_list(int64_t{0}, ".Lrt_sa_enter_ok"),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lrt_sa_enter_fail"),
    al_list(int64_t{4}, int64_t{0}, int64_t{0}),
    al_list(int64_t{21})
  );
}

/// Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
[[nodiscard]] AlVal xa_be_x64_sa_anchor_ins(auto tc_r15_p) {
  if (al_truthy(tc_r15_p)) {
    return al_list(
      al_list(int64_t{17}, "rt_sa_main_tc", int64_t{15}),
      al_list(int64_t{17}, "rt_sa_main_sp_hi", int64_t{4})
    );
  } else {
    return al_list(
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{17}, "rt_sa_main_tc", int64_t{0}),
      al_list(int64_t{17}, "rt_sa_main_sp_hi", int64_t{4})
    );
  }
}

/// Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
[[nodiscard]] AlVal xa_be_x64_emit_x64_c_main(auto entry_fn_lbl, auto nursery_bytes) {
  const auto a0 = al_list(
    al_list(int64_t{0}, "main"),
    al_list(int64_t{18}, int64_t{3}),
    al_list(int64_t{18}, int64_t{5}),
    al_list(int64_t{18}, int64_t{12}),
    al_list(int64_t{18}, int64_t{13}),
    al_list(int64_t{18}, int64_t{14}),
    al_list(int64_t{18}, int64_t{15}),
    al_list(int64_t{12}, int64_t{4}, int64_t{40}),
    al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
    al_list(int64_t{3}, int64_t{4}, int64_t{8}, int64_t{6}),
    al_list(int64_t{9}, "rt_pal_init_fsgsbase"),
    al_list(int64_t{4}, int64_t{7}, int64_t{131072}),
    al_list(int64_t{9}, "rt_pal_mmap_anon_raw"),
    al_list(int64_t{10}, int64_t{0}, int64_t{0}),
    al_list(int64_t{5}, "le", ".Lx64_cmain_fail"),
    al_list(int64_t{3}, int64_t{4}, int64_t{24}, int64_t{0}),
    al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{0}),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lx64_cmain_prctl"),
    al_list(int64_t{177}, int64_t{2}),
    al_list(int64_t{3}, int64_t{4}, int64_t{16}, int64_t{2}),
    al_list(int64_t{178}, int64_t{0}),
    al_list(int64_t{7}, ".Lx64_cmain_gs_ok"),
    al_list(int64_t{0}, ".Lx64_cmain_prctl"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4100}),
    al_list(int64_t{1}, int64_t{6}, int64_t{4}),
    al_list(int64_t{11}, int64_t{6}, int64_t{16}),
    al_list(int64_t{53}),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{24}),
    al_list(int64_t{53}),
    al_list(int64_t{0}, ".Lx64_cmain_gs_ok"),
    al_list(int64_t{2}, int64_t{2}, int64_t{4}, int64_t{16}),
    al_list(int64_t{71}, int64_t{70032}, int64_t{2}),
    al_list(int64_t{1}, int64_t{0}, int64_t{4}),
    al_list(int64_t{12}, int64_t{0}, int64_t{6291456}),
    al_list(int64_t{71}, int64_t{504}, int64_t{0}),
    al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{8}),
    al_list(int64_t{4}, int64_t{2}, nursery_bytes),
    al_list(int64_t{9}, "rt_init_main_tc"),
    al_list(int64_t{70}, int64_t{12}, int64_t{70016}),
    al_list(int64_t{70}, int64_t{13}, int64_t{70024}),
    al_list(int64_t{4}, int64_t{3}, int64_t{7}),
    al_list(int64_t{4}, int64_t{14}, int64_t{7}),
    al_list(int64_t{4}, int64_t{15}, int64_t{7}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{1}, int64_t{5}, int64_t{4}),
    al_list(int64_t{20}, int64_t{0}),
    al_list(int64_t{9}, "xa_init_program")
  );
  const auto a1 = [&]() -> AlVal {
    if (al_is_str(entry_fn_lbl) && (al_len(entry_fn_lbl) > int64_t{0})) {
      return xa_append_fast(
        a0,
        al_list(
          al_list(int64_t{9}, "rt_freeze_const_globals"),
          al_list(int64_t{9}, entry_fn_lbl)
        )
      );
    } else {
      return xa_append_fast(a0, al_list(al_list(int64_t{163}, int64_t{0}, int64_t{0})));
    }
  }();
  const auto a2 = al_list(
    al_list(int64_t{1}, int64_t{11}, int64_t{0}),
    al_list(int64_t{31}, int64_t{11}, int64_t{7}),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "ne", ".Lx64_cmain_zret"),
    al_list(int64_t{36}, int64_t{0}, int64_t{3}),
    al_list(int64_t{7}, ".Lx64_cmain_ret"),
    al_list(int64_t{0}, ".Lx64_cmain_zret"),
    al_list(int64_t{163}, int64_t{0}, int64_t{0}),
    al_list(int64_t{0}, ".Lx64_cmain_ret"),
    al_list(int64_t{1}, int64_t{3}, int64_t{0}),
    al_list(int64_t{11}, int64_t{4}, int64_t{16}),
    al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{16}),
    al_list(int64_t{16}, int64_t{11}, "rt_has_fsgsbase"),
    al_list(int64_t{10}, int64_t{11}, int64_t{0}),
    al_list(int64_t{5}, "e", ".Lx64_cmain_rs_prctl"),
    al_list(int64_t{178}, int64_t{6}),
    al_list(int64_t{7}, ".Lx64_cmain_done"),
    al_list(int64_t{0}, ".Lx64_cmain_rs_prctl"),
    al_list(int64_t{4}, int64_t{0}, int64_t{158}),
    al_list(int64_t{4}, int64_t{7}, int64_t{4097}),
    al_list(int64_t{53}),
    al_list(int64_t{0}, ".Lx64_cmain_done"),
    al_list(int64_t{1}, int64_t{0}, int64_t{3}),
    al_list(int64_t{11}, int64_t{4}, int64_t{40}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21}),
    al_list(int64_t{0}, ".Lx64_cmain_fail"),
    al_list(int64_t{4}, int64_t{0}, int64_t{1}),
    al_list(int64_t{11}, int64_t{4}, int64_t{40}),
    al_list(int64_t{19}, int64_t{15}),
    al_list(int64_t{19}, int64_t{14}),
    al_list(int64_t{19}, int64_t{13}),
    al_list(int64_t{19}, int64_t{12}),
    al_list(int64_t{19}, int64_t{5}),
    al_list(int64_t{19}, int64_t{3}),
    al_list(int64_t{21})
  );
  return xa_append_fast(a1, a2);
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td_nhr(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td, auto nogc_fns, auto nhr_ctx) {
  const auto wide_site = xa_be_x64_wide_abi_site(fn);
  if (al_is_null(wide_site)) {
    return xa_be_x64_compile_fn_ra_sv_td_nhr(
      fn,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      ra_tgt,
      nullptr,
      td,
      nogc_fns,
      nhr_ctx
    );
  } else {
    return xa_air_err(al_cat("x64 SIMD: 256-bit vector crosses a function boundary as ", al_cat(wide_site, al_cat(" in ", al_str(xa_air_fn_name(fn))))));
  }
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td_nogc(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td, auto nogc_fns) {
  return xa_be_x64_compile_fn_td_nhr(
    fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    ra_tgt,
    td,
    nogc_fns,
    al_sym("local")
  );
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
[[nodiscard]] AlVal xa_be_x64_compile_fn_td(auto fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto ra_tgt, auto td) {
  return xa_be_x64_compile_fn_td_nogc(
    fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    ra_tgt,
    td,
    nullptr
  );
}

/// Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
[[nodiscard]] AlVal xa_be_x64_param_fty(auto p) {
  if (!al_is_pair(p)) {
    return al_str(p);
  } else if (al_is_pair(al_tail(p))) {
    return al_str(al_head(al_tail(p)));
  } else {
    return al_str(al_tail(p));
  }
}

/// Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
/// stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_sysv(auto params, auto idx, auto gi, auto fi, auto so, auto outer_off, auto c_sym, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto gc_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    const auto is_fp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const auto in_stack = (al_truthy(is_fp) ? (fi >= int64_t{8}) : (gi >= int64_t{6}));
    const auto src_off = [&]() -> AlVal {
      if (al_truthy(in_stack)) {
        return al_fx_add(int64_t{208}, so);
      } else if (al_truthy(is_fp)) {
        return al_fx_add(int64_t{48}, al_fx_mul(fi, int64_t{8}));
      } else {
        return al_fx_mul(gi, int64_t{8});
      }
    }();
    const auto ngi = al_if((al_truthy(is_fp) || al_truthy(in_stack)), [&]() { return gi; }, [&]() { return al_fx_add(gi, int64_t{1}); });
    const auto nfi = al_if(((!al_truthy(is_fp)) || al_truthy(in_stack)), [&]() { return fi; }, [&]() { return al_fx_add(fi, int64_t{1}); });
    const auto nso = al_if(al_truthy(in_stack), [&]() { return al_fx_add(so, int64_t{8}); }, [&]() { return so; });
    const auto a0 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), acc);
    if (al_equal(fty, "i64") || al_equal(fty, "int")) {
      const auto l_dn = al_cat(".Ltramp_ai64_", al_cat(c_sym, al_cat("_", al_str(idx))));
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{36}, int64_t{11}, int64_t{3}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{22}, int64_t{7}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_dn), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_ffi_i64_to_val"), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_dn), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_10);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_11
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr")) {
      const auto l_dn = al_cat(".Ltramp_au64_", al_cat(c_sym, al_cat("_", al_str(idx))));
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{11}, int64_t{7}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{35}, int64_t{11}, int64_t{60}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{0}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_dn), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_ffi_u64_to_val"), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{0}, l_dn), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_10);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_11
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{56}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{38}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{11}), _x_th_7);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_8
      );
    } else if (al_equal(fty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_4
      );
    } else if (al_equal(fty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{116}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else if (al_equal(fty, "c-str")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_cstr_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi,
        nfi,
        nso,
        outer_off,
        c_sym,
        _x_th_4
      );
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      const auto len_in_stk = (ngi >= int64_t{6});
      const auto len_off = al_if(al_truthy(len_in_stk), [&]() { return al_fx_add(int64_t{208}, nso); }, [&]() { return al_fx_mul(ngi, int64_t{8}); });
      const auto ngi2 = al_if(al_truthy(len_in_stk), [&]() { return ngi; }, [&]() { return al_fx_add(ngi, int64_t{1}); });
      const auto nso2 = al_if(al_truthy(len_in_stk), [&]() { return al_fx_add(nso, int64_t{8}); }, [&]() { return nso; });
      const auto rt_fn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, len_off), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, rt_fn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_sysv(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        ngi2,
        nfi,
        nso2,
        outer_off,
        c_sym,
        _x_th_5
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: ", fty)));
    }
  }
}

/// Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
// local
[[nodiscard]] AlVal xa_be_x64_win64_slot_off(auto slot, auto is_fp) {
  if (slot < int64_t{4}) {
    return al_fx_add((al_truthy(is_fp) ? int64_t{224} : int64_t{192}), al_fx_mul(slot, int64_t{8}));
  } else {
    return al_fx_add(int64_t{368}, al_fx_mul(al_fx_sub(slot, int64_t{4}), int64_t{8}));
  }
}

/// Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_win64_at(auto params, auto idx, auto slot, auto outer_off, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    const auto gc_off = al_fx_sub(int64_t{-16}, al_fx_mul(idx, int64_t{8}));
    const auto is_fp = (al_equal(fty, "f64") || al_equal(fty, "f32"));
    const auto src_off = xa_be_x64_win64_slot_off(slot, is_fp);
    const auto a0 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), acc);
    if (al_equal(fty, "i64") || al_equal(fty, "int")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_i64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "u64") || al_equal(fty, "c-ptr")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_u64_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "i32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{145}, int64_t{32}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "u32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{56}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "bool")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{38}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{7}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_val_t"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{76}, "ne", int64_t{11}, int64_t{10}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{11}), _x_th_7);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_8
      );
    } else if (al_equal(fty, "f64")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "f32")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{116}, int64_t{0}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, "rt_ffi_box_f64"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_5
      );
    } else if (al_equal(fty, "c-str")) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_cstr_to_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_3);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{1}),
        outer_off,
        _x_th_4
      );
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      const auto len_off = xa_be_x64_win64_slot_off(al_fx_add(slot, int64_t{1}), nullptr);
      const auto rt_fn = (al_equal(fty, "c-mut-bytes") ? "rt_ffi_cmutbytes_to_val" : "rt_ffi_cbytes_to_val");
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{10}, src_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{6}, int64_t{10}, len_off), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{9}, rt_fn), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, gc_off, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_marshal_args_win64_at(
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(slot, int64_t{2}),
        outer_off,
        _x_th_5
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: ", fty)));
    }
  }
}

/// Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
[[nodiscard]] AlVal xa_be_x64_tramp_marshal_args_win64(auto params, auto idx, auto outer_off, auto acc) {
  return xa_be_x64_tramp_marshal_args_win64_at(params, idx, idx, outer_off, acc);
}

/// Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
[[nodiscard]] AlVal xa_be_x64_tramp_unmarshal_ret_off(auto ret_ty, auto outer_off, auto dst_off, auto acc) {
  if (al_equal(ret_ty, "void")) {
    return acc;
  } else if (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u64") || al_equal(ret_ty, "c-ptr")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "i32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_i32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "u32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_u32"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "bool")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{11}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{141}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{10}, dst_off, int64_t{0}), _x_th_6);
  } else if (al_equal(ret_ty, "f64")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_3);
    return al_cons(al_list(int64_t{96}, int64_t{10}, dst_off, int64_t{0}), _x_th_4);
  } else if (al_equal(ret_ty, "f32")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_val_to_f64"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{117}, int64_t{0}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_4);
    return al_cons(al_list(int64_t{115}, int64_t{10}, dst_off, int64_t{0}), _x_th_5);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty)));
  }
}

/// Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
[[nodiscard]] AlVal xa_be_x64_win64_save_xmms(auto k, auto acc) {
  if (k > int64_t{15}) {
    return acc;
  } else {
    return xa_be_x64_win64_save_xmms(
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(
        int64_t{151},
        int64_t{4},
        al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(k, int64_t{6}), int64_t{16})),
        k
      ), acc)
    );
  }
}

/// Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
[[nodiscard]] AlVal xa_be_x64_win64_restore_xmms(auto k, auto acc) {
  if (k > int64_t{15}) {
    return acc;
  } else {
    return xa_be_x64_win64_restore_xmms(
      al_fx_add(k, int64_t{1}),
      al_cons(al_list(
        int64_t{81},
        k,
        int64_t{4},
        al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(k, int64_t{6}), int64_t{16}))
      ), acc)
    );
  }
}

/// Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
[[nodiscard]] AlVal xa_be_x64_tramp_err_ret_onto(auto ret_ty, auto on_err, auto acc) {
  const auto fp_ret_p = (al_equal(ret_ty, "f64") || al_equal(ret_ty, "f32"));
  const auto r0 = al_if((al_is_null(on_err) || al_equal(on_err, int64_t{0})), [&]() { return al_cons(al_list(int64_t{163}, int64_t{0}, int64_t{0}), acc); }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{0}, on_err), acc); });
  if (al_truthy(fp_ret_p)) {
    return al_cons(al_list(int64_t{168}, int64_t{0}, int64_t{0}), r0);
  } else {
    return r0;
  }
}

/// Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
/// reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_entry_onto(auto c_sym, auto tc_offs, auto base_off, auto acc) {
  const auto l_reent_in = al_cat(".Ltramp_rin_", c_sym);
  const auto l_body = al_cat(".Ltramp_body_", c_sym);
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_clr_in = al_cat(".Ltramp_clrin_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{70040}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70072}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{70064}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "ne", l_reent_in), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{256}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{1}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{320}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{16}), int64_t{11}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{504}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{24}), int64_t{11}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{80}), int64_t{11}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{96}), int64_t{11}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_f), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{15}, int64_t{8704}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{142}, int64_t{2}, int64_t{0}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{7}, l_body), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(int64_t{0}, l_reent_in), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{256}, int64_t{1}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{1}), _x_th_31);
    return al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{0}), _x_th_32);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_save_tc(tc_offs, int64_t{0}, base_off, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{150}, int64_t{320}, int64_t{3}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_r), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_be_x64_tramp_catch_barrier_onto(c_sym, _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{0}, l_body), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{5}, "e", l_clr_in), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{9}, "rt_ffi_clear_last_err"), _x_th_15);
  return al_cons(al_list(int64_t{0}, l_clr_in), _x_th_16);
}

/// Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_exit_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto acc) {
  const auto l_reent_ex = al_cat(".Ltramp_rex_", c_sym);
  const auto l_cln_f = al_cat(".Ltramp_clnf_", c_sym);
  const auto l_cln_r = al_cat(".Ltramp_clnr_", c_sym);
  const auto l_epi_ok = al_cat(".Ltramp_epok_", c_sym);
  const auto l_clr_ex = al_cat(".Ltramp_clrex_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{256}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{5}, "ne", l_reent_ex), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_cln_f), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_cln_f), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{7}, l_epi_ok), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{0}, l_reent_ex), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{22}, int64_t{11}, int64_t{7}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{5}, "e", l_cln_r), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_29);
    return al_cons(al_list(int64_t{0}, l_cln_r), _x_th_30);
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{0}, l_epi_ok), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "e", l_clr_ex), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_clear_last_err"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_clr_ex), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_12);
  return al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_13);
}

/// Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_win64_catch_onto(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto acc) {
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_epi_er = al_cat(".Ltramp_eper_", c_sym);
  const auto af = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_f), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_26);
    return al_cons(al_list(int64_t{7}, l_epi_er), _x_th_27);
  }();
  const auto ar = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_r), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_9);
    return al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_10);
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, ar);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{1}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_7);
  return al_cons(al_list(int64_t{0}, l_epi_er), _x_th_8);
}

/// Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
/// preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_win64_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err) {
  const auto nparams = xa_list_len(params);
  const auto m_slots = al_if((nparams > int64_t{0}), [&]() { return nparams; }, [&]() { return int64_t{1}; });
  const auto base_off = al_fx_sub(int64_t{-16}, al_fx_mul(m_slots, int64_t{8}));
  const auto outer_off = al_fx_sub(base_off, int64_t{120});
  const auto raw_frame = al_fx_add(al_fx_mul(m_slots, int64_t{8}), int64_t{128});
  const auto frame_sz = al_if(((raw_frame & int64_t{15}) == int64_t{0}), [&]() { return raw_frame; }, [&]() { return al_fx_add(raw_frame, int64_t{8}); });
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto l_fail = al_cat(".Ltramp_fail_", c_sym);
  const auto a0 = xa_be_x64_win64_save_xmms(
    int64_t{6},
    al_list(
      al_list(int64_t{12}, int64_t{4}, int64_t{264}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{13}),
      al_list(int64_t{18}, int64_t{12}),
      al_list(int64_t{18}, int64_t{6}),
      al_list(int64_t{18}, int64_t{7}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{0}, c_sym)
    )
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{5}, int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{192}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{200}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{208}, int64_t{8}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{216}, int64_t{9}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{224}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{232}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{240}, int64_t{2}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{96}, int64_t{4}, int64_t{248}, int64_t{3}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{9}, "GetLastError"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{256}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{9}, "rt_lib_enter"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{1}, int64_t{15}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{1}, int64_t{4}, int64_t{256}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{9}, "SetLastError"), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{10}, int64_t{15}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{5}, "e", l_fail), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{1}, int64_t{10}, int64_t{4}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{4}, int64_t{11}, int64_t{0}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{11}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{20}, m_slots), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{12}, int64_t{4}, al_fx_add(frame_sz, int64_t{8})), _x_th_26);
    return al_cons(al_list(int64_t{3}, int64_t{5}, outer_off, int64_t{10}), _x_th_27);
  }();
  const auto a2 = xa_be_x64_tramp_nil_slots(int64_t{0}, m_slots, a1);
  const auto a4 = xa_be_x64_tramp_win64_entry_onto(c_sym, tc_offs, base_off, a2);
  const auto a5 = xa_be_x64_tramp_marshal_args_win64(params, int64_t{0}, outer_off, a4);
  const auto a6 = xa_be_x64_tramp_load_alien_args(int64_t{0}, nparams, a5);
  const auto a7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, alien_fn), _x_th_1);
    return al_cons(al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}), _x_th_2);
  }();
  const auto a8 = xa_be_x64_tramp_unmarshal_ret_off(ret_ty, outer_off, int64_t{192}, a7);
  const auto a11 = xa_be_x64_tramp_win64_exit_onto(c_sym, tc_offs, base_off, outer_off, a8);
  const auto a12 = [&]() -> AlVal {
    if (al_equal(ret_ty, "void")) {
      return a11;
    } else if (al_equal(ret_ty, "f64")) {
      return al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    } else if (al_equal(ret_ty, "f32")) {
      return al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    } else {
      return al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{192}), a11);
    }
  }();
  const auto a13 = xa_be_x64_win64_restore_xmms(
    int64_t{6},
    al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), a12)
  );
  const auto a14 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a13;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  const auto a17 = xa_be_x64_tramp_win64_catch_onto(c_sym, tc_offs, base_off, outer_off, a14);
  const auto a18 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a17);
  const auto a19 = xa_be_x64_win64_restore_xmms(
    int64_t{6},
    al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), a18)
  );
  const auto a20 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a19;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  const auto a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, al_cons(al_list(int64_t{0}, l_fail), a20));
  const auto a23 = xa_be_x64_win64_restore_xmms(int64_t{6}, a22);
  const auto a24 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a23;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{264}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{6}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_9);
    return al_cons(al_list(int64_t{21}), _x_th_10);
  }();
  return al_reverse(a24);
}

/// Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc_ptr(auto offs, auto idx, auto acc) {
  if (al_is_null(offs)) {
    return al_cons(sexp(int64_t{21}), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, al_head(offs)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
      int64_t{3},
      int64_t{7},
      al_fx_sub(int64_t{0}, al_fx_mul(idx, int64_t{8})),
      int64_t{11}
    ), _x_th_2);
    return xa_be_x64_tramp_save_tc_ptr(al_tail(offs), al_fx_add(idx, int64_t{1}), _x_th_3);
  }
}

/// Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_rest_tc_ptr(auto offs, auto idx, auto acc) {
  if (al_is_null(offs)) {
    return al_cons(sexp(int64_t{21}), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
      int64_t{2},
      int64_t{11},
      int64_t{7},
      al_fx_sub(int64_t{0}, al_fx_mul(idx, int64_t{8}))
    ), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, al_head(offs), int64_t{11}), _x_th_2);
    return xa_be_x64_tramp_rest_tc_ptr(al_tail(offs), al_fx_add(idx, int64_t{1}), _x_th_3);
  }
}

/// Shared outlined SysV catch-barrier helper body using `r9` as record pointer and `r8` as saved caller `rsp`
/// (preserving `rdx`/`rsi`/`rdi` and storing exact caller `rsp` = `rsp + 8` inside `__xa_x64_tramp_sysv_entry`).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_sh_catch_barrier(auto tc_r15_p, auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{208}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{1}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", ".Ltramp_sh_cbz"), _x_th_3);
    return al_cons(al_list(int64_t{14}, int64_t{9}, int64_t{1}, int64_t{32}), _x_th_4);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      return al_cons(al_list(int64_t{14}, int64_t{0}, int64_t{15}, int64_t{63392}), _x_th_1);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_1);
      return al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{63392}), _x_th_2);
    }
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{22}, int64_t{9}, int64_t{0}), _x_th_1);
    return al_cons(al_list(int64_t{5}, "ne", ".Ltramp_sh_cbc"), _x_th_2);
  }();
  const auto a3 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      [[maybe_unused]] const auto _x_th_1 = a2;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{14}, int64_t{9}, int64_t{15}, int64_t{66624}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{7}, ".Ltramp_sh_cbp"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_cbc"), _x_th_3);
      return al_cons(al_list(int64_t{14}, int64_t{0}, int64_t{15}, int64_t{69632}), _x_th_4);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a2;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{9}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{9}, int64_t{66624}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{7}, ".Ltramp_sh_cbp"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_cbc"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_5);
      return al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{69632}), _x_th_6);
    }
  }();
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{22}, int64_t{9}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{5}, "ae", "rt_err_catch_depth"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{7}, ".Ltramp_sh_cbp"), _x_th_3);
    return al_cons(al_list(int64_t{0}, ".Ltramp_sh_cbz"), _x_th_4);
  }();
  const auto a5 = al_if(al_truthy(tc_r15_p), [&]() { return al_cons(al_list(int64_t{14}, int64_t{9}, int64_t{15}, int64_t{8704}), a4); }, [&]() { return al_cons(al_list(int64_t{11}, int64_t{9}, int64_t{8704}), al_cons(al_list(int64_t{70}, int64_t{9}, int64_t{0}), a4)); });
  [[maybe_unused]] const auto _x_th_1 = a5;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_cbp"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{0}, int64_t{1}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{5}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{16}, int64_t{8}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{24}, int64_t{0}), _x_th_6);
  return al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{9}), _x_th_7);
}

/// Shared outlined SysV entry helper `__xa_x64_tramp_sysv_entry` (`rdi=&rbp[base-off]`, `rsi=l_catch_f`,
/// `rdx=l_catch_r`, `r10=outer_rsp`, `rbp=tramp_rbp`, `rsp=tramp_rsp-8`).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_sh_entry(auto tc_r15_p, auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(int64_t{0}, "__xa_x64_tramp_sysv_entry"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{14}, int64_t{8}, int64_t{4}, int64_t{8}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{70040}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70072}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{70064}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "ne", ".Ltramp_sh_rin"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{0}), _x_th_9);
    return al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{1}), _x_th_10);
  }();
  const auto a1 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrf", a0);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{320}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{7}, int64_t{-16}, int64_t{11}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{504}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{7}, int64_t{-24}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{3}, int64_t{7}, int64_t{-80}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{3}, int64_t{7}, int64_t{-96}, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{8}), _x_th_10);
    return al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{6}), _x_th_11);
  }();
  const auto a3 = al_if(al_truthy(tc_r15_p), [&]() { return al_cons(al_list(int64_t{14}, int64_t{9}, int64_t{15}, int64_t{8704}), a2); }, [&]() { return al_cons(al_list(int64_t{11}, int64_t{9}, int64_t{8704}), al_cons(al_list(int64_t{70}, int64_t{9}, int64_t{0}), a2)); });
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{142}, int64_t{9}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{5}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{16}, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{3}, int64_t{9}, int64_t{24}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{9}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(int64_t{21}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_rin"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{1}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_save"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{150}, int64_t{320}, int64_t{3}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrr", _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{8}), _x_th_19);
    return al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{2}), _x_th_20);
  }();
  return al_cons(sexp(int64_t{21}), xa_be_x64_tramp_sh_catch_barrier(tc_r15_p, a4));
}

/// Shared outlined SysV normal-exit helper `__xa_x64_tramp_sysv_exit` (`rdi=&rbp[base-off]`, returns `r10=outer_rsp`).
/// On outermost fast exit, clears `[rbp-8]=0` (dead marshaled args) and calls `rt_lib_exit_maybe_trim` so transient
/// >8 MiB C-FFI allocations are reclaimed and `MADV_DONTNEED`-trimmed automatically with zero small-call overhead.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_sh_exit(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(int64_t{0}, "__xa_x64_tramp_sysv_exit"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{18}, int64_t{7}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{-120}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{136}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "ne", ".Ltramp_sh_rex"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{5}, "e", ".Ltramp_sh_clnf"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_clnf"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexf", _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{9}, "rt_lib_exit_maybe_trim"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-16}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-24}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-80}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-96}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{-120}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(int64_t{21}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_rex"), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{7}, int64_t{-112}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(al_list(int64_t{22}, int64_t{11}, int64_t{7}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(al_list(int64_t{5}, "e", ".Ltramp_sh_clnr"), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_39);
  [[maybe_unused]] const auto _x_th_41 = al_cons(al_list(int64_t{0}, ".Ltramp_sh_clnr"), _x_th_40);
  [[maybe_unused]] const auto _x_th_42 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_41);
  [[maybe_unused]] const auto _x_th_43 = al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_rest"), _x_th_42);
  [[maybe_unused]] const auto _x_th_44 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexr", _x_th_43);
  [[maybe_unused]] const auto _x_th_45 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_44);
  [[maybe_unused]] const auto _x_th_46 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_45);
  [[maybe_unused]] const auto _x_th_47 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_46);
  [[maybe_unused]] const auto _x_th_48 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_47);
  [[maybe_unused]] const auto _x_th_49 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_48);
  [[maybe_unused]] const auto _x_th_50 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_49);
  [[maybe_unused]] const auto _x_th_51 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{-120}), _x_th_50);
  return al_cons(sexp(int64_t{21}), _x_th_51);
}

/// Shared outlined SysV fast & reentrant catch helpers `__xa_x64_tramp_sysv_catch_f` / `_catch_r`
/// (`rdi=&rbp[base-off]`, `rax=err_val`, returns `r10=outer_rsp`).
// local
[[nodiscard]] AlVal xa_be_x64_tramp_sh_catch(auto tc_r15_p, auto acc) {
  const auto af0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(int64_t{0}, "__xa_x64_tramp_sysv_catch_f"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{18}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_3);
    return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_4);
  }();
  const auto af1 = al_if(al_truthy(tc_r15_p), [&]() { return af0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), af0); });
  const auto af = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{7}, int64_t{-80}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-16}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-24}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-80}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{-96}), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{-120}), _x_th_26);
    return al_cons(sexp(int64_t{21}), _x_th_27);
  }();
  const auto ar0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = af;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(int64_t{0}, "__xa_x64_tramp_sysv_catch_r"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{18}, int64_t{7}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_3);
    return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_4);
  }();
  const auto ar1 = al_if(al_truthy(tc_r15_p), [&]() { return ar0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), ar0); });
  [[maybe_unused]] const auto _x_th_1 = ar1;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{7}, int64_t{-80}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{7}, int64_t{-112}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{4}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_rest"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{1}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{19}, int64_t{7}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{-120}), _x_th_19);
  return al_cons(sexp(int64_t{21}), _x_th_20);
}

/// Emit once-per-object shared SysV export-c TC save/restore, entry/exit/catch, and `gs:` restore helpers.
[[nodiscard]] AlVal xa_be_x64_tramp_shared_helpers(auto tc_r15_p) {
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto a1 = xa_be_x64_tramp_save_tc_ptr(
    tc_offs,
    int64_t{0},
    sexp(sexp(int64_t{0}, "__xa_x64_tramp_tc_save"))
  );
  const auto a2 = xa_be_x64_tramp_rest_tc_ptr(
    tc_offs,
    int64_t{0},
    al_cons(sexp(int64_t{0}, "__xa_x64_tramp_tc_rest"), a1)
  );
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a2;
    } else {
      return al_cons(sexp(int64_t{21}), xa_be_x64_tramp_emit_gs_restore(
        ".Ltramp_sh_gsp",
        ".Ltramp_sh_gsd",
        al_cons(sexp(int64_t{0}, "__xa_x64_tramp_gs_rest"), a2)
      ));
    }
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_sh_entry(tc_r15_p, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_x64_tramp_sh_exit(_x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_x64_tramp_sh_catch(tc_r15_p, _x_th_3);
  return al_reverse(_x_th_4);
}

/// Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_save_tc_opt(auto tc_offs, auto base_off, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_save"), al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), acc));
  } else {
    return xa_be_x64_tramp_save_tc(tc_offs, int64_t{0}, base_off, acc);
  }
}

/// Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
// local
[[nodiscard]] AlVal xa_be_x64_tramp_rest_tc_opt(auto tc_offs, auto base_off, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_tc_rest"), al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), acc));
  } else {
    return xa_be_x64_tramp_restore_tc(tc_offs, int64_t{0}, base_off, acc);
  }
}

/// Emit SysV FFI v2 TC entry setup with optional outlined shared helper (`out-p`). Both `gs:` and `tc-r15`
/// admit the 4-slot fast path strictly when `TC[70040]==TC[70072]==TC[70064]==0` and clear ffi-last-err through
/// `xa-be-x64-tramp-clear-err-onto`, keeping `rt_lib_err_active` balanced on every export and callback.
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_entry_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto tc_r15_p, auto out_p, auto acc) {
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  if (al_truthy(out_p)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{15}, int64_t{6}, l_catch_f), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{15}, int64_t{2}, l_catch_r), _x_th_3);
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_sysv_entry"), _x_th_4);
  } else {
    const auto l_reent_in = al_cat(".Ltramp_rin_", c_sym);
    const auto l_body = al_cat(".Ltramp_body_", c_sym);
    const auto a_f0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{70040}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70072}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{70064}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{1}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "ne", l_reent_in), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{0}), _x_th_7);
      return al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{1}), _x_th_8);
    }();
    const auto a_f1 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_clrf_", c_sym), a_f0);
    const auto a_f2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a_f1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{320}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{16}), int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{504}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{24}), int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{65496}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{80}), int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{216}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{3}, int64_t{5}, al_fx_sub(base_off, int64_t{96}), int64_t{11}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_f), _x_th_11);
      return al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_12);
    }();
    const auto a_f3 = al_if(al_truthy(tc_r15_p), [&]() { return al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{15}, int64_t{8704}), a_f2); }, [&]() { return al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{8704}), al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), a_f2)); });
    const auto a_r0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a_f3;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{142}, int64_t{2}, int64_t{0}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{7}, l_body), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, l_reent_in), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{142}, int64_t{10}, int64_t{136}, int64_t{1}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{1}), _x_th_10);
      return al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{0}), _x_th_11);
    }();
    const auto a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, nullptr, a_r0);
    const auto a_r2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a_r1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{320}, int64_t{3}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_4);
      return xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_clrr_", c_sym), _x_th_5);
    }();
    [[maybe_unused]] const auto _x_th_1 = a_r2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{71}, int64_t{344}, int64_t{5}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{352}, int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{15}, int64_t{11}, l_catch_r), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{360}, int64_t{11}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_x64_tramp_catch_barrier_onto(c_sym, _x_th_5);
    return al_cons(al_list(int64_t{0}, l_body), _x_th_6);
  }
}

/// Emit SysV FFI v2 normal-return TC restoration with optional outlined shared helper (`out-p`).
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_exit_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto outer_off, [[maybe_unused]] auto nparams, [[maybe_unused]] auto tc_r15_p, auto out_p, auto acc) {
  if (al_truthy(out_p)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), _x_th_1);
    return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_sysv_exit"), _x_th_2);
  } else {
    const auto l_cln_r = al_cat(".Ltramp_clnr_", c_sym);
    const auto l_reent_ex = al_cat(".Ltramp_rex_", c_sym);
    const auto l_cln_f = al_cat(".Ltramp_clnf_", c_sym);
    const auto l_epi_ok = al_cat(".Ltramp_epok_", c_sym);
    const auto af0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{136}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{5}, "ne", l_reent_ex), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{5}, "e", l_cln_f), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{0}, l_cln_f), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_cexf_", c_sym), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_13);
      return al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_14);
    }();
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = af0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{7}, l_epi_ok), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{0}, l_reent_ex), _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70064}), _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{22}, int64_t{11}, int64_t{7}), _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{5}, "e", l_cln_r), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_19);
      return al_cons(al_list(int64_t{0}, l_cln_r), _x_th_20);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, nullptr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_x64_tramp_clear_err_onto(al_cat(".Ltramp_cexr_", c_sym), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_8);
    return al_cons(al_list(int64_t{0}, l_epi_ok), _x_th_9);
  }
}

/// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined shared helpers (`out-p`).
[[nodiscard]] AlVal xa_be_x64_tramp_sysv_catch_onto_opt(auto c_sym, auto tc_offs, auto base_off, auto outer_off, auto tc_r15_p, auto out_p, auto acc) {
  const auto l_catch_f = al_cat(".Ltramp_catf_", c_sym);
  const auto l_catch_r = al_cat(".Ltramp_catr_", c_sym);
  const auto l_epi_er = al_cat(".Ltramp_eper_", c_sym);
  if (al_truthy(out_p)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_f), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(int64_t{9}, "__xa_x64_tramp_sysv_catch_f"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{7}, l_epi_er), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{0}, l_catch_r), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{14}, int64_t{7}, int64_t{5}, base_off), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(int64_t{9}, "__xa_x64_tramp_sysv_catch_r"), _x_th_7);
    return al_cons(al_list(int64_t{0}, l_epi_er), _x_th_8);
  } else {
    const auto af0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_f), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
      return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    }();
    const auto af1 = al_if(al_truthy(tc_r15_p), [&]() { return af0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), af0); });
    const auto af = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = af1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{163}, int64_t{7}, int64_t{7}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{150}, int64_t{208}, int64_t{0}), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{150}, int64_t{63392}, int64_t{0}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{150}, int64_t{200}, int64_t{0}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{150}, int64_t{224}, int64_t{0}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{16})), _x_th_12);
      [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{71}, int64_t{320}, int64_t{11}), _x_th_13);
      [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{24})), _x_th_14);
      [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{71}, int64_t{504}, int64_t{11}), _x_th_15);
      [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_16);
      [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{71}, int64_t{65496}, int64_t{11}), _x_th_17);
      [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{2}, int64_t{11}, int64_t{5}, al_fx_sub(base_off, int64_t{96})), _x_th_18);
      [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{71}, int64_t{216}, int64_t{11}), _x_th_19);
      [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_20);
      [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_21);
      [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{150}, int64_t{70040}, int64_t{0}), _x_th_22);
      [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_23);
      return al_cons(al_list(int64_t{7}, l_epi_er), _x_th_24);
    }();
    const auto ar0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = af;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{0}, l_catch_r), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_2);
      return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_3);
    }();
    const auto ar1 = al_if(al_truthy(tc_r15_p), [&]() { return ar0; }, [&]() { return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), ar0); });
    [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = ar1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{7}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{9}, "rt_ffi_set_last_err_val"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{80})), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{6}, int64_t{1}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{9}, "rt_arena_unwind_to_depth"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{2}, int64_t{7}, int64_t{5}, al_fx_sub(base_off, int64_t{112})), _x_th_6);
      return al_cons(al_list(int64_t{9}, "rt_ffi_cleanup_unwind"), _x_th_7);
    }();
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, nullptr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{71}, int64_t{70016}, int64_t{12}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{71}, int64_t{70024}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70040}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{12}, int64_t{11}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70040}, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{2}, int64_t{10}, int64_t{5}, outer_off), _x_th_8);
    return al_cons(al_list(int64_t{0}, l_epi_er), _x_th_9);
  }
}

/// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_opt(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err, auto out_p) {
  const auto nparams = xa_list_len(params);
  const auto arg_cnts = xa_be_x64_count_param_tys(params, int64_t{0}, int64_t{0});
  const auto ngpr = al_head(arg_cnts);
  const auto nfpr = al_tail(arg_cnts);
  const auto m_slots = al_if((nparams > int64_t{0}), [&]() { return nparams; }, [&]() { return int64_t{1}; });
  const auto base_off = al_fx_sub(int64_t{-16}, al_fx_mul(m_slots, int64_t{8}));
  const auto outer_off = al_fx_sub(base_off, int64_t{120});
  const auto raw_frame = al_fx_add(al_fx_mul(m_slots, int64_t{8}), int64_t{128});
  const auto frame_sz = al_if(((raw_frame & int64_t{15}) == int64_t{0}), [&]() { return raw_frame; }, [&]() { return al_fx_add(raw_frame, int64_t{8}); });
  const auto tc_offs = sexp(
    int64_t{208},
    int64_t{63392},
    int64_t{320},
    int64_t{504},
    int64_t{344},
    int64_t{352},
    int64_t{360},
    int64_t{376},
    int64_t{384},
    int64_t{392},
    int64_t{65496},
    int64_t{200},
    int64_t{216},
    int64_t{224},
    int64_t{70064}
  );
  const auto l_fail = al_cat(".Ltramp_fail_", c_sym);
  const auto l_pr_ok = al_cat(".Ltramp_prok_", c_sym);
  const auto l_dn_ok = al_cat(".Ltramp_dnok_", c_sym);
  const auto l_pr_er = al_cat(".Ltramp_prer_", c_sym);
  const auto l_dn_er = al_cat(".Ltramp_dner_", c_sym);
  const auto l_gs_keep = al_cat(".Ltramp_gsk_", c_sym);
  const auto a0_pre = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{0}, c_sym));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{18}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{18}, int64_t{5}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{18}, int64_t{12}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{18}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{18}, int64_t{14}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{18}, int64_t{15}), _x_th_6);
    return al_cons(al_list(int64_t{12}, int64_t{4}, int64_t{152}), _x_th_7);
  }();
  const auto a0_g = xa_be_x64_tramp_save_gprs(
    int64_t{0},
    al_if((ngpr > int64_t{6}), [&]() { return int64_t{6}; }, [&]() { return ngpr; }),
    a0_pre
  );
  const auto a0_f = xa_be_x64_tramp_save_fprs(
    int64_t{0},
    al_if((nfpr > int64_t{8}), [&]() { return int64_t{8}; }, [&]() { return nfpr; }),
    a0_g
  );
  const auto a0 = al_cons(al_list(int64_t{9}, "rt_lib_enter"), a0_f);
  const auto a1a = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{10}, int64_t{0}, int64_t{0}), _x_th_1);
    return al_cons(al_list(int64_t{5}, "e", l_fail), _x_th_2);
  }();
  const auto a1b = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      [[maybe_unused]] const auto _x_th_1 = a1a;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{15}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_4);
      return al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_5);
    } else {
      [[maybe_unused]] const auto _x_th_1 = a1a;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{112}, int64_t{2}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{120}, int64_t{0}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70032}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{3}, int64_t{4}, int64_t{128}, int64_t{11}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{5}, "e", l_gs_keep), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{71}, int64_t{70032}, int64_t{2}), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{0}, l_gs_keep), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{12}, int64_t{70016}), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{70}, int64_t{13}, int64_t{70024}), _x_th_10);
      [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{4}, int64_t{3}, int64_t{7}), _x_th_11);
      [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{4}, int64_t{14}, int64_t{7}), _x_th_12);
      return al_cons(al_list(int64_t{4}, int64_t{15}, int64_t{7}), _x_th_13);
    }
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1b;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{10}, int64_t{4}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{20}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{1}, int64_t{5}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{20}, m_slots), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{12}, int64_t{4}, frame_sz), _x_th_5);
    return al_cons(al_list(int64_t{3}, int64_t{5}, outer_off, int64_t{10}), _x_th_6);
  }();
  const auto a2 = xa_be_x64_tramp_nil_slots(int64_t{0}, m_slots, a1);
  const auto a4 = xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, a2);
  const auto a5 = xa_be_x64_tramp_marshal_args_sysv(
    params,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    outer_off,
    c_sym,
    a4
  );
  const auto a6 = xa_be_x64_tramp_load_alien_args(int64_t{0}, nparams, a5);
  const auto a7 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a6;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{9}, alien_fn), _x_th_1);
    return al_cons(al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}), _x_th_2);
  }();
  const auto a8 = xa_be_x64_tramp_unmarshal_ret(ret_ty, outer_off, c_sym, a7);
  const auto a11 = xa_be_x64_tramp_sysv_exit_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    nparams,
    tc_r15_p,
    out_p,
    a8
  );
  const auto a12 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a11;
    } else if (al_truthy(out_p)) {
      return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_gs_rest"), a11);
    } else {
      return xa_be_x64_tramp_emit_gs_restore(l_pr_ok, l_dn_ok, a11);
    }
  }();
  const auto a13 = [&]() -> AlVal {
    if (al_equal(ret_ty, "void")) {
      return a12;
    } else if (al_equal(ret_ty, "f64")) {
      return al_cons(al_list(int64_t{95}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    } else if (al_equal(ret_ty, "f32")) {
      return al_cons(al_list(int64_t{114}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    } else {
      return al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{0}), a12);
    }
  }();
  const auto a14 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a13;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_8);
    return al_cons(al_list(int64_t{21}), _x_th_9);
  }();
  const auto a17 = xa_be_x64_tramp_sysv_catch_onto_opt(
    c_sym,
    tc_offs,
    base_off,
    outer_off,
    tc_r15_p,
    out_p,
    a14
  );
  const auto a18 = [&]() -> AlVal {
    if (al_truthy(tc_r15_p)) {
      return a17;
    } else if (al_truthy(out_p)) {
      return al_cons(sexp(int64_t{9}, "__xa_x64_tramp_gs_rest"), a17);
    } else {
      return xa_be_x64_tramp_emit_gs_restore(l_pr_er, l_dn_er, a17);
    }
  }();
  const auto a19 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a18);
  const auto a20 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a19;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{4}, int64_t{10}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_8);
    return al_cons(al_list(int64_t{21}), _x_th_9);
  }();
  const auto a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, al_cons(al_list(int64_t{0}, l_fail), a20));
  const auto a23 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a22;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{11}, int64_t{4}, int64_t{152}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{19}, int64_t{15}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{19}, int64_t{14}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{19}, int64_t{13}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{19}, int64_t{12}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{19}, int64_t{5}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{19}, int64_t{3}), _x_th_7);
    return al_cons(al_list(int64_t{21}), _x_th_8);
  }();
  return al_reverse(a23);
}

/// Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_sysv_v2_err(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto tc_r15_p, auto on_err) {
  return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
    c_sym,
    alien_fn,
    params,
    ret_ty,
    tc_r15_p,
    on_err,
    nullptr
  );
}

/// Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
[[nodiscard]] AlVal xa_be_x64_count_param_tys(auto params, auto ng, auto nf) {
  if (al_is_null(params)) {
    return al_cons(ng, nf);
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    if (al_equal(fty, "f64") || al_equal(fty, "f32")) {
      return xa_be_x64_count_param_tys(al_tail(params), ng, al_fx_add(nf, int64_t{1}));
    } else if (al_equal(fty, "c-bytes") || al_equal(fty, "c-mut-bytes")) {
      return xa_be_x64_count_param_tys(al_tail(params), al_fx_add(ng, int64_t{2}), nf);
    } else {
      return xa_be_x64_count_param_tys(al_tail(params), al_fx_add(ng, int64_t{1}), nf);
    }
  }
}

/// Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_td_opt(auto export_decl, [[maybe_unused]] auto lib_pfx, auto flbl, auto td, auto out_p) {
  const auto c_sym = xa_ffi_exp_c_sym(export_decl);
  const auto alien_fn = al_if(al_is_str(flbl), [&]() { return flbl; }, [&]() { return al_str(xa_ffi_exp_alien_fn(export_decl)); });
  const auto params = xa_ffi_exp_params(export_decl);
  const auto ret_ty = al_str(xa_ffi_exp_ret(export_decl));
  const auto on_err = xa_ffi_exp_on_error(export_decl);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  if (al_truthy(win64_p)) {
    return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err);
  } else if (al_truthy(tc_r15_p)) {
    return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
      c_sym,
      alien_fn,
      params,
      ret_ty,
      true,
      on_err,
      out_p
    );
  } else {
    return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(
      c_sym,
      alien_fn,
      params,
      ret_ty,
      nullptr,
      on_err,
      out_p
    );
  }
}

/// Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
[[nodiscard]] AlVal xa_be_x64_emit_export_c_tramp_lbl_td(auto export_decl, auto lib_pfx, auto flbl, auto td) {
  return xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl, lib_pfx, flbl, td, nullptr);
}

/// Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
/// trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
/// nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
[[nodiscard]] AlVal xa_be_x64_tramp_catch_barrier_onto(auto c_sym, auto acc) {
  const auto l_cb_zero = al_cat(".Ltramp_cbz_", c_sym);
  const auto l_cb_chk = al_cat(".Ltramp_cbc_", c_sym);
  const auto l_cb_push = al_cat(".Ltramp_cbp_", c_sym);
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{1}, int64_t{208}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{10}, int64_t{1}, int64_t{0}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", l_cb_zero), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{14}, int64_t{2}, int64_t{1}, int64_t{32}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{63392}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(int64_t{5}, "ne", l_cb_chk), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{66624}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(int64_t{7}, l_cb_push), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(int64_t{0}, l_cb_chk), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(int64_t{70}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(int64_t{11}, int64_t{0}, int64_t{69632}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(int64_t{22}, int64_t{2}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(int64_t{5}, "ae", "rt_err_catch_depth"), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(int64_t{7}, l_cb_push), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(int64_t{0}, l_cb_zero), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(int64_t{70}, int64_t{2}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(int64_t{11}, int64_t{2}, int64_t{8704}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(int64_t{0}, l_cb_push), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{1}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{8}, int64_t{5}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{16}, int64_t{4}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(int64_t{15}, int64_t{0}, "rt_bad_ret"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(int64_t{3}, int64_t{2}, int64_t{24}, int64_t{0}), _x_th_26);
  return al_cons(al_list(int64_t{71}, int64_t{208}, int64_t{2}), _x_th_27);
}

/// Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
/// inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
/// count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
/// Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
[[nodiscard]] AlVal xa_be_x64_tramp_clear_err_onto(auto l_skip, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{70}, int64_t{11}, int64_t{70048}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, int64_t{11}, int64_t{11}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{5}, "e", l_skip), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{150}, int64_t{70048}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{15}, int64_t{11}, "rt_lib_err_active"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{-1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{72}, int64_t{11}, int64_t{0}, int64_t{10}), _x_th_7);
  return al_cons(al_list(int64_t{0}, l_skip), _x_th_8);
}

// local
[[nodiscard]] bool xa_be_x64_pp_sld_has_cand_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return false;
  } else {
    const auto i0 = al_head(xs);
    const auto op = al_head(i0);
    const auto r1 = al_tail(xs);
    if (!((op == int64_t{42}) || (op == int64_t{120}))) {
      return xa_be_x64_pp_sld_has_cand_p(r1);
    } else {
      const auto d = al_nth(int64_t{1}, i0);
      const auto rc = al_if(((al_head(al_head(r1)) == int64_t{0}) && al_is_pair(al_tail(r1))), [&]() { return al_tail(r1); }, [&]() { return r1; });
      const auto i1 = al_head(rc);
      const auto o1 = al_head(i1);
      if (al_is_pair(al_tail(rc)) &&
        al_truthy([&]() -> AlVal {
          const auto o2 = al_head(al_head(al_tail(rc)));
          return (((o2 == int64_t{5}) || (o2 == int64_t{6})) &&
            ((((o1 == int64_t{22}) || (o1 == int64_t{28})) &&
                (!(al_nth(int64_t{1}, i1) == d)) &&
                (!(al_nth(int64_t{2}, i1) == d))) ||
              ((o1 == int64_t{10}) && (!(al_nth(int64_t{1}, i1) == d)))));
        }())) {
        return true;
      } else {
        return xa_be_x64_pp_sld_has_cand_p(r1);
      }
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_sld_lv_ctx(auto ir, auto no_mv_ret_p, auto lv_ctx) {
  if (!al_is_null(lv_ctx)) {
    return lv_ctx;
  } else {
    const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
    const auto sp = xa_be_x64_lv_split(
      ir,
      ref_m,
      nullptr,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      (!al_truthy(no_mv_ret_p)),
      nullptr,
      AlMap{}
    );
    const auto blks_raw = al_nth(int64_t{0}, sp);
    const auto lbl_to_bid = al_nth(int64_t{1}, sp);
    const auto ret_mask = [&]() -> AlVal {
      if (al_truthy(al_nth(int64_t{2}, sp))) {
        return int64_t{61759};
      } else if (al_eq(no_mv_ret_p, al_sym("sr1"))) {
        return int64_t{61497};
      } else {
        return int64_t{61501};
      }
    }();
    const auto blks = al_if(al_is_null(blks_raw), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, nullptr, ret_mask, nullptr); });
    const auto live_in_m = al_if(al_is_null(blks), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_solve(blks, al_len(blks)); });
    if (al_is_null(live_in_m)) {
      return nullptr;
    } else {
      return al_list(lbl_to_bid, live_in_m, ret_mask, int64_t{-1});
    }
  }
}

/// Explicit allowlist of strictly 0-argument non-returning runtime traps (excludes returning `rt_err_i64_msg`,
/// `rt_err_user`, and all argument-taking `rt_err_*` routines).
// local
[[nodiscard]] bool xa_be_x64_pp_sld_trap_call_p(auto tgt) {
  return (al_is_str(tgt) &&
    (al_equal(tgt, "rt_prim_oob") ||
      al_equal(tgt, "rt_prim_oob_val") ||
      al_equal(tgt, "rt_div_zero") ||
      al_equal(tgt, "rt_gc_oom") ||
      al_equal(tgt, "rt_sb_stack_err") ||
      al_equal(tgt, "rt_sandbox_fuel_err") ||
      al_equal(tgt, "rt_err_pair") ||
      al_equal(tgt, "rt_err_pair_val") ||
      al_equal(tgt, "rt_err_not_num") ||
      al_equal(tgt, "rt_err_not_num_val") ||
      al_equal(tgt, "rt_err_not_str") ||
      al_equal(tgt, "rt_err_not_str_val") ||
      al_equal(tgt, "rt_err_not_vec") ||
      al_equal(tgt, "rt_err_str_big") ||
      al_equal(tgt, "rt_err_str_big_val") ||
      al_equal(tgt, "rt_err_arity") ||
      al_equal(tgt, "rt_err_notfn") ||
      al_equal(tgt, "rt_err_type") ||
      al_equal(tgt, "rt_err_type_val") ||
      al_equal(tgt, "rt_err_i64raw_ovf") ||
      al_equal(tgt, "rt_err_catch_depth") ||
      al_equal(tgt, "rt_err_not_map") ||
      al_equal(tgt, "rt_err_not_slice") ||
      al_equal(tgt, "rt_err_depth") ||
      al_equal(tgt, "rt_err_i32_rng") ||
      al_equal(tgt, "rt_err_u8_rng") ||
      al_equal(tgt, "rt_err_f32add_len") ||
      al_equal(tgt, "rt_err_i32add_len") ||
      al_equal(tgt, "rt_err_nul") ||
      al_equal(tgt, "rt_err_io") ||
      al_equal(tgt, "rt_err_f64_int") ||
      al_equal(tgt, "rt_err_arena_depth")));
}

/// Stage-0 tail-recursive CFG deadness proof for non-pointer-proven `d` (treats strictly 0-arg noreturn runtime
/// traps as dead exits; treats `op 75` (`pause`) as fallthrough; fails closed on all other calls or budget exhaustion).
// local
[[nodiscard]] bool xa_be_x64_pp_sld_dead_cfg_p(int64_t d, auto xs, auto lt_m, auto wl, auto seen, int64_t fuel, auto em, auto ev, int64_t ret_m) {
  if (fuel <= int64_t{0}) {
    return false;
  } else if (al_is_null(xs)) {
    if (al_is_null(wl)) {
      return true;
    } else {
      const auto nx = al_head(wl);
      if (al_has(seen, nx)) {
        return xa_be_x64_pp_sld_dead_cfg_p(d, nullptr, lt_m, al_tail(wl), seen, fuel, em, ev, ret_m);
      } else {
        const auto tl = al_get(lt_m, nx);
        if (al_is_null(tl)) {
          return false;
        } else {
          return xa_be_x64_pp_sld_dead_cfg_p(
            d,
            tl,
            lt_m,
            al_tail(wl),
            al_put(seen, nx, true),
            fuel,
            em,
            ev,
            ret_m
          );
        }
      }
    }
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto bit = al_shl(int64_t{1}, d);
    if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        return xa_be_x64_pp_sld_dead_cfg_p(d, nullptr, lt_m, wl, seen, fuel, em, ev, ret_m);
      } else {
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          r1,
          lt_m,
          wl,
          al_put(seen, lbl, true),
          al_fx_sub(fuel, int64_t{1}),
          em,
          ev,
          ret_m
        );
      }
    } else if ((op == int64_t{51}) || (op == int64_t{75}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_be_x64_pp_sld_dead_cfg_p(
        d,
        r1,
        lt_m,
        wl,
        seen,
        al_fx_sub(fuel, int64_t{1}),
        em,
        ev,
        ret_m
      );
    } else if (op == int64_t{21}) {
      if ((ret_m & bit) == int64_t{0}) {
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          nullptr,
          lt_m,
          wl,
          seen,
          al_fx_sub(fuel, int64_t{1}),
          em,
          ev,
          ret_m
        );
      } else {
        return false;
      }
    } else if (op == int64_t{9}) {
      if (xa_be_x64_pp_sld_trap_call_p(al_nth(int64_t{1}, ins))) {
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          nullptr,
          lt_m,
          wl,
          seen,
          al_fx_sub(fuel, int64_t{1}),
          em,
          ev,
          ret_m
        );
      } else {
        return false;
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          nullptr,
          lt_m,
          al_cons(tgt, wl),
          seen,
          al_fx_sub(fuel, int64_t{1}),
          em,
          ev,
          ret_m
        );
      } else {
        return false;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          r1,
          lt_m,
          al_cons(tgt, wl),
          seen,
          al_fx_sub(fuel, int64_t{1}),
          em,
          ev,
          ret_m
        );
      } else {
        return false;
      }
    } else if ((op == int64_t{59}) || (op == int64_t{60})) {
      return false;
    } else {
      const auto u0 = xa_be_x64_lv_step(ins, int64_t{0}, em, ev, nullptr, int64_t{0});
      if (!((u0 & bit) == int64_t{0})) {
        return false;
      } else {
        const auto u1 = xa_be_x64_lv_step(ins, bit, em, ev, nullptr, int64_t{0});
        if ((u1 & bit) == int64_t{0}) {
          return xa_be_x64_pp_sld_dead_cfg_p(
            d,
            nullptr,
            lt_m,
            wl,
            seen,
            al_fx_sub(fuel, int64_t{1}),
            em,
            ev,
            ret_m
          );
        } else {
          return xa_be_x64_pp_sld_dead_cfg_p(
            d,
            r1,
            lt_m,
            wl,
            seen,
            al_fx_sub(fuel, int64_t{1}),
            em,
            ev,
            ret_m
          );
        }
      }
    }
  }
}

/// Exact deadness check for register `d` starting at `xs` (peephole bounded scan + exact CFG `lv-ctx`).
[[nodiscard]] bool xa_be_x64_pp_sld_dead_p(int64_t d, auto xs, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  return (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, xs, lt_m, no_mv_ret_p, int64_t{96})) ||
    ((!al_is_null(lv_ctx)) &&
      (!(d == al_nth(int64_t{3}, lv_ctx))) &&
      al_truthy(xa_be_x64_pp_hbm_reg_dead_p(
        d,
        xs,
        al_nth(int64_t{0}, lv_ctx),
        al_nth(int64_t{1}, lv_ctx),
        al_nth(int64_t{2}, lv_ctx)
      ))));
}

/// Deadness check for non-pointer-proven `d` (adds CFG traversal treating 0-arg noreturn traps as dead exits).
// local
[[nodiscard]] bool xa_be_x64_pp_sld_dead_nonptr_p(int64_t d, auto xs, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  return (xa_be_x64_pp_sld_dead_p(d, xs, lt_m, no_mv_ret_p, lv_ctx) ||
    ((al_is_null(lv_ctx) || (!(d == al_nth(int64_t{3}, lv_ctx)))) &&
      al_truthy([&]() -> AlVal {
        const auto rm = al_if(al_is_null(lv_ctx), [&]() { return int64_t{61501}; }, [&]() { return al_nth(int64_t{2}, lv_ctx); });
        return xa_be_x64_pp_sld_dead_cfg_p(
          d,
          xs,
          lt_m,
          nullptr,
          AlMap{},
          int64_t{800},
          AlMap{},
          nullptr,
          rm
        );
      }())));
}

/// Exact deadness check for register `d` at local branch target `lbl`.
[[nodiscard]] bool xa_be_x64_pp_sld_dead_lbl_p(int64_t d, auto lbl, auto lt_m, auto no_mv_ret_p, auto lv_ctx, bool nonptr_p) {
  return (((!al_is_null(lv_ctx)) &&
      (!(d == al_nth(int64_t{3}, lv_ctx))) &&
      al_truthy([&]() -> AlVal {
        const auto bid = al_get(al_nth(int64_t{0}, lv_ctx), lbl);
        return ((!al_is_null(bid)) &&
          ((al_vec_ref(al_nth(int64_t{1}, lv_ctx), bid) & al_shl(int64_t{1}, d)) == int64_t{0}));
      }())) ||
    al_truthy([&]() -> AlVal {
      const auto tl = al_get(lt_m, lbl);
      return al_and(
        (!al_is_null(tl)),
        [&]() -> AlVal {
          return (nonptr_p ? xa_be_x64_pp_sld_dead_nonptr_p(d, tl, lt_m, no_mv_ret_p, lv_ctx) : xa_be_x64_pp_sld_dead_p(d, tl, lt_m, no_mv_ret_p, lv_ctx));
        }
      );
    }()));
}

/// O(1) check: `(120 d ...)` consumed only by `(test d, d | cmp d, K); je/jne` (`0 <= K <= 2^31 - 1`) with `d` dead after.
// local
[[nodiscard]] bool xa_be_x64_pp_sld_eq_dead_p(int64_t d, auto xs0, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  const auto xs = al_if((al_is_pair(xs0) && (al_head(al_head(xs0)) == int64_t{0})), [&]() { return al_tail(xs0); }, [&]() { return xs0; });
  if ((!al_is_pair(xs)) || (!al_is_pair(al_tail(xs)))) {
    return false;
  } else {
    const auto c1 = al_head(xs);
    const auto j1 = al_head(al_tail(xs));
    const auto rest = al_tail(al_tail(xs));
    const auto oc = al_head(c1);
    const auto oj = al_head(j1);
    return (((oj == int64_t{5}) || (oj == int64_t{6})) &&
      (al_equal(al_nth(int64_t{1}, j1), "e") || al_equal(al_nth(int64_t{1}, j1), "ne")) &&
      (((oc == int64_t{28}) && (al_nth(int64_t{1}, c1) == d) && (al_nth(int64_t{2}, c1) == d)) ||
        ((oc == int64_t{10}) &&
          (al_nth(int64_t{1}, c1) == d) &&
          al_is_int(al_nth(int64_t{2}, c1)) &&
          (!(al_is_f64(al_nth(int64_t{2}, c1)))) &&
          (al_nth(int64_t{2}, c1) >= int64_t{0}) &&
          (al_nth(int64_t{2}, c1) <= int64_t{2147483647}))) &&
      al_truthy([&]() -> AlVal {
        const auto lbl = al_nth(int64_t{2}, j1);
        const auto tl = al_get(lt_m, al_nth(int64_t{2}, j1));
        return al_and(
          (!al_is_null(tl)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, int64_t{16}),
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16}),
                  [&]() -> AlVal {
                    return (xa_be_x64_pp_sld_dead_nonptr_p(d, rest, lt_m, no_mv_ret_p, lv_ctx) &&
                      xa_be_x64_pp_sld_dead_lbl_p(d, lbl, lt_m, no_mv_ret_p, lv_ctx, true));
                  }
                );
              }
            );
          }
        );
      }()));
  }
}

/// O(1) check: `(120 d ...)` immediately followed by `[(0 L)] (145 32 d2 d)` with `d` dead after -> safe to demote to `op 42`.
// local
[[nodiscard]] bool xa_be_x64_pp_sld_sext_dead_p(int64_t d, auto xs0, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  const auto xs = al_if((al_is_pair(xs0) && (al_head(al_head(xs0)) == int64_t{0})), [&]() { return al_tail(xs0); }, [&]() { return xs0; });
  return (al_is_pair(xs) &&
    al_truthy([&]() -> AlVal {
      const auto nx = al_head(xs);
      return al_and(
        (al_head(nx) == int64_t{145}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, nx) == int64_t{32}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{3}, nx) == d),
                [&]() -> AlVal {
                  return ((al_nth(int64_t{2}, nx) == d) ||
                    xa_be_x64_pp_sld_dead_nonptr_p(d, al_tail(xs), lt_m, no_mv_ret_p, lv_ctx));
                }
              );
            }
          );
        }
      );
    }()));
}

/// Extract length-prefixed bijective function tag `<len>_<name>` from entry label `(0 name)`.
/// Because the leading decimal length uniquely delimits `<name>`, distinct functions never share prefixes.
// local
[[nodiscard]] std::string xa_be_x64_pp_fn_tag(auto ir) {
  const auto s = al_if((al_is_pair(ir) && (al_head(al_head(ir)) == int64_t{0})), [&]() { return al_str(al_nth(int64_t{1}, al_head(ir))); }, [&]() { return "fn"; });
  return al_cat(al_str(al_len(s)), "_", s);
}

/// Allocate a fresh local label `(cat pfx sid)` unused in `lt-m` and `ref-m`, returning `(cons lbl next-sid)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_sld_fresh_lbl(std::string pfx, int64_t sid, auto lt_m, auto ref_m) {
  const auto cand = al_cat(pfx, al_str(sid));
  if (al_has(lt_m, cand) || al_has(ref_m, cand)) {
    return xa_be_x64_pp_sld_fresh_lbl(pfx, al_fx_add(sid, int64_t{1}), lt_m, ref_m);
  } else {
    return al_cons(cand, al_fx_add(sid, int64_t{1}));
  }
}

/// Rewrite pass for `xa-be-x64-pp-sink-ld32-cmp-ex`: sink pure indexed 32-bit loads past independent compares/branches
/// and apply exact-CFG `movsxd -> movl` demotion, prefixing any cold `(0 L_mid)` stubs with `fn-pfx`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_sld_rw(auto xs, auto lt_m, auto ref_m, auto no_mv_ret_p, auto lv_ctx, bool stub_ok_p, std::string fn_pfx, int64_t sid, bool chg, auto acc, auto stubs) {
  if (al_is_null(xs)) {
    if (!chg) {
      return nullptr;
    } else {
      return xa_rev_prepend(acc, al_reverse(stubs));
    }
  } else {
    const auto i0 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op0 = al_head(i0);
    if (op0 == int64_t{6}) {
      return xa_be_x64_pp_sld_rw(
        r1,
        lt_m,
        ref_m,
        no_mv_ret_p,
        lv_ctx,
        stub_ok_p,
        fn_pfx,
        sid,
        chg,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, i0), al_nth(int64_t{2}, i0)), acc),
        stubs
      );
    } else if (op0 == int64_t{8}) {
      return xa_be_x64_pp_sld_rw(
        r1,
        lt_m,
        ref_m,
        no_mv_ret_p,
        lv_ctx,
        stub_ok_p,
        fn_pfx,
        sid,
        chg,
        al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, i0)), acc),
        stubs
      );
    } else if (!((op0 == int64_t{42}) || (op0 == int64_t{120}))) {
      return xa_be_x64_pp_sld_rw(
        r1,
        lt_m,
        ref_m,
        no_mv_ret_p,
        lv_ctx,
        stub_ok_p,
        fn_pfx,
        sid,
        chg,
        al_cons(i0, acc),
        stubs
      );
    } else {
      const auto d = al_nth(int64_t{1}, i0);
      const auto np_p = ((int64_t{61448} & al_shl(int64_t{1}, d)) == int64_t{0});
      const auto mid_l = [&]() -> AlVal {
        if (al_is_pair(r1) &&
          (al_head(al_head(r1)) == int64_t{0}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1))))) {
          return al_nth(int64_t{1}, al_head(r1));
        } else {
          return nullptr;
        }
      }();
      const auto rc = al_if(al_is_null(mid_l), [&]() { return r1; }, [&]() { return al_tail(r1); });
      if ((al_is_null(mid_l) || stub_ok_p) &&
        (!(d == int64_t{4})) &&
        (!(d == int64_t{5})) &&
        al_is_pair(rc) &&
        al_is_pair(al_tail(rc)) &&
        al_truthy([&]() -> AlVal {
          const auto i1 = al_head(rc);
          const auto i2 = al_head(al_tail(rc));
          const auto o1 = al_head(i1);
          const auto o2 = al_head(i2);
          return (((o2 == int64_t{5}) || (o2 == int64_t{6})) &&
            ((((o1 == int64_t{22}) || (o1 == int64_t{28})) &&
                (!(al_nth(int64_t{1}, i1) == d)) &&
                (!(al_nth(int64_t{2}, i1) == d))) ||
              ((o1 == int64_t{10}) && (!(al_nth(int64_t{1}, i1) == d)))) &&
            xa_be_x64_pp_sld_dead_lbl_p(
              d,
              al_nth(int64_t{2}, i2),
              lt_m,
              no_mv_ret_p,
              lv_ctx,
              al_truthy(np_p)
            ));
        }())) {
        const auto r2 = al_tail(al_tail(rc));
        const auto i1 = al_head(rc);
        const auto i2 = al_head(al_tail(rc));
        const auto j2 = al_if((al_head(i2) == int64_t{6}), [&]() { return al_list(int64_t{5}, al_nth(int64_t{1}, i2), al_nth(int64_t{2}, i2)); }, [&]() { return i2; });
        const auto dem = al_and(
          (op0 == int64_t{120}),
          [&]() -> AlVal {
            return (xa_be_x64_pp_sld_eq_dead_p(d, r2, lt_m, no_mv_ret_p, lv_ctx) ||
              xa_be_x64_pp_sld_sext_dead_p(d, r2, lt_m, no_mv_ret_p, lv_ctx));
          }
        );
        const auto ld1 = al_if(al_truthy(dem), [&]() { return al_cons(int64_t{42}, al_tail(i0)); }, [&]() { return i0; });
        if (al_is_null(mid_l)) {
          return xa_be_x64_pp_sld_rw(
            r2,
            lt_m,
            ref_m,
            no_mv_ret_p,
            lv_ctx,
            stub_ok_p,
            fn_pfx,
            sid,
            true,
            al_cons(ld1, al_cons(j2, al_cons(i1, acc))),
            stubs
          );
        } else {
          const auto fr = xa_be_x64_pp_sld_fresh_lbl(fn_pfx, sid, lt_m, ref_m);
          const auto pl = al_head(fr);
          const auto sb = al_list(al_list(int64_t{0}, mid_l), i1, j2, al_list(int64_t{7}, pl));
          return xa_be_x64_pp_sld_rw(
            r2,
            lt_m,
            ref_m,
            no_mv_ret_p,
            lv_ctx,
            stub_ok_p,
            fn_pfx,
            al_tail(fr),
            true,
            al_cons(al_list(int64_t{0}, pl), al_cons(ld1, al_cons(j2, al_cons(i1, acc)))),
            xa_rev_prepend(sb, stubs)
          );
        }
      } else if ((op0 == int64_t{120}) &&
        (!(d == int64_t{4})) &&
        (!(d == int64_t{5})) &&
        al_is_pair(r1) &&
        (xa_be_x64_pp_sld_eq_dead_p(d, r1, lt_m, no_mv_ret_p, lv_ctx) ||
          xa_be_x64_pp_sld_sext_dead_p(d, r1, lt_m, no_mv_ret_p, lv_ctx))) {
        return xa_be_x64_pp_sld_rw(
          r1,
          lt_m,
          ref_m,
          no_mv_ret_p,
          lv_ctx,
          stub_ok_p,
          fn_pfx,
          sid,
          true,
          al_cons(al_cons(int64_t{42}, al_tail(i0)), acc),
          stubs
        );
      } else {
        return xa_be_x64_pp_sld_rw(
          r1,
          lt_m,
          ref_m,
          no_mv_ret_p,
          lv_ctx,
          stub_ok_p,
          fn_pfx,
          sid,
          chg,
          al_cons(i0, acc),
          stubs
        );
      }
    }
  }
}

/// True when the last instruction of `xs` cannot fall through into appended cold stubs: `7`/`8`/`21`/`60`,
/// or a strictly 0-arg noreturn runtime trap `(9 tgt)` optionally followed by trailing `(75)` (`pause`).
// local
[[nodiscard]] bool xa_be_x64_pp_sld_last_nft_p(auto xs, bool ok) {
  if (al_is_null(xs)) {
    return ok;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ok1 = [&]() -> AlVal {
      if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21}) || (op == int64_t{60})) {
        return true;
      } else if (op == int64_t{9}) {
        return xa_be_x64_pp_sld_trap_call_p(al_nth(int64_t{1}, ins));
      } else if (op == int64_t{75}) {
        return ok;
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_pp_sld_last_nft_p(al_tail(xs), al_truthy(ok1));
  }
}

/// Public entry for R25-4: sink pure indexed 32-bit loads past independent branches + exact-CFG `movsxd -> movl` demotion.
[[nodiscard]] AlVal xa_be_x64_pp_sink_ld32_cmp_ex(auto ir, auto no_mv_ret_p, auto lv_ctx) {
  if (!xa_be_x64_pp_sld_has_cand_p(ir)) {
    return al_cons(ir, lv_ctx);
  } else {
    const auto lt_m = xa_be_x64_pp_dm120_lbl_map(ir, AlMap{});
    const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
    const auto ctx = xa_be_x64_pp_sld_lv_ctx(ir, no_mv_ret_p, lv_ctx);
    const auto stub_ok_p = (xa_be_x64_pp_sld_last_nft_p(ir, false) &&
      (!(al_truthy(xa_be_x64_pp_csf_frame_split_p(al_tail(ir), nullptr)))));
    const auto fn_pfx = al_cat(".Lsld_", xa_be_x64_pp_fn_tag(ir), "_p_");
    const auto rw = xa_be_x64_pp_sld_rw(
      ir,
      lt_m,
      ref_m,
      no_mv_ret_p,
      ctx,
      al_truthy(stub_ok_p),
      fn_pfx,
      int64_t{0},
      false,
      nullptr,
      nullptr
    );
    return al_cons(al_if(al_is_null(rw), [&]() { return ir; }, [&]() { return rw; }), ctx);
  }
}

/// Store-free, label-free opcodes permitted in the straight-line loop prefix between `(0 H)` and the forwarded load.
// local
[[nodiscard]] bool xa_be_x64_lc_no_store_p(int64_t op) {
  const auto xar_case_k = op;
  switch (al_int(xar_case_k)) {
    case int64_t{1}:
    case int64_t{2}:
    case int64_t{4}:
    case int64_t{5}:
    case int64_t{6}:
    case int64_t{10}:
    case int64_t{11}:
    case int64_t{12}:
    case int64_t{13}:
    case int64_t{14}:
    case int64_t{22}:
    case int64_t{23}:
    case int64_t{24}:
    case int64_t{25}:
    case int64_t{26}:
    case int64_t{27}:
    case int64_t{28}:
    case int64_t{31}:
    case int64_t{32}:
    case int64_t{33}:
    case int64_t{34}:
    case int64_t{35}:
    case int64_t{36}:
    case int64_t{37}:
    case int64_t{38}:
    case int64_t{40}:
    case int64_t{42}:
    case int64_t{44}:
    case int64_t{51}:
    case int64_t{56}:
    case int64_t{61}:
    case int64_t{62}:
    case int64_t{76}:
    case int64_t{120}:
    case int64_t{135}:
    case int64_t{140}:
    case int64_t{141}:
    case int64_t{143}:
    case int64_t{145}:
    case int64_t{148}:
    case int64_t{163}:
    case int64_t{187}:
    case int64_t{191}:
    case int64_t{245}:
    case int64_t{246}:
    case int64_t{247}:
    case int64_t{261}:
    case int64_t{263}:
    case int64_t{267}:
    {
      return true;
    }
    default: {
      return false;
    }
  }
}

/// Return `(cons read-write-mask def-mask)` for known x86-64 MIR instruction `ins`, or `nil` on unknown/complex ops.
// local
[[nodiscard]] AlVal xa_be_x64_lc_rw_def(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{51}:
      case int64_t{75}:
      case int64_t{191}:
      case int64_t{267}:
      {
        return al_cons(int64_t{0}, int64_t{0});
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{14}:
      case int64_t{38}:
      case int64_t{56}:
      case int64_t{77}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons((d | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))), d);
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{16}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons(d, d);
      }
      case int64_t{10}:
      case int64_t{13}:
      {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{1}, ins)), int64_t{0});
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{141}:
      case int64_t{266}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons(d, d);
      }
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return al_cons((al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))), int64_t{0});
      }
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{37}:
      case int64_t{163}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons((d | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))), d);
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{148}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons((d | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))), d);
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{248}:
      {
        return al_cons((al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins)))), int64_t{0});
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        return al_cons((al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))), int64_t{0});
      }
      case int64_t{52}:
      {
        return al_cons(int64_t{5}, int64_t{4});
      }
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      {
        return al_cons((int64_t{5} | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))), int64_t{5});
      }
      case int64_t{19}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
        return al_cons((d | int64_t{16}), (d | int64_t{16}));
      }
      case int64_t{21}:
      {
        return al_cons(int64_t{0}, int64_t{0});
      }
      case int64_t{76}:
      case int64_t{145}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
        return al_cons((d | al_shl(int64_t{1}, al_nth(int64_t{3}, ins))), d);
      }
      case int64_t{140}:
      {
        const auto d = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
        return al_cons(d, d);
      }
      default: break;
    }
  }
  return nullptr;
}

/// Peel optional single leading local label `(0 L)` from `xs` -> `(cons opt-lbl rest)`.
// local
[[nodiscard]] AlVal xa_be_x64_lc_peel_lbl(auto xs) {
  if (al_is_pair(xs) &&
    (al_head(al_head(xs)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs))))) {
    return al_cons(al_nth(int64_t{1}, al_head(xs)), al_tail(xs));
  } else {
    return al_cons(nullptr, xs);
  }
}

/// Match `(22 ri lim) (5|6 "ae" Lt) [(0 L1)] [(34 ri K)] (42|120 rv A ri [disp])` -> `(list lop rv A ri lim shk disp Lt L1 rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lc_match_ld(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto p2 = xa_be_x64_lc_peel_lbl(al_tail(al_tail(xs)));
    const auto l1 = al_head(p2);
    const auto r2 = al_tail(p2);
    const auto ok_c = (al_is_pair(r2) &&
      (al_head(i0) == int64_t{22}) &&
      ((al_head(i1) == int64_t{5}) || (al_head(i1) == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, i1), "ae"));
    if (!al_truthy(ok_c)) {
      return nullptr;
    } else {
      const auto ri = al_nth(int64_t{1}, i0);
      const auto lim = al_nth(int64_t{2}, i0);
      const auto lt = al_nth(int64_t{2}, i1);
      const auto i2 = al_head(r2);
      const auto has_s = ((al_head(i2) == int64_t{34}) &&
        (al_nth(int64_t{1}, i2) == ri) &&
        al_is_int(al_nth(int64_t{2}, i2)) &&
        (al_nth(int64_t{2}, i2) >= int64_t{1}) &&
        (al_nth(int64_t{2}, i2) <= int64_t{4}) &&
        al_is_pair(al_tail(r2)));
      const auto shk = al_if(al_truthy(has_s), [&]() { return al_nth(int64_t{2}, i2); }, [&]() { return int64_t{0}; });
      const auto ld = al_if(al_truthy(has_s), [&]() { return al_head(al_tail(r2)); }, [&]() { return i2; });
      const auto rest = al_if(al_truthy(has_s), [&]() { return al_tail(al_tail(r2)); }, [&]() { return al_tail(r2); });
      const auto lop = al_head(ld);
      if (((lop == int64_t{42}) || (lop == int64_t{120})) &&
        (al_nth(int64_t{3}, ld) == ri) &&
        al_truthy([&]() -> AlVal {
          const auto rv = al_nth(int64_t{1}, ld);
          const auto a = al_nth(int64_t{2}, ld);
          return ((!(rv == int64_t{4})) &&
            (!(rv == int64_t{5})) &&
            (!(ri == int64_t{4})) &&
            (!(ri == int64_t{5})) &&
            (!(a == int64_t{4})) &&
            (!(a == int64_t{5})) &&
            (!(lim == int64_t{4})) &&
            (!(lim == int64_t{5})) &&
            (!(rv == ri)) &&
            (!(rv == a)) &&
            (!(rv == lim)) &&
            (!(ri == a)) &&
            (!(ri == lim)));
        }())) {
        return al_list(
          lop,
          al_nth(int64_t{1}, ld),
          al_nth(int64_t{2}, ld),
          ri,
          lim,
          shk,
          xa_idx_disp(ld),
          lt,
          l1,
          rest
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Match `[(0 Lgot)] (22 rw lim) (5|6 "ae" Lt2) [(0 L2)] [(34 rw K)] (43 A rw rv [disp]) (11 iv 1) (22 iv end) (5|6 cc H)`.
/// When `(0 L2)` is present and referenced in `ref-m`, requires `after-be` to start with a local `(7|8 ex-l)` so the
/// cold `(0 L2)` stub can invalidate `k1`, store `rv` without poisoning the cache, and execute the loop back-edge safely.
// local
[[nodiscard]] AlVal xa_be_x64_lc_match_st(auto xs0, auto a, auto lim, auto rv, int64_t shk, int64_t disp, auto hdr, auto ref_m) {
  const auto p0 = xa_be_x64_lc_peel_lbl(xs0);
  const auto lgot = al_head(p0);
  const auto xs = al_tail(p0);
  if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto p2 = xa_be_x64_lc_peel_lbl(al_tail(al_tail(xs)));
    const auto l20 = al_head(p2);
    const auto r2 = al_tail(p2);
    const auto l2 = al_if(((!al_is_null(l20)) && al_has(ref_m, l20)), [&]() { return l20; }, [&]() { return nullptr; });
    if (!(al_is_pair(r2) &&
      (al_head(i0) == int64_t{22}) &&
      (al_nth(int64_t{2}, i0) == lim) &&
      ((al_head(i1) == int64_t{5}) || (al_head(i1) == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, i1), "ae"))) {
      return nullptr;
    } else {
      const auto rw = al_nth(int64_t{1}, i0);
      const auto lt2 = al_nth(int64_t{2}, i1);
      const auto has_s = (shk > int64_t{0});
      const auto sh_ok = ((!al_truthy(has_s)) ||
        (al_is_pair(r2) &&
          al_is_pair(al_tail(r2)) &&
          al_equal(al_head(r2), al_list(int64_t{34}, rw, shk))));
      const auto st = [&]() -> AlVal {
        if (al_truthy(sh_ok) && al_is_pair(r2)) {
          if (al_truthy(has_s)) {
            return al_head(al_tail(r2));
          } else {
            return al_head(r2);
          }
        } else {
          return nullptr;
        }
      }();
      const auto r3 = [&]() -> AlVal {
        if (al_truthy(sh_ok) && al_is_pair(r2)) {
          if (al_truthy(has_s)) {
            return al_tail(al_tail(r2));
          } else {
            return al_tail(r2);
          }
        } else {
          return nullptr;
        }
      }();
      if (!(al_truthy(sh_ok) &&
        al_is_pair(st) &&
        (al_head(st) == int64_t{43}) &&
        (al_nth(int64_t{1}, st) == a) &&
        (al_nth(int64_t{2}, st) == rw) &&
        (al_nth(int64_t{3}, st) == rv) &&
        al_equal(xa_idx_disp(st), disp) &&
        (!(rw == int64_t{4})) &&
        (!(rw == int64_t{5})) &&
        (!(rw == a)) &&
        (!(rw == lim)) &&
        (!(rw == rv)) &&
        al_is_pair(r3) &&
        al_is_pair(al_tail(r3)) &&
        al_is_pair(al_tail(al_tail(r3))))) {
        return nullptr;
      } else {
        const auto b0 = al_head(r3);
        const auto b1 = al_head(al_tail(r3));
        const auto b2 = al_nth(int64_t{2}, r3);
        const auto r4 = al_tail(al_tail(al_tail(r3)));
        const auto ex_ok = al_or(
          al_is_null(l2),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(r4),
              [&]() -> AlVal {
                return al_and(
                  ((al_head(al_head(r4)) == int64_t{7}) || (al_head(al_head(r4)) == int64_t{8})),
                  [&]() -> AlVal {
                    return xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r4)));
                  }
                );
              }
            );
          }
        );
        if (al_truthy(ex_ok) &&
          (al_head(b0) == int64_t{11}) &&
          (al_head(b1) == int64_t{22}) &&
          ((al_head(b2) == int64_t{5}) || (al_head(b2) == int64_t{6})) &&
          al_equal(al_nth(int64_t{2}, b2), hdr) &&
          (!(al_nth(int64_t{1}, b0) == a)) &&
          (!(al_nth(int64_t{1}, b0) == lim))) {
          return al_list(rw, lt2, al_list(b0, b1, b2), r4, lgot, l2);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Walk straight-line store-free prefix from `(0 hdr)` looking for `match-ld` + `match-st`.
/// Interior labels `(0 L)` are admitted strictly when `L` is local and unreferenced in `ref-m` (fallthrough-only).
// local
[[nodiscard]] AlVal xa_be_x64_lc_scan_path(auto xs, auto hdr, int64_t fuel, auto ref_m, auto rev_pfx, int64_t prw, auto pfx_exits) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto lm = xa_be_x64_lc_match_ld(xs);
    const auto sm = [&]() -> AlVal {
      if (al_is_null(lm)) {
        return nullptr;
      } else {
        return xa_be_x64_lc_match_st(
          al_nth(int64_t{9}, lm),
          al_nth(int64_t{2}, lm),
          al_nth(int64_t{4}, lm),
          al_nth(int64_t{1}, lm),
          al_nth(int64_t{5}, lm),
          al_nth(int64_t{6}, lm),
          hdr,
          ref_m
        );
      }
    }();
    if (!al_is_null(sm)) {
      const auto rw1 = (prw | (al_shl(int64_t{1}, al_nth(int64_t{1}, lm)) | (al_shl(int64_t{1}, al_nth(int64_t{2}, lm)) | (al_shl(int64_t{1}, al_nth(int64_t{3}, lm)) | (al_shl(int64_t{1}, al_nth(int64_t{4}, lm)) | al_shl(int64_t{1}, al_nth(int64_t{0}, sm)))))));
      const auto b0 = al_nth(int64_t{0}, al_nth(int64_t{2}, sm));
      const auto b1 = al_nth(int64_t{1}, al_nth(int64_t{2}, sm));
      const auto rw2 = (rw1 | (al_shl(int64_t{1}, al_nth(int64_t{1}, b0)) | (al_shl(int64_t{1}, al_nth(int64_t{1}, b1)) | al_shl(int64_t{1}, al_nth(int64_t{2}, b1)))));
      return al_list(
        rev_pfx,
        lm,
        sm,
        rw2,
        al_cons(al_nth(int64_t{7}, lm), al_cons(al_nth(int64_t{1}, sm), pfx_exits)),
        pfx_exits
      );
    } else {
      const auto ins = al_head(xs);
      const auto op = al_head(ins);
      const auto rwd = xa_be_x64_lc_rw_def(ins);
      if (op == int64_t{0}) {
        if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
          (!(al_has(ref_m, al_nth(int64_t{1}, ins))))) {
          return xa_be_x64_lc_scan_path(
            al_tail(xs),
            hdr,
            al_fx_sub(fuel, int64_t{1}),
            ref_m,
            al_cons(ins, rev_pfx),
            prw,
            pfx_exits
          );
        } else {
          return nullptr;
        }
      } else if ((!xa_be_x64_lc_no_store_p(op)) || al_is_null(rwd)) {
        return nullptr;
      } else {
        const auto ex1 = al_if(((op == int64_t{5}) || (op == int64_t{6})), [&]() { return al_cons(al_nth(int64_t{2}, ins), pfx_exits); }, [&]() { return pfx_exits; });
        return xa_be_x64_lc_scan_path(
          al_tail(xs),
          hdr,
          al_fx_sub(fuel, int64_t{1}),
          ref_m,
          al_cons(ins, rev_pfx),
          (prw | al_head(rwd)),
          ex1
        );
      }
    }
  }
}

/// True when straight-line block starting at `xs` ends in `(21)` (`ret`) with no branches/calls (an exit epilogue).
// local
[[nodiscard]] bool xa_be_x64_lc_epilogue_p(auto xs, int64_t k) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return false;
  } else {
    const auto op = al_head(al_head(xs));
    if (op == int64_t{21}) {
      return true;
    } else if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return false;
    } else {
      return xa_be_x64_lc_epilogue_p(al_tail(xs), al_fx_sub(k, int64_t{1}));
    }
  }
}

/// True when `xs` starts with a strictly 0-arg noreturn runtime trap call, which can never reach `hdr`.
// local
[[nodiscard]] bool xa_be_x64_lc_trap_blk_p(auto xs) {
  return (al_is_pair(xs) &&
    (al_head(al_head(xs)) == int64_t{9}) &&
    xa_be_x64_pp_sld_trap_call_p(al_nth(int64_t{1}, al_head(xs))));
}

/// Scan one straight-line block starting at `xs` until terminator (`7`/`8`/`21`/fallthrough `(0 L)`), pushing every
/// reachable local target (including fallthrough `(0 L)`) onto `wl`. Returns `'bad` on any call/indirect-jmp or write to `a`/`lim`.
// local
[[nodiscard]] AlVal xa_be_x64_lc_scan_blk(auto xs, int64_t a, int64_t lim, auto wl) {
  if (al_is_null(xs)) {
    return wl;
  } else if (xa_be_x64_lc_trap_blk_p(xs)) {
    return wl;
  } else if (xa_be_x64_lc_epilogue_p(xs, int64_t{24})) {
    return wl;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rwd = xa_be_x64_lc_rw_def(ins);
    if (op == int64_t{0}) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
        return al_cons(al_nth(int64_t{1}, ins), wl);
      } else {
        return al_sym("bad");
      }
    } else if ((op == int64_t{9}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{15}) ||
      (op == int64_t{16}) ||
      (op == int64_t{17}) ||
      (op == int64_t{47}) ||
      (op == int64_t{180}) ||
      al_is_null(rwd)) {
      return al_sym("bad");
    } else if (!((al_tail(rwd) & (al_shl(int64_t{1}, a) | al_shl(int64_t{1}, lim))) == int64_t{0})) {
      return al_sym("bad");
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
        return al_cons(al_nth(int64_t{1}, ins), wl);
      } else {
        return al_sym("bad");
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
        return xa_be_x64_lc_scan_blk(al_tail(xs), a, lim, al_cons(al_nth(int64_t{2}, ins), wl));
      } else {
        return al_sym("bad");
      }
    } else {
      return xa_be_x64_lc_scan_blk(al_tail(xs), a, lim, wl);
    }
  }
}

/// BFS over all blocks reachable from `hdr` (excluding `ret` epilogues and 0-arg noreturn traps):
/// verifies zero calls/indirect jumps and neither `a` nor `lim` is ever written on any path reachable from `hdr`.
// local
[[nodiscard]] bool xa_be_x64_lc_reach_ok_p(auto wl, auto seen, int64_t a, int64_t lim, auto lt_m, int64_t fuel) {
  if (al_is_null(wl)) {
    return true;
  } else if (fuel <= int64_t{0}) {
    return false;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_lc_reach_ok_p(al_tail(wl), seen, a, lim, lt_m, fuel);
  } else {
    const auto lbl = al_head(wl);
    const auto tl = al_get(lt_m, lbl);
    if (al_is_null(tl)) {
      return false;
    } else {
      const auto wl1 = xa_be_x64_lc_scan_blk(tl, a, lim, al_tail(wl));
      if (al_eq(wl1, al_sym("bad"))) {
        return false;
      } else {
        return xa_be_x64_lc_reach_ok_p(
          wl1,
          al_put(seen, lbl, true),
          a,
          lim,
          lt_m,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// True when register `r` is dead at every exit label in `exits`.
// local
[[nodiscard]] bool xa_be_x64_lc_dead_exits_p(int64_t r, auto exits, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(exits)) {
    return true;
  } else {
    const auto tl = al_get(lt_m, al_head(exits));
    return ((!al_is_null(tl)) &&
      xa_be_x64_pp_sld_dead_p(r, tl, lt_m, no_mv_ret_p, lv_ctx) &&
      xa_be_x64_lc_dead_exits_p(r, al_tail(exits), lt_m, no_mv_ret_p, lv_ctx));
  }
}

/// Pick the first register in `cands` not in `forb`, dead at `hdr-tail`, `after-be`, and every exit in `exits`.
// local
[[nodiscard]] int64_t xa_be_x64_lc_pick_reg(auto cands, int64_t forb, auto hdr_tail, auto after_be, auto exits, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else {
    const auto r = al_head(cands);
    if (((forb & al_shl(int64_t{1}, r)) == int64_t{0}) &&
      (!(r == al_nth(int64_t{3}, lv_ctx))) &&
      xa_be_x64_pp_sld_dead_p(r, hdr_tail, lt_m, no_mv_ret_p, lv_ctx) &&
      xa_be_x64_pp_sld_dead_p(r, after_be, lt_m, no_mv_ret_p, lv_ctx) &&
      xa_be_x64_lc_dead_exits_p(r, exits, lt_m, no_mv_ret_p, lv_ctx)) {
      return r;
    } else {
      return xa_be_x64_lc_pick_reg(
        al_tail(cands),
        forb,
        hdr_tail,
        after_be,
        exits,
        lt_m,
        no_mv_ret_p,
        lv_ctx
      );
    }
  }
}

/// Collect callee-saved GPRs (`rbx`, `r12..r15`) saved in the function prologue before the first branch/call.
// local
[[nodiscard]] AlVal xa_be_x64_lc_pro_saved(auto xs, int64_t k, auto acc) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_nth(int64_t{3}, ins);
        return ((r == int64_t{3}) || ((r >= int64_t{12}) && (r <= int64_t{15})));
      }())) {
      return xa_be_x64_lc_pro_saved(
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(al_nth(int64_t{3}, ins), acc)
      );
    } else if ((op == int64_t{5}) && al_equal(al_nth(int64_t{2}, ins), "rt_sb_stack_err")) {
      return xa_be_x64_lc_pro_saved(al_tail(xs), al_fx_sub(k, int64_t{1}), acc);
    } else if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21})) {
      return acc;
    } else {
      return xa_be_x64_lc_pro_saved(al_tail(xs), al_fx_sub(k, int64_t{1}), acc);
    }
  }
}

/// True when `ri` is provably a 32-bit sign/zero-extended value (`op 42`/`120`/`135`/`261`/`145 32`) in `rev-pfx`,
/// guaranteeing `ri` can never equal the 64-bit sentinel `2^62 = 4611686018427387904`.
// local
[[nodiscard]] bool xa_be_x64_lc_ri32_p(int64_t ri, auto rev_pfx) {
  if (al_is_null(rev_pfx)) {
    return false;
  } else {
    const auto ins = al_head(rev_pfx);
    const auto op = al_head(ins);
    const auto rwd = xa_be_x64_lc_rw_def(ins);
    if (al_is_null(rwd)) {
      return false;
    } else if ((al_tail(rwd) & al_shl(int64_t{1}, ri)) == int64_t{0}) {
      return xa_be_x64_lc_ri32_p(ri, al_tail(rev_pfx));
    } else if ((op == int64_t{42}) ||
      (op == int64_t{120}) ||
      (op == int64_t{135}) ||
      (op == int64_t{261})) {
      return true;
    } else if ((op == int64_t{145}) && (al_nth(int64_t{1}, ins) == int64_t{32})) {
      return true;
    } else {
      return false;
    }
  }
}

/// Find the first back-edge loop header matching `lc-scan-path` with loop-invariant `a`/`lim`, proven 32-bit `ri`,
/// and two dead cache registers `(k1, k2)`.
// local
[[nodiscard]] AlVal xa_be_x64_lc_find(auto xs, auto bm, auto cands, auto lt_m, auto ref_m, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (!((al_head(ins) == int64_t{0}) && al_has(bm, al_nth(int64_t{1}, ins)))) {
      return xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx);
    } else {
      const auto hdr = al_nth(int64_t{1}, ins);
      const auto hit = xa_be_x64_lc_scan_path(r1, hdr, int64_t{24}, ref_m, nullptr, int64_t{0}, nullptr);
      if (al_is_null(hit)) {
        return xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx);
      } else {
        const auto rev_pfx = al_nth(int64_t{0}, hit);
        const auto lm = al_nth(int64_t{1}, hit);
        const auto sm = al_nth(int64_t{2}, hit);
        const auto rwm = al_nth(int64_t{3}, hit);
        const auto exits = al_nth(int64_t{4}, hit);
        const auto pfx_exits = al_nth(int64_t{5}, hit);
        const auto a = al_nth(int64_t{2}, lm);
        const auto ri = al_nth(int64_t{3}, lm);
        const auto lim = al_nth(int64_t{4}, lm);
        const auto after_ld = al_nth(int64_t{9}, lm);
        const auto after_be = al_nth(int64_t{3}, sm);
        const auto ok_ri = (xa_be_x64_lc_ri32_p(ri, rev_pfx) &&
          xa_be_x64_pp_sld_dead_p(ri, after_ld, lt_m, no_mv_ret_p, lv_ctx));
        const auto ok_inv = al_and(
          ok_ri,
          [&]() -> AlVal {
            return xa_be_x64_lc_reach_ok_p(al_list(hdr), AlMap{}, a, lim, lt_m, int64_t{512});
          }
        );
        const auto k1 = al_if(al_truthy(ok_inv), [&]() { return xa_be_x64_lc_pick_reg(cands, rwm, r1, after_be, exits, lt_m, no_mv_ret_p, lv_ctx); }, [&]() { return int64_t{-1}; });
        const auto k2 = [&]() -> AlVal {
          if (k1 >= int64_t{0}) {
            return xa_be_x64_lc_pick_reg(
              cands,
              (rwm | al_shl(int64_t{1}, k1)),
              r1,
              after_be,
              exits,
              lt_m,
              no_mv_ret_p,
              lv_ctx
            );
          } else {
            return int64_t{-1};
          }
        }();
        if (k2 >= int64_t{0}) {
          return al_list(hdr, k1, k2, lm, sm, al_reverse(rev_pfx), r1, pfx_exits);
        } else {
          return xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx);
        }
      }
    }
  }
}

/// True when `pfx` tail neither reads nor writes any register in `mask` (`iv`/`lim2`), and every branch target has dead RFLAGS.
// local
[[nodiscard]] bool xa_be_x64_lc_u2_pfx_ok_p(auto xs, int64_t mask, auto lt_m) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rwd = xa_be_x64_lc_rw_def(ins);
    return ((!al_is_null(rwd)) &&
      ((al_head(rwd) & mask) == int64_t{0}) &&
      ((!((op == int64_t{5}) || (op == int64_t{6}))) ||
        al_truthy([&]() -> AlVal {
          const auto tl = al_get(lt_m, al_nth(int64_t{2}, ins));
          return al_and(
            (!al_is_null(tl)),
            [&]() -> AlVal {
              return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16});
            }
          );
        }())) &&
      xa_be_x64_lc_u2_pfx_ok_p(al_tail(xs), mask, lt_m));
  }
}

/// Rewrite `pfx` for unrolled lane `step` (`0..k-1`): strip unreferenced fallthrough labels `(0 L)` so zero duplicate
/// labels are emitted across lanes, bump first load's disp by `4 * step`, and redirect every `(5|6 cc L)` to a cold bridge.
// local
[[nodiscard]] AlVal xa_be_x64_lc_u2_rw_pfx(auto xs, bool first, int64_t iv, int64_t lim2, int64_t step, int64_t r_adj, auto tag, int64_t bi, auto acc, auto stubs) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(acc), stubs);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return xa_be_x64_lc_u2_rw_pfx(al_tail(xs), first, iv, lim2, step, r_adj, tag, bi, acc, stubs);
    } else if (first && (step > int64_t{0})) {
      const auto d1 = al_fx_add(xa_idx_disp(ins), al_fx_mul(int64_t{4}, step));
      const auto i1 = al_list(
        op,
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, ins),
        al_nth(int64_t{3}, ins),
        d1
      );
      return xa_be_x64_lc_u2_rw_pfx(
        al_tail(xs),
        false,
        iv,
        lim2,
        step,
        r_adj,
        tag,
        bi,
        al_cons(i1, acc),
        stubs
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto bl = al_cat(tag, al_str(bi));
      const auto br = [&]() -> AlVal {
        if (step > int64_t{0}) {
          return al_list(
            al_list(int64_t{0}, bl),
            al_list(int64_t{11}, lim2, r_adj),
            al_list(int64_t{11}, iv, step),
            al_list(int64_t{7}, al_nth(int64_t{2}, ins))
          );
        } else {
          return al_list(
            al_list(int64_t{0}, bl),
            al_list(int64_t{11}, lim2, r_adj),
            al_list(int64_t{7}, al_nth(int64_t{2}, ins))
          );
        }
      }();
      return xa_be_x64_lc_u2_rw_pfx(
        al_tail(xs),
        false,
        iv,
        lim2,
        step,
        r_adj,
        tag,
        al_fx_add(bi, int64_t{1}),
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), bl), acc),
        xa_rev_prepend(br, stubs)
      );
    } else {
      return xa_be_x64_lc_u2_rw_pfx(
        al_tail(xs),
        false,
        iv,
        lim2,
        step,
        r_adj,
        tag,
        bi,
        al_cons(ins, acc),
        stubs
      );
    }
  }
}

/// Build lanes `step .. n-1` of the `n`-way unrolled zero-copy fast loop using module-unique prefix `lp`.
// local
[[nodiscard]] AlVal xa_be_x64_lc_u4_lanes(int64_t step, int64_t n, auto pfx, int64_t iv, int64_t lim2, int64_t k1, int64_t k2, auto lm, auto sm, auto ld_ins, auto st_ins, auto sh_ri, auto sh_rw, std::string lp, auto bacc, auto stubs) {
  if (step >= n) {
    return al_list(bacc, stubs);
  } else {
    const auto r_adj = al_fx_sub(n, int64_t{1});
    const auto ss = al_str(step);
    const auto rv = al_nth(int64_t{1}, lm);
    const auto ri = al_nth(int64_t{3}, lm);
    const auto lim = al_nth(int64_t{4}, lm);
    const auto lt1 = al_nth(int64_t{7}, lm);
    const auto rw = al_nth(int64_t{0}, sm);
    const auto lt2 = al_nth(int64_t{1}, sm);
    const auto ml = al_cat(lp, "um", ss);
    const auto gl = al_cat(lp, "ug", ss);
    const auto mtl = al_cat(lp, "umt", ss);
    const auto tl = al_cat(lp, "ut", ss);
    const auto rp = xa_be_x64_lc_u2_rw_pfx(
      pfx,
      true,
      iv,
      lim2,
      step,
      r_adj,
      al_cat(lp, "ub", ss, "_"),
      int64_t{0},
      nullptr,
      stubs
    );
    const auto r_iv = al_if((step > int64_t{0}), [&]() { return al_list(al_list(int64_t{11}, iv, step)); }, [&]() { return nullptr; });
    const auto ms = xa_append_fast(
      al_list(
        al_list(int64_t{0}, ml),
        al_list(int64_t{22}, ri, lim),
        al_list(int64_t{5}, "ae", mtl)
      ),
      xa_append_fast(
        sh_ri,
        xa_append_fast(
          al_list(
            ld_ins,
            al_list(int64_t{7}, gl),
            al_list(int64_t{0}, mtl),
            al_list(int64_t{11}, lim2, r_adj)
          ),
          xa_append_fast(
            r_iv,
            xa_append_fast(
              al_list(
                al_list(int64_t{7}, lt1),
                al_list(int64_t{0}, tl),
                al_list(int64_t{56}, rv, k2),
                al_list(int64_t{11}, lim2, r_adj)
              ),
              xa_append_fast(r_iv, al_list(al_list(int64_t{7}, lt2)))
            )
          )
        )
      )
    );
    const auto bdy = xa_append_fast(
      al_nth(int64_t{0}, rp),
      xa_append_fast(
        al_list(
          al_list(int64_t{22}, ri, k1),
          al_list(int64_t{5}, "ne", ml),
          al_list(int64_t{0}, gl),
          al_list(int64_t{22}, rw, lim),
          al_list(int64_t{5}, "ae", tl),
          al_list(int64_t{1}, k1, rw)
        ),
        xa_append_fast(sh_rw, al_list(st_ins))
      )
    );
    return xa_be_x64_lc_u4_lanes(
      al_fx_add(step, int64_t{1}),
      n,
      pfx,
      iv,
      lim2,
      k1,
      k2,
      lm,
      sm,
      ld_ins,
      st_ins,
      sh_ri,
      sh_rw,
      lp,
      xa_rev_prepend(bdy, bacc),
      xa_rev_prepend(ms, al_nth(int64_t{1}, rp))
    );
  }
}

/// Build 4x unrolled zero-copy fast loop `<lp>u2` (entered from scalar `hot-seq` after `(11 iv 1) (22 iv lim2) (5 "l" <lp>u2_ent)`
/// so `k1`/`k2` are already warm; checks `(11 lim2 -3) (5 "o" <lp>u2_fin)` for zero signed underflow on all 2^64 `lim2`).
// local
[[nodiscard]] AlVal xa_be_x64_lc_u2_build(auto pfx, auto hdr, int64_t k1, int64_t k2, auto lm, auto sm, std::string lp, auto lt_m, auto no_mv_ret_p, auto lv_ctx, auto stubs) {
  const auto lop = al_nth(int64_t{0}, lm);
  const auto rv = al_nth(int64_t{1}, lm);
  const auto a = al_nth(int64_t{2}, lm);
  const auto ri = al_nth(int64_t{3}, lm);
  const auto lim = al_nth(int64_t{4}, lm);
  const auto shk = al_nth(int64_t{5}, lm);
  const auto disp = al_nth(int64_t{6}, lm);
  const auto lt1 = al_nth(int64_t{7}, lm);
  const auto rw = al_nth(int64_t{0}, sm);
  const auto lt2 = al_nth(int64_t{1}, sm);
  const auto bt0 = al_nth(int64_t{2}, sm);
  const auto after_be = al_nth(int64_t{3}, sm);
  const auto lgot0 = al_nth(int64_t{4}, sm);
  const auto b0 = al_nth(int64_t{0}, bt0);
  const auto b1 = al_nth(int64_t{1}, bt0);
  const auto b2 = al_nth(int64_t{2}, bt0);
  const auto iv = al_nth(int64_t{1}, b0);
  const auto lim2 = al_nth(int64_t{2}, b1);
  const auto ex_l = [&]() -> AlVal {
    if (al_is_pair(after_be) &&
      ((al_head(al_head(after_be)) == int64_t{7}) || (al_head(al_head(after_be)) == int64_t{8}))) {
      return al_nth(int64_t{1}, al_head(after_be));
    } else {
      return nullptr;
    }
  }();
  const auto p0 = al_if(al_is_pair(pfx), [&]() { return al_head(pfx); }, [&]() { return nullptr; });
  const auto p0_op = al_if(al_is_null(p0), [&]() { return int64_t{-1}; }, [&]() { return al_head(p0); });
  const auto p0_d = al_if(((p0_op == int64_t{42}) || (p0_op == int64_t{120})), [&]() { return xa_idx_disp(p0); }, [&]() { return int64_t{2147483647}; });
  const auto forb = (al_shl(int64_t{1}, a) | (al_shl(int64_t{1}, lim) | (al_shl(int64_t{1}, ri) | (al_shl(int64_t{1}, rw) | (al_shl(int64_t{1}, rv) | (al_shl(int64_t{1}, k1) | al_shl(int64_t{1}, k2)))))));
  const auto m_il = (al_shl(int64_t{1}, iv) | al_shl(int64_t{1}, lim2));
  if (!((lop == int64_t{42}) &&
    al_is_null(lgot0) &&
    (!al_is_null(ex_l)) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(ex_l)) &&
    (al_nth(int64_t{2}, b0) == int64_t{1}) &&
    (al_nth(int64_t{1}, b1) == iv) &&
    (!(iv == lim2)) &&
    al_equal(al_nth(int64_t{1}, b2), "l") &&
    (!(iv == int64_t{4})) &&
    (!(iv == int64_t{5})) &&
    (!(lim2 == int64_t{4})) &&
    (!(lim2 == int64_t{5})) &&
    ((forb & m_il) == int64_t{0}) &&
    xa_be_x64_pp_sld_dead_p(rv, after_be, lt_m, no_mv_ret_p, lv_ctx) &&
    ((p0_op == int64_t{42}) || (p0_op == int64_t{120})) &&
    (al_nth(int64_t{3}, p0) == iv) &&
    (!(al_nth(int64_t{1}, p0) == iv)) &&
    (!(al_nth(int64_t{2}, p0) == iv)) &&
    (!(al_nth(int64_t{1}, p0) == lim2)) &&
    (!(al_nth(int64_t{2}, p0) == lim2)) &&
    al_is_int(p0_d) &&
    (p0_d <= int64_t{2147483635}) &&
    xa_be_x64_lc_u2_pfx_ok_p(al_tail(pfx), m_il, lt_m) &&
    al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(al_get(lt_m, lt1), lt_m, int64_t{16})) &&
    al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(al_get(lt_m, lt2), lt_m, int64_t{16})))) {
    return nullptr;
  } else {
    const auto ld_ins = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{42}, k2, a, ri); }, [&]() { return al_list(int64_t{42}, k2, a, ri, disp); });
    const auto st_ins = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{43}, a, rw, k2); }, [&]() { return al_list(int64_t{43}, a, rw, k2, disp); });
    const auto sh_ri = al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, ri, shk)); }, [&]() { return nullptr; });
    const auto sh_rw = al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, rw, shk)); }, [&]() { return nullptr; });
    const auto u2_ent = al_cat(lp, "u2_ent");
    const auto u2_lbl = al_cat(lp, "u2");
    const auto u2_fin = al_cat(lp, "u2_fin");
    const auto ls = xa_be_x64_lc_u4_lanes(
      int64_t{0},
      int64_t{4},
      pfx,
      iv,
      lim2,
      k1,
      k2,
      lm,
      sm,
      ld_ins,
      st_ins,
      sh_ri,
      sh_rw,
      lp,
      nullptr,
      stubs
    );
    const auto pre = al_list(
      al_list(int64_t{0}, u2_ent),
      al_list(int64_t{11}, lim2, int64_t{-3}),
      al_list(int64_t{5}, "o", u2_fin),
      al_list(int64_t{22}, iv, lim2),
      al_list(int64_t{5}, "ge", u2_fin),
      al_list(int64_t{267}),
      al_list(int64_t{0}, u2_lbl)
    );
    const auto post = al_list(
      al_list(int64_t{11}, iv, int64_t{4}),
      al_list(int64_t{22}, iv, lim2),
      al_list(int64_t{5}, "l", u2_lbl),
      al_list(int64_t{0}, u2_fin),
      al_list(int64_t{11}, lim2, int64_t{3}),
      al_list(int64_t{22}, iv, lim2),
      al_list(int64_t{5}, "ge", ex_l),
      al_list(int64_t{7}, hdr)
    );
    const auto seq = xa_append_fast(pre, xa_append_fast(al_reverse(al_nth(int64_t{0}, ls)), post));
    return xa_rev_prepend(seq, al_nth(int64_t{1}, ls));
  }
}

/// Collect `pfx` side-exit targets occurring BEFORE `pfx` unconditionally writes `rv` (any exit after `pfx`
/// overwrites `rv` observes `pfx`'s fresh value, never the previous iteration's loaded `A[ri]`).
// local
[[nodiscard]] AlVal xa_be_x64_lc_zc_pfx_exits(auto xs, int64_t rv, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rwd = xa_be_x64_lc_rw_def(ins);
    if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_be_x64_lc_zc_pfx_exits(al_tail(xs), rv, al_cons(al_nth(int64_t{2}, ins), acc));
    } else if ((!al_is_null(rwd)) && (!((al_tail(rwd) & al_shl(int64_t{1}, rv)) == int64_t{0}))) {
      return acc;
    } else {
      return xa_be_x64_lc_zc_pfx_exits(al_tail(xs), rv, acc);
    }
  }
}

/// True when zero-copy `k2` mode is sound: `rv` is dead at `hdr-tail`, `after-be`, `lt1`, and every `pfx` side-exit
/// reached before `pfx` overwrites `rv`, and `rv` is neither the loop counter `iv` nor the loop bound `lim2`.
// local
[[nodiscard]] bool xa_be_x64_lc_zc_ok_p(int64_t rv, auto pfx, auto hdr_tail, auto after_be, auto lt1, auto bt0, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  const auto b0 = al_nth(int64_t{0}, bt0);
  const auto b1 = al_nth(int64_t{1}, bt0);
  const auto ex = al_cons(lt1, xa_be_x64_lc_zc_pfx_exits(pfx, rv, nullptr));
  return ((!(rv == al_nth(int64_t{1}, b0))) &&
    (!(rv == al_nth(int64_t{1}, b1))) &&
    (!(rv == al_nth(int64_t{2}, b1))) &&
    xa_be_x64_pp_sld_dead_p(rv, hdr_tail, lt_m, no_mv_ret_p, lv_ctx) &&
    xa_be_x64_pp_sld_dead_p(rv, after_be, lt_m, no_mv_ret_p, lv_ctx) &&
    xa_be_x64_lc_dead_exits_p(rv, ex, lt_m, no_mv_ret_p, lv_ctx));
}

/// Emit rewritten scalar forwarding body (and optional 4x unrolled fast loop) for `xa-be-x64-pp-lc-stlf`.
/// Any referenced `(0 L2)` is routed to a cold stub that resets `k1 = sentinel` and stores `rv` directly (never poisoning `k1`/`k2`).
// local
[[nodiscard]] AlVal xa_be_x64_lc_rw_body([[maybe_unused]] auto xs, auto hdr, int64_t k1, int64_t k2, auto lm, auto sm, auto pfx, auto hdr_tail, [[maybe_unused]] auto pfx_exits, std::string lp, auto miss_l, auto got_l, auto st_l, auto t2_l, auto lt_m, auto no_mv_ret_p, auto lv_ctx, auto acc, auto stubs) {
  const auto lop = al_nth(int64_t{0}, lm);
  const auto rv = al_nth(int64_t{1}, lm);
  const auto a = al_nth(int64_t{2}, lm);
  const auto ri = al_nth(int64_t{3}, lm);
  const auto lim = al_nth(int64_t{4}, lm);
  const auto shk = al_nth(int64_t{5}, lm);
  const auto disp = al_nth(int64_t{6}, lm);
  const auto lt1 = al_nth(int64_t{7}, lm);
  const auto l1 = al_nth(int64_t{8}, lm);
  const auto rw = al_nth(int64_t{0}, sm);
  const auto lt2 = al_nth(int64_t{1}, sm);
  const auto bt0 = al_nth(int64_t{2}, sm);
  const auto after_be = al_nth(int64_t{3}, sm);
  const auto lgot0 = al_nth(int64_t{4}, sm);
  const auto l2 = al_nth(int64_t{5}, sm);
  const auto gl = al_if(al_is_null(lgot0), [&]() { return got_l; }, [&]() { return lgot0; });
  const auto b20 = al_nth(int64_t{2}, bt0);
  const auto zc_p = ((lop == int64_t{42}) &&
    al_is_null(lgot0) &&
    xa_be_x64_lc_zc_ok_p(rv, pfx, hdr_tail, after_be, lt1, bt0, lt_m, no_mv_ret_p, lv_ctx));
  const auto u2_st = al_if(al_truthy(zc_p), [&]() { return xa_be_x64_lc_u2_build(pfx, hdr, k1, k2, lm, sm, lp, lt_m, no_mv_ret_p, lv_ctx, stubs); }, [&]() { return nullptr; });
  const auto be_tgt = al_if(al_is_null(u2_st), [&]() { return al_nth(int64_t{2}, b20); }, [&]() { return al_cat(lp, "u2_ent"); });
  const auto bt = al_list(
    al_nth(int64_t{0}, bt0),
    al_nth(int64_t{1}, bt0),
    al_list(int64_t{5}, al_nth(int64_t{1}, b20), be_tgt)
  );
  const auto ld_dst = al_if(al_truthy(zc_p), [&]() { return k2; }, [&]() { return rv; });
  const auto st_src = al_if(al_truthy(zc_p), [&]() { return k2; }, [&]() { return rv; });
  const auto ld_ins = al_if((disp == int64_t{0}), [&]() { return al_list(lop, ld_dst, a, ri); }, [&]() { return al_list(lop, ld_dst, a, ri, disp); });
  const auto st_ins = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{43}, a, rw, st_src); }, [&]() { return al_list(int64_t{43}, a, rw, st_src, disp); });
  const auto st_rv = al_if((disp == int64_t{0}), [&]() { return al_list(int64_t{43}, a, rw, rv); }, [&]() { return al_list(int64_t{43}, a, rw, rv, disp); });
  const auto hit_mv = al_if((lop == int64_t{42}), [&]() { return al_list(int64_t{56}, rv, k2); }, [&]() { return al_list(int64_t{145}, int64_t{32}, rv, k2); });
  const auto miss_blk = xa_append_fast(
    al_list(
      al_list(int64_t{0}, miss_l),
      al_list(int64_t{22}, ri, lim),
      al_list(int64_t{5}, "ae", lt1)
    ),
    xa_append_fast(
      al_if(al_is_null(l1), [&]() { return nullptr; }, [&]() { return al_list(al_list(int64_t{0}, l1)); }),
      xa_append_fast(
        al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, ri, shk)); }, [&]() { return nullptr; }),
        al_list(ld_ins, al_list(int64_t{7}, gl))
      )
    )
  );
  const auto l2_stub = [&]() -> AlVal {
    if (al_is_null(l2)) {
      return nullptr;
    } else {
      const auto ex_l = al_nth(int64_t{1}, al_head(after_be));
      return xa_append_fast(
        al_list(
          al_list(int64_t{0}, l2),
          al_list(int64_t{4}, k1, int64_t{4611686018427387904LL})
        ),
        xa_append_fast(
          al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, rw, shk)); }, [&]() { return nullptr; }),
          al_list(
            st_rv,
            al_nth(int64_t{0}, bt0),
            al_nth(int64_t{1}, bt0),
            al_list(int64_t{5}, al_nth(int64_t{1}, b20), hdr),
            al_list(int64_t{7}, ex_l)
          )
        )
      );
    }
  }();
  const auto zc_stubs = xa_append_fast(
    [&]() -> AlVal {
      if (!al_truthy(zc_p)) {
        return nullptr;
      } else {
        return al_list(
          al_list(int64_t{0}, t2_l),
          al_list(int64_t{56}, rv, k2),
          al_list(int64_t{7}, lt2)
        );
      }
    }(),
    l2_stub
  );
  const auto stubs1 = al_if(al_is_null(u2_st), [&]() { return stubs; }, [&]() { return u2_st; });
  const auto hot_seq = [&]() -> AlVal {
    if (al_truthy(zc_p)) {
      return xa_append_fast(
        al_list(
          al_list(int64_t{22}, ri, k1),
          al_list(int64_t{5}, "ne", miss_l),
          al_list(int64_t{0}, gl),
          al_list(int64_t{22}, rw, lim),
          al_list(int64_t{5}, "ae", t2_l),
          al_list(int64_t{0}, st_l),
          al_list(int64_t{1}, k1, rw)
        ),
        xa_append_fast(
          al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, rw, shk)); }, [&]() { return nullptr; }),
          al_cons(st_ins, bt)
        )
      );
    } else {
      return xa_append_fast(
        al_list(
          al_list(int64_t{22}, ri, k1),
          al_list(int64_t{5}, "ne", miss_l),
          hit_mv,
          al_list(int64_t{0}, gl),
          al_list(int64_t{22}, rw, lim),
          al_list(int64_t{5}, "ae", lt2),
          al_list(int64_t{1}, k1, rw),
          al_list(int64_t{56}, k2, rv)
        ),
        xa_append_fast(
          al_if((shk > int64_t{0}), [&]() { return al_list(al_list(int64_t{34}, rw, shk)); }, [&]() { return nullptr; }),
          al_cons(st_ins, bt)
        )
      );
    }
  }();
  return al_list(
    after_be,
    xa_rev_prepend(hot_seq, acc),
    xa_rev_prepend(zc_stubs, xa_rev_prepend(miss_blk, stubs1))
  );
}

/// Rewrite function IR with sentinel initialization on every entry/back-edge to `hdr` and forwarded loop body.
// local
[[nodiscard]] AlVal xa_be_x64_lc_rw_fn(auto xs, auto hdr, int64_t k1, int64_t k2, auto lm, auto sm, auto pfx, auto hdr_tail, auto pfx_exits, std::string lp, bool in_hdr, bool done, int64_t prev_op, int64_t sid, auto lt_m, auto no_mv_ret_p, auto lv_ctx, auto acc, auto stubs) {
  if (al_is_null(xs)) {
    return xa_rev_prepend(acc, al_reverse(stubs));
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto sent = int64_t{4611686018427387904LL};
    if (in_hdr && (!done) && al_equal(xa_be_x64_lc_match_ld(xs), lm)) {
      const auto ml = al_cat(lp, "m_", al_str(sid));
      const auto gl = al_cat(lp, "g_", al_str(sid));
      const auto sl = al_cat(lp, "s_", al_str(sid));
      const auto tl = al_cat(lp, "t_", al_str(sid));
      const auto rb = xa_be_x64_lc_rw_body(
        xs,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        ml,
        gl,
        sl,
        tl,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        acc,
        stubs
      );
      return xa_be_x64_lc_rw_fn(
        al_nth(int64_t{0}, rb),
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        false,
        true,
        int64_t{5},
        al_fx_add(sid, int64_t{1}),
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        al_nth(int64_t{1}, rb),
        al_nth(int64_t{2}, rb)
      );
    } else if ((op == int64_t{0}) && al_equal(al_nth(int64_t{1}, ins), hdr)) {
      const auto has_aln = (((prev_op == int64_t{51}) || (prev_op == int64_t{191}) || (prev_op == int64_t{267})) &&
        al_is_pair(acc));
      const auto fall_p = (!((prev_op == int64_t{7}) ||
        (prev_op == int64_t{8}) ||
        (prev_op == int64_t{21}) ||
        (prev_op == int64_t{60}) ||
        (al_truthy(has_aln) &&
          al_is_pair(al_tail(acc)) &&
          al_truthy([&]() -> AlVal {
            const auto pp = al_head(al_head(al_tail(acc)));
            return ((pp == int64_t{7}) || (pp == int64_t{8}) || (pp == int64_t{21}) || (pp == int64_t{60}));
          }()))));
      const auto acc1 = [&]() -> AlVal {
        if (!al_truthy(fall_p)) {
          return al_cons(ins, acc);
        } else if (al_truthy(has_aln)) {
          return al_cons(ins, al_cons(al_head(acc), al_cons(al_list(int64_t{4}, k1, sent), al_tail(acc))));
        } else {
          return al_cons(ins, al_cons(al_list(int64_t{4}, k1, sent), acc));
        }
      }();
      return xa_be_x64_lc_rw_fn(
        r1,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        (!done),
        done,
        int64_t{0},
        sid,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        acc1,
        stubs
      );
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_equal(al_nth(int64_t{1}, ins), hdr)) {
      return xa_be_x64_lc_rw_fn(
        r1,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        false,
        done,
        int64_t{7},
        sid,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        al_cons(al_list(int64_t{7}, hdr), al_cons(al_list(int64_t{4}, k1, sent), acc)),
        stubs
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_equal(al_nth(int64_t{2}, ins), hdr)) {
      if (xa_be_x64_pp_sld_dead_p(k1, r1, lt_m, no_mv_ret_p, lv_ctx)) {
        const auto p0 = al_if(al_is_pair(acc), [&]() { return al_head(acc); }, [&]() { return nullptr; });
        const auto po = al_if(al_is_null(p0), [&]() { return int64_t{-1}; }, [&]() { return al_head(p0); });
        const auto fuse_p = ((((po == int64_t{22}) || (po == int64_t{28})) &&
            (!(al_nth(int64_t{1}, p0) == k1)) &&
            (!(al_nth(int64_t{2}, p0) == k1))) ||
          ((po == int64_t{10}) && (!(al_nth(int64_t{1}, p0) == k1))));
        const auto acc1 = al_if(al_truthy(fuse_p), [&]() { return al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), hdr), al_cons(p0, al_cons(al_list(int64_t{4}, k1, sent), al_tail(acc)))); }, [&]() { return al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), hdr), al_cons(al_list(int64_t{4}, k1, sent), acc)); });
        return xa_be_x64_lc_rw_fn(
          r1,
          hdr,
          k1,
          k2,
          lm,
          sm,
          pfx,
          hdr_tail,
          pfx_exits,
          lp,
          in_hdr,
          done,
          int64_t{5},
          sid,
          lt_m,
          no_mv_ret_p,
          lv_ctx,
          acc1,
          stubs
        );
      } else {
        const auto rl = al_cat(lp, "r_", al_str(sid));
        return xa_be_x64_lc_rw_fn(
          r1,
          hdr,
          k1,
          k2,
          lm,
          sm,
          pfx,
          hdr_tail,
          pfx_exits,
          lp,
          in_hdr,
          done,
          int64_t{5},
          al_fx_add(sid, int64_t{1}),
          lt_m,
          no_mv_ret_p,
          lv_ctx,
          al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), rl), acc),
          al_cons(al_list(int64_t{7}, hdr), al_cons(al_list(int64_t{4}, k1, sent), al_cons(al_list(int64_t{0}, rl), stubs)))
        );
      }
    } else if (op == int64_t{6}) {
      return xa_be_x64_lc_rw_fn(
        r1,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        in_hdr,
        done,
        int64_t{5},
        sid,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)), acc),
        stubs
      );
    } else if (op == int64_t{8}) {
      return xa_be_x64_lc_rw_fn(
        r1,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        false,
        done,
        int64_t{7},
        sid,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, ins)), acc),
        stubs
      );
    } else {
      return xa_be_x64_lc_rw_fn(
        r1,
        hdr,
        k1,
        k2,
        lm,
        sm,
        pfx,
        hdr_tail,
        pfx_exits,
        lp,
        in_hdr,
        done,
        op,
        sid,
        lt_m,
        no_mv_ret_p,
        lv_ctx,
        al_cons(ins, acc),
        stubs
      );
    }
  }
}

/// True when any key in `ks` starts with prefix `pfx`.
// local
[[nodiscard]] bool xa_be_x64_lc_pfx_used_p(auto ks, std::string pfx) {
  if (al_is_null(ks)) {
    return false;
  } else if (al_is_str(al_head(ks)) &&
    (al_len(al_head(ks)) >= al_len(pfx)) &&
    al_string_eq_at(al_head(ks), int64_t{0}, pfx)) {
    return true;
  } else {
    return xa_be_x64_lc_pfx_used_p(al_tail(ks), pfx);
  }
}

/// Pick a module-unique bijective label prefix `.Llc_<len>_<fn>_<k>_` colliding with no label in `lt-m` or `ref-m`.
// local
[[nodiscard]] std::string xa_be_x64_lc_fresh_pfx(std::string tag, auto lt_m, auto ref_m, int64_t k) {
  const auto cand = al_cat(".Llc_", tag, "_", al_str(k), "_");
  if (xa_be_x64_lc_pfx_used_p(al_map_keys(lt_m), cand) ||
    xa_be_x64_lc_pfx_used_p(al_map_keys(ref_m), cand)) {
    return xa_be_x64_lc_fresh_pfx(tag, lt_m, ref_m, al_fx_add(k, int64_t{1}));
  } else {
    return cand;
  }
}

/// Fast O(N) pre-check: true only when `ir` contains both an indexed 32-bit load (`42`/`120`) and store (`43`).
// local
[[nodiscard]] bool xa_be_x64_lc_has_ldst_p(auto xs, bool has_ld, bool has_st) {
  if (has_ld && has_st) {
    return true;
  } else if (al_is_null(xs)) {
    return false;
  } else {
    const auto op = al_head(al_head(xs));
    return xa_be_x64_lc_has_ldst_p(
      al_tail(xs),
      (has_ld || (op == int64_t{42}) || (op == int64_t{120})),
      (has_st || (op == int64_t{43}))
    );
  }
}

/// Fast O(N) pattern pre-check: true only when some back-edge header matches `lc-scan-path` (skips `lv-solve` on 99% of fns).
// local
[[nodiscard]] bool xa_be_x64_lc_any_pat_p(auto xs, auto bm, auto ref_m) {
  if (al_is_null(xs)) {
    return false;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if ((al_head(ins) == int64_t{0}) &&
      al_has(bm, al_nth(int64_t{1}, ins)) &&
      (!(al_is_null(xa_be_x64_lc_scan_path(
        r1,
        al_nth(int64_t{1}, ins),
        int64_t{24},
        ref_m,
        nullptr,
        int64_t{0},
        nullptr
      ))))) {
      return true;
    } else {
      return xa_be_x64_lc_any_pat_p(r1, bm, ref_m);
    }
  }
}

/// Public entry for R25-5: loop-carried STLF register forwarding + zero-copy 4x fast-loop unroller.
[[nodiscard]] AlVal xa_be_x64_pp_lc_stlf(auto ir, auto no_mv_ret_p, auto lv_ctx) {
  if ((!(xa_be_x64_lc_has_ldst_p(ir, false, false))) ||
    al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir)) ||
    (!(xa_be_x64_pp_sld_last_nft_p(ir, false))) ||
    al_truthy(xa_be_x64_pp_csf_frame_split_p(al_tail(ir), nullptr))) {
    return ir;
  } else {
    const auto bm = xa_be_x64_pp_abl_scan(ir, int64_t{0}, AlMap{}, AlMap{});
    if (al_len(bm) == int64_t{0}) {
      return ir;
    } else {
      const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
      if (!(xa_be_x64_lc_any_pat_p(ir, bm, ref_m))) {
        return ir;
      } else {
        const auto lt_m = xa_be_x64_pp_dm120_lbl_map(ir, AlMap{});
        const auto ctx = xa_be_x64_pp_sld_lv_ctx(ir, no_mv_ret_p, lv_ctx);
        if (al_is_null(ctx)) {
          return ir;
        } else {
          const auto cands = xa_append_fast(
            sexp(
              int64_t{11},
              int64_t{10},
              int64_t{9},
              int64_t{8},
              int64_t{6},
              int64_t{2},
              int64_t{1},
              int64_t{0}
            ),
            xa_be_x64_lc_pro_saved(ir, int64_t{20}, nullptr)
          );
          const auto hit = xa_be_x64_lc_find(ir, bm, cands, lt_m, ref_m, no_mv_ret_p, ctx);
          if (al_is_null(hit)) {
            return ir;
          } else {
            const auto lp = xa_be_x64_lc_fresh_pfx(xa_be_x64_pp_fn_tag(ir), lt_m, ref_m, int64_t{0});
            return xa_be_x64_lc_rw_fn(
              ir,
              al_nth(int64_t{0}, hit),
              al_nth(int64_t{1}, hit),
              al_nth(int64_t{2}, hit),
              al_nth(int64_t{3}, hit),
              al_nth(int64_t{4}, hit),
              al_nth(int64_t{5}, hit),
              al_nth(int64_t{6}, hit),
              al_nth(int64_t{7}, hit),
              lp,
              false,
              false,
              int64_t{-1},
              int64_t{0},
              lt_m,
              no_mv_ret_p,
              ctx,
              nullptr,
              nullptr
            );
          }
        }
      }
    }
  }
}

