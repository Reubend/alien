// [Alien pure view (cpp) | 194 fns, 0 structs | 0 effectful]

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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_x64_sh_path_body(auto iv, auto n, auto s);
[[nodiscard]] AlVal xa_be_x64_sh_dead_walk(auto iv, auto n, auto lbl_pos, auto kind, auto dst, auto call_arity_m, auto i, auto wl, AlMap seen, auto budget);
[[nodiscard]] AlVal xa_be_x64_sh_find_push(auto iv, auto i, auto lim);
[[nodiscard]] AlVal xa_be_x64_sh_hdr_written_p(auto iv, auto i, auto n);
[[nodiscard]] AlVal xa_be_x64_sh_cc_class(auto cc);
[[nodiscard]] AlVal xa_be_x64_sh_moves_safe_p(auto moves, auto safe_min);
[[nodiscard]] AlVal xa_be_x64_stub_hoist_run(auto ir, auto call_arity_m, auto safe_min);
[[nodiscard]] AlVal xa_be_x64_jrf_run_lbls(auto iv, auto j, auto acc);
[[nodiscard]] AlVal xa_be_x64_jrf_term_p(auto ins);
[[nodiscard]] AlVal xa_be_x64_jrf_label_facts(auto ls, auto pm, auto acc);
[[nodiscard]] AlVal xa_be_x64_jrf_any_bad_p(auto fs);
[[nodiscard]] AlVal xa_be_x64_join_reload_fwd(auto ir);
[[nodiscard]] AlVal xa_be_x64_rtc_ins3_p(auto ins, auto op, auto a, auto b);
[[nodiscard]] AlVal xa_be_x64_steady_prescan(auto xs, auto prev, auto stubs, auto jccs, auto flags);
[[nodiscard]] AlVal xa_be_x64_sh_rbp_escape_p(auto ins);
[[nodiscard]] AlVal xa_be_x64_tco_rt_ok_p(auto lbl);
[[nodiscard]] AlVal xa_be_x64_rt_tailcall_any_p(auto xs);
[[nodiscard]] AlVal xa_be_x64_rt_tailcall(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_x64_gs_reach_walk(auto iv, auto n, auto lbl_pos, auto i, auto wl, AlMap seen, auto budget);
[[nodiscard]] AlVal xa_be_x64_gs_flags_walk(auto iv, auto n, auto lbl_pos, auto i, auto wl, AlMap seen, auto budget);
[[nodiscard]] AlVal xa_be_x64_gs_local_clobber(auto iv, auto i, auto n, auto r11_done, auto fl_done, auto k);
[[nodiscard]] AlVal xa_be_x64_gs_has_push_p(auto xs);
[[nodiscard]] AlVal xa_be_x64_gs_push_rbp_p(auto ins);
[[nodiscard]] AlVal xa_be_x64_gs_fast_guard_p(auto a, auto b, auto c);
[[nodiscard]] AlVal xa_be_x64_gs_skip_lbls(auto iv, auto i, auto n);
[[nodiscard]] AlVal xa_be_x64_gs_traps_only_p(auto xs);
[[nodiscard]] AlVal xa_be_x64_fgs_trap_frame_p(auto xs);
[[nodiscard]] AlVal xa_be_x64_gs_sink_list(auto xs, auto dropped, auto acc);
[[nodiscard]] AlVal xa_be_x64_guard_sink_cfg(auto ir);
[[nodiscard]] AlVal xa_be_x64_nzc_insts_forms(auto insts, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_be_x64_nzc_defs_insts(auto insts, auto i, auto n, auto m);
[[nodiscard]] AlVal xa_be_x64_nzc_target(auto blks, auto j, auto n, auto sn, auto v, auto k, auto v_fix_p, auto res);
[[nodiscard]] AlVal xa_be_x64_nzc_insts_ctz_p(auto insts, auto i, auto n);
[[nodiscard]] AlMap xa_be_x64_pred_add(auto b, auto ss, AlMap acc);
[[nodiscard]] AlVal xa_be_x64_ft_align_loop(auto ord, auto prev, auto pc, auto align_m);
[[nodiscard]] AlVal xa_be_x64_gcd_skip_nils(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_be_x64_gcd_noreturn_lbl_p(auto lbl);
[[nodiscard]] AlVal xa_be_x64_gcd(auto ir, auto fr, auto cmod_in, auto cmod_out, auto cold_first);
[[nodiscard]] AlVal xa_be_x64_gcd_cold_idx(auto xs, auto cold_spec, auto i);
[[nodiscard]] AlVal xa_be_x64_gcd_set_count(auto xs, auto k, auto c, auto acc);
[[nodiscard]] AlVal xa_be_x64_pp_inv_br_rw(auto xs, auto acc);
[[nodiscard]] bool xa_be_x64_pp_rb_lead_lbl_p(auto xs, auto lbl);
[[nodiscard]] AlVal xa_be_x64_pp_cmov_stlf_fwd(auto ir, auto no_mv_ret_p, auto lv_ctx);
[[nodiscard]] AlVal xa_be_x64_pp_reloc_bridge(auto ir);
[[nodiscard]] AlVal xa_be_x64_pp_demote_movsxd_rx32_ex(auto ir0, auto no_mv_ret_p, auto lv_ctx);
[[nodiscard]] AlVal xa_be_x64_pp_thread_cmp_jmp(auto ir);
[[nodiscard]] AlVal xa_be_x64_pp_abl_widen_rev(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_x64_pp_align_back_loops_ex(auto ir, auto align64_p);

/// Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
/// `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
/// immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
[[nodiscard]] AlVal xa_be_x64_sh_mov_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto s = al_nth(int64_t{2}, ins);
        if ((d == int64_t{4}) ||
          (d == int64_t{5}) ||
          (d == int64_t{12}) ||
          (d == int64_t{13}) ||
          (d == s) ||
          (s == int64_t{4}) ||
          (s == int64_t{5})) {
          return nullptr;
        } else {
          return al_list(al_sym("reg"), d, s);
        }
      }
      case int64_t{2}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        const auto off = al_nth(int64_t{3}, ins);
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          (off < int64_t{-8}) &&
          ((off & int64_t{7}) == int64_t{0}) &&
          (!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          (!(d == int64_t{12})) &&
          (!(d == int64_t{13}))) {
          return al_list(al_sym("reg"), d, off);
        } else {
          return nullptr;
        }
      }
      case int64_t{3}:
      {
        const auto off = al_nth(int64_t{2}, ins);
        const auto s = al_nth(int64_t{3}, ins);
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (off < int64_t{-8}) &&
          ((off & int64_t{7}) == int64_t{0}) &&
          (!(s == int64_t{4})) &&
          (!(s == int64_t{5}))) {
          return al_list(al_sym("slot"), off, s);
        } else {
          return nullptr;
        }
      }
      case int64_t{4}:
      {
        const auto d = al_nth(int64_t{1}, ins);
        if ((d == int64_t{4}) || (d == int64_t{5}) || (d == int64_t{12}) || (d == int64_t{13})) {
          return nullptr;
        } else {
          return al_list(al_sym("reg"), d, nullptr);
        }
      }
      case int64_t{142}:
      {
        const auto off = al_nth(int64_t{2}, ins);
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          (off < int64_t{-8}) &&
          ((off & int64_t{7}) == int64_t{0})) {
          return al_list(al_sym("slot"), off, nullptr);
        } else {
          return nullptr;
        }
      }
      default: break;
    }
  }
  return nullptr;
}

/// Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
/// label, else nil.
[[nodiscard]] AlVal xa_be_x64_sh_stub(auto iv, auto i, auto n, auto k, auto acc) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    if (op == int64_t{7}) {
      const auto lt = al_nth(int64_t{1}, ins);
      if ((k > int64_t{0}) && al_truthy(xa_be_x64_peep_local_lbl_p(lt))) {
        return al_cons(al_reverse(acc), lt);
      } else {
        return nullptr;
      }
    } else if (k >= int64_t{2}) {
      return nullptr;
    } else if (al_is_null(xa_be_x64_sh_mov_info(ins))) {
      return nullptr;
    } else {
      return xa_be_x64_sh_stub(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(k, int64_t{1}),
        al_cons(ins, acc)
      );
    }
  }
}

/// True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`.
[[nodiscard]] AlVal xa_be_x64_sh_overlap_p(auto disp, auto w, auto off) {
  return ((disp < al_fx_add(off, int64_t{8})) && (al_fx_add(disp, w) > off));
}

/// Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
/// `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
/// copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
/// call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
[[nodiscard]] AlVal xa_be_x64_sh_slot_touch(auto ins, auto off, auto groot) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        if (!(al_nth(int64_t{2}, ins) == int64_t{5})) {
          return nullptr;
        } else if (al_nth(int64_t{1}, ins) == int64_t{4}) {
          return al_sym("kill");
        } else {
          return al_sym("use");
        }
      }
      case int64_t{3}:
      case int64_t{142}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          const auto d = al_nth(int64_t{2}, ins);
          if (d == off) {
            return al_sym("kill");
          } else if (al_truthy(xa_be_x64_sh_overlap_p(d, int64_t{8}, off))) {
            return al_sym("use");
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{96}:
      case int64_t{115}:
      case int64_t{98}:
      case int64_t{151}:
      case int64_t{107}:
      case int64_t{122}:
      case int64_t{128}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          al_truthy(xa_be_x64_sh_overlap_p(al_nth(int64_t{2}, ins), int64_t{32}, off))) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      case int64_t{95}:
      case int64_t{114}:
      case int64_t{81}:
      case int64_t{97}:
      case int64_t{111}:
      case int64_t{126}:
      case int64_t{134}:
      case int64_t{171}:
      case int64_t{106}:
      case int64_t{121}:
      case int64_t{127}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) &&
          al_truthy(xa_be_x64_sh_overlap_p(al_nth(int64_t{3}, ins), int64_t{32}, off))) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{14}:
      {
        if (al_nth(int64_t{2}, ins) == int64_t{5}) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{148}:
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{187}:
      case int64_t{196}:
      case int64_t{197}:
      case int64_t{210}:
      case int64_t{120}:
      case int64_t{246}:
      case int64_t{247}:
      {
        if ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5})) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{211}:
      case int64_t{248}:
      {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) || (al_nth(int64_t{2}, ins) == int64_t{5})) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        if (al_nth(int64_t{1}, ins) == int64_t{5}) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{9}:
      {
        const auto tgt = al_nth(int64_t{1}, ins);
        if (al_truthy(groot) ||
          (!al_is_str(tgt)) ||
          (al_string_find(tgt, "arena", int64_t{0}) >= int64_t{0})) {
          return al_sym("use");
        } else {
          return nullptr;
        }
      }
      case int64_t{54}:
      case int64_t{55}:
      case int64_t{59}:
      case int64_t{243}:
      case int64_t{244}:
      {
        return al_sym("use");
      }
      default: break;
    }
  }
  return nullptr;
}

/// True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
/// spin-wait hint, falls through like an ordinary instruction).
[[nodiscard]] AlVal xa_be_x64_sh_pause_exit_p(auto iv, auto i) {
  return al_and(
    (i > int64_t{0}),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto p = al_vec_ref(iv, al_fx_sub(i, int64_t{1}));
        return al_and(
          (al_head(p) == int64_t{9}),
          [&]() -> AlVal {
            return xa_be_x64_gcd_noreturn_lbl_p(al_nth(int64_t{1}, p));
          }
        );
      }();
    }
  );
}

/// At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
/// read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
[[nodiscard]] AlVal xa_be_x64_sh_exit_ok_p(auto kind, auto dst, auto mask) {
  if (al_eq(kind, al_sym("slot"))) {
    return true;
  } else if (al_eq(kind, al_sym("groot"))) {
    return nullptr;
  } else {
    return ((mask & al_shl(int64_t{1}, dst)) == int64_t{0});
  }
}

/// Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_sh_dead_p(auto iv, auto n, auto lbl_pos, auto kind, auto dst, auto call_arity_m, auto wl, AlMap seen, auto budget) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, al_tail(wl), seen, budget);
  } else {
    return xa_be_x64_sh_dead_walk(
      iv,
      n,
      lbl_pos,
      kind,
      dst,
      call_arity_m,
      xa_be_x64_sh_path_body(iv, n, al_head(wl)),
      al_tail(wl),
      al_put(seen, al_head(wl), true),
      budget
    );
  }
}

/// First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
/// instruction after it.
[[nodiscard]] AlVal xa_be_x64_sh_path_body(auto iv, auto n, auto s) {
  if ((s < n) && (al_head(al_vec_ref(iv, s)) == int64_t{0})) {
    return al_fx_add(s, int64_t{1});
  } else {
    return s;
  }
}

/// Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
/// read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
/// budget, unknown transfers and missing labels fail closed (nil).
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_sh_dead_walk(auto iv, auto n, auto lbl_pos, auto kind, auto dst, auto call_arity_m, auto i, auto wl, AlMap seen, auto budget) {
  if ((budget <= int64_t{0}) || (i >= n)) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if (al_has(seen, i)) {
            return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
          } else {
            return xa_be_x64_sh_dead_walk(
              iv,
              n,
              lbl_pos,
              kind,
              dst,
              call_arity_m,
              al_fx_add(i, int64_t{1}),
              wl,
              al_put(seen, i, true),
              b1
            );
          }
        }
        case int64_t{51}:
        case int64_t{191}:
        case int64_t{267}:
        {
          return xa_be_x64_sh_dead_walk(
            iv,
            n,
            lbl_pos,
            kind,
            dst,
            call_arity_m,
            al_fx_add(i, int64_t{1}),
            wl,
            seen,
            b1
          );
        }
        case int64_t{5}:
        case int64_t{6}:
        {
          const auto tgt = al_nth(int64_t{2}, ins);
          const auto ti = al_get(lbl_pos, tgt);
          if (!al_is_null(ti)) {
            return xa_be_x64_sh_dead_walk(
              iv,
              n,
              lbl_pos,
              kind,
              dst,
              call_arity_m,
              al_fx_add(i, int64_t{1}),
              al_cons(ti, wl),
              seen,
              b1
            );
          } else if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
            return nullptr;
          } else if ((al_eq(kind, al_sym("slot")) || al_eq(kind, al_sym("groot"))) &&
            (!(al_equal(tgt, "rt_sb_stack_err")))) {
            return nullptr;
          } else if (al_truthy(xa_be_x64_sh_exit_ok_p(
            kind,
            dst,
            (al_equal(tgt, "rt_sb_stack_err") ? int64_t{12336} : int64_t{65535})
          ))) {
            return xa_be_x64_sh_dead_walk(
              iv,
              n,
              lbl_pos,
              kind,
              dst,
              call_arity_m,
              al_fx_add(i, int64_t{1}),
              wl,
              seen,
              b1
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{7}:
        case int64_t{8}:
        {
          const auto tgt = al_nth(int64_t{1}, ins);
          const auto ti = al_get(lbl_pos, tgt);
          if (!al_is_null(ti)) {
            return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, al_cons(ti, wl), seen, b1);
          } else if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
            return nullptr;
          } else if (al_truthy(xa_be_x64_sh_exit_ok_p(
            kind,
            dst,
            (int64_t{49160} | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))
          ))) {
            return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
          } else {
            return nullptr;
          }
        }
        case int64_t{21}:
        {
          if (al_eq(kind, al_sym("groot")) ||
            al_truthy(xa_be_x64_sh_exit_ok_p(kind, dst, int64_t{61759}))) {
            return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
          } else {
            return nullptr;
          }
        }
        case int64_t{60}:
        {
          return nullptr;
        }
        case int64_t{75}:
        {
          if (al_truthy(xa_be_x64_sh_pause_exit_p(iv, i))) {
            return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
          } else {
            return xa_be_x64_sh_dead_walk(
              iv,
              n,
              lbl_pos,
              kind,
              dst,
              call_arity_m,
              al_fx_add(i, int64_t{1}),
              wl,
              seen,
              b1
            );
          }
        }
        default: break;
      }
    }
    if (al_eq(kind, al_sym("slot")) || al_eq(kind, al_sym("groot"))) {
      const auto tc = xa_be_x64_sh_slot_touch(ins, dst, al_eq(kind, al_sym("groot")));
      if (al_eq(tc, al_sym("use"))) {
        return nullptr;
      } else if (al_eq(tc, al_sym("kill"))) {
        return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
      } else {
        return xa_be_x64_sh_dead_walk(
          iv,
          n,
          lbl_pos,
          kind,
          dst,
          call_arity_m,
          al_fx_add(i, int64_t{1}),
          wl,
          seen,
          b1
        );
      }
    } else {
      const auto bit = al_shl(int64_t{1}, dst);
      const auto u = xa_be_x64_lv_step(ins, int64_t{0}, nullptr, nullptr, call_arity_m, int64_t{61759});
      const auto a = xa_be_x64_lv_step(ins, int64_t{131071}, nullptr, nullptr, call_arity_m, int64_t{61759});
      if (!((u & bit) == int64_t{0})) {
        return nullptr;
      } else if ((a & bit) == int64_t{0}) {
        return xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1);
      } else {
        return xa_be_x64_sh_dead_walk(
          iv,
          n,
          lbl_pos,
          kind,
          dst,
          call_arity_m,
          al_fx_add(i, int64_t{1}),
          wl,
          seen,
          b1
        );
      }
    }
  }
}

/// True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
/// (the counted GC-root region) are walked as 'groot.
[[nodiscard]] AlVal xa_be_x64_sh_moves_dead_p(auto moves, auto iv, auto n, auto lbl_pos, auto start, auto call_arity_m, auto gc_lo) {
  if (al_is_null(moves)) {
    return true;
  } else {
    const auto mi = xa_be_x64_sh_mov_info(al_head(moves));
    const auto k0 = al_head(mi);
    const auto k = al_if((al_eq(k0, al_sym("slot")) && (al_nth(int64_t{1}, mi) >= gc_lo)), [&]() { return al_sym("groot"); }, [&]() { return k0; });
    return al_and(
      xa_be_x64_sh_dead_p(
        iv,
        n,
        lbl_pos,
        k,
        al_nth(int64_t{1}, mi),
        call_arity_m,
        al_list(start),
        {},
        int64_t{96}
      ),
      [&]() -> AlVal {
        return xa_be_x64_sh_moves_dead_p(al_tail(moves), iv, n, lbl_pos, start, call_arity_m, gc_lo);
      }
    );
  }
}

/// Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
/// its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
/// the count header `[rbp - 8]` is ever written.
[[nodiscard]] AlVal xa_be_x64_sh_gc_lo(auto iv, auto n) {
  const auto pidx = xa_be_x64_sh_find_push(
    iv,
    int64_t{0},
    al_if((n < int64_t{16}), [&]() { return n; }, [&]() { return int64_t{16}; })
  );
  if ((pidx < int64_t{0}) ||
    (al_fx_add(pidx, int64_t{2}) >= n) ||
    (!(al_truthy(xa_be_x64_rtc_ins3_p(
      al_vec_ref(iv, al_fx_add(pidx, int64_t{1})),
      int64_t{1},
      int64_t{5},
      int64_t{4}
    )))) ||
    (!(al_head(al_vec_ref(iv, al_fx_add(pidx, int64_t{2}))) == int64_t{20})) ||
    (!(al_is_int(al_nth(int64_t{1}, al_vec_ref(iv, al_fx_add(pidx, int64_t{2})))))) ||
    (al_nth(int64_t{1}, al_vec_ref(iv, al_fx_add(pidx, int64_t{2}))) < int64_t{0}) ||
    al_truthy(xa_be_x64_sh_hdr_written_p(iv, al_fx_add(pidx, int64_t{3}), n))) {
    return int64_t{-1000000000};
  } else {
    return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, al_nth(int64_t{1}, al_vec_ref(iv, al_fx_add(pidx, int64_t{2})))));
  }
}

/// Index of the first frame push `push rbp` in `iv` before index `lim`, or -1.
[[nodiscard]] AlVal xa_be_x64_sh_find_push(auto iv, auto i, auto lim) {
  if (i >= lim) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
    return i;
  } else {
    return xa_be_x64_sh_find_push(iv, al_fx_add(i, int64_t{1}), lim);
  }
}

/// True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`.
[[nodiscard]] AlVal xa_be_x64_sh_hdr_written_p(auto iv, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_vec_ref(iv, i);
    const auto xar_case_k = al_head(ins);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{3}:
        case int64_t{142}:
        case int64_t{39}:
        case int64_t{136}:
        case int64_t{144}:
        case int64_t{96}:
        case int64_t{115}:
        case int64_t{98}:
        case int64_t{151}:
        case int64_t{107}:
        case int64_t{122}:
        case int64_t{128}:
        {
          return al_and(
            (al_nth(int64_t{1}, ins) == int64_t{5}),
            [&]() -> AlVal {
              return xa_be_x64_sh_overlap_p(al_nth(int64_t{2}, ins), int64_t{32}, int64_t{-8});
            }
          );
        }
        default: break;
      }
    }
    return nullptr;
  }())) {
    return true;
  } else {
    return xa_be_x64_sh_hdr_written_p(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op.
[[nodiscard]] AlVal xa_be_x64_sh_flag_src_mask(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{10}:
      case int64_t{13}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{22}:
      case int64_t{28}:
      {
        return (al_shl(int64_t{1}, al_nth(int64_t{1}, ins)) | al_shl(int64_t{1}, al_nth(int64_t{2}, ins)));
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
/// constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
/// tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
/// pair equality/ordering and unsigned range checks have no prior and are never hoisted.
[[nodiscard]] AlVal xa_be_x64_sh_hot_arm_p(auto fs, auto cc) {
  const auto op = al_head(fs);
  const auto zero_test = ((op == int64_t{28}) && (al_nth(int64_t{1}, fs) == al_nth(int64_t{2}, fs)));
  const auto mask_test = ((op == int64_t{13}) || ((op == int64_t{28}) && (!al_truthy(zero_test))));
  const auto vs_const = al_or((op == int64_t{10}), [&]() -> AlVal { return zero_test; });
  const auto k = xa_be_x64_sh_cc_class(cc);
  if (k == int64_t{4}) {
    return true;
  } else if (al_truthy(mask_test)) {
    return (k == int64_t{1});
  } else if (!al_truthy(vs_const)) {
    return nullptr;
  } else {
    return ((k == int64_t{2}) || (k == int64_t{3}));
  }
}

/// Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
/// 0 anything else.
[[nodiscard]] AlVal xa_be_x64_sh_cc_class(auto cc) {
  const auto n = al_len(cc);
  if (n == int64_t{1}) {
    const auto c0 = al_at_c<0>(cc);
    if (c0 == int64_t{101}) {
      return int64_t{1};
    } else if ((c0 == int64_t{103}) || (c0 == int64_t{108})) {
      return int64_t{3};
    } else {
      return int64_t{0};
    }
  } else if (n == int64_t{2}) {
    const auto c0 = al_at_c<0>(cc);
    const auto c1 = al_at_c<1>(cc);
    if ((c0 == int64_t{110}) && (c1 == int64_t{101})) {
      return int64_t{2};
    } else if (((c0 == int64_t{103}) || (c0 == int64_t{108})) && (c1 == int64_t{101})) {
      return int64_t{3};
    } else if ((c0 == int64_t{110}) && ((c1 == int64_t{115}) || (c1 == int64_t{111}))) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// GPR write mask of hoistable `moves`.
[[nodiscard]] AlVal xa_be_x64_sh_moves_wmask(auto moves, auto acc) {
  if (al_is_null(moves)) {
    return acc;
  } else {
    const auto mi = xa_be_x64_sh_mov_info(al_head(moves));
    return xa_be_x64_sh_moves_wmask(
      al_tail(moves),
      al_if(al_eq(al_head(mi), al_sym("reg")), [&]() { return (acc | al_shl(int64_t{1}, al_nth(int64_t{1}, mi))); }, [&]() { return acc; })
    );
  }
}

/// Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`.
[[nodiscard]] AlVal xa_be_x64_sh_locs(auto moves, auto acc) {
  if (al_is_null(moves)) {
    return acc;
  } else {
    const auto mi = xa_be_x64_sh_mov_info(al_head(moves));
    const auto a1 = al_cons(al_nth(int64_t{1}, mi), acc);
    return xa_be_x64_sh_locs(
      al_tail(moves),
      al_if(al_is_null(al_nth(int64_t{2}, mi)), [&]() { return a1; }, [&]() { return al_cons(al_nth(int64_t{2}, mi), a1); })
    );
  }
}

/// Map each local label to its instruction index.
// local
// !unique: m: !map
[[nodiscard]] AlMap xa_be_x64_sh_lbl_pos(auto iv, auto i, auto n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    return xa_be_x64_sh_lbl_pos(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{0}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
          return al_put(m, al_nth(int64_t{1}, ins), i);
        } else {
          return m;
        }
      }()
    );
  }
}

/// Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
/// switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
// local
// !unique: m: !map
[[nodiscard]] AlMap xa_be_x64_sh_body_lbl_pos(auto iv, auto i, auto n, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    return xa_be_x64_sh_body_lbl_pos(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(m, al_nth(int64_t{1}, ins), i); }, [&]() { return m; })
    );
  }
}

/// True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications.
[[nodiscard]] AlVal xa_be_x64_sh_has_sete_p(auto iv, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_vec_ref(iv, i);
    return ((al_head(ins) == int64_t{140}) && al_equal(al_nth(int64_t{1}, ins), "e"));
  }())) {
    return true;
  } else {
    return xa_be_x64_sh_has_sete_p(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
/// fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
/// it, so such a store must stay below the fixnum-proving `test r, 7`.
[[nodiscard]] AlVal xa_be_x64_sh_moves_reg_store_p(auto moves) {
  if (al_is_null(moves)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(moves);
    return ((al_head(ins) == int64_t{3}) && (al_nth(int64_t{1}, ins) == int64_t{5}));
  }())) {
    return true;
  } else {
    return xa_be_x64_sh_moves_reg_store_p(al_tail(moves));
  }
}

/// True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
/// register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
[[nodiscard]] AlVal xa_be_x64_sh_moves_read_reg_p(auto moves) {
  if (al_is_null(moves)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = al_head(al_head(moves));
    return ((op == int64_t{1}) || (op == int64_t{3}));
  }())) {
    return true;
  } else {
    return xa_be_x64_sh_moves_read_reg_p(al_tail(moves));
  }
}

/// True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
/// plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
/// idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
/// so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
/// A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
[[nodiscard]] AlVal xa_be_x64_sh_reg_killed_p(auto iv, auto i, auto r, auto f) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{21}) ||
      (op == int64_t{60})) {
      return nullptr;
    } else if (op == int64_t{141}) {
      if (al_nth(int64_t{1}, ins) == f) {
        return nullptr;
      } else {
        return xa_be_x64_sh_reg_killed_p(iv, al_fx_sub(i, int64_t{1}), r, f);
      }
    } else if ((op == int64_t{9}) || (op == int64_t{59})) {
      return true;
    } else if ((op == int64_t{76}) && (al_nth(int64_t{2}, ins) == r)) {
      return true;
    } else if (((op == int64_t{1}) ||
        (op == int64_t{2}) ||
        (op == int64_t{4}) ||
        (op == int64_t{14}) ||
        (op == int64_t{11}) ||
        (op == int64_t{12}) ||
        (op == int64_t{23}) ||
        (op == int64_t{24}) ||
        (op == int64_t{25}) ||
        (op == int64_t{26}) ||
        (op == int64_t{27}) ||
        (op == int64_t{31}) ||
        (op == int64_t{32}) ||
        (op == int64_t{33}) ||
        (op == int64_t{34}) ||
        (op == int64_t{35}) ||
        (op == int64_t{36}) ||
        (op == int64_t{37})) &&
      (al_nth(int64_t{1}, ins) == r)) {
      return true;
    } else {
      return xa_be_x64_sh_reg_killed_p(iv, al_fx_sub(i, int64_t{1}), r, f);
    }
  }
}

/// True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
/// (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
[[nodiscard]] AlVal xa_be_x64_sh_srcs_killed_p(auto moves, auto iv, auto fi, auto f) {
  if (al_is_null(moves)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(moves);
    const auto op = al_head(ins);
    return (((op == int64_t{1}) || (op == int64_t{3})) &&
      (!(al_truthy(xa_be_x64_sh_reg_killed_p(
        iv,
        al_fx_sub(fi, int64_t{1}),
        al_if((op == int64_t{1}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); }),
        f
      )))));
  }())) {
    return nullptr;
  } else {
    return xa_be_x64_sh_srcs_killed_p(al_tail(moves), iv, fi, f);
  }
}

/// True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
/// `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
/// register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
/// may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
/// xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
/// witness (xa-be-x64-sh-reg-killed-p).
[[nodiscard]] AlVal xa_be_x64_sh_guard_hazard_p(auto iv, auto fi, auto moves, auto has_sete_p) {
  const auto fs = al_vec_ref(iv, fi);
  const auto op = al_head(fs);
  const auto prev = al_if((fi > int64_t{0}), [&]() { return al_vec_ref(iv, al_fx_sub(fi, int64_t{1})); }, [&]() { return nullptr; });
  const auto pop = al_if(al_is_null(prev), [&]() { return int64_t{-1}; }, [&]() { return al_head(prev); });
  if ((op == int64_t{13}) && al_equal(al_nth(int64_t{2}, fs), int64_t{7})) {
    return al_or(
      ((pop == int64_t{25}) && (al_nth(int64_t{1}, prev) == al_nth(int64_t{1}, fs))),
      [&]() -> AlVal {
        return al_or(
          ((pop == int64_t{2}) &&
            (al_nth(int64_t{1}, prev) == al_nth(int64_t{1}, fs)) &&
            (al_nth(int64_t{2}, prev) == int64_t{5})),
          [&]() -> AlVal {
            return xa_be_x64_sh_moves_reg_store_p(moves);
          }
        );
      }
    );
  } else if (((op == int64_t{28}) && (al_nth(int64_t{1}, fs) == al_nth(int64_t{2}, fs))) ||
    ((op == int64_t{10}) && al_equal(al_nth(int64_t{2}, fs), int64_t{0}))) {
    return al_or(
      ((pop == int64_t{31}) &&
        (al_nth(int64_t{1}, prev) == al_nth(int64_t{1}, fs)) &&
        al_equal(al_nth(int64_t{2}, prev), int64_t{7})),
      [&]() -> AlVal {
        return al_and(
          has_sete_p,
          [&]() -> AlVal {
            return al_and(
              (op == int64_t{28}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{1}, al_vec_ref(iv, al_fx_add(fi, int64_t{1}))), "ne"),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_sh_moves_read_reg_p(moves),
                      [&]() -> AlVal {
                        return ((!(al_truthy(xa_be_x64_sh_reg_killed_p(
                            iv,
                            al_fx_sub(fi, int64_t{1}),
                            al_nth(int64_t{1}, fs),
                            al_nth(int64_t{1}, fs)
                          )))) &&
                          (!(al_truthy(xa_be_x64_sh_srcs_killed_p(moves, iv, fi, al_nth(int64_t{1}, fs))))));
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
  } else {
    return nullptr;
  }
}

/// Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`.
[[nodiscard]] AlVal xa_be_x64_sh_first_lbl(auto iv, auto i, auto n) {
  if (i >= n) {
    return n;
  } else if ((al_head(al_vec_ref(iv, i)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_vec_ref(iv, i))))) {
    return i;
  } else {
    return xa_be_x64_sh_first_lbl(iv, al_fx_add(i, int64_t{1}), n);
  }
}

/// Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
/// stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
/// A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
[[nodiscard]] AlVal xa_be_x64_sh_collect(auto iv, auto i, auto n, auto lbl_pos, auto call_arity_m, auto safe_min, auto gc_lo, auto has_sete_p, auto touched, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(iv, i);
    if ((al_head(ins) == int64_t{5}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      const auto fs = al_vec_ref(iv, al_fx_sub(i, int64_t{1}));
      const auto fm = al_if(al_truthy(xa_be_x64_sh_hot_arm_p(fs, al_nth(int64_t{1}, ins))), [&]() { return xa_be_x64_sh_flag_src_mask(fs); }, [&]() { return int64_t{-1}; });
      const auto si = al_if((fm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_get(lbl_pos, al_nth(int64_t{2}, ins)); });
      const auto sb = al_if(al_is_null(si), [&]() { return nullptr; }, [&]() { return xa_be_x64_sh_stub(iv, al_fx_add(si, int64_t{1}), n, int64_t{0}, nullptr); });
      const auto ks = al_if(al_is_null(sb), [&]() { return nullptr; }, [&]() { return xa_be_x64_sh_locs(al_head(sb), nullptr); });
      if ((!al_is_null(sb)) &&
        (!(al_equal(al_tail(sb), al_nth(int64_t{2}, ins)))) &&
        (!(al_is_null(al_get(lbl_pos, al_tail(sb))))) &&
        ((fm & xa_be_x64_sh_moves_wmask(al_head(sb), int64_t{0})) == int64_t{0}) &&
        al_truthy(xa_be_x64_sh_moves_safe_p(al_head(sb), safe_min)) &&
        (!(al_truthy(xa_be_x64_sh_guard_hazard_p(iv, al_fx_sub(i, int64_t{1}), al_head(sb), has_sete_p)))) &&
        (!(al_truthy(xa_air_sroa_any_in_p(ks, touched)))) &&
        al_truthy(xa_be_x64_sh_moves_dead_p(
          al_head(sb),
          iv,
          n,
          lbl_pos,
          al_fx_add(i, int64_t{1}),
          call_arity_m,
          gc_lo
        ))) {
        return xa_be_x64_sh_collect(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          lbl_pos,
          call_arity_m,
          safe_min,
          gc_lo,
          has_sete_p,
          xa_obj_x64_str_set(ks, touched),
          al_cons(al_list(al_fx_sub(i, int64_t{1}), i, al_head(sb), al_tail(sb)), acc)
        );
      } else {
        return xa_be_x64_sh_collect(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          lbl_pos,
          call_arity_m,
          safe_min,
          gc_lo,
          has_sete_p,
          touched,
          acc
        );
      }
    } else {
      return xa_be_x64_sh_collect(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lbl_pos,
        call_arity_m,
        safe_min,
        gc_lo,
        has_sete_p,
        touched,
        acc
      );
    }
  }
}

/// Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`).
[[nodiscard]] AlVal xa_be_x64_sh_apply(auto iv, auto i, auto n, auto ins_m, auto tgt_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto pre = al_get(ins_m, i);
    const auto acc1 = al_if(al_is_null(pre), [&]() { return acc; }, [&]() { return xa_rev_prepend(pre, acc); });
    const auto nt = al_get(tgt_m, i);
    return xa_be_x64_sh_apply(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      ins_m,
      tgt_m,
      al_cons(al_if(al_is_null(nt), [&]() { return ins; }, [&]() { return al_list(int64_t{5}, al_nth(int64_t{1}, ins), nt); }), acc1)
    );
  }
}

/// Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps.
[[nodiscard]] AlVal xa_be_x64_sh_maps(auto cands, auto ins_m, auto tgt_m) {
  if (al_is_null(cands)) {
    return al_cons(ins_m, tgt_m);
  } else {
    const auto c = al_head(cands);
    return xa_be_x64_sh_maps(
      al_tail(cands),
      al_put(ins_m, al_nth(int64_t{0}, c), al_nth(int64_t{2}, c)),
      al_put(tgt_m, al_nth(int64_t{1}, c), al_nth(int64_t{3}, c))
    );
  }
}

/// True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased).
[[nodiscard]] AlVal xa_be_x64_sh_moves_safe_p(auto moves, auto safe_min) {
  if (al_is_null(moves)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto mi = xa_be_x64_sh_mov_info(al_head(moves));
    return (al_eq(al_head(mi), al_sym("slot")) && (al_nth(int64_t{1}, mi) < safe_min));
  }())) {
    return nullptr;
  } else {
    return xa_be_x64_sh_moves_safe_p(al_tail(moves), safe_min);
  }
}

/// True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label.
[[nodiscard]] AlVal xa_be_x64_sh_stub_list_p(auto xs, auto k) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{7}) {
    return al_and(
      (k > int64_t{0}),
      [&]() -> AlVal {
        return xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)));
      }
    );
  } else if (k >= int64_t{2}) {
    return nullptr;
  } else if (al_is_null(xa_be_x64_sh_mov_info(al_head(xs)))) {
    return nullptr;
  } else {
    return xa_be_x64_sh_stub_list_p(al_tail(xs), al_fx_add(k, int64_t{1}));
  }
}

/// Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
/// the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
[[nodiscard]] AlVal xa_be_x64_stub_hoist(auto ir, auto has_fp_get_p, auto call_arity_m, auto safe_min) {
  if (al_is_null(ir) || al_truthy(has_fp_get_p)) {
    return ir;
  } else {
    const auto pf = xa_be_x64_steady_prescan(ir, nullptr, nullptr, nullptr, int64_t{0});
    if (((pf & int64_t{1}) == int64_t{1}) && ((pf & int64_t{4}) == int64_t{0})) {
      return xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min);
    } else {
      return ir;
    }
  }
}

/// Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
/// join-reload forwarding.
[[nodiscard]] AlVal xa_be_x64_stub_hoist_run(auto ir, auto call_arity_m, auto safe_min) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto iv = xa_air_list_to_vec(ir);
    const auto n = al_len(iv);
    const auto body0 = xa_be_x64_gs_skip_lbls(iv, int64_t{0}, n);
    const auto lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, body0, n, {});
    const auto start = xa_be_x64_sh_first_lbl(iv, int64_t{1}, n);
    const auto cands = [&]() -> AlVal {
      if (start >= n) {
        return nullptr;
      } else {
        return xa_be_x64_sh_collect(
          iv,
          al_fx_add(start, int64_t{1}),
          n,
          lbl_pos,
          call_arity_m,
          safe_min,
          xa_be_x64_sh_gc_lo(iv, n),
          xa_be_x64_sh_has_sete_p(iv, body0, n),
          AlMap{},
          nullptr
        );
      }
    }();
    if (al_is_null(cands)) {
      return ir;
    } else {
      const auto ms = xa_be_x64_sh_maps(cands, AlMap{}, AlMap{});
      return xa_be_x64_join_reload_fwd(xa_be_x64_sh_apply(iv, int64_t{0}, n, al_head(ms), al_tail(ms), nullptr));
    }
  }
}

/// The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
/// `j - 1` followed by a register-only cmp/test at `j`), or nil.
[[nodiscard]] AlVal xa_be_x64_jrf_fact(auto iv, auto j, auto off) {
  if (j < int64_t{0}) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, j);
    if ((al_head(ins) == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      return al_nth(int64_t{3}, ins);
    } else if ((xa_be_x64_sh_flag_src_mask(ins) >= int64_t{0}) && (j > int64_t{0})) {
      const auto p = al_vec_ref(iv, al_fx_sub(j, int64_t{1}));
      if ((al_head(p) == int64_t{3}) &&
        (al_nth(int64_t{1}, p) == int64_t{5}) &&
        (al_nth(int64_t{2}, p) == off)) {
        return al_nth(int64_t{3}, p);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
/// escapes (RIP-relative use or data reference) as 'bad.
// local
// !unique: m: !map
[[nodiscard]] AlMap xa_be_x64_jrf_preds(auto iv, auto i, auto n, auto lbl_pos, AlMap m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    const auto l = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{15}) || (op == int64_t{16})) {
        return al_nth(int64_t{2}, ins);
      } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{17}) || (op == int64_t{47})) {
        return al_nth(int64_t{1}, ins);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(l) || (!(al_has(lbl_pos, l)))) {
      return xa_be_x64_jrf_preds(iv, al_fx_add(i, int64_t{1}), n, lbl_pos, m);
    } else {
      const auto tgt = al_get(lbl_pos, l);
      const auto first = xa_be_x64_gs_skip_lbls(iv, tgt, n);
      const auto ld = al_if((first < n), [&]() { return al_vec_ref(iv, first); }, [&]() { return nullptr; });
      const auto off = al_if((al_is_pair(ld) && (al_head(ld) == int64_t{2}) && (al_nth(int64_t{2}, ld) == int64_t{5})), [&]() { return al_nth(int64_t{3}, ld); }, [&]() { return nullptr; });
      const auto f = [&]() -> AlVal {
        if (al_is_null(off)) {
          return al_sym("bad");
        } else if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{7}) || (op == int64_t{8})) {
          return xa_be_x64_jrf_fact(iv, al_fx_sub(i, int64_t{1}), off);
        } else {
          return al_sym("bad");
        }
      }();
      const auto old = al_get(m, l);
      return xa_be_x64_jrf_preds(
        iv,
        al_fx_add(i, int64_t{1}),
        n,
        lbl_pos,
        al_put(m, l, al_cons(al_if(al_is_null(f), [&]() { return al_sym("bad"); }, [&]() { return f; }), al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return old; })))
      );
    }
  }
}

/// True when every element of `fs` is the register `r`.
[[nodiscard]] AlVal xa_be_x64_jrf_all_p(auto fs, auto r) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_equal(al_head(fs), r)) {
    return xa_be_x64_jrf_all_p(al_tail(fs), r);
  } else {
    return nullptr;
  }
}

/// Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
/// predecessor (if any) and every jump predecessor store the same register to the slot.
[[nodiscard]] AlVal xa_be_x64_jrf_rw(auto iv, auto i, auto n, auto pm, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(iv, i);
    if ((al_head(ins) == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (i > int64_t{0}) &&
      (al_head(al_vec_ref(iv, al_fx_sub(i, int64_t{1}))) == int64_t{0})) {
      const auto ls = xa_be_x64_jrf_run_lbls(iv, al_fx_sub(i, int64_t{1}), nullptr);
      const auto lstart = al_fx_sub(i, xa_list_len(ls));
      const auto prev = al_if((lstart > int64_t{0}), [&]() { return al_vec_ref(iv, al_fx_sub(lstart, int64_t{1})); }, [&]() { return nullptr; });
      const auto falls = (al_is_pair(prev) && (!al_truthy(xa_be_x64_jrf_term_p(prev))));
      const auto ff = al_if(al_truthy(falls), [&]() { return xa_be_x64_jrf_fact(iv, al_fx_sub(lstart, int64_t{1}), al_nth(int64_t{3}, ins)); }, [&]() { return nullptr; });
      const auto jf = xa_be_x64_jrf_label_facts(ls, pm, nullptr);
      const auto r = [&]() -> AlVal {
        if (al_eq(jf, al_sym("bad"))) {
          return nullptr;
        } else if (al_truthy(falls)) {
          return ff;
        } else if (al_is_pair(jf)) {
          return al_head(jf);
        } else {
          return nullptr;
        }
      }();
      if ((!al_is_null(r)) &&
        (!(al_eq(jf, al_sym("bad")))) &&
        al_truthy(xa_be_x64_jrf_all_p(jf, r)) &&
        (!(r == int64_t{4})) &&
        (!(r == int64_t{5})) &&
        (!(r == int64_t{11}))) {
        return xa_be_x64_jrf_rw(
          iv,
          al_fx_add(i, int64_t{1}),
          n,
          pm,
          al_if((r == al_nth(int64_t{1}, ins)), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, ins), r), acc); })
        );
      } else {
        return xa_be_x64_jrf_rw(iv, al_fx_add(i, int64_t{1}), n, pm, al_cons(ins, acc));
      }
    } else {
      return xa_be_x64_jrf_rw(iv, al_fx_add(i, int64_t{1}), n, pm, al_cons(ins, acc));
    }
  }
}

/// Labels of the run of consecutive label instructions ending at index `j` (scanning backwards).
[[nodiscard]] AlVal xa_be_x64_jrf_run_lbls(auto iv, auto j, auto acc) {
  if ((j >= int64_t{0}) && (al_head(al_vec_ref(iv, j)) == int64_t{0})) {
    return xa_be_x64_jrf_run_lbls(
      iv,
      al_fx_sub(j, int64_t{1}),
      al_cons(al_nth(int64_t{1}, al_vec_ref(iv, j)), acc)
    );
  } else {
    return acc;
  }
}

/// True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
/// falling through, which only forgoes forwarding after an unreachable trap tail.
[[nodiscard]] AlVal xa_be_x64_jrf_term_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{21}:
      case int64_t{60}:
      {
        return true;
      }
      default: break;
    }
  }
  return nullptr;
}

/// Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact.
[[nodiscard]] AlVal xa_be_x64_jrf_label_facts(auto ls, auto pm, auto acc) {
  if (al_is_null(ls)) {
    return acc;
  } else if (!al_truthy(xa_be_x64_peep_local_lbl_p(al_head(ls)))) {
    return al_sym("bad");
  } else {
    const auto fs = al_get(pm, al_head(ls));
    if (al_truthy(xa_be_x64_jrf_any_bad_p(fs))) {
      return al_sym("bad");
    } else {
      return xa_be_x64_jrf_label_facts(al_tail(ls), pm, xa_append_fast(fs, acc));
    }
  }
}

/// True when the fact list `fs` contains 'bad.
[[nodiscard]] AlVal xa_be_x64_jrf_any_bad_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_eq(al_head(fs), al_sym("bad"))) {
    return true;
  } else {
    return xa_be_x64_jrf_any_bad_p(al_tail(fs));
  }
}

/// Join-reload forwarding over a function's IR.
[[nodiscard]] AlVal xa_be_x64_join_reload_fwd(auto ir) {
  const auto iv = xa_air_list_to_vec(ir);
  const auto n = al_len(iv);
  const auto lbl_pos = xa_be_x64_sh_lbl_pos(iv, int64_t{0}, n, {});
  const auto pm = xa_be_x64_jrf_preds(iv, int64_t{0}, n, lbl_pos, {});
  return xa_be_x64_jrf_rw(iv, int64_t{0}, n, pm, nullptr);
}

/// True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality).
[[nodiscard]] AlVal xa_be_x64_rtc_ins3_p(auto ins, auto op, auto a, auto b) {
  return ((al_head(ins) == op) && (al_nth(int64_t{1}, ins) == a) && (al_nth(int64_t{2}, ins) == b));
}

/// True for the MV-marker clear `mov qword gs:[224], 0`.
[[nodiscard]] AlVal xa_be_x64_rtc_mv_clear_p(auto ins) {
  return ((al_head(ins) == int64_t{150}) &&
    (al_nth(int64_t{1}, ins) == int64_t{224}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}));
}

/// Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
/// when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
[[nodiscard]] AlVal xa_be_x64_rtc_epi(auto xs, auto k, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((k < int64_t{5}) &&
    (al_head(al_head(xs)) == int64_t{2}) &&
    (al_nth(int64_t{2}, al_head(xs)) == int64_t{5}) &&
    (al_nth(int64_t{3}, al_head(xs)) < int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto r = al_nth(int64_t{1}, al_head(xs));
      return ((r == int64_t{3}) ||
        (r == int64_t{12}) ||
        (r == int64_t{13}) ||
        (r == int64_t{14}) ||
        (r == int64_t{15}));
    }())) {
    return xa_be_x64_rtc_epi(al_tail(xs), al_fx_add(k, int64_t{1}), al_cons(al_head(xs), acc));
  } else if (al_truthy(xa_be_x64_rtc_ins3_p(al_head(xs), int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    (al_head(al_nth(int64_t{1}, xs)) == int64_t{19}) &&
    (al_nth(int64_t{1}, al_nth(int64_t{1}, xs)) == int64_t{5}) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    (al_head(al_nth(int64_t{2}, xs)) == int64_t{21})) {
    return al_cons(al_reverse(al_cons(sexp(int64_t{19}, int64_t{5}), al_cons(sexp(int64_t{1}, int64_t{4}, int64_t{5}), acc))), al_tail(al_tail(al_tail(xs))));
  } else {
    return nullptr;
  }
}

/// One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
/// 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
/// call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
/// `lea`) or catch-frame push (tail-call conversion declined).
[[nodiscard]] AlVal xa_be_x64_steady_prescan(auto xs, auto prev, auto stubs, auto jccs, auto flags) {
  if (al_is_null(xs)) {
    if (al_is_pair(jccs) &&
      al_is_pair(stubs) &&
      al_truthy(xa_air_sroa_any_in_p(jccs, xa_obj_x64_str_set(stubs, AlMap{})))) {
      return (flags | int64_t{1});
    } else {
      return flags;
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      return xa_be_x64_steady_prescan(
        al_tail(xs),
        ins,
        [&]() -> AlVal {
          if (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
            al_truthy(xa_be_x64_sh_stub_list_p(al_tail(xs), int64_t{0}))) {
            return al_cons(al_nth(int64_t{1}, ins), stubs);
          } else {
            return stubs;
          }
        }(),
        jccs,
        flags
      );
    } else if (op == int64_t{5}) {
      return xa_be_x64_steady_prescan(
        al_tail(xs),
        ins,
        stubs,
        [&]() -> AlVal {
          if (al_is_pair(prev) &&
            (xa_be_x64_sh_flag_src_mask(prev) >= int64_t{0}) &&
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))) &&
            al_truthy(xa_be_x64_sh_hot_arm_p(prev, al_nth(int64_t{1}, ins)))) {
            return al_cons(al_nth(int64_t{2}, ins), jccs);
          } else {
            return jccs;
          }
        }(),
        flags
      );
    } else if (op == int64_t{9}) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto f1 = al_if(((!al_is_str(tgt)) || (!(al_string_find(tgt, "arena", int64_t{0}) < int64_t{0}))), [&]() { return (flags | int64_t{4}); }, [&]() { return flags; });
      const auto f2 = [&]() -> AlVal {
        if (((f1 & int64_t{2}) == int64_t{0}) &&
          al_truthy(xa_be_x64_tco_rt_ok_p(tgt)) &&
          (!(al_is_null(xa_be_x64_rtc_epi(
            al_if((al_is_pair(al_tail(xs)) && al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(int64_t{1}, xs)))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return al_tail(xs); }),
            int64_t{0},
            nullptr
          ))))) {
          return (f1 | int64_t{2});
        } else {
          return f1;
        }
      }();
      return xa_be_x64_steady_prescan(al_tail(xs), ins, stubs, jccs, f2);
    } else if ((op == int64_t{71}) && (al_nth(int64_t{1}, ins) == int64_t{208})) {
      return xa_be_x64_steady_prescan(al_tail(xs), ins, stubs, jccs, (flags | int64_t{12}));
    } else if (al_truthy(xa_be_x64_sh_rbp_escape_p(ins))) {
      return xa_be_x64_steady_prescan(al_tail(xs), ins, stubs, jccs, (flags | int64_t{12}));
    } else {
      return xa_be_x64_steady_prescan(al_tail(xs), ins, stubs, jccs, flags);
    }
  }
}

/// True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
/// than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
[[nodiscard]] AlVal xa_be_x64_sh_rbp_escape_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{14}:
      {
        return (al_nth(int64_t{2}, ins) == int64_t{5});
      }
      case int64_t{148}:
      {
        return ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}));
      }
      case int64_t{1}:
      {
        return ((al_nth(int64_t{2}, ins) == int64_t{5}) && (!(al_nth(int64_t{1}, ins) == int64_t{4})));
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{248}:
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      case int64_t{76}:
      case int64_t{136}:
      case int64_t{144}:
      case int64_t{145}:
      {
        return (al_nth(int64_t{3}, ins) == int64_t{5});
      }
      case int64_t{17}:
      case int64_t{56}:
      case int64_t{71}:
      case int64_t{79}:
      {
        return (al_nth(int64_t{2}, ins) == int64_t{5});
      }
      default: break;
    }
  }
  return nullptr;
}

/// Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
/// the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
/// module-less builds.
[[nodiscard]] AlVal xa_be_x64_steady_peep(auto ir, auto fr, auto has_fp_get_p, auto call_arity_m, auto safe_min, auto cmod_out) {
  if (al_is_null(ir) ||
    al_truthy(has_fp_get_p) ||
    al_is_null(cmod_out) ||
    al_truthy(xa_cmod_sandbox_p(cmod_out))) {
    return ir;
  } else {
    const auto pf = xa_be_x64_steady_prescan(ir, nullptr, nullptr, nullptr, int64_t{0});
    const auto ir1 = al_if((((pf & int64_t{1}) == int64_t{1}) && ((pf & int64_t{4}) == int64_t{0})), [&]() { return xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min); }, [&]() { return ir; });
    if (((pf & int64_t{2}) == int64_t{2}) &&
      ((pf & int64_t{8}) == int64_t{0}) &&
      (!(xa_be_x64_fr_alloca_base(fr) < int64_t{0})) &&
      al_truthy(xa_be_x64_rt_tailcall_any_p(ir1))) {
      return xa_be_x64_rt_tailcall(ir1, nullptr);
    } else {
      return ir1;
    }
  }
}

/// Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
/// memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
/// stay calls so runtime backtraces preserve the calling frame.
[[nodiscard]] AlVal xa_be_x64_tco_rt_ok_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_equal(lbl, "rt_alloc") || al_equal(lbl, "rt_alloc_slow") || al_equal(lbl, "rt_b_cons")));
}

/// True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
/// passing the same test), so a list without one is kept as is.
[[nodiscard]] AlVal xa_be_x64_rt_tailcall_any_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return al_and(
      (al_head(ins) == int64_t{9}),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_tco_rt_ok_p(al_nth(int64_t{1}, ins)),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto r1 = al_if((al_is_pair(al_tail(xs)) && al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(int64_t{1}, xs)))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return al_tail(xs); });
              return (!(al_is_null(xa_be_x64_rtc_epi(r1, int64_t{0}, nullptr))));
            }();
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_x64_rt_tailcall_any_p(al_tail(xs));
  }
}

/// Rewrite every eligible runtime call-then-return into a tail jump.
[[nodiscard]] AlVal xa_be_x64_rt_tailcall(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((al_head(ins) == int64_t{9}) && al_truthy(xa_be_x64_tco_rt_ok_p(al_nth(int64_t{1}, ins)))) {
      const auto r1 = al_if((al_is_pair(al_tail(xs)) && al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(int64_t{1}, xs)))), [&]() { return al_tail(al_tail(xs)); }, [&]() { return al_tail(xs); });
      const auto ep = xa_be_x64_rtc_epi(r1, int64_t{0}, nullptr);
      if (al_is_null(ep)) {
        return xa_be_x64_rt_tailcall(al_tail(xs), al_cons(ins, acc));
      } else {
        return xa_be_x64_rt_tailcall(
          al_tail(ep),
          al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, ins)), xa_rev_prepend(al_head(ep), acc))
        );
      }
    } else {
      return xa_be_x64_rt_tailcall(al_tail(xs), al_cons(ins, acc));
    }
  }
}

/// True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
/// immediate, or any other instruction writing rsp (fail closed).
[[nodiscard]] AlVal xa_be_x64_gs_grow_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{9}:
      case int64_t{59}:
      case int64_t{18}:
      case int64_t{20}:
      {
        return true;
      }
      case int64_t{12}:
      {
        return (al_nth(int64_t{1}, ins) == int64_t{4});
      }
      case int64_t{11}:
      {
        return ((al_nth(int64_t{1}, ins) == int64_t{4}) &&
          (!(al_is_int(al_nth(int64_t{2}, ins)) && (al_nth(int64_t{2}, ins) >= int64_t{0}))));
      }
      case int64_t{72}:
      case int64_t{73}:
      {
        return (al_nth(int64_t{3}, ins) == int64_t{4});
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        return (al_nth(int64_t{2}, ins) == int64_t{4});
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{14}:
      case int64_t{15}:
      case int64_t{16}:
      case int64_t{19}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{29}:
      case int64_t{30}:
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
      case int64_t{187}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{56}:
      case int64_t{57}:
      case int64_t{58}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{67}:
      case int64_t{69}:
      case int64_t{70}:
      case int64_t{77}:
      case int64_t{78}:
      case int64_t{189}:
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{183}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{177}:
      case int64_t{260}:
      case int64_t{261}:
      case int64_t{266}:
      case int64_t{271}:
      case int64_t{272}:
      {
        return (al_nth(int64_t{1}, ins) == int64_t{4});
      }
      default: break;
    }
  }
  return nullptr;
}

/// Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
/// none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_gs_reach_ok_p(auto iv, auto n, auto lbl_pos, auto wl, AlMap seen, auto budget) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, al_tail(wl), seen, budget);
  } else {
    return xa_be_x64_gs_reach_walk(
      iv,
      n,
      lbl_pos,
      xa_be_x64_sh_path_body(iv, n, al_head(wl)),
      al_tail(wl),
      al_put(seen, al_head(wl), true),
      budget
    );
  }
}

/// Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_gs_reach_walk(auto iv, auto n, auto lbl_pos, auto i, auto wl, AlMap seen, auto budget) {
  if ((budget <= int64_t{0}) || (i >= n)) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if (op == int64_t{0}) {
      if (al_has(seen, i)) {
        return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1);
      } else {
        return xa_be_x64_gs_reach_walk(
          iv,
          n,
          lbl_pos,
          al_fx_add(i, int64_t{1}),
          wl,
          al_put(seen, i, true),
          b1
        );
      }
    } else if (al_truthy(xa_be_x64_gs_push_rbp_p(ins))) {
      return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1);
    } else if (al_truthy(xa_be_x64_gs_grow_p(ins))) {
      return nullptr;
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      const auto ti = al_get(lbl_pos, tgt);
      if (!al_is_null(ti)) {
        return xa_be_x64_gs_reach_walk(
          iv,
          n,
          lbl_pos,
          al_fx_add(i, int64_t{1}),
          al_cons(ti, wl),
          seen,
          b1
        );
      } else if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return nullptr;
      } else {
        return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_fx_add(i, int64_t{1}), wl, seen, b1);
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto ti = al_get(lbl_pos, tgt);
      if (!al_is_null(ti)) {
        return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, al_cons(ti, wl), seen, b1);
      } else if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return nullptr;
      } else {
        return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1);
      }
    } else if ((op == int64_t{21}) ||
      ((op == int64_t{75}) && al_truthy(xa_be_x64_sh_pause_exit_p(iv, i)))) {
      return xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1);
    } else if (op == int64_t{60}) {
      return nullptr;
    } else {
      return xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_fx_add(i, int64_t{1}), wl, seen, b1);
    }
  }
}

/// Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
/// returns -1 on a malformed frame push.
[[nodiscard]] AlVal xa_be_x64_gs_pushes(auto iv, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
    if ((al_fx_add(i, int64_t{1}) < n) &&
      al_truthy(xa_be_x64_rtc_ins3_p(
        al_vec_ref(iv, al_fx_add(i, int64_t{1})),
        int64_t{1},
        int64_t{5},
        int64_t{4}
      ))) {
      return xa_be_x64_gs_pushes(iv, al_fx_add(i, int64_t{1}), n, al_cons(i, acc));
    } else {
      return int64_t{-1};
    }
  } else {
    return xa_be_x64_gs_pushes(iv, al_fx_add(i, int64_t{1}), n, acc);
  }
}

/// True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
/// branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_gs_flags_dead_p(auto iv, auto n, auto lbl_pos, auto wl, AlMap seen, auto budget) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_has(seen, al_head(wl))) {
    return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, al_tail(wl), seen, budget);
  } else {
    return xa_be_x64_gs_flags_walk(
      iv,
      n,
      lbl_pos,
      xa_be_x64_sh_path_body(iv, n, al_head(wl)),
      al_tail(wl),
      al_put(seen, al_head(wl), true),
      budget
    );
  }
}

/// Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
[[nodiscard]] AlVal xa_be_x64_gs_flags_walk(auto iv, auto n, auto lbl_pos, auto i, auto wl, AlMap seen, auto budget) {
  if ((budget <= int64_t{0}) || (i >= n)) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    const auto b1 = al_fx_sub(budget, int64_t{1});
    if (op == int64_t{0}) {
      if (al_has(seen, i)) {
        return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1);
      } else {
        return xa_be_x64_gs_flags_walk(
          iv,
          n,
          lbl_pos,
          al_fx_add(i, int64_t{1}),
          wl,
          al_put(seen, i, true),
          b1
        );
      }
    } else if ((op == int64_t{51}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_fx_add(i, int64_t{1}), wl, seen, b1);
    } else if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{60})) {
      return nullptr;
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto ti = al_get(lbl_pos, tgt);
      if (!al_is_null(ti)) {
        return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, al_cons(ti, wl), seen, b1);
      } else if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) {
        return nullptr;
      } else {
        return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1);
      }
    } else if ((op == int64_t{21}) ||
      ((op == int64_t{75}) && al_truthy(xa_be_x64_sh_pause_exit_p(iv, i)))) {
      return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1);
    } else {
      const auto u = xa_be_x64_lv_step(ins, int64_t{0}, nullptr, nullptr, nullptr, int64_t{61759});
      const auto a = xa_be_x64_lv_step(ins, int64_t{131071}, nullptr, nullptr, nullptr, int64_t{61759});
      if (!((u & int64_t{65536}) == int64_t{0})) {
        return nullptr;
      } else if ((a & int64_t{65536}) == int64_t{0}) {
        return xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1);
      } else {
        return xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_fx_add(i, int64_t{1}), wl, seen, b1);
      }
    }
  }
}

/// True when r11 and RFLAGS are dead at every frame-push index in `ps`.
[[nodiscard]] AlVal xa_be_x64_gs_clobber_ok_p(auto ps, auto iv, auto n, auto lbl_pos) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto lc = xa_be_x64_gs_local_clobber(iv, al_head(ps), n, nullptr, nullptr, int64_t{24});
    if (al_eq(lc, al_sym("live"))) {
      return nullptr;
    } else if ((!(al_eq(lc, al_sym("dead")))) &&
      (!(al_truthy(xa_be_x64_sh_dead_p(
        iv,
        n,
        lbl_pos,
        al_sym("reg"),
        int64_t{11},
        nullptr,
        al_list(al_head(ps)),
        {},
        int64_t{512}
      ))))) {
      return nullptr;
    } else if ((!(al_eq(lc, al_sym("dead")))) &&
      (!(al_truthy(xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, al_list(al_head(ps)), {}, int64_t{512}))))) {
      return nullptr;
    } else {
      return xa_be_x64_gs_clobber_ok_p(al_tail(ps), iv, n, lbl_pos);
    }
  }
}

/// Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
/// read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
[[nodiscard]] AlVal xa_be_x64_gs_local_clobber(auto iv, auto i, auto n, auto r11_done, auto fl_done, auto k) {
  if ((i >= n) || (k <= int64_t{0})) {
    return al_sym("unknown");
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_head(ins);
    if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{0}:
          case int64_t{5}:
          case int64_t{6}:
          case int64_t{7}:
          case int64_t{8}:
          case int64_t{21}:
          case int64_t{51}:
          case int64_t{191}:
          case int64_t{267}:
          case int64_t{60}:
          case int64_t{75}:
          {
            return true;
          }
          default: break;
        }
      }
      return nullptr;
    }())) {
      return al_sym("unknown");
    } else {
      const auto u = xa_be_x64_lv_step(ins, int64_t{0}, nullptr, nullptr, nullptr, int64_t{61759});
      const auto a = xa_be_x64_lv_step(ins, int64_t{131071}, nullptr, nullptr, nullptr, int64_t{61759});
      if ((!al_truthy(r11_done)) && (!((u & int64_t{2048}) == int64_t{0}))) {
        return al_sym("live");
      } else if ((!al_truthy(fl_done)) && (!((u & int64_t{65536}) == int64_t{0}))) {
        return al_sym("live");
      } else {
        const auto r1 = al_or(r11_done, [&]() -> AlVal { return ((a & int64_t{2048}) == int64_t{0}); });
        const auto f1 = al_or(fl_done, [&]() -> AlVal { return ((a & int64_t{65536}) == int64_t{0}); });
        if (al_truthy(r1) && al_truthy(f1)) {
          return al_sym("dead");
        } else {
          return xa_be_x64_gs_local_clobber(
            iv,
            al_fx_add(i, int64_t{1}),
            n,
            r1,
            f1,
            al_fx_sub(k, int64_t{1})
          );
        }
      }
    }
  }
}

/// Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push.
[[nodiscard]] AlVal xa_be_x64_gs_rebuild(auto iv, auto i, auto n, auto g0, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else if ((i >= g0) && (i < al_fx_add(g0, int64_t{3}))) {
    return xa_be_x64_gs_rebuild(iv, al_fx_add(i, int64_t{1}), n, g0, acc);
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
    return xa_be_x64_gs_rebuild(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      g0,
      al_cons(al_vec_ref(iv, i), al_cons(sexp(int64_t{5}, "be", "rt_sb_stack_err"), al_cons(sexp(int64_t{22}, int64_t{4}, int64_t{11}), al_cons(sexp(int64_t{70}, int64_t{11}, int64_t{504}), acc))))
    );
  } else {
    return xa_be_x64_gs_rebuild(
      iv,
      al_fx_add(i, int64_t{1}),
      n,
      g0,
      al_cons(al_vec_ref(iv, i), acc)
    );
  }
}

/// Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
/// frame push comes next, and some frame push exists later.
[[nodiscard]] AlVal xa_be_x64_gs_precheck(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{0}) {
    return xa_be_x64_gs_precheck(al_tail(xs));
  } else {
    return al_and(
      al_is_pair(al_tail(xs)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(al_tail(xs))),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(al_tail(al_tail(xs)))),
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_gs_fast_guard_p(al_head(xs), al_nth(int64_t{1}, xs), al_nth(int64_t{2}, xs)),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_be_x64_gs_push_rbp_p(al_nth(int64_t{3}, xs))))),
                      [&]() -> AlVal {
                        return xa_be_x64_gs_has_push_p(al_tail(al_tail(al_tail(xs))));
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

/// True when `xs` contains a frame push `(18 5)`.
[[nodiscard]] AlVal xa_be_x64_gs_has_push_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_head(xs)))) {
    return true;
  } else {
    return xa_be_x64_gs_has_push_p(al_tail(xs));
  }
}

/// True for a frame push `push rbp` `(18 5)`.
[[nodiscard]] AlVal xa_be_x64_gs_push_rbp_p(auto ins) {
  return ((al_head(ins) == int64_t{18}) && (al_nth(int64_t{1}, ins) == int64_t{5}));
}

/// True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`.
[[nodiscard]] AlVal xa_be_x64_gs_fast_guard_p(auto a, auto b, auto c) {
  return al_and(
    xa_be_x64_rtc_ins3_p(a, int64_t{70}, int64_t{11}, int64_t{504}),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_rtc_ins3_p(b, int64_t{22}, int64_t{4}, int64_t{11}),
        [&]() -> AlVal {
          return ((al_head(c) == int64_t{5}) &&
            al_equal(al_nth(int64_t{2}, c), "rt_sb_stack_err") &&
            al_equal(al_nth(int64_t{1}, c), "be"));
        }
      );
    }
  );
}

/// Index of the first non-label instruction of `iv` from `i`.
[[nodiscard]] AlVal xa_be_x64_gs_skip_lbls(auto iv, auto i, auto n) {
  if ((i < n) && (al_head(al_vec_ref(iv, i)) == int64_t{0})) {
    return xa_be_x64_gs_skip_lbls(iv, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
/// builds); otherwise return `ir` unchanged.
[[nodiscard]] AlVal xa_be_x64_guard_sink(auto ir, auto cmod) {
  if (al_is_null(ir) ||
    al_is_null(cmod) ||
    al_truthy(xa_cmod_sandbox_p(cmod)) ||
    (!al_truthy(xa_be_x64_gs_precheck(ir)))) {
    return ir;
  } else if (al_truthy(xa_be_x64_gs_traps_only_p(ir))) {
    return xa_be_x64_gs_sink_list(ir, nullptr, nullptr);
  } else {
    return xa_be_x64_guard_sink_cfg(ir);
  }
}

/// True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
/// pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
/// frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
[[nodiscard]] AlVal xa_be_x64_gs_traps_only_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_head(xs)))) {
    return al_and(
      xa_be_x64_fgs_trap_frame_p(xs),
      [&]() -> AlVal {
        return xa_be_x64_gs_traps_only_p(al_tail(al_tail(al_tail(al_tail(xs)))));
      }
    );
  } else if (al_truthy(xa_be_x64_gs_grow_p(al_head(xs)))) {
    return nullptr;
  } else {
    return xa_be_x64_gs_traps_only_p(al_tail(xs));
  }
}

/// True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap.
[[nodiscard]] AlVal xa_be_x64_fgs_trap_frame_p(auto xs) {
  return al_and(
    al_is_pair(al_tail(xs)),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_rtc_ins3_p(al_nth(int64_t{1}, xs), int64_t{1}, int64_t{5}, int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(xs))),
            [&]() -> AlVal {
              return al_and(
                (al_head(al_nth(int64_t{2}, xs)) == int64_t{9}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_gcd_noreturn_lbl_p(al_nth(int64_t{1}, al_nth(int64_t{2}, xs))),
                    [&]() -> AlVal {
                      return (al_is_pair(al_tail(al_tail(al_tail(xs)))) &&
                        (al_head(al_nth(int64_t{3}, xs)) == int64_t{75}));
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

/// Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
/// front of every frame push, onto reversed `acc`.
[[nodiscard]] AlVal xa_be_x64_gs_sink_list(auto xs, auto dropped, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if ((!al_truthy(dropped)) && (al_head(al_head(xs)) == int64_t{70})) {
    return xa_be_x64_gs_sink_list(al_tail(al_tail(al_tail(xs))), true, acc);
  } else if (al_truthy(xa_be_x64_gs_push_rbp_p(al_head(xs)))) {
    return xa_be_x64_gs_sink_list(
      al_tail(xs),
      dropped,
      al_cons(al_head(xs), al_cons(sexp(int64_t{5}, "be", "rt_sb_stack_err"), al_cons(sexp(int64_t{22}, int64_t{4}, int64_t{11}), al_cons(sexp(int64_t{70}, int64_t{11}, int64_t{504}), acc))))
    );
  } else {
    return xa_be_x64_gs_sink_list(al_tail(xs), dropped, al_cons(al_head(xs), acc));
  }
}

/// Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
/// push and that r11 and RFLAGS are dead at every frame push.
[[nodiscard]] AlVal xa_be_x64_guard_sink_cfg(auto ir) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto iv = xa_air_list_to_vec(ir);
    const auto n = al_len(iv);
    const auto g0 = xa_be_x64_gs_skip_lbls(iv, int64_t{0}, n);
    if (!((al_fx_add(g0, int64_t{3}) < n) &&
      al_truthy(xa_be_x64_gs_fast_guard_p(
        al_vec_ref(iv, g0),
        al_vec_ref(iv, al_fx_add(g0, int64_t{1})),
        al_vec_ref(iv, al_fx_add(g0, int64_t{2}))
      )) &&
      (!(al_truthy(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, al_fx_add(g0, int64_t{3})))))))) {
      return ir;
    } else {
      const auto ps = xa_be_x64_gs_pushes(iv, al_fx_add(g0, int64_t{3}), n, nullptr);
      if ((!al_is_pair(ps)) || (xa_list_len(ps) > int64_t{64})) {
        return ir;
      } else {
        const auto lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, al_fx_add(g0, int64_t{3}), n, {});
        if (al_truthy(xa_be_x64_gs_reach_ok_p(
            iv,
            n,
            lbl_pos,
            al_list(al_fx_add(g0, int64_t{3})),
            {},
            int64_t{4096}
          )) &&
          al_truthy(xa_be_x64_gs_clobber_ok_p(ps, iv, n, lbl_pos))) {
          return xa_be_x64_gs_rebuild(iv, int64_t{0}, n, g0, nullptr);
        } else {
          return ir;
        }
      }
    }
  }
}

/// Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
/// reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_refs(auto stk, auto m) {
  if (al_is_null(stk)) {
    return m;
  } else if (!al_is_pair(al_head(stk))) {
    return xa_be_x64_nzc_refs(al_tail(stk), m);
  } else if (al_eq(al_head(al_head(stk)), al_sym("blk-ref")) && al_is_pair(al_tail(al_head(stk)))) {
    const auto nm = al_nth(int64_t{1}, al_head(stk));
    return xa_be_x64_nzc_refs(
      al_cons(al_tail(al_tail(al_head(stk))), al_tail(stk)),
      al_put(m, nm, al_fx_add(al_if(al_has(m, nm), [&]() { return al_get(m, nm); }, [&]() { return int64_t{0}; }), int64_t{1}))
    );
  } else {
    return xa_be_x64_nzc_refs(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      m
    );
  }
}

/// Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_all_forms(auto blks, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(b);
    const auto tm = xa_air_blk_term(b);
    return xa_be_x64_nzc_all_forms(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_nzc_insts_forms(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        al_if(al_is_null(tm), [&]() { return acc; }, [&]() { return al_cons(xa_air_term_args(tm), acc); })
      )
    );
  }
}

/// Pushes the operand lists of instructions i..n-1 of one block onto acc.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_insts_forms(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_x64_nzc_insts_forms(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_inst_args(xa_air_v_inst_at(insts, i)), acc)
    );
  }
}

/// Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_defs(auto blks, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    return xa_be_x64_nzc_defs(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_x64_nzc_defs_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), m)
    );
  }
}

/// Adds the single-destination definitions of instructions i..n-1 to m.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_defs_insts(auto insts, auto i, auto n, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    return xa_be_x64_nzc_defs_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_put(m, xa_air_v_dst_name(al_head(ds)), ins); }, [&]() { return m; })
    );
  }
}

/// Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_var_imm(auto args, auto valtbl) {
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  if (al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) &&
    al_equal(al_str(xa_air_v_op_type(a, valtbl)), "i64")) {
    return al_cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b));
  } else if (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) &&
    al_equal(al_str(xa_air_v_op_type(b, valtbl)), "i64")) {
    return al_cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a));
  } else {
    return nullptr;
  }
}

/// True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_fix_bits_p(auto v, auto defs, auto valtbl) {
  const auto vd = al_get(defs, v);
  const auto vargs = al_if(((!al_is_null(vd)) && al_equal(al_str(xa_air_inst_op(vd)), "l.val.bits")), [&]() { return xa_air_inst_args(vd); }, [&]() { return nullptr; });
  const auto p = al_if((al_is_pair(vargs) && al_eq(xa_air_v_op_tag(al_head(vargs)), al_sym("var"))), [&]() { return xa_air_v_op_arg1(al_head(vargs)); }, [&]() { return nullptr; });
  const auto vt = al_if(al_is_null(p), [&]() { return nullptr; }, [&]() { return al_get(valtbl, p); });
  const auto fs = al_if(al_is_pair(vt), [&]() { return al_nth(int64_t{2}, vt); }, [&]() { return nullptr; });
  const auto pd = al_if(al_is_null(p), [&]() { return nullptr; }, [&]() { return al_get(defs, p); });
  return al_and(
    (!al_is_null(p)),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_fact_p(fs, "fix"),
        [&]() -> AlVal {
          return ((!al_is_null(pd)) && al_equal(al_str(xa_air_inst_op(pd)), "l.fix.word"));
        }
      );
    }
  );
}

/// True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
/// `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_diff_p(auto ins, auto v, auto k, auto v_fix_p) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto a_v = (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), v));
  const auto b_v = (al_eq(xa_air_v_op_tag(b), al_sym("var")) && al_equal(xa_air_v_op_arg1(b), v));
  const auto a_k = (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) && (xa_air_v_op_arg1(a) == k));
  const auto b_k = (al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) && (xa_air_v_op_arg1(b) == k));
  if (!(al_equal(al_str(xa_air_v_param_type(al_head(xa_air_inst_dsts(ins)))), "i64"))) {
    return nullptr;
  } else if (al_equal(op, "l.xor")) {
    return al_or(
      al_and(a_v, [&]() -> AlVal { return b_k; }),
      [&]() -> AlVal {
        return al_and(b_v, [&]() -> AlVal { return a_k; });
      }
    );
  } else if (al_equal(op, "l.sub")) {
    return al_and(a_v, [&]() -> AlVal { return b_k; });
  } else if (al_equal(op, "l.add")) {
    return al_or(
      al_and(
        a_v,
        [&]() -> AlVal {
          return (al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) && ((xa_air_v_op_arg1(b) + k) == int64_t{0}));
        }
      ),
      [&]() -> AlVal {
        return al_and(
          b_v,
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(a), al_sym("imm-i")) && ((xa_air_v_op_arg1(a) + k) == int64_t{0}));
          }
        );
      }
    );
  } else if (al_equal(op, "l.not")) {
    return al_and(a_v, [&]() -> AlVal { return (k == int64_t{-1}); });
  } else if (al_equal(op, "l.sar")) {
    return al_and(
      v_fix_p,
      [&]() -> AlVal {
        return al_and(
          a_v,
          [&]() -> AlVal {
            return (al_eq(xa_air_v_op_tag(b), al_sym("imm-i")) && (xa_air_v_op_arg1(b) == int64_t{3}));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
/// `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_scan(auto insts, auto i, auto n, auto v, auto k, auto v_fix_p, auto nzs, auto res) {
  if (i >= n) {
    return res;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_head(ds); }, [&]() { return nullptr; });
    const auto args = xa_air_inst_args(ins);
    const auto a = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    if (al_is_null(d)) {
      return xa_be_x64_nzc_scan(insts, al_fx_add(i, int64_t{1}), n, v, k, v_fix_p, nzs, res);
    } else if (al_equal(al_str(xa_air_inst_op(ins)), "l.ctz") &&
      al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      al_equal(al_str(xa_air_v_param_type(d)), "i64") &&
      al_has(nzs, xa_air_v_op_arg1(a))) {
      return xa_be_x64_nzc_scan(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        v,
        k,
        v_fix_p,
        nzs,
        al_put(res, xa_air_v_dst_name(d), true)
      );
    } else if (al_truthy(xa_be_x64_nzc_diff_p(ins, v, k, v_fix_p))) {
      return xa_be_x64_nzc_scan(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        v,
        k,
        v_fix_p,
        al_put(nzs, xa_air_v_dst_name(d), true),
        res
      );
    } else {
      return xa_be_x64_nzc_scan(insts, al_fx_add(i, int64_t{1}), n, v, k, v_fix_p, nzs, res);
    }
  }
}

/// For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
/// the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_blk(auto blks, auto i, auto defs, auto refs, auto valtbl, auto entry, auto res) {
  const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
  const auto targs = al_if((!al_is_null(tm)), [&]() { return xa_air_term_args(tm); }, [&]() { return nullptr; });
  const auto c = al_if(al_is_pair(targs), [&]() { return al_head(targs); }, [&]() { return nullptr; });
  const auto cdef = [&]() -> AlVal {
    if ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_eq(xa_air_v_op_tag(c), al_sym("var")) &&
      al_has(defs, xa_air_v_op_arg1(c))) {
      return al_get(defs, xa_air_v_op_arg1(c));
    } else {
      return nullptr;
    }
  }();
  const auto cop = al_if(al_is_null(cdef), [&]() { return ""; }, [&]() { return al_str(xa_air_inst_op(cdef)); });
  const auto vk = al_if((al_equal(cop, "l.ne") || al_equal(cop, "l.eq")), [&]() { return xa_be_x64_nzc_var_imm(xa_air_inst_args(cdef), valtbl); }, [&]() { return nullptr; });
  const auto tn = al_if(al_is_null(vk), [&]() { return nullptr; }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{1}, targs)); });
  const auto fn = al_if(al_is_null(vk), [&]() { return nullptr; }, [&]() { return xa_air_v_op_arg1(al_nth(int64_t{2}, targs)); });
  const auto sn = al_if(al_equal(cop, "l.ne"), [&]() { return tn; }, [&]() { return fn; });
  if (al_is_null(vk) ||
    (!al_is_str(tn)) ||
    (!al_is_str(fn)) ||
    al_equal(tn, fn) ||
    al_equal(sn, entry) ||
    (!(al_has(refs, sn))) ||
    (!(al_get(refs, sn) == int64_t{1}))) {
    return res;
  } else {
    return xa_be_x64_nzc_target(
      blks,
      int64_t{0},
      xa_air_v_nblks(blks),
      sn,
      al_head(vk),
      al_tail(vk),
      al_and(
        (al_tail(vk) == int64_t{0}),
        [&]() -> AlVal {
          return xa_be_x64_nzc_fix_bits_p(al_head(vk), defs, valtbl);
        }
      ),
      res
    );
  }
}

/// Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_target(auto blks, auto j, auto n, auto sn, auto v, auto k, auto v_fix_p, auto res) {
  if (j >= n) {
    return res;
  } else if (al_equal(xa_air_blk_name(xa_air_v_blk_at(blks, j)), sn)) {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, j));
    return xa_be_x64_nzc_scan(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      v,
      k,
      v_fix_p,
      al_if((k == int64_t{0}), [&]() { return al_put(AlMap{}, v, true); }, [&]() { return AlMap{}; }),
      res
    );
  } else {
    return xa_be_x64_nzc_target(blks, al_fx_add(j, int64_t{1}), n, sn, v, k, v_fix_p, res);
  }
}

/// Applies xa-be-x64-nzc-blk to blocks i..n-1.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_blks(auto blks, auto i, auto n, auto defs, auto refs, auto valtbl, auto entry, auto res) {
  if (i >= n) {
    return res;
  } else {
    return xa_be_x64_nzc_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      defs,
      refs,
      valtbl,
      entry,
      xa_be_x64_nzc_blk(blks, i, defs, refs, valtbl, entry, res)
    );
  }
}

/// True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis).
// local
[[nodiscard]] AlVal xa_be_x64_nzc_has_ctz_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_nzc_insts_ctz_p(
    xa_air_blk_insts(xa_air_v_blk_at(blks, i)),
    int64_t{0},
    xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i)))
  ))) {
    return true;
  } else {
    return xa_be_x64_nzc_has_ctz_p(blks, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when one of instructions i..n-1 is an `l.ctz`.
// local
[[nodiscard]] AlVal xa_be_x64_nzc_insts_ctz_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "l.ctz")) {
    return true;
  } else {
    return xa_be_x64_nzc_insts_ctz_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
/// reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
/// Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
[[nodiscard]] AlVal xa_be_x64_nz_ctz_map(auto air_fn) {
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto n = xa_air_v_nblks(blks);
  if ((n == int64_t{0}) || (!(al_truthy(xa_be_x64_nzc_has_ctz_p(blks, int64_t{0}, n))))) {
    return nullptr;
  } else {
    const auto refs = xa_be_x64_nzc_refs(xa_be_x64_nzc_all_forms(blks, int64_t{0}, n, nullptr), AlMap{});
    const auto defs = xa_be_x64_nzc_defs(blks, int64_t{0}, n, AlMap{});
    return xa_be_x64_nzc_blks(
      blks,
      int64_t{0},
      n,
      defs,
      refs,
      xa_air_fn_valtbl(air_fn),
      xa_air_blk_name(xa_air_v_blk_at(blks, int64_t{0})),
      AlMap{}
    );
  }
}

/// True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero.
[[nodiscard]] AlVal xa_be_x64_nz_ctz_p(auto ctx, auto d0) {
  const auto m = al_if((al_len(ctx) > int64_t{14}), [&]() { return al_at_c<14>(ctx); }, [&]() { return nullptr; });
  return ((!al_is_null(m)) && al_has(m, xa_air_v_dst_name(d0)));
}

/// MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
/// one for sub), or 0.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_op(auto ins, auto w) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  const auto a_w = (al_eq(xa_air_v_op_tag(a), al_sym("var")) && al_equal(xa_air_v_op_arg1(a), w));
  const auto b_w = (al_eq(xa_air_v_op_tag(b), al_sym("var")) && al_equal(xa_air_v_op_arg1(b), w));
  const auto code = [&]() -> AlVal {
    if (al_equal(op, "l.add")) {
      return int64_t{23};
    } else if (al_equal(op, "l.sub")) {
      return int64_t{24};
    } else if (al_equal(op, "l.or")) {
      return int64_t{25};
    } else if (al_equal(op, "l.and")) {
      return int64_t{26};
    } else if (al_equal(op, "l.xor")) {
      return int64_t{27};
    } else {
      return int64_t{0};
    }
  }();
  if ((code == int64_t{0}) || (al_truthy(a_w) && al_truthy(b_w))) {
    return int64_t{0};
  } else if (code == int64_t{24}) {
    if (al_truthy(a_w)) {
      return int64_t{24};
    } else {
      return int64_t{0};
    }
  } else if (al_truthy(a_w) || al_truthy(b_w)) {
    return code;
  } else {
    return int64_t{0};
  }
}

/// True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
/// store or call, so delaying the load past them changes nothing.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_pure_p(auto ins) {
  return xa_air_rt_in_list_p(
    al_str(xa_air_inst_op(ins)),
    sexp(
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.not",
      "l.neg",
      "l.ctz",
      "l.clz",
      "l.popcnt",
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
      "l.zext",
      "l.sext",
      "l.trunc"
    )
  );
}

/// Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_find_op(auto insts, auto k, auto n, auto w, auto fuel) {
  if ((k >= n) || (fuel <= int64_t{0})) {
    return int64_t{-1};
  } else if (xa_be_x64_rmw_op(xa_air_v_inst_at(insts, k), w) > int64_t{0}) {
    return k;
  } else if (al_truthy(xa_be_x64_rmw_pure_p(xa_air_v_inst_at(insts, k)))) {
    return xa_be_x64_rmw_find_op(
      insts,
      al_fx_add(k, int64_t{1}),
      n,
      w,
      al_fx_sub(fuel, int64_t{1})
    );
  } else {
    return int64_t{-1};
  }
}

/// GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_gpr(auto o, auto ctx) {
  if (al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
    return xa_be_x64_op_gpr_id(
      xa_be_x64_vreg_loc(
        xa_air_v_op_arg1(o),
        al_at_c<2>(ctx),
        al_at_c<3>(ctx),
        al_at_c<4>(ctx)
      )
    );
  } else {
    return int64_t{-1};
  }
}

/// True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_mem_p(auto ins, auto opname, auto p, auto o) {
  const auto args = xa_air_inst_args(ins);
  return (al_equal(al_str(xa_air_inst_op(ins)), opname) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "i64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("var")) &&
    (al_is_null(p) ||
      (al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), p) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), o))));
}

/// Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
/// store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
/// register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_at(auto insts, auto i, auto n, auto ctx, auto m) {
  const auto ld = xa_air_v_inst_at(insts, i);
  const auto ds = xa_air_inst_dsts(ld);
  if (!(al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(al_str(xa_air_v_param_type(al_head(ds))), "i64") &&
    al_truthy(xa_be_x64_rmw_mem_p(ld, "l.load", nullptr, nullptr)))) {
    return m;
  } else {
    const auto w = xa_air_v_dst_name(al_head(ds));
    const auto args = xa_air_inst_args(ld);
    const auto p = xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    const auto o = xa_air_v_op_arg1(al_nth(int64_t{2}, args));
    const auto k = al_if(al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), w), int64_t{1}), [&]() { return xa_be_x64_rmw_find_op(insts, al_fx_add(i, int64_t{1}), n, w, int64_t{8}); }, [&]() { return int64_t{-1}; });
    const auto a = al_if((k >= int64_t{0}), [&]() { return xa_air_v_inst_at(insts, k); }, [&]() { return nullptr; });
    const auto ads = al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(a); });
    const auto nw = [&]() -> AlVal {
      if (al_is_pair(ads) &&
        al_is_null(al_tail(ads)) &&
        al_equal(al_str(xa_air_v_param_type(al_head(ads))), "i64")) {
        return xa_air_v_dst_name(al_head(ads));
      } else {
        return nullptr;
      }
    }();
    const auto s = al_if(((!al_is_null(nw)) && (al_fx_add(k, int64_t{1}) < n)), [&]() { return xa_air_v_inst_at(insts, al_fx_add(k, int64_t{1})); }, [&]() { return nullptr; });
    const auto sv = al_if(al_is_null(s), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, xa_air_inst_args(s)); });
    const auto bg = xa_be_x64_rmw_gpr(al_nth(int64_t{1}, args), ctx);
    const auto ig = xa_be_x64_rmw_gpr(al_nth(int64_t{2}, args), ctx);
    if (!((!al_is_null(s)) &&
      al_truthy(xa_be_x64_rmw_mem_p(s, "l.store", p, o)) &&
      al_eq(xa_air_v_op_tag(sv), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(sv), nw) &&
      al_equal(xa_be_x64_use_cnt(al_at_c<8>(ctx), nw), int64_t{1}) &&
      (al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig)) || al_truthy(xa_be_x64_sib_regs_ok_p(ig, bg))))) {
      return m;
    } else {
      const auto aargs = xa_air_inst_args(a);
      const auto x = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(al_head(aargs)), al_sym("var")) &&
          al_equal(xa_air_v_op_arg1(al_head(aargs)), w)) {
          return al_nth(int64_t{1}, aargs);
        } else {
          return al_head(aargs);
        }
      }();
      const auto swap = (!(al_truthy(xa_be_x64_sib_regs_ok_p(bg, ig))));
      if (!(al_eq(xa_air_v_op_tag(x), al_sym("var")) ||
        (al_eq(xa_air_v_op_tag(x), al_sym("imm-i")) &&
          al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(x)))))) {
        return m;
      } else {
        return al_put(al_put(al_put(m, al_cat("s:", w), true), al_cat("s:", nw), true), al_cat("r:", nw), al_list(
          al_if(al_truthy(swap), [&]() { return ig; }, [&]() { return bg; }),
          al_if(al_truthy(swap), [&]() { return bg; }, [&]() { return ig; }),
          x,
          xa_be_x64_rmw_op(a, w)
        ));
      }
    }
  }
}

/// Scans instructions i..n-1 of one block for fusible read-modify-write triples.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_insts(auto insts, auto i, auto n, auto ctx, auto m) {
  if (i >= n) {
    return m;
  } else {
    return xa_be_x64_rmw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      ctx,
      xa_be_x64_rmw_at(insts, i, n, ctx, m)
    );
  }
}

/// Scans blocks i..n-1.
// local
[[nodiscard]] AlVal xa_be_x64_rmw_blks(auto blks, auto i, auto n, auto ctx, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    return xa_be_x64_rmw_blks(
      blks,
      al_fx_add(i, int64_t{1}),
      n,
      ctx,
      xa_be_x64_rmw_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), ctx, m)
    );
  }
}

/// Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
/// "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
[[nodiscard]] AlVal xa_be_x64_rmw_map(auto air_fn, auto ctx) {
  const auto blks = xa_air_fn_blocks(air_fn);
  const auto m = xa_be_x64_rmw_blks(blks, int64_t{0}, xa_air_v_nblks(blks), ctx, AlMap{});
  if (al_len(m) == int64_t{0}) {
    return nullptr;
  } else {
    return m;
  }
}

/// True for the ALU opcodes a read-modify-write (190) may name.
[[nodiscard]] AlVal xa_be_x64_rmw_alu_p(auto op) {
  return (al_is_int(op) && (!al_is_f64(op)) && (op >= int64_t{23}) && (op <= int64_t{27}));
}

/// The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
/// fused store, else nil.
[[nodiscard]] AlVal xa_be_x64_rmw_entry(auto ctx, auto ins) {
  const auto m = al_if((al_len(ctx) > int64_t{15}), [&]() { return al_at_c<15>(ctx); }, [&]() { return nullptr; });
  if (al_is_null(m)) {
    return nullptr;
  } else {
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_has(m, al_cat("s:", xa_air_v_dst_name(al_head(ds))))) {
      return al_sym("skip");
    } else if (al_is_null(ds) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.store") &&
      al_is_pair(al_tail(al_tail(al_tail(xa_air_inst_args(ins))))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, xa_air_inst_args(ins))), al_sym("var"))) {
      return al_get(m, al_cat("r:", xa_air_v_op_arg1(al_nth(int64_t{3}, xa_air_inst_args(ins)))));
    } else {
      return nullptr;
    }
  }
}

/// True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
/// fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
[[nodiscard]] AlVal xa_be_x64_rmw_near_p(auto ctx, auto insts, auto i, auto j, auto n) {
  if ((i >= j) || (i >= n) || (!(al_len(ctx) > int64_t{15})) || al_is_null(al_at_c<15>(ctx))) {
    return nullptr;
  } else if (!(al_is_null(xa_be_x64_rmw_entry(ctx, xa_air_v_inst_at(insts, i))))) {
    return true;
  } else {
    return xa_be_x64_rmw_near_p(ctx, insts, al_fx_add(i, int64_t{1}), j, n);
  }
}

/// Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first.
[[nodiscard]] AlVal xa_be_x64_emit_rmw(auto e, auto ctx, auto st) {
  const auto x = al_nth(int64_t{2}, e);
  const auto xg = xa_be_x64_rmw_gpr(x, ctx);
  if (xg >= int64_t{0}) {
    return xa_be_x64_emit(
      al_list(
        int64_t{190},
        al_nth(int64_t{0}, e),
        al_nth(int64_t{1}, e),
        xg,
        int64_t{0},
        al_nth(int64_t{3}, e)
      ),
      st
    );
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_load_op_gpr(
      x,
      int64_t{11},
      al_at_c<2>(ctx),
      al_at_c<3>(ctx),
      al_at_c<4>(ctx),
      nullptr,
      al_at_c<1>(ctx),
      _x_th_1
    );
    return xa_be_x64_emit(
      al_list(
        int64_t{190},
        al_nth(int64_t{0}, e),
        al_nth(int64_t{1}, e),
        int64_t{11},
        int64_t{0},
        al_nth(int64_t{3}, e)
      ),
      _x_th_2
    );
  }
}

/// Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors).
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_be_x64_pred_sets(auto blks, auto b, auto nb, auto bmap, AlMap acc) {
  if (b >= nb) {
    return acc;
  } else {
    return xa_be_x64_pred_sets(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bmap,
      xa_be_x64_pred_add(b, xa_air_opt_blk_succs(xa_air_v_blk_at(blks, b), bmap), acc)
    );
  }
}

/// Record block `b` as a predecessor of every successor id in `ss`.
// !unique: acc: !map, -> !map
[[nodiscard]] AlMap xa_be_x64_pred_add(auto b, auto ss, AlMap acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    return xa_be_x64_pred_add(
      b,
      al_tail(ss),
      al_put(acc, al_head(ss), al_cons(b, al_get(acc, al_head(ss))))
    );
  }
}

/// Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header.
[[nodiscard]] AlVal xa_be_x64_ft_align_m(auto ord, auto blks, auto bmap, auto align_m) {
  const auto nb = xa_air_v_nblks(blks);
  if ((nb <= int64_t{1}) || (!(al_truthy(xa_be_x64_blks_has_lh_p(blks, int64_t{1}, nb))))) {
    return align_m;
  } else {
    return xa_be_x64_ft_align_loop(
      ord,
      nullptr,
      xa_be_x64_pred_sets(blks, int64_t{0}, nb, bmap, {}),
      align_m
    );
  }
}

/// Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record.
[[nodiscard]] AlVal xa_be_x64_ft_align_loop(auto ord, auto prev, auto pc, auto align_m) {
  if (al_is_null(ord)) {
    return align_m;
  } else {
    const auto bid = al_head(ord);
    const auto ps = al_if(al_has(pc, bid), [&]() { return al_get(pc, bid); }, [&]() { return nullptr; });
    const auto ft = ((!al_is_null(prev)) &&
      al_is_pair(ps) &&
      al_is_null(al_tail(ps)) &&
      al_equal(al_head(ps), prev) &&
      (al_is_null(align_m) || (!(al_has(align_m, bid)))));
    return xa_be_x64_ft_align_loop(
      al_tail(ord),
      bid,
      pc,
      al_if(al_truthy(ft), [&]() { return al_put(al_if(al_is_null(align_m), [&]() { return AlMap{}; }, [&]() { return align_m; }), bid, al_sym("ft")); }, [&]() { return align_m; })
    );
  }
}

/// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
/// `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
[[nodiscard]] AlVal xa_be_x64_emit_fn_body_sv_td(auto air_l_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto fn_lbl_map, auto data_map, auto fn_lbl, auto entry_aliases, auto noguard_p, auto blk_lbl_map, auto bmap, auto use_cnt_m, auto bjoin_m, auto emit_ord, auto target, auto clo_self_vids, auto cmod1, auto sv_m, auto td) {
  const auto blks = xa_air_fn_blocks(air_l_fn);
  const auto fscan_fl = al_if((al_len(fr) > int64_t{26}), [&]() { return al_at_c<26>(fr); }, [&]() { return nullptr; });
  const auto has_sw = al_if(al_is_null(fscan_fl), [&]() { return al_head(xa_be_x64_fn_has_jtbl_or_fp_p(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr, nullptr)); }, [&]() { return (!((fscan_fl & int64_t{8}) == int64_t{0})); });
  const auto has_fp_get = al_if(al_is_null(fscan_fl), [&]() { return al_tail(xa_be_x64_fn_has_jtbl_or_fp_p(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr, nullptr)); }, [&]() { return (!((fscan_fl & int64_t{4}) == int64_t{0})); });
  const auto jbl_res = [&]() -> AlVal {
    if (al_truthy(has_sw)) {
      return xa_be_x64_alloc_jtbl_blk_lbls(
        air_l_fn,
        emit_ord,
        bmap,
        bjoin_m,
        std::vector<AlVal>{
          fn_lbl_map,
          data_map,
          loc_map,
          vmap,
          fr,
          ra_res,
          blk_lbl_map,
          bmap,
          use_cnt_m,
          bjoin_m,
          nullptr,
          nullptr,
          nullptr,
          td,
        },
        cmod1
      );
    } else {
      return al_cons(nullptr, cmod1);
    }
  }();
  const auto jtbl_blk_m = al_head(jbl_res);
  const auto cmod2 = al_tail(jbl_res);
  const auto layout = xa_air_opt_loop_layout(emit_ord, blks, bmap, nullptr, nullptr);
  const auto ctx0 = std::vector<AlVal>{
    fn_lbl_map,
    data_map,
    loc_map,
    vmap,
    fr,
    ra_res,
    blk_lbl_map,
    bmap,
    use_cnt_m,
    bjoin_m,
    xa_be_x64_ft_align_m(al_head(layout), blks, bmap, al_tail(layout)),
    xa_be_leaf_ut_al_map(xa_air_ra_res_save_plan(ra_res), AlMap{}),
    jtbl_blk_m,
    td,
    xa_be_x64_nz_ctz_map(air_l_fn),
    nullptr,
  };
  const auto ctx = al_vec_set(ctx0, int64_t{15}, xa_be_x64_rmw_map(air_l_fn, ctx0));
  const auto st0 = al_list(nullptr, nullptr, xa_dws_x64_reset(cmod2));
  const auto st1 = xa_be_x64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0);
  const auto st2 = xa_be_x64_emit_entry_params_dm(
    air_l_fn,
    ra_res,
    loc_map,
    vmap,
    fr,
    target,
    clo_self_vids,
    data_map,
    st1
  );
  const auto st3 = xa_be_x64_lower_blks_loop(al_head(layout), air_l_fn, ctx, st2);
  const auto dbg_m = xa_dws_x64_map(st3);
  const auto cold_ir = al_reverse(al_nth(int64_t{1}, st3));
  const auto ir_raw = xa_rev_prepend(al_nth(int64_t{0}, st3), cold_ir);
  const auto cold_first = al_if(al_is_null(cold_ir), [&]() { return nullptr; }, [&]() { return al_head(cold_ir); });
  const auto cold_set0 = xa_be_x64_cold_lbl_set(al_head(layout), blks, bjoin_m, blk_lbl_map, nullptr);
  const auto gcd_cold_m = al_if((al_is_pair(cold_first) && (al_head(cold_first) == int64_t{0})), [&]() { return al_put(al_if(al_is_null(cold_set0), [&]() { return AlMap{}; }, [&]() { return cold_set0; }), al_nth(int64_t{1}, cold_first), true); }, [&]() { return cold_set0; });
  const auto call_ar_m = [&]() -> AlVal {
    if ((al_if(al_is_null(fscan_fl), [&]() { return int64_t{17}; }, [&]() { return fscan_fl; }) & int64_t{17}) == int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_x64_collect_fn_arities(
        blks,
        int64_t{0},
        xa_air_v_nblks(blks),
        fn_lbl_map,
        AlMap{}
      );
    }
  }();
  const auto isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr");
  const auto leaf_cabi_p = (!al_is_null(xa_be_leaf_ctx_of(data_map)));
  const auto mv_ret_p = (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), int64_t{0}) >= int64_t{2});
  const auto ir_peep = [&]() -> AlVal {
    if (al_truthy(isr_p)) {
      return ir_raw;
    } else {
      return xa_be_x64_peephole_sv_ex(
        ir_raw,
        fr,
        has_sw,
        has_fp_get,
        cmod1,
        al_nth(int64_t{2}, st3),
        cold_first,
        call_ar_m,
        sv_m,
        mv_ret_p
      );
    }
  }();
  const auto ir_rcs = [&]() -> AlVal {
    if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
      return ir_peep;
    } else {
      return xa_be_x64_remap_callee_saved_ex(
        ir_peep,
        fr,
        clo_self_vids,
        has_fp_get,
        call_ar_m,
        mv_ret_p
      );
    }
  }();
  const auto ir_gcd = [&]() -> AlVal {
    if (al_truthy(isr_p)) {
      return xa_be_x64_trim_frame(ir_rcs, fr);
    } else {
      return xa_be_x64_gcd(
        xa_be_x64_trim_frame(ir_rcs, fr),
        fr,
        cmod1,
        al_nth(int64_t{2}, st3),
        gcd_cold_m
      );
    }
  }();
  const auto ccw_res = [&]() -> AlVal {
    if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
      return al_cons(ir_gcd, al_nth(int64_t{2}, st3));
    } else {
      return xa_be_x64_cold_call_wrap(
        ir_gcd,
        air_l_fn,
        fr,
        gcd_cold_m,
        clo_self_vids,
        has_sw,
        has_fp_get,
        call_ar_m,
        al_nth(int64_t{2}, st3)
      );
    }
  }();
  const auto sw_res = [&]() -> AlVal {
    if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
      return ccw_res;
    } else {
      return xa_be_x64_shrink_wrap_ex(
        al_head(ccw_res),
        air_l_fn,
        fr,
        fn_lbl,
        noguard_p,
        sv_m,
        use_cnt_m,
        al_tail(ccw_res)
      );
    }
  }();
  const auto fx_res = xa_be_x64_fix_ext_jcc(al_head(sw_res), fr, al_tail(sw_res), (!(al_eq(ir_rcs, ir_peep))));
  const auto ir_dead0 = xa_be_x64_drop_dead_blks(al_head(fx_res), nullptr);
  const auto ir_dead = al_if((al_truthy(isr_p) || al_truthy(leaf_cabi_p)), [&]() { return ir_dead0; }, [&]() { return xa_be_x64_guard_sink(ir_dead0, al_tail(fx_res)); });
  const auto ir_clean0 = [&]() -> AlVal {
    if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
      return ir_dead;
    } else {
      return xa_be_x64_compact_raw_frame_ex(
        ir_dead,
        air_l_fn,
        fr,
        noguard_p,
        has_fp_get,
        ((!al_truthy(xa_tgt_win64_abi_p(target))) &&
          (!al_truthy(xa_cmod_sandbox_p(al_tail(fx_res)))))
      );
    }
  }();
  const auto ir_clean = [&]() -> AlVal {
    if (al_truthy(isr_p) ||
      al_truthy(xa_cmod_sandbox_p(al_tail(fx_res))) ||
      al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "ffi-export")) ||
      (al_is_str(fn_lbl) &&
        (al_len(fn_lbl) >= int64_t{3}) &&
        al_string_eq_at(fn_lbl, int64_t{0}, "rt_"))) {
      return ir_clean0;
    } else {
      const auto no_eh = (!(al_truthy(xa_air_ra_blocks_have_handler_p(blks, int64_t{0}, xa_air_v_nblks(blks)))));
      const auto o2_reloc = al_if((al_truthy(no_eh) && al_truthy(xa_cmod_o2_p(cmod1)) && (!al_truthy(leaf_cabi_p))), [&]() { return al_sym("o2"); }, [&]() { return no_eh; });
      const auto rets = xa_air_fn_rets(air_l_fn);
      const auto sr0 = al_and(
        (!al_truthy(mv_ret_p)),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(rets) <= int64_t{1}),
            [&]() -> AlVal {
              return xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "sv-nomv");
            }
          );
        }
      );
      const auto sr = [&]() -> AlVal {
        if (al_truthy(sr0) &&
          (al_is_null(rets) ||
            ((!(al_equal(al_str(al_head(rets)), "i128"))) &&
              (!(al_equal(al_str(al_head(rets)), "u128")))))) {
          return al_sym("sr1");
        } else {
          return sr0;
        }
      }();
      return xa_be_x64_pp_r2_pass_ex4(
        ir_clean0,
        sr,
        al_and((!al_truthy(has_sw)), [&]() -> AlVal { return no_eh; }),
        o2_reloc
      );
    }
  }();
  return xa_dws_x64_finish_fn(
    xa_be_x64_guard_sink(ir_clean, al_tail(fx_res)),
    dbg_m,
    fn_lbl,
    air_l_fn,
    loc_map,
    vmap,
    fr,
    (!(al_eq(ir_rcs, ir_peep))),
    ((!al_truthy(xa_be_x64_fr_counted_p(fr))) &&
      (!al_truthy(xa_be_x64_fr_frameless_p(fr))) &&
      (!(al_eq(ir_clean0, ir_dead)))),
    al_tail(fx_res)
  );
}

/// Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
/// mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
/// sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
[[nodiscard]] AlVal xa_be_x64_gcd_split(auto xs, auto n_tot, auto roots, auto k, auto phase, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto xar_case_k = phase;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if (al_head(ins) == int64_t{0}) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{0}, al_cons(ins, acc));
          } else if (al_equal(ins, al_list(int64_t{70}, int64_t{11}, int64_t{504}))) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{0}, al_cons(ins, acc));
          } else if (al_equal(ins, al_list(int64_t{22}, int64_t{4}, int64_t{11}))) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{0}, al_cons(ins, acc));
          } else if (al_equal(ins, al_list(int64_t{5}, "be", "rt_sb_stack_err"))) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{0}, al_cons(ins, acc));
          } else if (al_equal(ins, al_list(int64_t{18}, int64_t{5}))) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{1}, al_cons(ins, acc));
          } else {
            return nullptr;
          }
        }
        case int64_t{1}:
        {
          if (al_equal(ins, al_list(int64_t{1}, int64_t{5}, int64_t{4}))) {
            return xa_be_x64_gcd_split(al_tail(xs), n_tot, roots, k, int64_t{2}, al_cons(ins, acc));
          } else {
            return nullptr;
          }
        }
        case int64_t{2}:
        {
          if (al_equal(ins, al_list(int64_t{20}, n_tot))) {
            return xa_be_x64_gcd_split(
              al_tail(xs),
              n_tot,
              roots,
              k,
              int64_t{3},
              al_cons(al_list(int64_t{20}, k), acc)
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{3}:
        {
          if (!al_is_null(roots)) {
            if (al_equal(ins, al_list(int64_t{18}, xa_be_x64_gpr_id(al_head(roots))))) {
              return xa_be_x64_gcd_split(
                al_tail(xs),
                n_tot,
                al_tail(roots),
                k,
                int64_t{3},
                al_cons(ins, acc)
              );
            } else {
              return nullptr;
            }
          } else {
            return xa_be_x64_gcd_skip_nils(xs, al_fx_sub(n_tot, k), acc);
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split).
[[nodiscard]] AlVal xa_be_x64_gcd_skip_nils(auto xs, auto n, auto acc) {
  if (n > int64_t{0}) {
    if ((!al_is_null(xs)) && al_equal(al_head(xs), al_list(int64_t{20}, int64_t{7}))) {
      return xa_be_x64_gcd_skip_nils(al_tail(xs), al_fx_sub(n, int64_t{1}), acc);
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(xs)) &&
    (al_head(al_head(xs)) == int64_t{12}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{4}) &&
    al_is_int(al_nth(int64_t{2}, al_head(xs)))) {
    return al_list(acc, al_nth(int64_t{2}, al_head(xs)), al_tail(xs));
  } else {
    return al_list(acc, int64_t{0}, xs);
  }
}

/// True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
/// that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
[[nodiscard]] AlVal xa_be_x64_gcd_noreturn_lbl_p(auto lbl) {
  return (al_is_str(lbl) &&
    (!(al_equal(lbl, "rt_err_i64_msg"))) &&
    (((al_len(lbl) > int64_t{7}) && al_equal(al_sub(lbl, int64_t{0}, int64_t{7}), "rt_err_")) ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_prim_oob_val") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_fatal_str") ||
      al_equal(lbl, "rt_b_error")));
}

/// Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
/// a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
/// bleeding backward from unrelated cold blocks through `pause` to function entry.
[[nodiscard]] AlVal xa_be_x64_gcd_mark_traps(auto xs, auto prev_trap_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(prev_trap_p) && (op == int64_t{75})) {
      return xa_be_x64_gcd_mark_traps(
        al_tail(xs),
        nullptr,
        al_cons(sexp(int64_t{46}, int64_t{0}), acc)
      );
    } else {
      return xa_be_x64_gcd_mark_traps(
        al_tail(xs),
        al_and(
          (op == int64_t{9}),
          [&]() -> AlVal {
            return xa_be_x64_gcd_noreturn_lbl_p(al_nth(int64_t{1}, ins));
          }
        ),
        al_cons(ins, acc)
      );
    }
  }
}

/// True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`).
[[nodiscard]] AlVal xa_be_x64_gcd_has_hot_plan_p(auto plan, auto cold_idx) {
  if (al_is_null(plan)) {
    return nullptr;
  } else if (al_head(al_head(plan)) < cold_idx) {
    return true;
  } else {
    return xa_be_x64_gcd_has_hot_plan_p(al_tail(plan), cold_idx);
  }
}

/// Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
/// and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
[[nodiscard]] AlVal xa_be_x64_gcd_hot_blks(auto xs, auto i, auto cold_idx, auto plan, auto bid, auto cur_mp, auto cur_succ, auto cur_ind, auto has_ins, auto lbl_m, auto acc) {
  if (al_is_null(xs) || (i >= cold_idx)) {
    const auto acc1 = al_if(al_truthy(has_ins), [&]() { return al_cons(std::vector<AlVal>{bid, cur_mp, cur_succ, nullptr, cur_ind}, acc); }, [&]() { return acc; });
    return al_cons(xa_air_list_to_vec(al_reverse(acc1)), lbl_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto p_hit = (al_is_pair(plan) && (al_head(al_head(plan)) == i));
    const auto mp1 = al_if(al_truthy(p_hit), [&]() { return xa_be_x64_max2(cur_mp, al_nth(int64_t{2}, al_head(plan))); }, [&]() { return cur_mp; });
    const auto plan1 = al_if(al_truthy(p_hit), [&]() { return al_tail(plan); }, [&]() { return plan; });
    if (op == int64_t{0}) {
      if (!al_truthy(has_ins)) {
        return xa_be_x64_gcd_hot_blks(
          al_tail(xs),
          al_fx_add(i, int64_t{1}),
          cold_idx,
          plan1,
          bid,
          mp1,
          cur_succ,
          cur_ind,
          nullptr,
          al_put(lbl_m, al_nth(int64_t{1}, ins), bid),
          acc
        );
      } else {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_x64_gcd_hot_blks(
          al_tail(xs),
          al_fx_add(i, int64_t{1}),
          cold_idx,
          plan1,
          nbid,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          al_put(lbl_m, al_nth(int64_t{1}, ins), nbid),
          al_cons(std::vector<AlVal>{bid, cur_mp, cur_succ, true, cur_ind}, acc)
        );
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      return xa_be_x64_gcd_hot_blks(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        cold_idx,
        plan1,
        bid,
        mp1,
        al_cons(al_nth(int64_t{2}, ins), cur_succ),
        cur_ind,
        true,
        lbl_m,
        acc
      );
    } else if ((op == int64_t{7}) || (op == int64_t{8})) {
      return xa_be_x64_gcd_hot_blks(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        cold_idx,
        plan1,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{
          bid,
          mp1,
          al_cons(al_nth(int64_t{1}, ins), cur_succ),
          nullptr,
          cur_ind,
        }, acc)
      );
    } else if ((op == int64_t{21}) || (op == int64_t{46})) {
      return xa_be_x64_gcd_hot_blks(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        cold_idx,
        plan1,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{bid, mp1, cur_succ, nullptr, cur_ind}, acc)
      );
    } else if (op == int64_t{60}) {
      return xa_be_x64_gcd_hot_blks(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        cold_idx,
        plan1,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        lbl_m,
        al_cons(std::vector<AlVal>{bid, mp1, cur_succ, nullptr, true}, acc)
      );
    } else {
      return xa_be_x64_gcd_hot_blks(
        al_tail(xs),
        al_fx_add(i, int64_t{1}),
        cold_idx,
        plan1,
        bid,
        mp1,
        cur_succ,
        cur_ind,
        true,
        lbl_m,
        acc
      );
    }
  }
}

/// Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge).
[[nodiscard]] AlVal xa_be_x64_gcd_has_back_p(auto succs, auto bid, auto lbl_m) {
  if (al_is_null(succs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto tbid = al_get(lbl_m, al_head(succs));
    return ((!al_is_null(tbid)) && (tbid <= bid));
  }())) {
    return true;
  } else {
    return xa_be_x64_gcd_has_back_p(al_tail(succs), bid, lbl_m);
  }
}

/// Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`).
[[nodiscard]] AlVal xa_be_x64_gcd_seed_back(auto blks, auto i, auto nb, auto lbl_m, auto m) {
  if (i >= nb) {
    return m;
  } else {
    const auto b = al_vec_ref(blks, i);
    return xa_be_x64_gcd_seed_back(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      lbl_m,
      al_if(al_truthy(xa_be_x64_gcd_has_back_p(al_at_c<2>(b), i, lbl_m)), [&]() { return al_put(m, i, true); }, [&]() { return m; })
    );
  }
}

/// Return true if any label in `succs` targets a block marked in `in-loop`.
[[nodiscard]] AlVal xa_be_x64_gcd_succ_in_loop_p(auto succs, auto lbl_m, auto in_loop) {
  if (al_is_null(succs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto tbid = al_get(lbl_m, al_head(succs));
    return ((!al_is_null(tbid)) && al_has(in_loop, tbid));
  }())) {
    return true;
  } else {
    return xa_be_x64_gcd_succ_in_loop_p(al_tail(succs), lbl_m, in_loop);
  }
}

/// One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
/// dispatch targets whose arms exit without looping).
[[nodiscard]] AlVal xa_be_x64_gcd_loop_sweep(auto blks, auto i, auto nb, auto lbl_m, auto in_loop, auto chg) {
  if (i < int64_t{0}) {
    return al_cons(in_loop, chg);
  } else if (al_has(in_loop, i)) {
    return xa_be_x64_gcd_loop_sweep(blks, al_fx_sub(i, int64_t{1}), nb, lbl_m, in_loop, chg);
  } else {
    const auto b = al_vec_ref(blks, i);
    const auto reach = al_or(
      al_and(
        al_at_c<3>(b),
        [&]() -> AlVal {
          return ((al_fx_add(i, int64_t{1}) < nb) && al_has(in_loop, al_fx_add(i, int64_t{1})));
        }
      ),
      [&]() -> AlVal {
        return xa_be_x64_gcd_succ_in_loop_p(al_at_c<2>(b), lbl_m, in_loop);
      }
    );
    if (al_truthy(reach)) {
      return xa_be_x64_gcd_loop_sweep(
        blks,
        al_fx_sub(i, int64_t{1}),
        nb,
        lbl_m,
        al_put(in_loop, i, true),
        true
      );
    } else {
      return xa_be_x64_gcd_loop_sweep(blks, al_fx_sub(i, int64_t{1}), nb, lbl_m, in_loop, chg);
    }
  }
}

/// Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence).
[[nodiscard]] AlVal xa_be_x64_gcd_loop_fix(auto blks, auto nb, auto lbl_m, auto in_loop, auto iter) {
  if (iter >= int64_t{24}) {
    return nullptr;
  } else {
    const auto r = xa_be_x64_gcd_loop_sweep(blks, al_fx_sub(nb, int64_t{1}), nb, lbl_m, in_loop, nullptr);
    if (al_truthy(al_tail(r))) {
      return xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, al_head(r), al_fx_add(iter, int64_t{1}));
    } else {
      return al_head(r);
    }
  }
}

/// Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge.
[[nodiscard]] AlVal xa_be_x64_gcd_max_loop_plan(auto blks, auto i, auto nb, auto in_loop, auto fl) {
  if (i >= nb) {
    return fl;
  } else {
    const auto b = al_vec_ref(blks, i);
    const auto mp = al_at_c<1>(b);
    return xa_be_x64_gcd_max_loop_plan(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      in_loop,
      al_if(((mp > fl) && al_has(in_loop, i)), [&]() { return mp; }, [&]() { return fl; })
    );
  }
}

/// Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores.
[[nodiscard]] AlVal xa_be_x64_gcd_safe_floor(auto body_gcd, auto cold_idx, auto plan, auto fl, auto n_tot) {
  if (!(al_truthy(xa_be_x64_gcd_has_hot_plan_p(plan, cold_idx)))) {
    return fl;
  } else {
    const auto hb = xa_be_x64_gcd_hot_blks(
      body_gcd,
      int64_t{0},
      cold_idx,
      plan,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      nullptr
    );
    const auto blks = al_head(hb);
    const auto lbl_m = al_tail(hb);
    const auto nb = al_len(blks);
    const auto seed = xa_be_x64_gcd_seed_back(blks, int64_t{0}, nb, lbl_m, AlMap{});
    if (al_len(seed) == int64_t{0}) {
      return fl;
    } else {
      const auto in_loop = xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, seed, int64_t{0});
      if (al_is_null(in_loop)) {
        return n_tot;
      } else {
        return xa_be_x64_gcd_max_loop_plan(blks, int64_t{0}, nb, in_loop, fl);
      }
    }
  }
}

/// Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
/// and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
[[nodiscard]] AlVal xa_be_x64_gcd_filter_plan(auto plan, auto fl2, auto clear_m, auto acc) {
  if (al_is_null(plan)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(plan);
    const auto cnt = al_nth(int64_t{2}, p);
    if (cnt <= fl2) {
      return xa_be_x64_gcd_filter_plan(al_tail(plan), fl2, clear_m, acc);
    } else {
      return xa_be_x64_gcd_filter_plan(
        al_tail(plan),
        fl2,
        clear_m,
        al_cons(al_list(al_nth(int64_t{0}, p), (al_nth(int64_t{1}, p) & clear_m), cnt), acc)
      );
    }
  }
}

/// Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
/// of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
/// safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
[[nodiscard]] AlVal xa_be_x64_gcd(auto ir, auto fr, auto cmod_in, auto cmod_out, auto cold_first) {
  if ((!al_truthy(xa_be_x64_fr_counted_p(fr))) ||
    al_truthy(xa_be_x64_fr_frameless_p(fr)) ||
    (!al_truthy(xa_cmod_o2_p(cmod_out)))) {
    return ir;
  } else {
    const auto n_tot = xa_be_x64_fr_n_tot(fr);
    const auto roots = xa_be_x64_fr_saved_roots(fr);
    const auto k = xa_list_len(roots);
    const auto sp = al_if((k < n_tot), [&]() { return xa_be_x64_gcd_split(ir, n_tot, roots, k, int64_t{0}, nullptr); }, [&]() { return nullptr; });
    const auto body_gcd = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return xa_be_x64_gcd_mark_traps(al_nth(int64_t{2}, sp), nullptr, nullptr); });
    const auto cold_idx = al_if(al_is_null(sp), [&]() { return int64_t{1073741824}; }, [&]() { return xa_be_x64_gcd_cold_idx(al_nth(int64_t{2}, sp), cold_first, int64_t{0}); });
    const auto dyn = [&]() -> AlVal {
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        return xa_gcd_run_ex(
          al_list(body_gcd),
          n_tot,
          k,
          xa_cmod_xcmdata(cmod_out),
          xa_cmod_xcmdata(cmod_in),
          AlMap{},
          cold_idx
        );
      }
    }();
    if (al_is_null(dyn)) {
      return ir;
    } else {
      const auto fl0 = al_nth(int64_t{2}, dyn);
      const auto plan0 = al_nth(int64_t{1}, dyn);
      const auto ekill = al_nth(int64_t{3}, dyn);
      const auto fl = xa_be_x64_gcd_safe_floor(body_gcd, cold_idx, plan0, fl0, n_tot);
      const auto init0 = al_head(dyn);
      const auto initm = al_if((fl == fl0), [&]() { return init0; }, [&]() { return (((xa_gcd_lowmask(fl) & (ekill ^ int64_t{-1})) | init0) & (xa_gcd_lowmask(k) ^ int64_t{-1})); });
      const auto fullm = (xa_gcd_lowmask(n_tot) & (xa_gcd_lowmask(k) ^ int64_t{-1}));
      if ((fl >= n_tot) && (initm == fullm)) {
        return ir;
      } else {
        const auto plan = [&]() -> AlVal {
          if (fl >= n_tot) {
            return nullptr;
          } else if (fl == fl0) {
            return plan0;
          } else {
            return xa_be_x64_gcd_filter_plan(plan0, fl, (xa_gcd_lowmask(fl) ^ int64_t{-1}), nullptr);
          }
        }();
        const auto sub = al_fx_add(al_fx_mul(int64_t{8}, al_fx_sub(n_tot, k)), al_nth(int64_t{1}, sp));
        const auto pre = xa_be_x64_gcd_set_count(al_nth(int64_t{0}, sp), k, fl, nullptr);
        const auto acc = al_if((sub > int64_t{0}), [&]() { return al_cons(al_list(int64_t{12}, int64_t{4}, sub), pre); }, [&]() { return pre; });
        return al_reverse(xa_gcd_rewrite(
          al_nth(int64_t{2}, sp),
          nullptr,
          int64_t{0},
          plan,
          xa_gcd_emit_fills(initm, int64_t{0}, acc)
        ));
      }
    }
  }
}

/// Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
/// label names -> t) that starts the out-of-line cold code, or a huge index when absent.
[[nodiscard]] AlVal xa_be_x64_gcd_cold_idx(auto xs, auto cold_spec, auto i) {
  if (al_is_null(xs) || al_is_null(cold_spec)) {
    return int64_t{1073741824};
  } else if (al_is_pair(cold_spec)) {
    if (!(al_eq(al_head(cold_spec), int64_t{0}))) {
      return int64_t{1073741824};
    } else if (al_eq(al_head(al_head(xs)), int64_t{0}) && al_equal(al_head(xs), cold_spec)) {
      return i;
    } else {
      return xa_be_x64_gcd_cold_idx(al_tail(xs), cold_spec, al_fx_add(i, int64_t{1}));
    }
  } else if (al_len(cold_spec) == int64_t{0}) {
    return int64_t{1073741824};
  } else if (al_eq(al_head(al_head(xs)), int64_t{0}) &&
    al_has(cold_spec, al_nth(int64_t{1}, al_head(xs)))) {
    return i;
  } else {
    return xa_be_x64_gcd_cold_idx(al_tail(xs), cold_spec, al_fx_add(i, int64_t{1}));
  }
}

/// Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
/// xa-gcd-run chose (k in running mode, the largest needed count in static mode).
[[nodiscard]] AlVal xa_be_x64_gcd_set_count(auto xs, auto k, auto c, auto acc) {
  if (k == c) {
    return xs;
  } else if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), al_list(int64_t{20}, k))) {
    return xa_rev_prepend(acc, al_cons(al_list(int64_t{20}, c), al_tail(xs)));
  } else {
    return xa_be_x64_gcd_set_count(al_tail(xs), k, c, al_cons(al_head(xs), acc));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_pro(auto xs, int64_t st, auto ref_m, auto pfx, auto sm, auto cm, int64_t pw_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (st == int64_t{0}) {
      if (op == int64_t{18}) {
        if ((al_nth(int64_t{1}, ins) == int64_t{5}) &&
          al_is_pair(al_tail(xs)) &&
          al_equal(al_head(al_tail(xs)), sexp(int64_t{1}, int64_t{5}, int64_t{4}))) {
          return xa_be_x64_pp_hbm_pro(
            al_tail(al_tail(xs)),
            int64_t{1},
            ref_m,
            al_cons(sexp(int64_t{1}, int64_t{5}, int64_t{4}), al_cons(ins, pfx)),
            sm,
            cm,
            pw_m
          );
        } else {
          return nullptr;
        }
      } else if ((op == int64_t{0}) ||
        (op == int64_t{51}) ||
        (op == int64_t{191}) ||
        (op == int64_t{267}) ||
        (op == int64_t{70}) ||
        (op == int64_t{22}) ||
        (((op == int64_t{5}) || (op == int64_t{6})) &&
          (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))))))) {
        return xa_be_x64_pp_hbm_pro(al_tail(xs), int64_t{0}, ref_m, al_cons(ins, pfx), sm, cm, pw_m);
      } else {
        return nullptr;
      }
    } else if (st == int64_t{1}) {
      if (((op == int64_t{20}) &&
          al_truthy([&]() -> AlVal {
            const auto v = al_nth(int64_t{1}, ins);
            return (al_equal(v, int64_t{0}) ||
              (al_is_int(v) && (v >= int64_t{1515870800}) && (v <= int64_t{1515870815})));
          }())) ||
        ((op == int64_t{12}) && (al_nth(int64_t{1}, ins) == int64_t{4}))) {
        return xa_be_x64_pp_hbm_pro(al_tail(xs), int64_t{1}, ref_m, al_cons(ins, pfx), sm, cm, pw_m);
      } else if ((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) < int64_t{0}) &&
        ((al_nth(int64_t{3}, ins) == int64_t{3}) ||
          (al_nth(int64_t{3}, ins) == int64_t{12}) ||
          (al_nth(int64_t{3}, ins) == int64_t{13}) ||
          (al_nth(int64_t{3}, ins) == int64_t{14}) ||
          (al_nth(int64_t{3}, ins) == int64_t{15}))) {
        return xa_be_x64_pp_hbm_pro(
          al_tail(xs),
          int64_t{2},
          ref_m,
          al_cons(ins, pfx),
          al_put(sm, al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)),
          cm,
          pw_m
        );
      } else {
        return nullptr;
      }
    } else if (st == int64_t{2}) {
      if ((op == int64_t{3}) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) < int64_t{0}) &&
        ((al_nth(int64_t{3}, ins) == int64_t{3}) ||
          (al_nth(int64_t{3}, ins) == int64_t{12}) ||
          (al_nth(int64_t{3}, ins) == int64_t{13}) ||
          (al_nth(int64_t{3}, ins) == int64_t{14}) ||
          (al_nth(int64_t{3}, ins) == int64_t{15}))) {
        return xa_be_x64_pp_hbm_pro(
          al_tail(xs),
          int64_t{2},
          ref_m,
          al_cons(ins, pfx),
          al_put(sm, al_nth(int64_t{3}, ins), al_nth(int64_t{2}, ins)),
          cm,
          pw_m
        );
      } else if ((op == int64_t{51}) ||
        (op == int64_t{191}) ||
        (op == int64_t{267}) ||
        ((op == int64_t{0}) && (!(al_has(ref_m, al_nth(int64_t{1}, ins)))))) {
        return xa_be_x64_pp_hbm_pro(al_tail(xs), int64_t{2}, ref_m, al_cons(ins, pfx), sm, cm, pw_m);
      } else if ((op == int64_t{1}) &&
        (!(al_has(sm, al_nth(int64_t{1}, ins)))) &&
        (!(al_has(cm, al_nth(int64_t{1}, ins)))) &&
        (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
        return xa_be_x64_pp_hbm_pro(
          al_tail(xs),
          int64_t{2},
          ref_m,
          al_cons(ins, pfx),
          sm,
          cm,
          (pw_m | al_shl(int64_t{1}, al_nth(int64_t{1}, ins)))
        );
      } else if ((op == int64_t{4}) &&
        al_truthy([&]() -> AlVal {
          const auto r = al_nth(int64_t{1}, ins);
          return ((al_has(sm, r) ||
              (r == int64_t{0}) ||
              (r == int64_t{1}) ||
              (r == int64_t{2}) ||
              (r == int64_t{8}) ||
              (r == int64_t{9}) ||
              (r == int64_t{10})) &&
            (!(al_has(cm, r))) &&
            ((pw_m & al_shl(int64_t{1}, r)) == int64_t{0}));
        }()) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        (!(al_equal(al_nth(int64_t{2}, ins), int64_t{0}))) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins)))) {
        return xa_be_x64_pp_hbm_pro(
          al_tail(xs),
          int64_t{3},
          ref_m,
          al_cons(ins, pfx),
          sm,
          al_put(cm, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
          pw_m
        );
      } else {
        return al_list(pfx, sm, xs, cm, pw_m);
      }
    } else {
      return al_list(pfx, sm, xs, cm, pw_m);
    }
  }
}

/// Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
/// `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
// local
[[nodiscard]] bool xa_be_x64_pp_hbm_trap_sym_p(auto sym) {
  return (al_is_str(sym) &&
    (al_equal(sym, "rt_err_i32_rng") ||
      al_equal(sym, "rt_err_u8_rng") ||
      al_equal(sym, "rt_prim_oob") ||
      al_equal(sym, "rt_div_zero") ||
      al_equal(sym, "rt_err_type") ||
      al_equal(sym, "rt_err_pair") ||
      al_equal(sym, "rt_err_not_num") ||
      al_equal(sym, "rt_err_arity") ||
      al_equal(sym, "rt_err_i64raw_ovf") ||
      al_equal(sym, "rt_sb_cap_err") ||
      al_equal(sym, "rt_sb_stack_err") ||
      al_equal(sym, "rt_sandbox_fuel_err") ||
      al_equal(sym, "rt_gc_oom") ||
      al_equal(sym, "rt_err_catch_depth")));
}

/// True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
/// + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
/// user call can NEVER be exempted from `%rax` blocking!
// local
[[nodiscard]] bool xa_be_x64_pp_hbm_trap_tail_p(auto ins, auto r1) {
  return (xa_be_x64_pp_hbm_trap_sym_p(al_nth(int64_t{1}, ins)) &&
    al_is_pair(r1) &&
    (((al_head(al_head(r1)) == int64_t{75}) &&
        (al_is_null(al_tail(r1)) || (al_head(al_head(al_tail(r1))) == int64_t{0}))) ||
      ((al_head(al_head(r1)) == int64_t{9}) &&
        xa_be_x64_pp_hbm_trap_sym_p(al_nth(int64_t{1}, al_head(r1))) &&
        al_is_pair(al_tail(r1)) &&
        (al_head(al_head(al_tail(r1))) == int64_t{75}) &&
        (al_is_null(al_tail(al_tail(r1))) || (al_head(al_nth(int64_t{2}, r1)) == int64_t{0})))));
}

/// Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_skip_epi(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), sexp(int64_t{21}))) {
    return al_tail(xs);
  } else {
    return xa_be_x64_pp_hbm_skip_epi(al_tail(xs));
  }
}

/// Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`.
// local
[[nodiscard]] bool xa_be_x64_pp_hbm_epi_p(auto xs, auto sm, int64_t k) {
  if (al_is_null(xs) || (k > int64_t{8})) {
    return false;
  } else if (al_equal(al_head(xs), sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), sexp(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), sexp(int64_t{21}))) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return ((al_head(ins) == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(sm, al_nth(int64_t{1}, ins)) &&
      (al_nth(int64_t{3}, ins) == al_get(sm, al_nth(int64_t{1}, ins))));
  }())) {
    return xa_be_x64_pp_hbm_epi_p(al_tail(xs), sm, al_fx_add(k, int64_t{1}));
  } else {
    return false;
  }
}

/// Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
/// label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_blk_rev(auto xs, auto lbl_to_bid, auto acc, int64_t k) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_has(lbl_to_bid, al_nth(int64_t{1}, ins))) {
      return al_cons(al_nth(int64_t{1}, ins), acc);
    } else if (op == int64_t{0}) {
      return xa_be_x64_pp_hbm_blk_rev(al_tail(xs), lbl_to_bid, acc, al_fx_sub(k, int64_t{1}));
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{21})) {
      return al_cons(nullptr, al_cons(ins, acc));
    } else {
      return xa_be_x64_pp_hbm_blk_rev(
        al_tail(xs),
        lbl_to_bid,
        al_cons(ins, acc),
        al_fx_sub(k, int64_t{1})
      );
    }
  }
}

// local
[[nodiscard]] int64_t xa_be_x64_pp_hbm_step_rev(auto rev, int64_t live, auto lbl_to_bid, auto live_in_m, int64_t ret_mask) {
  if (al_is_null(rev) || (live < int64_t{0})) {
    return live;
  } else {
    return xa_be_x64_pp_hbm_step_rev(
      al_tail(rev),
      xa_be_x64_lv_step(al_head(rev), live, lbl_to_bid, live_in_m, nullptr, ret_mask),
      lbl_to_bid,
      live_in_m,
      ret_mask
    );
  }
}

/// Exact live-in bitmask at the head of `xs` (returns -1 on bailout).
// local
[[nodiscard]] int64_t xa_be_x64_pp_hbm_live_at(auto xs, auto lbl_to_bid, auto live_in_m, int64_t ret_mask) {
  const auto br = xa_be_x64_pp_hbm_blk_rev(xs, lbl_to_bid, nullptr, int64_t{256});
  if (al_is_null(br)) {
    return int64_t{-1};
  } else {
    const auto nlbl = al_head(br);
    const auto rev = al_tail(br);
    const auto seed = al_if(al_is_null(nlbl), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_lv_tgt_in(nlbl, lbl_to_bid, live_in_m); });
    if (seed < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xa_be_x64_pp_hbm_step_rev(rev, seed, lbl_to_bid, live_in_m, ret_mask);
    }
  }
}

// local
[[nodiscard]] bool xa_be_x64_pp_hbm_reg_dead_p(int64_t r, auto xs, auto lbl_to_bid, auto live_in_m, int64_t ret_mask) {
  const auto lv = xa_be_x64_pp_hbm_live_at(xs, lbl_to_bid, live_in_m, ret_mask);
  return ((lv >= int64_t{0}) && ((lv & al_shl(int64_t{1}, r)) == int64_t{0}));
}

// local
[[nodiscard]] int64_t xa_be_x64_pp_hbm_cread_p(auto ins, auto r1, int64_t r, auto lbl_to_bid, auto live_in_m, int64_t ret_mask) {
  const auto op = al_head(ins);
  if ((op == int64_t{1}) && (al_nth(int64_t{2}, ins) == r) && (!(al_nth(int64_t{1}, ins) == r))) {
    return int64_t{0};
  } else if ((op == int64_t{145}) &&
    (al_nth(int64_t{1}, ins) == int64_t{32}) &&
    (al_nth(int64_t{3}, ins) == r) &&
    (!(al_nth(int64_t{2}, ins) == r))) {
    return int64_t{0};
  } else if ((op == int64_t{136}) &&
    (al_nth(int64_t{3}, ins) == r) &&
    (!(al_nth(int64_t{1}, ins) == r)) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{11})) &&
    xa_be_x64_pp_hbm_reg_dead_p(int64_t{11}, r1, lbl_to_bid, live_in_m, ret_mask)) {
    return int64_t{1};
  } else if ((op == int64_t{43}) &&
    (al_nth(int64_t{3}, ins) == r) &&
    (!(al_nth(int64_t{1}, ins) == r)) &&
    (!(al_nth(int64_t{2}, ins) == r)) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{11})) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{11})) &&
    xa_be_x64_pp_hbm_reg_dead_p(int64_t{11}, r1, lbl_to_bid, live_in_m, ret_mask)) {
    return int64_t{1};
  } else {
    return int64_t{-1};
  }
}

/// Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely.
// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_chk_cm(auto rs, auto ins, auto r1, int64_t gm, auto cm, auto lbl_to_bid, auto live_in_m, int64_t ret_mask, int64_t bcm, int64_t rc) {
  if (al_is_null(rs)) {
    return al_cons(bcm, rc);
  } else {
    const auto r = al_head(rs);
    if ((!(al_has(cm, r))) || ((gm & al_shl(int64_t{1}, r)) == int64_t{0})) {
      return xa_be_x64_pp_hbm_chk_cm(
        al_tail(rs),
        ins,
        r1,
        gm,
        cm,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        bcm,
        rc
      );
    } else {
      const auto ccost = xa_be_x64_pp_hbm_cread_p(ins, r1, r, lbl_to_bid, live_in_m, ret_mask);
      return xa_be_x64_pp_hbm_chk_cm(
        al_tail(rs),
        ins,
        r1,
        gm,
        cm,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_if((ccost < int64_t{0}), [&]() { return (bcm | al_shl(int64_t{1}, r)); }, [&]() { return bcm; }),
        al_if((ccost > int64_t{0}), [&]() { return al_fx_add(rc, ccost); }, [&]() { return rc; })
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_scan(auto xs, auto sm, auto cm, auto lbl_to_bid, auto live_in_m, int64_t ret_mask, int64_t um, int64_t bcm, int64_t rc, auto km) {
  if (al_is_null(xs)) {
    return al_list(um, km, bcm, rc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{59}) || (op == int64_t{60}) || (op == int64_t{53}) || (op == int64_t{180})) {
      return nullptr;
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{1}, ins) == int64_t{0}) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{0})) &&
      xa_be_x64_pp_hbm_epi_p(r1, sm, int64_t{0})) {
      const auto smask = al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      return xa_be_x64_pp_hbm_scan(
        xa_be_x64_pp_hbm_skip_epi(r1),
        sm,
        cm,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        (um | smask),
        (bcm | smask),
        rc,
        km
      );
    } else if ((op == int64_t{8}) ||
      ((op == int64_t{7}) && (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))))) ||
      (((op == int64_t{5}) || (op == int64_t{6})) &&
        (!(al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins))))) &&
        (!(xa_be_x64_pp_hbm_trap_sym_p(al_nth(int64_t{2}, ins))))) ||
      (((op == int64_t{71}) || (op == int64_t{150})) &&
        al_is_int(al_nth(int64_t{1}, ins)) &&
        ((al_nth(int64_t{1}, ins) == int64_t{208}) ||
          (al_nth(int64_t{1}, ins) == int64_t{70016}) ||
          (al_nth(int64_t{1}, ins) == int64_t{70024}))) ||
      ((op == int64_t{9}) && (!(xa_be_x64_pp_hbm_trap_tail_p(ins, r1))))) {
      const auto rm = (int64_t{1991} | al_if((op == int64_t{71}), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{2}, ins)); }, [&]() { return int64_t{0}; }));
      return xa_be_x64_pp_hbm_scan(
        r1,
        sm,
        cm,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        (um | rm),
        (bcm | rm),
        rc,
        km
      );
    } else if (op == int64_t{21}) {
      return xa_be_x64_pp_hbm_scan(
        r1,
        sm,
        cm,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        (um | int64_t{1}),
        (bcm | int64_t{1}),
        rc,
        km
      );
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{9}) ||
      (op == int64_t{51}) ||
      (op == int64_t{75}) ||
      (op == int64_t{191}) ||
      (op == int64_t{267}) ||
      ((op == int64_t{19}) && (al_nth(int64_t{1}, ins) == int64_t{5}))) {
      return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km);
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(sm, al_nth(int64_t{1}, ins)) &&
      (al_nth(int64_t{3}, ins) == al_get(sm, al_nth(int64_t{1}, ins))) &&
      xa_be_x64_pp_hbm_epi_p(xs, sm, int64_t{0})) {
      return xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km);
    } else {
      const auto gm = xa_be_x64_ccw_ins_gpr_mask(ins);
      if (gm < int64_t{0}) {
        return nullptr;
      } else {
        const auto um1 = (um | gm);
        const auto cr = xa_be_x64_pp_hbm_chk_cm(
          sexp(
            int64_t{3},
            int64_t{14},
            int64_t{15},
            int64_t{12},
            int64_t{13},
            int64_t{0},
            int64_t{1},
            int64_t{2},
            int64_t{8},
            int64_t{9},
            int64_t{10}
          ),
          ins,
          r1,
          gm,
          cm,
          lbl_to_bid,
          live_in_m,
          ret_mask,
          bcm,
          rc
        );
        const auto km1 = [&]() -> AlVal {
          if ((op == int64_t{4}) &&
            al_is_int(al_nth(int64_t{2}, ins)) &&
            (!(al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, ins))))) &&
            al_is_pair(r1) &&
            (al_head(al_head(r1)) == int64_t{263}) &&
            (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
            (!(al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins))) &&
            xa_be_x64_pp_hbm_reg_dead_p(
              al_nth(int64_t{1}, ins),
              al_tail(r1),
              lbl_to_bid,
              live_in_m,
              ret_mask
            )) {
            const auto k = al_nth(int64_t{2}, ins);
            return al_put(km, k, al_fx_add(al_if(al_has(km, k), [&]() { return al_get(km, k); }, [&]() { return int64_t{0}; }), int64_t{1}));
          } else {
            return km;
          }
        }();
        return xa_be_x64_pp_hbm_scan(
          r1,
          sm,
          cm,
          lbl_to_bid,
          live_in_m,
          ret_mask,
          um1,
          al_head(cr),
          al_tail(cr),
          km1
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_best_k(auto ks, auto km, auto best_k, int64_t best_c) {
  if (al_is_null(ks)) {
    if (best_c >= int64_t{3}) {
      return al_cons(best_k, best_c);
    } else {
      return nullptr;
    }
  } else {
    const auto k = al_head(ks);
    const auto c = al_get(km, k);
    if (c > best_c) {
      return xa_be_x64_pp_hbm_best_k(al_tail(ks), km, k, c);
    } else {
      return xa_be_x64_pp_hbm_best_k(al_tail(ks), km, best_k, best_c);
    }
  }
}

// local
[[nodiscard]] int64_t xa_be_x64_pp_hbm_pick_reg(auto cands, auto sm, int64_t um) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else if (al_has(sm, al_head(cands)) && ((um & al_shl(int64_t{1}, al_head(cands))) == int64_t{0})) {
    return al_head(cands);
  } else {
    return xa_be_x64_pp_hbm_pick_reg(al_tail(cands), sm, um);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_rw(auto xs, int64_t kreg, auto kv, auto cval, auto lbl_to_bid, auto live_in_m, int64_t ret_mask, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((!al_is_null(cval)) &&
      (op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == kreg) &&
      (!(al_nth(int64_t{1}, ins) == kreg))) {
      return xa_be_x64_pp_hbm_rw(
        r1,
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(al_list(int64_t{4}, al_nth(int64_t{1}, ins), cval), acc)
      );
    } else if ((!al_is_null(cval)) &&
      (op == int64_t{145}) &&
      (al_nth(int64_t{1}, ins) == int64_t{32}) &&
      (al_nth(int64_t{3}, ins) == kreg) &&
      (!(al_nth(int64_t{2}, ins) == kreg))) {
      return xa_be_x64_pp_hbm_rw(
        r1,
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(al_list(int64_t{4}, al_nth(int64_t{2}, ins), cval), acc)
      );
    } else if ((!al_is_null(cval)) && (op == int64_t{136}) && (al_nth(int64_t{3}, ins) == kreg)) {
      return xa_be_x64_pp_hbm_rw(
        r1,
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(al_list(int64_t{136}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{11}), al_cons(al_list(int64_t{4}, int64_t{11}, cval), acc))
      );
    } else if ((!al_is_null(cval)) && (op == int64_t{43}) && (al_nth(int64_t{3}, ins) == kreg)) {
      const auto st43 = [&]() -> AlVal {
        if (xa_list_len(ins) == int64_t{5}) {
          return al_list(
            int64_t{43},
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            int64_t{11},
            al_nth(int64_t{4}, ins)
          );
        } else {
          return al_list(int64_t{43}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), int64_t{11});
        }
      }();
      return xa_be_x64_pp_hbm_rw(
        r1,
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(st43, al_cons(al_list(int64_t{4}, int64_t{11}, cval), acc))
      );
    } else if ((op == int64_t{4}) &&
      al_equal(al_nth(int64_t{2}, ins), kv) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{263}) &&
      (al_nth(int64_t{1}, al_head(r1)) == al_nth(int64_t{1}, ins)) &&
      (!(al_nth(int64_t{2}, al_head(r1)) == al_nth(int64_t{1}, ins))) &&
      xa_be_x64_pp_hbm_reg_dead_p(
        al_nth(int64_t{1}, ins),
        al_tail(r1),
        lbl_to_bid,
        live_in_m,
        ret_mask
      )) {
      return xa_be_x64_pp_hbm_rw(
        al_tail(r1),
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(al_list(int64_t{263}, kreg, al_nth(int64_t{2}, al_head(r1))), acc)
      );
    } else {
      return xa_be_x64_pp_hbm_rw(
        r1,
        kreg,
        kv,
        cval,
        lbl_to_bid,
        live_in_m,
        ret_mask,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_hbm_replace_init(auto pfx, int64_t kreg, auto kv, auto cval) {
  if ((!al_is_null(cval)) &&
    al_is_pair(pfx) &&
    al_equal(al_head(pfx), al_list(int64_t{4}, kreg, cval))) {
    return al_cons(al_list(int64_t{4}, kreg, kv), al_tail(pfx));
  } else {
    return al_cons(al_list(int64_t{4}, kreg, kv), pfx);
  }
}

// local
[[nodiscard]] bool xa_be_x64_pp_hbm_has_bt_p(auto xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_head(al_head(xs)) == int64_t{263}) {
    return true;
  } else {
    return xa_be_x64_pp_hbm_has_bt_p(al_tail(xs));
  }
}

/// Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
/// `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
// local
[[nodiscard]] bool xa_be_x64_crf_nhr_fatal_trap_p(std::string tgt) {
  return (al_equal(tgt, "rt_prim_oob") ||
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
    al_equal(tgt, "rt_err_arity") ||
    al_equal(tgt, "rt_err_notfn") ||
    al_equal(tgt, "rt_err_type") ||
    al_equal(tgt, "rt_err_type_val") ||
    al_equal(tgt, "rt_err_i64raw_ovf") ||
    al_equal(tgt, "rt_err_not_map") ||
    al_equal(tgt, "rt_err_not_slice") ||
    al_equal(tgt, "rt_err_i32_rng") ||
    al_equal(tgt, "rt_err_u8_rng") ||
    al_equal(tgt, "rt_err_depth") ||
    al_equal(tgt, "rt_err_str_big") ||
    al_equal(tgt, "rt_err_str_big_val") ||
    al_equal(tgt, "rt_err_i64_val") ||
    al_equal(tgt, "rt_err_expects") ||
    al_equal(tgt, "rt_err_arity_clo") ||
    al_equal(tgt, "rt_err_len_type") ||
    al_equal(tgt, "rt_err_vsz") ||
    al_equal(tgt, "rt_err_not_f64") ||
    al_equal(tgt, "rt_err_not_i64v") ||
    al_equal(tgt, "rt_err_not_f64v") ||
    al_equal(tgt, "rt_err_not_f32v") ||
    al_equal(tgt, "rt_err_not_i32v") ||
    al_equal(tgt, "rt_err_not_u8v") ||
    al_equal(tgt, "rt_err_f32add_len") ||
    al_equal(tgt, "rt_err_i32add_len") ||
    al_equal(tgt, "rt_err_nul") ||
    al_equal(tgt, "rt_err_io") ||
    al_equal(tgt, "rt_err_f64_int") ||
    al_equal(tgt, "rt_err_arena_depth") ||
    al_equal(tgt, "rt_err_catch_depth"));
}

/// True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
/// and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
// local
[[nodiscard]] bool xa_be_x64_crf_self_nogc_scan(auto xs, std::string fn_lbl) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{53}) ||
      (op == int64_t{54}) ||
      (op == int64_t{55}) ||
      (op == int64_t{243}) ||
      (op == int64_t{244}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60}) ||
      (op == int64_t{177}) ||
      (op == int64_t{178})) {
      return false;
    } else if (((op == int64_t{71}) || (op == int64_t{150})) &&
      al_is_int(al_nth(int64_t{1}, ins)) &&
      ((al_nth(int64_t{1}, ins) == int64_t{208}) ||
        (al_nth(int64_t{1}, ins) == int64_t{70016}) ||
        (al_nth(int64_t{1}, ins) == int64_t{70024}))) {
      return false;
    } else if (op == int64_t{9}) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_is_str(tgt) && (al_equal(tgt, fn_lbl) || xa_be_x64_crf_nhr_fatal_trap_p(tgt))) {
        return xa_be_x64_crf_self_nogc_scan(al_tail(xs), fn_lbl);
      } else {
        return false;
      }
    } else {
      return xa_be_x64_crf_self_nogc_scan(al_tail(xs), fn_lbl);
    }
  }
}

/// Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
/// reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
/// before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
// local
[[nodiscard]] bool xa_be_x64_crf_exits_wl(auto xs, auto wl, auto seen, auto tails, auto saves, bool want_epi, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return false;
  } else if (al_is_null(xs)) {
    if (al_is_null(wl)) {
      return true;
    } else {
      return xa_be_x64_crf_exits_wl(
        al_head(wl),
        al_tail(wl),
        seen,
        tails,
        saves,
        want_epi,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_equal(ins, sexp(int64_t{18}, int64_t{5}))) {
      if (want_epi) {
        return false;
      } else if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_crf_exits_wl(
          al_head(wl),
          al_tail(wl),
          seen,
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((!want_epi) && (op == int64_t{9})) {
      return false;
    } else if (al_truthy([&]() -> AlVal {
      const auto em = xa_be_x64_crf_match_epi(xs, saves);
      return (!al_is_null(em));
    }())) {
      if (!want_epi) {
        return false;
      } else if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_crf_exits_wl(
          al_head(wl),
          al_tail(wl),
          seen,
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (op == int64_t{21}) {
      if (want_epi) {
        return false;
      } else if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_crf_exits_wl(
          al_head(wl),
          al_tail(wl),
          seen,
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (((op == int64_t{7}) || (op == int64_t{8})) && al_has(tails, al_nth(int64_t{1}, ins))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_crf_exits_wl(
            al_head(wl),
            al_tail(wl),
            seen,
            tails,
            saves,
            want_epi,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return xa_be_x64_crf_exits_wl(
          al_get(tails, lbl),
          wl,
          al_put(seen, lbl, true),
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{75})) {
      if (al_is_null(wl)) {
        return true;
      } else {
        return xa_be_x64_crf_exits_wl(
          al_head(wl),
          al_tail(wl),
          seen,
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(tails, al_nth(int64_t{2}, ins))) {
      const auto lbl = al_nth(int64_t{2}, ins);
      if (al_has(seen, lbl)) {
        return xa_be_x64_crf_exits_wl(
          al_tail(xs),
          wl,
          seen,
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return xa_be_x64_crf_exits_wl(
          al_tail(xs),
          al_cons(al_get(tails, lbl), wl),
          al_put(seen, lbl, true),
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else if (op == int64_t{0}) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        if (al_is_null(wl)) {
          return true;
        } else {
          return xa_be_x64_crf_exits_wl(
            al_head(wl),
            al_tail(wl),
            seen,
            tails,
            saves,
            want_epi,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      } else {
        return xa_be_x64_crf_exits_wl(
          al_tail(xs),
          wl,
          al_put(seen, lbl, true),
          tails,
          saves,
          want_epi,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    } else {
      return xa_be_x64_crf_exits_wl(
        al_tail(xs),
        wl,
        seen,
        tails,
        saves,
        want_epi,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_crf_after_pro(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), sexp(int64_t{18}, int64_t{5}))) {
    const auto pm = xa_be_x64_crf_match_pro(xs);
    if (al_is_null(pm)) {
      return nullptr;
    } else {
      return al_tail(pm);
    }
  } else {
    return xa_be_x64_crf_after_pro(al_tail(xs));
  }
}

/// True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13).
[[nodiscard]] bool xa_be_x64_crf_self_nogc_ok_p(auto ir, auto saves, int64_t used_cs, auto has_trap_jmp) {
  return ((!al_truthy(has_trap_jmp)) &&
    ((used_cs & int64_t{12288}) == int64_t{0}) &&
    (!al_truthy(xa_be_x64_crf_has_heap_p(saves))) &&
    al_is_pair(ir) &&
    (al_head(al_head(ir)) == int64_t{0}) &&
    al_is_str(al_nth(int64_t{1}, al_head(ir))) &&
    xa_be_x64_crf_self_nogc_scan(ir, al_nth(int64_t{1}, al_head(ir))) &&
    al_truthy([&]() -> AlVal {
      const auto after = xa_be_x64_crf_after_pro(ir);
      const auto tails = xa_be_x64_pp_lbl_tails(ir, AlMap{});
      return ((!al_is_null(after)) &&
        xa_be_x64_crf_exits_wl(ir, nullptr, AlMap{}, tails, saves, false, int64_t{2048}) &&
        xa_be_x64_crf_exits_wl(after, nullptr, AlMap{}, tails, saves, true, int64_t{2048}));
    }()));
}

/// Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`).
[[nodiscard]] AlVal xa_be_x64_pp_hoist_bt_mask_ex(auto ir, auto no_mv_ret_p, auto reloc_ok_p) {
  const auto ir0 = xa_be_x64_pp_inv_br_rw(ir, nullptr);
  const auto hbm = [&]() -> AlVal {
    if (!xa_be_x64_pp_hbm_has_bt_p(ir0)) {
      return al_cons(ir0, nullptr);
    } else {
      const auto ref_m = xa_be_x64_collect_ref_lbls(ir0, AlMap{});
      const auto pro = xa_be_x64_pp_hbm_pro(ir0, int64_t{0}, ref_m, nullptr, AlMap{}, AlMap{}, int64_t{0});
      if (al_is_null(pro)) {
        return al_cons(ir0, nullptr);
      } else {
        const auto pfx = al_nth(int64_t{0}, pro);
        const auto sm = al_nth(int64_t{1}, pro);
        const auto rest = al_nth(int64_t{2}, pro);
        const auto cm = al_nth(int64_t{3}, pro);
        const auto pw_m = al_nth(int64_t{4}, pro);
        const auto sp = xa_be_x64_lv_split(
          ir0,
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
        const auto ret_blk = [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{2}, sp))) {
            return int64_t{263};
          } else if (al_eq(no_mv_ret_p, al_sym("sr1"))) {
            return int64_t{0};
          } else {
            return int64_t{4};
          }
        }();
        const auto blks = al_if(al_is_null(blks_raw), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, nullptr, ret_mask, nullptr); });
        const auto live_in_m = al_if(al_is_null(blks), [&]() { return nullptr; }, [&]() { return xa_be_x64_lv_solve(blks, al_len(blks)); });
        if (al_is_null(live_in_m)) {
          return al_cons(ir0, nullptr);
        } else {
          const auto sc = xa_be_x64_pp_hbm_scan(
            rest,
            sm,
            cm,
            lbl_to_bid,
            live_in_m,
            ret_mask,
            (pw_m | ret_blk),
            ret_blk,
            int64_t{0},
            AlMap{}
          );
          if (al_is_null(sc) || (al_len(al_nth(int64_t{1}, sc)) == int64_t{0})) {
            return al_cons(ir0, al_list(lbl_to_bid, live_in_m, ret_mask, int64_t{-1}));
          } else {
            const auto bk = xa_be_x64_pp_hbm_best_k(
              al_map_keys(al_nth(int64_t{1}, sc)),
              al_nth(int64_t{1}, sc),
              nullptr,
              int64_t{0}
            );
            const auto kv = al_if(al_is_null(bk), [&]() { return nullptr; }, [&]() { return al_head(bk); });
            const auto bc = al_if(al_is_null(bk), [&]() { return int64_t{0}; }, [&]() { return al_tail(bk); });
            const auto fr = [&]() -> AlVal {
              if (al_is_null(kv)) {
                return int64_t{-1};
              } else {
                return xa_be_x64_pp_hbm_pick_reg(
                  sexp(int64_t{14}, int64_t{15}, int64_t{3}, int64_t{12}, int64_t{13}),
                  sm,
                  al_nth(int64_t{0}, sc)
                );
              }
            }();
            const auto cr = [&]() -> AlVal {
              if ((fr < int64_t{0}) &&
                (!al_is_null(kv)) &&
                (bc >= int64_t{5}) &&
                (al_fx_mul(int64_t{2}, bc) > al_nth(int64_t{3}, sc))) {
                return xa_be_x64_pp_hbm_pick_reg(
                  sexp(
                    int64_t{3},
                    int64_t{14},
                    int64_t{15},
                    int64_t{12},
                    int64_t{13},
                    int64_t{0},
                    int64_t{1},
                    int64_t{2},
                    int64_t{8},
                    int64_t{9},
                    int64_t{10}
                  ),
                  cm,
                  al_nth(int64_t{2}, sc)
                );
              } else {
                return int64_t{-1};
              }
            }();
            const auto kreg = al_if((fr >= int64_t{0}), [&]() { return fr; }, [&]() { return cr; });
            const auto cval = al_if(((fr < int64_t{0}) && (cr >= int64_t{0})), [&]() { return al_get(cm, cr); }, [&]() { return nullptr; });
            if (kreg < int64_t{0}) {
              return al_cons(ir0, al_list(lbl_to_bid, live_in_m, ret_mask, int64_t{-1}));
            } else {
              return al_cons(xa_rev_prepend(
                xa_be_x64_pp_hbm_replace_init(pfx, kreg, kv, cval),
                xa_be_x64_pp_hbm_rw(rest, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, nullptr)
              ), al_list(lbl_to_bid, live_in_m, ret_mask, kreg));
            }
          }
        }
      }
    }
  }();
  const auto ir_dm0 = xa_be_x64_pp_demote_movsxd_rx32_ex(al_head(hbm), no_mv_ret_p, al_tail(hbm));
  const auto sld_r = al_if(al_eq(reloc_ok_p, al_sym("o2")), [&]() { return xa_be_x64_pp_sink_ld32_cmp_ex(ir_dm0, no_mv_ret_p, al_tail(hbm)); }, [&]() { return al_cons(ir_dm0, al_tail(hbm)); });
  const auto ir_sld = al_head(sld_r);
  const auto ir_lc = [&]() -> AlVal {
    if (al_eq(reloc_ok_p, al_sym("o2"))) {
      return xa_be_x64_pp_lc_stlf(
        ir_sld,
        no_mv_ret_p,
        al_if(al_eq(ir_sld, ir_dm0), [&]() { return al_tail(sld_r); }, [&]() { return nullptr; })
      );
    } else {
      return ir_sld;
    }
  }();
  const auto ir_dm1 = [&]() -> AlVal {
    if (al_truthy(reloc_ok_p)) {
      return xa_be_x64_pp_cmov_stlf_fwd(
        ir_lc,
        no_mv_ret_p,
        al_if((al_eq(ir_lc, ir_sld) && al_eq(ir_sld, ir_dm0)), [&]() { return al_tail(hbm); }, [&]() { return nullptr; })
      );
    } else {
      return ir_lc;
    }
  }();
  const auto ir_dm = xa_be_x64_pp_thread_cmp_jmp(ir_dm1);
  const auto ir_rb = al_if(al_truthy(reloc_ok_p), [&]() { return xa_be_x64_pp_reloc_bridge(ir_dm); }, [&]() { return ir_dm; });
  return xa_be_x64_pp_align_back_loops_ex(ir_rb, al_eq(reloc_ok_p, al_sym("o2")));
}

[[nodiscard]] AlVal xa_be_x64_pp_hoist_bt_mask(auto ir, auto no_mv_ret_p) {
  return xa_be_x64_pp_hoist_bt_mask_ex(ir, no_mv_ret_p, nullptr);
}

[[nodiscard]] AlVal xa_be_x64_pp_dm120_lbl_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_pp_dm120_lbl_map(
      al_tail(xs),
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{0}) &&
          al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
          return al_put(m, al_nth(int64_t{1}, ins), al_tail(xs));
        } else {
          return m;
        }
      }()
    );
  }
}

/// True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
/// immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
// local
[[nodiscard]] bool xa_be_x64_pp_dm120_dead_p(int64_t d, auto xs, auto lt_m, auto no_mv_ret_p) {
  return (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, xs, lt_m, no_mv_ret_p, int64_t{96})) ||
    ((d == int64_t{0}) &&
      al_is_pair(xs) &&
      al_truthy([&]() -> AlVal {
        const auto i0 = al_head(xs);
        const auto o0 = al_head(i0);
        const auto c_ins = [&]() -> AlVal {
          if (o0 == int64_t{9}) {
            return i0;
          } else if ((o0 == int64_t{1}) &&
            (!(al_nth(int64_t{2}, i0) == int64_t{0})) &&
            al_is_pair(al_tail(xs)) &&
            (al_head(al_head(al_tail(xs))) == int64_t{9})) {
            return al_head(al_tail(xs));
          } else {
            return nullptr;
          }
        }();
        return ((!al_is_null(c_ins)) &&
          al_is_str(al_nth(int64_t{1}, c_ins)) &&
          (al_len(al_nth(int64_t{1}, c_ins)) >= int64_t{4}) &&
          al_string_eq_at(al_nth(int64_t{1}, c_ins), int64_t{0}, "xfn_"));
      }())));
}

/// True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
/// of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
// local
[[nodiscard]] bool xa_be_x64_pp_dm120_low32_win_p(int64_t d, auto xs, int64_t k, auto lt_m, auto no_mv_ret_p, auto seen) {
  if (al_truthy(seen) && xa_be_x64_pp_dm120_dead_p(d, xs, lt_m, no_mv_ret_p)) {
    return true;
  } else if (al_is_null(xs) || (k <= int64_t{0})) {
    return false;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{43}) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d))) {
      return xa_be_x64_pp_dm120_low32_win_p(
        d,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        lt_m,
        no_mv_ret_p,
        al_or(seen, [&]() -> AlVal { return (al_nth(int64_t{3}, ins) == d); })
      );
    } else if ((op == int64_t{136}) && (!(al_nth(int64_t{1}, ins) == d))) {
      return xa_be_x64_pp_dm120_low32_win_p(
        d,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        lt_m,
        no_mv_ret_p,
        al_or(seen, [&]() -> AlVal { return (al_nth(int64_t{3}, ins) == d); })
      );
    } else if (((op == int64_t{120}) || (op == int64_t{42})) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d))) {
      return xa_be_x64_pp_dm120_low32_win_p(
        d,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        lt_m,
        no_mv_ret_p,
        seen
      );
    } else if ((op == int64_t{135}) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d))) {
      return xa_be_x64_pp_dm120_low32_win_p(
        d,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        lt_m,
        no_mv_ret_p,
        seen
      );
    } else {
      return false;
    }
  }
}

/// True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
/// across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
/// Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
// local
[[nodiscard]] bool xa_be_x64_pp_dm120_or0_p(int64_t d, auto xs, int64_t k, auto lt_m, auto no_mv_ret_p, bool or_done) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return false;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (or_done &&
      ((op == int64_t{5}) || (op == int64_t{6})) &&
      (al_equal(al_nth(int64_t{1}, ins), "e") || al_equal(al_nth(int64_t{1}, ins), "ne"))) {
      const auto tl = al_get(lt_m, al_nth(int64_t{2}, ins));
      return ((!al_is_null(tl)) &&
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, al_cons(ins, r1), lt_m, no_mv_ret_p, int64_t{96})) &&
        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r1, lt_m, int64_t{16})) &&
        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16})));
    } else if (or_done &&
      (op == int64_t{28}) &&
      (al_nth(int64_t{1}, ins) == d) &&
      (al_nth(int64_t{2}, ins) == d)) {
      return xa_be_x64_pp_dm120_or0_p(d, r1, al_fx_sub(k, int64_t{1}), lt_m, no_mv_ret_p, true);
    } else if ((op == int64_t{25}) &&
      ((al_nth(int64_t{1}, ins) == d) || (al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
      const auto dst = al_nth(int64_t{1}, ins);
      return (((dst == d) || al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r1, lt_m, no_mv_ret_p, int64_t{96}))) &&
        xa_be_x64_pp_dm120_or0_p(dst, r1, al_fx_sub(k, int64_t{1}), lt_m, no_mv_ret_p, true));
    } else if (((op == int64_t{120}) || (op == int64_t{42})) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d)) &&
      (!(al_nth(int64_t{3}, ins) == d))) {
      return xa_be_x64_pp_dm120_or0_p(d, r1, al_fx_sub(k, int64_t{1}), lt_m, no_mv_ret_p, or_done);
    } else if (((op == int64_t{135}) || (op == int64_t{261})) &&
      (!(al_nth(int64_t{1}, ins) == d)) &&
      (!(al_nth(int64_t{2}, ins) == d))) {
      return xa_be_x64_pp_dm120_or0_p(d, r1, al_fx_sub(k, int64_t{1}), lt_m, no_mv_ret_p, or_done);
    } else {
      return false;
    }
  }
}

/// Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
/// with flags dead and `d` dead (or low-32-store-only) on both exits.
// local
[[nodiscard]] bool xa_be_x64_pp_dm120_c_p(int64_t d, auto xs, auto lt_m, auto no_mv_ret_p) {
  if ((!al_is_pair(xs)) || (!al_is_pair(al_tail(xs)))) {
    return false;
  } else {
    const auto i1 = al_head(xs);
    const auto i2 = al_head(al_tail(xs));
    const auto r2 = al_tail(al_tail(xs));
    const auto o1 = al_head(i1);
    const auto o2 = al_head(i2);
    return ((o2 == int64_t{5}) &&
      (al_equal(al_nth(int64_t{1}, i2), "e") || al_equal(al_nth(int64_t{1}, i2), "ne")) &&
      (((o1 == int64_t{28}) && (al_nth(int64_t{1}, i1) == d) && (al_nth(int64_t{2}, i1) == d)) ||
        ((o1 == int64_t{10}) &&
          (al_nth(int64_t{1}, i1) == d) &&
          al_is_int(al_nth(int64_t{2}, i1)) &&
          (!(al_is_f64(al_nth(int64_t{2}, i1)))) &&
          (al_nth(int64_t{2}, i1) >= int64_t{0}) &&
          (al_nth(int64_t{2}, i1) <= int64_t{2147483647}))) &&
      al_truthy([&]() -> AlVal {
        const auto tl = al_get(lt_m, al_nth(int64_t{2}, i2));
        return al_and(
          (!al_is_null(tl)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, int64_t{16}),
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16}),
                  [&]() -> AlVal {
                    return al_or(
                      xa_be_x64_pp_r2_dead_sr_p(d, al_cons(i2, r2), lt_m, no_mv_ret_p, int64_t{96}),
                      [&]() -> AlVal {
                        return al_and(
                          xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, int64_t{96}),
                          [&]() -> AlVal {
                            return xa_be_x64_pp_dm120_low32_win_p(d, r2, int64_t{2}, lt_m, no_mv_ret_p, nullptr);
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
      }()));
  }
}

/// Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
/// before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
// local
[[nodiscard]] bool xa_be_x64_pp_dm120_ext_p(int64_t d, auto r1, auto lt_m, auto no_mv_ret_p) {
  const auto i1 = al_head(r1);
  const auto i2 = al_head(al_tail(r1));
  const auto r2 = al_tail(al_tail(r1));
  const auto o1 = al_head(i1);
  const auto o2 = al_head(i2);
  return (((o2 == int64_t{5}) &&
      ((((o1 == int64_t{22}) || (o1 == int64_t{28})) &&
          (!(al_nth(int64_t{1}, i1) == d)) &&
          (!(al_nth(int64_t{2}, i1) == d))) ||
        ((o1 == int64_t{10}) && (!(al_nth(int64_t{1}, i1) == d)))) &&
      al_truthy([&]() -> AlVal {
        const auto tl0 = al_get(lt_m, al_nth(int64_t{2}, i2));
        return al_and(
          (!al_is_null(tl0)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_pp_r2_dead_sr_p(d, tl0, lt_m, no_mv_ret_p, int64_t{96}),
              [&]() -> AlVal {
                return xa_be_x64_pp_dm120_c_p(d, r2, lt_m, no_mv_ret_p);
              }
            );
          }
        );
      }())) ||
    al_truthy([&]() -> AlVal {
      const auto nx = al_if((o1 == int64_t{0}), [&]() { return i2; }, [&]() { return i1; });
      const auto rn = al_if((o1 == int64_t{0}), [&]() { return r2; }, [&]() { return al_tail(r1); });
      return al_and(
        (al_head(nx) == int64_t{145}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{1}, nx) == int64_t{32}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{3}, nx) == d),
                [&]() -> AlVal {
                  return al_or(
                    (al_nth(int64_t{2}, nx) == d),
                    [&]() -> AlVal {
                      return xa_be_x64_pp_r2_dead_sr_p(d, rn, lt_m, no_mv_ret_p, int64_t{96});
                    }
                  );
                }
              );
            }
          );
        }
      );
    }()));
}

// local
[[nodiscard]] bool xa_be_x64_pp_dm120_ok_p(int64_t d, auto r1, auto lt_m, auto no_mv_ret_p) {
  if ((d == int64_t{4}) || (d == int64_t{5}) || (!al_is_pair(r1)) || (!al_is_pair(al_tail(r1)))) {
    return false;
  } else {
    const auto i1 = al_head(r1);
    const auto i2 = al_head(al_tail(r1));
    const auto r2 = al_tail(al_tail(r1));
    const auto o1 = al_head(i1);
    const auto o2 = al_head(i2);
    if ((o1 == int64_t{263}) &&
      (al_nth(int64_t{2}, i1) == d) &&
      (!(al_nth(int64_t{1}, i1) == d)) &&
      (o2 == int64_t{5}) &&
      (al_equal(al_nth(int64_t{1}, i2), "b") || al_equal(al_nth(int64_t{1}, i2), "ae"))) {
      const auto tl1 = al_get(lt_m, al_nth(int64_t{2}, i2));
      return ((!al_is_null(tl1)) &&
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, tl1, lt_m, no_mv_ret_p, int64_t{96})) &&
        (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, int64_t{96})) ||
          (al_is_pair(r2) &&
            al_is_pair(al_tail(r2)) &&
            al_truthy([&]() -> AlVal {
              const auto c3 = al_head(r2);
              const auto j3 = al_head(al_tail(r2));
              const auto r3 = al_tail(al_tail(r2));
              const auto tl2 = al_if((al_head(j3) == int64_t{5}), [&]() { return al_get(lt_m, al_nth(int64_t{2}, j3)); }, [&]() { return nullptr; });
              return al_and(
                (al_head(c3) == int64_t{10}),
                [&]() -> AlVal {
                  return al_and(
                    (al_nth(int64_t{1}, c3) == d),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_int(al_nth(int64_t{2}, c3)),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_is_f64(al_nth(int64_t{2}, c3)))),
                            [&]() -> AlVal {
                              return al_and(
                                (al_nth(int64_t{2}, c3) >= int64_t{0}),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_nth(int64_t{2}, c3) <= int64_t{2147483647}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_head(j3) == int64_t{5}),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (al_equal(al_nth(int64_t{1}, j3), "e") || al_equal(al_nth(int64_t{1}, j3), "ne")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!al_is_null(tl2)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_pp_r2_dead_sr_p(d, al_cons(j3, r3), lt_m, no_mv_ret_p, int64_t{96}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, int64_t{16}),
                                                        [&]() -> AlVal {
                                                          return xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, int64_t{16});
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
            }()))));
    } else if (((o1 == int64_t{31}) || (o1 == int64_t{32}) || (o1 == int64_t{33})) &&
      (al_nth(int64_t{1}, i1) == d) &&
      (((o2 == int64_t{43}) &&
          (al_nth(int64_t{3}, i2) == d) &&
          (!(al_nth(int64_t{1}, i2) == d)) &&
          (!(al_nth(int64_t{2}, i2) == d))) ||
        ((o2 == int64_t{136}) && (al_nth(int64_t{3}, i2) == d) && (!(al_nth(int64_t{1}, i2) == d)))) &&
      al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, int64_t{96})) &&
      al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, int64_t{16}))) {
      return true;
    } else if (xa_be_x64_pp_dm120_c_p(d, r1, lt_m, no_mv_ret_p)) {
      return true;
    } else if (xa_be_x64_pp_dm120_ext_p(d, r1, lt_m, no_mv_ret_p)) {
      return true;
    } else if (xa_be_x64_pp_dm120_low32_win_p(d, r1, int64_t{4}, lt_m, no_mv_ret_p, nullptr)) {
      return true;
    } else if (xa_be_x64_pp_dm120_or0_p(d, r1, int64_t{5}, lt_m, no_mv_ret_p, false)) {
      return true;
    } else {
      return false;
    }
  }
}

/// Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
/// whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
/// 32->64 sign-extending STLF replay stall with ZERO extra instructions!
/// R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
///   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
///       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
///   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
/// R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
/// increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
// local
[[nodiscard]] AlVal xa_be_x64_pp_i32_inc_try(auto xs, auto lt_m, auto ref_m, bool has_ind, auto no_mv_ret_p) {
  if (al_is_null(xs) ||
    al_is_null(al_tail(xs)) ||
    al_is_null(al_tail(al_tail(xs))) ||
    al_is_null(al_tail(al_tail(al_tail(xs)))) ||
    al_is_null(al_tail(al_tail(al_tail(al_tail(xs)))))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto i4 = al_nth(int64_t{4}, xs);
    const auto t5 = al_tail(al_tail(al_tail(al_tail(al_tail(xs)))));
    if ((al_head(i0) == int64_t{135}) &&
      al_is_pair(t5) &&
      al_truthy([&]() -> AlVal {
        const auto skip_l = al_and(
          (!has_ind),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(t5)),
              [&]() -> AlVal {
                return al_and(
                  (al_head(al_head(t5)) == int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(t5))),
                      [&]() -> AlVal {
                        return (!(al_has(ref_m, al_nth(int64_t{1}, al_head(t5)))));
                      }
                    );
                  }
                );
              }
            );
          }
        );
        const auto i5 = al_if(al_truthy(skip_l), [&]() { return al_head(al_tail(t5)); }, [&]() { return al_head(t5); });
        const auto rest = al_if(al_truthy(skip_l), [&]() { return al_tail(al_tail(t5)); }, [&]() { return al_tail(t5); });
        const auto d = al_nth(int64_t{1}, i0);
        const auto b = al_nth(int64_t{2}, i0);
        const auto o = al_nth(int64_t{3}, i0);
        return al_and(
          (!(d == int64_t{4})),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{5})),
              [&]() -> AlVal {
                return al_and(
                  (!(d == b)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(i1, al_list(int64_t{145}, int64_t{32}, d, d)),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(i2) == int64_t{11}),
                          [&]() -> AlVal {
                            return al_and(
                              (al_nth(int64_t{1}, i2) == d),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_int(al_nth(int64_t{2}, i2)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_is_f64(al_nth(int64_t{2}, i2)))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_nth(int64_t{2}, i2) >= int64_t{1}),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (al_nth(int64_t{2}, i2) <= int64_t{127}),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_equal(i3, al_list(int64_t{10}, d, int64_t{2147483647})),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (al_head(i4) == int64_t{5}),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_equal(al_nth(int64_t{1}, i4), "g"),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_equal(i5, al_list(int64_t{136}, b, o, d)),
                                                              [&]() -> AlVal {
                                                                return [&]() -> AlVal {
                                                                  const auto tl = al_get(lt_m, al_nth(int64_t{2}, i4));
                                                                  return al_and(
                                                                    (!al_is_null(tl)),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, int64_t{96}),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16}),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_pp_r2_dead_sr_p(d, rest, lt_m, no_mv_ret_p, int64_t{96}),
                                                                                [&]() -> AlVal {
                                                                                  return xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, int64_t{16});
                                                                                }
                                                                              );
                                                                            }
                                                                          );
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }();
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
      }())) {
      const auto skip_l = al_and(
        (!has_ind),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(t5)),
            [&]() -> AlVal {
              return al_and(
                (al_head(al_head(t5)) == int64_t{0}),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(t5))),
                    [&]() -> AlVal {
                      return (!(al_has(ref_m, al_nth(int64_t{1}, al_head(t5)))));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto i5 = al_if(al_truthy(skip_l), [&]() { return al_head(al_tail(t5)); }, [&]() { return al_head(t5); });
      const auto rest = al_if(al_truthy(skip_l), [&]() { return al_tail(al_tail(t5)); }, [&]() { return al_tail(t5); });
      return al_cons(al_list(
        i0,
        al_list(int64_t{266}, al_nth(int64_t{1}, i0), al_nth(int64_t{2}, i2)),
        al_list(int64_t{5}, "o", al_nth(int64_t{2}, i4)),
        i5
      ), rest);
    } else if ((al_head(i0) == int64_t{135}) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_nth(int64_t{1}, i0);
        const auto b = al_nth(int64_t{2}, i0);
        const auto o = al_nth(int64_t{3}, i0);
        return al_and(
          (!(d == int64_t{4})),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{5})),
              [&]() -> AlVal {
                return al_and(
                  (!(d == b)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(i1, al_list(int64_t{10}, d, int64_t{2147483647})),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(i2) == int64_t{5}),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{1}, i2), "e"),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(i3, al_list(int64_t{11}, d, int64_t{1})),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(i4, al_list(int64_t{136}, b, o, d)),
                                      [&]() -> AlVal {
                                        return [&]() -> AlVal {
                                          const auto tl = al_get(lt_m, al_nth(int64_t{2}, i2));
                                          return al_and(
                                            (!al_is_null(tl)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, int64_t{96}),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16}),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_x64_pp_r2_dead_sr_p(d, t5, lt_m, no_mv_ret_p, int64_t{96}),
                                                        [&]() -> AlVal {
                                                          return xa_be_x64_pp_r2_flags_dead_lt_p(t5, lt_m, int64_t{16});
                                                        }
                                                      );
                                                    }
                                                  );
                                                }
                                              );
                                            }
                                          );
                                        }();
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
      }())) {
      return al_cons(al_list(
        i0,
        al_list(int64_t{266}, al_nth(int64_t{1}, i0), int64_t{1}),
        al_list(int64_t{5}, "o", al_nth(int64_t{2}, i2)),
        i4
      ), t5);
    } else {
      return nullptr;
    }
  }
}

/// R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
/// `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
// local
[[nodiscard]] AlVal xa_be_x64_pp_i32_dec_try(auto xs, auto lt_m, auto no_mv_ret_p) {
  if (al_is_null(xs) ||
    al_is_null(al_tail(xs)) ||
    al_is_null(al_tail(al_tail(xs))) ||
    al_is_null(al_tail(al_tail(al_tail(xs)))) ||
    al_is_null(al_tail(al_tail(al_tail(al_tail(xs)))))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto i4 = al_nth(int64_t{4}, xs);
    const auto r5 = al_tail(al_tail(al_tail(al_tail(al_tail(xs)))));
    if ((al_head(i0) == int64_t{120}) &&
      (al_head(i1) == int64_t{14}) &&
      (al_head(i2) == int64_t{10}) &&
      (al_head(i3) == int64_t{5}) &&
      (al_head(i4) == int64_t{43}) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_nth(int64_t{1}, i0);
        const auto b = al_nth(int64_t{2}, i0);
        const auto ix = al_nth(int64_t{3}, i0);
        const auto disp = xa_idx_disp(i0);
        const auto r = al_nth(int64_t{1}, i1);
        return ((!(d == int64_t{4})) &&
          (!(d == int64_t{5})) &&
          (!(r == int64_t{4})) &&
          (!(r == int64_t{5})) &&
          (!(d == b)) &&
          (!(d == ix)) &&
          (!(r == d)) &&
          (!(r == b)) &&
          (!(r == ix)) &&
          (al_nth(int64_t{2}, i1) == d) &&
          al_equal(al_nth(int64_t{3}, i1), int64_t{-1}) &&
          (al_nth(int64_t{1}, i2) == r) &&
          al_equal(al_nth(int64_t{2}, i2), int64_t{-2147483648}) &&
          al_equal(al_nth(int64_t{1}, i3), "l") &&
          (al_nth(int64_t{1}, i4) == b) &&
          (al_nth(int64_t{2}, i4) == ix) &&
          (al_nth(int64_t{3}, i4) == r) &&
          (xa_idx_disp(i4) == disp));
      }())) {
      const auto d = al_nth(int64_t{1}, i0);
      const auto b = al_nth(int64_t{2}, i0);
      const auto ix = al_nth(int64_t{3}, i0);
      const auto disp = xa_idx_disp(i0);
      const auto r = al_nth(int64_t{1}, i1);
      const auto tl = al_get(lt_m, al_nth(int64_t{2}, i3));
      const auto st_d = al_if((xa_list_len(i4) == int64_t{5}), [&]() { return al_list(int64_t{43}, b, ix, d, al_nth(int64_t{4}, i4)); }, [&]() { return al_list(int64_t{43}, b, ix, d); });
      const auto tr_ok = al_and(
        (!al_is_null(tl)),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, int64_t{96}),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, int64_t{96}),
                [&]() -> AlVal {
                  return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16});
                }
              );
            }
          );
        }
      );
      if (!al_truthy(tr_ok)) {
        return nullptr;
      } else {
        if (al_is_pair(r5) &&
          al_is_pair(al_tail(r5)) &&
          al_equal(al_head(r5), al_list(int64_t{10}, d, int64_t{1})) &&
          (al_head(al_head(al_tail(r5))) == int64_t{5}) &&
          (al_equal(al_nth(int64_t{1}, al_head(al_tail(r5))), "e") ||
            al_equal(al_nth(int64_t{1}, al_head(al_tail(r5))), "ne")) &&
          al_truthy([&]() -> AlVal {
            const auto j2 = al_head(al_tail(r5));
            const auto r7 = al_tail(al_tail(r5));
            const auto tl2 = al_get(lt_m, al_nth(int64_t{2}, j2));
            return al_and(
              (!al_is_null(tl2)),
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_pp_r2_dead_sr_p(d, tl2, lt_m, no_mv_ret_p, int64_t{96}),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_pp_r2_dead_sr_p(r, tl2, lt_m, no_mv_ret_p, int64_t{96}),
                      [&]() -> AlVal {
                        return al_and(
                          xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, int64_t{16}),
                          [&]() -> AlVal {
                            return al_and(
                              xa_be_x64_pp_r2_dead_sr_p(d, r7, lt_m, no_mv_ret_p, int64_t{96}),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_be_x64_pp_r2_dead_sr_p(r, r7, lt_m, no_mv_ret_p, int64_t{96}),
                                  [&]() -> AlVal {
                                    return xa_be_x64_pp_r2_flags_dead_lt_p(r7, lt_m, int64_t{16});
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
          }())) {
          return al_cons(al_list(
            al_list(int64_t{42}, d, b, ix, disp),
            al_list(int64_t{266}, d, int64_t{-1}),
            al_list(int64_t{5}, "o", al_nth(int64_t{2}, i3)),
            st_d,
            al_head(al_tail(r5))
          ), al_tail(al_tail(r5)));
        } else if (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r5, lt_m, no_mv_ret_p, int64_t{96})) &&
          al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, r5, lt_m, no_mv_ret_p, int64_t{96})) &&
          al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, int64_t{16}))) {
          return al_cons(al_list(
            al_list(int64_t{42}, d, b, ix, disp),
            al_list(int64_t{266}, d, int64_t{-1}),
            al_list(int64_t{5}, "o", al_nth(int64_t{2}, i3)),
            st_d
          ), r5);
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
/// replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
/// returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
// local
[[nodiscard]] AlVal xa_be_x64_pp_cp_rw_win(int64_t b, int64_t a, auto xs, int64_t k, auto acc, auto chg) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return al_cons(chg, xa_rev_prepend(acc, xs));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == b) &&
      (!(al_nth(int64_t{1}, ins) == a)) &&
      (!(al_nth(int64_t{1}, ins) == b)) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5}))) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(al_list(int64_t{1}, al_nth(int64_t{1}, ins), a), acc),
        true
      );
    } else if ((op == int64_t{10}) && (al_nth(int64_t{1}, ins) == b)) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(al_list(int64_t{10}, a, al_nth(int64_t{2}, ins)), acc),
        true
      );
    } else if ((op == int64_t{22}) && ((al_nth(int64_t{1}, ins) == b) || (al_nth(int64_t{2}, ins) == b))) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(al_list(
          int64_t{22},
          al_if((al_nth(int64_t{1}, ins) == b), [&]() { return a; }, [&]() { return al_nth(int64_t{1}, ins); }),
          al_if((al_nth(int64_t{2}, ins) == b), [&]() { return a; }, [&]() { return al_nth(int64_t{2}, ins); })
        ), acc),
        true
      );
    } else if ((op == int64_t{28}) && (al_nth(int64_t{1}, ins) == b) && (al_nth(int64_t{2}, ins) == b)) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(al_list(int64_t{28}, a, a), acc),
        true
      );
    } else if (((op == int64_t{34}) ||
        (op == int64_t{35}) ||
        (op == int64_t{36}) ||
        (op == int64_t{11}) ||
        (op == int64_t{12}) ||
        (op == int64_t{31}) ||
        (op == int64_t{32}) ||
        (op == int64_t{33})) &&
      (!(al_nth(int64_t{1}, ins) == a)) &&
      (!(al_nth(int64_t{1}, ins) == b))) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(ins, acc),
        chg
      );
    } else if (((op == int64_t{1}) || (op == int64_t{4}) || (op == int64_t{14})) &&
      (!(al_nth(int64_t{1}, ins) == a)) &&
      (!(al_nth(int64_t{1}, ins) == b)) &&
      ((op == int64_t{4}) || (!(al_nth(int64_t{2}, ins) == b)))) {
      return xa_be_x64_pp_cp_rw_win(
        b,
        a,
        al_tail(xs),
        al_fx_sub(k, int64_t{1}),
        al_cons(ins, acc),
        chg
      );
    } else if ((op == int64_t{43}) &&
      (!(al_nth(int64_t{1}, ins) == b)) &&
      (!(al_nth(int64_t{2}, ins) == b))) {
      if (al_nth(int64_t{3}, ins) == b) {
        return xa_be_x64_pp_cp_rw_win(
          b,
          a,
          al_tail(xs),
          al_fx_sub(k, int64_t{1}),
          al_cons([&]() -> AlVal {
            if (xa_list_len(ins) == int64_t{5}) {
              return al_list(
                int64_t{43},
                al_nth(int64_t{1}, ins),
                al_nth(int64_t{2}, ins),
                a,
                al_nth(int64_t{4}, ins)
              );
            } else {
              return al_list(int64_t{43}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), a);
            }
          }(), acc),
          true
        );
      } else {
        return xa_be_x64_pp_cp_rw_win(
          b,
          a,
          al_tail(xs),
          al_fx_sub(k, int64_t{1}),
          al_cons(ins, acc),
          chg
        );
      }
    } else if ((op == int64_t{136}) && (!(al_nth(int64_t{1}, ins) == b))) {
      if (al_nth(int64_t{3}, ins) == b) {
        return xa_be_x64_pp_cp_rw_win(
          b,
          a,
          al_tail(xs),
          al_fx_sub(k, int64_t{1}),
          al_cons(al_list(int64_t{136}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), a), acc),
          true
        );
      } else {
        return xa_be_x64_pp_cp_rw_win(
          b,
          a,
          al_tail(xs),
          al_fx_sub(k, int64_t{1}),
          al_cons(ins, acc),
          chg
        );
      }
    } else {
      return al_cons(chg, xa_rev_prepend(acc, xs));
    }
  }
}

/// True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs).
// local
[[nodiscard]] bool xa_be_x64_pp_inv_lead_lbl_p(auto xs, auto lbl) {
  if (al_is_null(xs)) {
    return false;
  } else {
    const auto op = al_head(al_head(xs));
    if (op == int64_t{0}) {
      if (al_equal(al_nth(int64_t{1}, al_head(xs)), lbl)) {
        return true;
      } else {
        return xa_be_x64_pp_inv_lead_lbl_p(al_tail(xs), lbl);
      }
    } else {
      return false;
    }
  }
}

/// Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
/// for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
// local
[[nodiscard]] AlVal xa_be_x64_pp_inv_br_rw(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto i0 = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto o0 = al_head(i0);
    if (((o0 == int64_t{5}) || (o0 == int64_t{6})) &&
      al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, i0))) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{7}) || (al_head(al_head(r1)) == int64_t{8})) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(r1)))) &&
      (!(al_equal(al_nth(int64_t{2}, i0), al_nth(int64_t{1}, al_head(r1))))) &&
      xa_be_x64_pp_inv_lead_lbl_p(al_tail(r1), al_nth(int64_t{2}, i0))) {
      return xa_be_x64_pp_inv_br_rw(
        al_tail(r1),
        al_cons(al_list(
          int64_t{5},
          xa_be_x64_invert_cc(al_nth(int64_t{1}, i0)),
          al_nth(int64_t{1}, al_head(r1))
        ), acc)
      );
    } else {
      return xa_be_x64_pp_inv_br_rw(r1, al_cons(i0, acc));
    }
  }
}

/// Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`).
// local
[[nodiscard]] int64_t xa_be_x64_pp_pick_dead_cs(auto cands, int64_t forb_m, auto xs, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else {
    const auto r = al_head(cands);
    if (((forb_m & al_shl(int64_t{1}, r)) == int64_t{0}) &&
      (al_truthy(xa_be_x64_pp_r2_dead_sr_p(r, xs, lt_m, no_mv_ret_p, int64_t{96})) ||
        ((!al_is_null(lv_ctx)) &&
          (!(r == al_nth(int64_t{3}, lv_ctx))) &&
          xa_be_x64_pp_hbm_reg_dead_p(
            r,
            xs,
            al_nth(int64_t{0}, lv_ctx),
            al_nth(int64_t{1}, lv_ctx),
            al_nth(int64_t{2}, lv_ctx)
          )))) {
      return r;
    } else {
      return xa_be_x64_pp_pick_dead_cs(al_tail(cands), forb_m, xs, lt_m, no_mv_ret_p, lv_ctx);
    }
  }
}

/// Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
/// When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
// local
[[nodiscard]] AlVal xa_be_x64_pp_setcc_z_try(auto xs, auto lt_m, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto r3 = al_tail(al_tail(al_tail(xs)));
    const auto o0 = al_head(i0);
    if (((o0 == int64_t{10}) || (o0 == int64_t{22})) &&
      (al_head(i1) == int64_t{140}) &&
      (al_head(i2) == int64_t{141}) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_nth(int64_t{2}, i1);
        return ((al_nth(int64_t{1}, i2) == d) && (!(d == int64_t{4})) && (!(d == int64_t{5})));
      }())) {
      const auto d = al_nth(int64_t{2}, i1);
      const auto a = al_nth(int64_t{1}, i0);
      const auto b = al_if((o0 == int64_t{22}), [&]() { return al_nth(int64_t{2}, i0); }, [&]() { return int64_t{-1}; });
      if ((!(d == a)) && (!(d == b))) {
        return al_cons(al_list(al_list(int64_t{163}, d, d), i0, i1), r3);
      } else if (al_is_pair(r3)) {
        const auto i3 = al_head(r3);
        const auto r4 = al_tail(r3);
        const auto o3 = al_head(i3);
        const auto st_ok = (((o3 == int64_t{43}) &&
            (al_nth(int64_t{3}, i3) == d) &&
            (!(al_nth(int64_t{1}, i3) == d)) &&
            (!(al_nth(int64_t{2}, i3) == d))) ||
          ((o3 == int64_t{136}) && (al_nth(int64_t{3}, i3) == d) && (!(al_nth(int64_t{1}, i3) == d))));
        if (al_truthy(st_ok) &&
          (al_truthy(xa_be_x64_pp_r2_dead_sr_p(d, r4, lt_m, no_mv_ret_p, int64_t{96})) ||
            ((!al_is_null(lv_ctx)) &&
              (!(d == al_nth(int64_t{3}, lv_ctx))) &&
              (!(d == int64_t{11})) &&
              xa_be_x64_pp_hbm_reg_dead_p(
                d,
                r4,
                al_nth(int64_t{0}, lv_ctx),
                al_nth(int64_t{1}, lv_ctx),
                al_nth(int64_t{2}, lv_ctx)
              )))) {
          const auto fm0 = (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, a));
          const auto fm1 = al_if((b >= int64_t{0}), [&]() { return (fm0 | al_shl(int64_t{1}, b)); }, [&]() { return fm0; });
          const auto fm2 = (fm1 | al_shl(int64_t{1}, al_nth(int64_t{1}, i3)));
          const auto fm3 = al_if((o3 == int64_t{43}), [&]() { return (fm2 | al_shl(int64_t{1}, al_nth(int64_t{2}, i3))); }, [&]() { return fm2; });
          const auto fm4 = al_if(((!al_is_null(lv_ctx)) && (al_nth(int64_t{3}, lv_ctx) >= int64_t{0})), [&]() { return (fm3 | al_shl(int64_t{1}, al_nth(int64_t{3}, lv_ctx))); }, [&]() { return fm3; });
          const auto tr = xa_be_x64_pp_pick_dead_cs(
            sexp(
              int64_t{11},
              int64_t{10},
              int64_t{9},
              int64_t{8},
              int64_t{7},
              int64_t{6},
              int64_t{2},
              int64_t{1},
              int64_t{0}
            ),
            fm4,
            xs,
            lt_m,
            no_mv_ret_p,
            lv_ctx
          );
          if (tr < int64_t{0}) {
            return nullptr;
          } else {
            const auto ni3 = [&]() -> AlVal {
              if (o3 == int64_t{43}) {
                if (xa_list_len(i3) == int64_t{5}) {
                  return al_list(
                    int64_t{43},
                    al_nth(int64_t{1}, i3),
                    al_nth(int64_t{2}, i3),
                    tr,
                    al_nth(int64_t{4}, i3)
                  );
                } else {
                  return al_list(int64_t{43}, al_nth(int64_t{1}, i3), al_nth(int64_t{2}, i3), tr);
                }
              } else {
                return al_list(int64_t{136}, al_nth(int64_t{1}, i3), al_nth(int64_t{2}, i3), tr);
              }
            }();
            return al_cons(al_list(
              al_list(int64_t{163}, tr, tr),
              i0,
              al_list(int64_t{140}, al_nth(int64_t{1}, i1), tr),
              ni3
            ), r4);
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
}

/// R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
/// and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
/// Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
// local
[[nodiscard]] AlVal xa_be_x64_pp_sink_shl_try(auto xs, auto lt_m, auto ref_m, bool has_ind, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(xs) ||
    al_is_null(al_tail(xs)) ||
    al_is_null(al_tail(al_tail(xs))) ||
    al_is_null(al_tail(al_tail(al_tail(xs)))) ||
    al_is_null(al_tail(al_tail(al_tail(al_tail(xs)))))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto t4 = al_tail(al_tail(al_tail(al_tail(xs))));
    const auto ulbl = al_and(
      (!has_ind),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(t4),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(t4)),
              [&]() -> AlVal {
                return al_and(
                  (al_head(al_head(t4)) == int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(t4))),
                      [&]() -> AlVal {
                        return (!(al_has(ref_m, al_nth(int64_t{1}, al_head(t4)))));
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
    const auto i4 = al_if(al_truthy(ulbl), [&]() { return al_head(al_tail(t4)); }, [&]() { return al_head(t4); });
    const auto r5 = al_if(al_truthy(ulbl), [&]() { return al_tail(al_tail(t4)); }, [&]() { return al_tail(t4); });
    if ((al_head(i0) == int64_t{1}) &&
      (al_head(i1) == int64_t{34}) &&
      (al_head(i2) == int64_t{10}) &&
      (al_head(i3) == int64_t{5}) &&
      (al_head(i4) == int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto treg = al_nth(int64_t{1}, i0);
        const auto s = al_nth(int64_t{2}, i0);
        const auto d = al_nth(int64_t{1}, i4);
        return al_and(
          (!(treg == s)),
          [&]() -> AlVal {
            return al_and(
              (!(treg == int64_t{4})),
              [&]() -> AlVal {
                return al_and(
                  (!(treg == int64_t{5})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(s == int64_t{4})),
                      [&]() -> AlVal {
                        return al_and(
                          (!(s == int64_t{5})),
                          [&]() -> AlVal {
                            return al_and(
                              (!(d == int64_t{4})),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(d == int64_t{5})),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(d == treg)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_nth(int64_t{1}, i1) == treg),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (al_nth(int64_t{1}, i2) == s),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (al_nth(int64_t{2}, i4) == treg),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (al_equal(al_nth(int64_t{1}, i3), "e") || al_equal(al_nth(int64_t{1}, i3), "ne")),
                                                      [&]() -> AlVal {
                                                        return [&]() -> AlVal {
                                                          const auto tl = al_get(lt_m, al_nth(int64_t{2}, i3));
                                                          return al_and(
                                                            (!al_is_null(tl)),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, int64_t{16}),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_or(
                                                                      xa_be_x64_pp_r2_dead_sr_p(treg, tl, lt_m, no_mv_ret_p, int64_t{96}),
                                                                      [&]() -> AlVal {
                                                                        return ((!al_is_null(lv_ctx)) &&
                                                                          (!(treg == al_nth(int64_t{3}, lv_ctx))) &&
                                                                          (!(treg == int64_t{11})) &&
                                                                          xa_be_x64_pp_hbm_reg_dead_p(
                                                                            treg,
                                                                            tl,
                                                                            al_nth(int64_t{0}, lv_ctx),
                                                                            al_nth(int64_t{1}, lv_ctx),
                                                                            al_nth(int64_t{2}, lv_ctx)
                                                                          ));
                                                                      }
                                                                    ),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        xa_be_x64_pp_r2_dead_sr_p(treg, r5, lt_m, no_mv_ret_p, int64_t{96}),
                                                                        [&]() -> AlVal {
                                                                          return ((!al_is_null(lv_ctx)) &&
                                                                            (!(treg == al_nth(int64_t{3}, lv_ctx))) &&
                                                                            (!(treg == int64_t{11})) &&
                                                                            xa_be_x64_pp_hbm_reg_dead_p(
                                                                              treg,
                                                                              r5,
                                                                              al_nth(int64_t{0}, lv_ctx),
                                                                              al_nth(int64_t{1}, lv_ctx),
                                                                              al_nth(int64_t{2}, lv_ctx)
                                                                            ));
                                                                        }
                                                                      );
                                                                    }
                                                                  );
                                                                }
                                                              );
                                                            }
                                                          );
                                                        }();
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
      }())) {
      const auto s = al_nth(int64_t{2}, i0);
      const auto d = al_nth(int64_t{1}, i4);
      const auto sh = al_list(int64_t{34}, d, al_nth(int64_t{2}, i1));
      const auto tail = al_if((d == s), [&]() { return al_list(sh); }, [&]() { return al_list(al_list(int64_t{1}, d, s), sh); });
      return al_cons(al_cons(i2, al_cons(i3, tail)), r5);
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_dm120_rw(auto xs, auto lt_m, auto ref_m, bool has_ind, auto no_mv_ret_p, auto lv_ctx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto inc_hit = xa_be_x64_pp_i32_inc_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p);
    const auto dec_hit = al_if(al_is_null(inc_hit), [&]() { return xa_be_x64_pp_i32_dec_try(xs, lt_m, no_mv_ret_p); }, [&]() { return nullptr; });
    const auto sc_hit = al_if((al_is_null(inc_hit) && al_is_null(dec_hit)), [&]() { return xa_be_x64_pp_setcc_z_try(xs, lt_m, no_mv_ret_p, lv_ctx); }, [&]() { return nullptr; });
    const auto sh_hit = al_if((al_is_null(inc_hit) && al_is_null(dec_hit) && al_is_null(sc_hit)), [&]() { return xa_be_x64_pp_sink_shl_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx); }, [&]() { return nullptr; });
    if (!al_is_null(inc_hit)) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(inc_hit),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        xa_rev_prepend(al_head(inc_hit), acc)
      );
    } else if (!al_is_null(dec_hit)) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(dec_hit),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        xa_rev_prepend(al_head(dec_hit), acc)
      );
    } else if (!al_is_null(sc_hit)) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(sc_hit),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        xa_rev_prepend(al_head(sc_hit), acc)
      );
    } else if (!al_is_null(sh_hit)) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(sh_hit),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        xa_rev_prepend(al_head(sh_hit), acc)
      );
    } else if ((al_head(ins) == int64_t{145}) &&
      (al_nth(int64_t{1}, ins) == int64_t{32}) &&
      (al_nth(int64_t{2}, ins) == al_nth(int64_t{3}, ins)) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      ((al_head(al_head(r1)) == int64_t{43}) || (al_head(al_head(r1)) == int64_t{136})) &&
      al_equal(al_head(al_tail(r1)), ins)) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(al_tail(r1)),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        al_cons(al_head(r1), al_cons(ins, acc))
      );
    } else if ((al_head(ins) == int64_t{145}) &&
      (al_nth(int64_t{1}, ins) == int64_t{32}) &&
      (al_nth(int64_t{2}, ins) == al_nth(int64_t{3}, ins)) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5})) &&
      xa_be_x64_pp_dm120_low32_win_p(
        al_nth(int64_t{2}, ins),
        r1,
        int64_t{4},
        lt_m,
        no_mv_ret_p,
        nullptr
      )) {
      return xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, acc);
    } else if ((al_head(ins) == int64_t{135}) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_nth(int64_t{1}, ins);
        const auto i1 = al_head(r1);
        const auto i2 = al_head(al_tail(r1));
        const auto i3 = al_nth(int64_t{2}, r1);
        const auto r3 = al_tail(al_tail(al_tail(r1)));
        const auto tl = al_if((al_head(i3) == int64_t{5}), [&]() { return al_get(lt_m, al_nth(int64_t{2}, i3)); }, [&]() { return nullptr; });
        return al_and(
          (!(d == int64_t{4})),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{5})),
              [&]() -> AlVal {
                return al_and(
                  al_equal(i1, al_list(int64_t{145}, int64_t{32}, d, d)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(i2, al_list(int64_t{28}, d, d)),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(i3) == int64_t{5}),
                          [&]() -> AlVal {
                            return al_and(
                              (al_equal(al_nth(int64_t{1}, i3), "e") || al_equal(al_nth(int64_t{1}, i3), "ne")),
                              [&]() -> AlVal {
                                return al_and(
                                  (!al_is_null(tl)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_be_x64_pp_r2_dead_sr_p(d, al_cons(i3, r3), lt_m, no_mv_ret_p, int64_t{96}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, int64_t{16}),
                                          [&]() -> AlVal {
                                            return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16});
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
      }())) {
      return xa_be_x64_pp_dm120_rw(
        al_tail(r1),
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        al_cons(ins, acc)
      );
    } else if ((al_head(ins) == int64_t{1}) &&
      al_is_pair(r1) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, ins) == int64_t{5}))) {
      const auto b = al_nth(int64_t{1}, ins);
      const auto a = al_nth(int64_t{2}, ins);
      const auto cw = xa_be_x64_pp_cp_rw_win(b, a, r1, int64_t{4}, nullptr, nullptr);
      const auto nr1 = al_if(al_truthy(al_head(cw)), [&]() { return al_tail(cw); }, [&]() { return r1; });
      const auto cs_safe = ((!(b == int64_t{3})) && (b < int64_t{12}));
      const auto dead_b = al_and(
        cs_safe,
        [&]() -> AlVal {
          return al_or(
            ((!al_is_null(lv_ctx)) &&
              (!(b == al_nth(int64_t{3}, lv_ctx))) &&
              (!(b == int64_t{11})) &&
              xa_be_x64_pp_hbm_reg_dead_p(
                b,
                nr1,
                al_nth(int64_t{0}, lv_ctx),
                al_nth(int64_t{1}, lv_ctx),
                al_nth(int64_t{2}, lv_ctx)
              )),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  al_head(cw),
                  [&]() -> AlVal {
                    return xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, int64_t{96});
                  }
                ),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(lv_ctx),
                    [&]() -> AlVal {
                      return xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, int64_t{12});
                    }
                  );
                }
              );
            }
          );
        }
      );
      return xa_be_x64_pp_dm120_rw(
        nr1,
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        al_if(al_truthy(dead_b), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
      );
    } else if ((al_head(ins) == int64_t{120}) &&
      xa_be_x64_pp_dm120_ok_p(al_nth(int64_t{1}, ins), r1, lt_m, no_mv_ret_p)) {
      return xa_be_x64_pp_dm120_rw(
        r1,
        lt_m,
        ref_m,
        has_ind,
        no_mv_ret_p,
        lv_ctx,
        al_cons(al_list(
          int64_t{42},
          al_nth(int64_t{1}, ins),
          al_nth(int64_t{2}, ins),
          al_nth(int64_t{3}, ins),
          xa_idx_disp(ins)
        ), acc)
      );
    } else {
      return xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, al_cons(ins, acc));
    }
  }
}

/// R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
/// Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
/// (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
/// cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
// local
[[nodiscard]] bool xa_be_x64_pp_rb_op_ok_p(auto ins) {
  const auto op = al_head(ins);
  if (op == int64_t{5}) {
    return al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)));
  } else if ((op == int64_t{10}) ||
    (op == int64_t{13}) ||
    (op == int64_t{22}) ||
    (op == int64_t{28}) ||
    (op == int64_t{263})) {
    return true;
  } else if ((op == int64_t{3}) ||
    (op == int64_t{39}) ||
    (op == int64_t{41}) ||
    (op == int64_t{43}) ||
    (op == int64_t{45}) ||
    (op == int64_t{136}) ||
    (op == int64_t{142}) ||
    (op == int64_t{144}) ||
    (op == int64_t{188}) ||
    (op == int64_t{248})) {
    return true;
  } else if ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{4}) ||
    (op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{14}) ||
    (op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}) ||
    (op == int64_t{37}) ||
    (op == int64_t{38}) ||
    (op == int64_t{40}) ||
    (op == int64_t{42}) ||
    (op == int64_t{44}) ||
    (op == int64_t{56}) ||
    (op == int64_t{61}) ||
    (op == int64_t{62}) ||
    (op == int64_t{69}) ||
    (op == int64_t{76}) ||
    (op == int64_t{77}) ||
    (op == int64_t{78}) ||
    (op == int64_t{120}) ||
    (op == int64_t{135}) ||
    (op == int64_t{137}) ||
    (op == int64_t{138}) ||
    (op == int64_t{139}) ||
    (op == int64_t{140}) ||
    (op == int64_t{141}) ||
    (op == int64_t{143}) ||
    (op == int64_t{145}) ||
    (op == int64_t{148}) ||
    (op == int64_t{163}) ||
    (op == int64_t{183}) ||
    (op == int64_t{187}) ||
    (op == int64_t{189}) ||
    (op == int64_t{207}) ||
    (op == int64_t{245}) ||
    (op == int64_t{246}) ||
    (op == int64_t{247}) ||
    (op == int64_t{261}) ||
    (op == int64_t{266})) {
    const auto d = al_if(((op == int64_t{76}) || (op == int64_t{140}) || (op == int64_t{145})), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{1}, ins); });
    return (al_is_int(d) && (!(d == int64_t{4})) && (!(d == int64_t{5})));
  } else {
    return false;
  }
}

// local
[[nodiscard]] bool xa_be_x64_pp_rb_in_lbls_p(auto lbls, auto x) {
  if (al_is_null(lbls)) {
    return false;
  } else if (al_equal(al_nth(int64_t{1}, al_head(lbls)), x)) {
    return true;
  } else {
    return xa_be_x64_pp_rb_in_lbls_p(al_tail(lbls), x);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_lbl_run(auto xs, int64_t idx, auto acc) {
  if (al_is_pair(xs) &&
    (al_head(al_head(xs)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs))))) {
    return xa_be_x64_pp_rb_lbl_run(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  } else {
    return al_list(al_reverse(acc), xs, idx);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_body(auto xs, int64_t idx, int64_t lim, auto ref_m, auto acc) {
  if (al_is_null(xs) || (lim < int64_t{0})) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{7}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    al_is_pair(acc)) {
    return al_list(
      al_reverse(acc),
      al_nth(int64_t{1}, al_head(xs)),
      al_tail(xs),
      al_fx_add(idx, int64_t{1})
    );
  } else if ((al_head(al_head(xs)) == int64_t{0}) &&
    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(xs)))) &&
    (!(al_has(ref_m, al_nth(int64_t{1}, al_head(xs)))))) {
    return xa_be_x64_pp_rb_body(al_tail(xs), al_fx_add(idx, int64_t{1}), lim, ref_m, acc);
  } else if ((lim > int64_t{0}) && xa_be_x64_pp_rb_op_ok_p(al_head(xs))) {
    return xa_be_x64_pp_rb_body(
      al_tail(xs),
      al_fx_add(idx, int64_t{1}),
      al_fx_sub(lim, int64_t{1}),
      ref_m,
      al_cons(al_head(xs), acc)
    );
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_put_lbls(auto lbls, auto val, auto m) {
  if (al_is_null(lbls)) {
    return m;
  } else {
    return xa_be_x64_pp_rb_put_lbls(
      al_tail(lbls),
      val,
      al_put(m, al_nth(int64_t{1}, al_head(lbls)), val)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_scan(auto xs, int64_t idx, int64_t prev_op, auto ref_m, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((idx > int64_t{0}) &&
      (op == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto lr = xa_be_x64_pp_rb_lbl_run(xs, idx, nullptr);
      const auto lbls = al_nth(int64_t{0}, lr);
      const auto after_l = al_nth(int64_t{1}, lr);
      const auto idx1 = al_nth(int64_t{2}, lr);
      const auto bd = xa_be_x64_pp_rb_body(after_l, idx1, int64_t{10}, ref_m, nullptr);
      if ((!al_is_null(bd)) &&
        (!(xa_be_x64_pp_rb_in_lbls_p(lbls, al_nth(int64_t{1}, bd)))) &&
        (!(xa_be_x64_pp_rb_lead_lbl_p(al_nth(int64_t{2}, bd), al_nth(int64_t{1}, bd))))) {
        const auto ft = (!((prev_op == int64_t{7}) ||
          (prev_op == int64_t{8}) ||
          (prev_op == int64_t{21}) ||
          (prev_op == int64_t{60})));
        const auto ent = al_list(
          idx,
          al_nth(int64_t{3}, bd),
          lbls,
          al_nth(int64_t{0}, bd),
          al_nth(int64_t{1}, bd),
          ft
        );
        return xa_be_x64_pp_rb_scan(
          al_nth(int64_t{2}, bd),
          al_nth(int64_t{3}, bd),
          int64_t{7},
          ref_m,
          xa_be_x64_pp_rb_put_lbls(lbls, ent, m)
        );
      } else {
        return xa_be_x64_pp_rb_scan(after_l, idx1, int64_t{0}, ref_m, m);
      }
    } else {
      return xa_be_x64_pp_rb_scan(al_tail(xs), al_fx_add(idx, int64_t{1}), op, ref_m, m);
    }
  }
}

/// True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`.
// local
[[nodiscard]] bool xa_be_x64_pp_rb_lead_lbl_p(auto xs, auto lbl) {
  if (al_is_null(xs)) {
    return false;
  } else {
    const auto op = al_head(al_head(xs));
    if (op == int64_t{0}) {
      if (al_equal(al_nth(int64_t{1}, al_head(xs)), lbl)) {
        return true;
      } else {
        return xa_be_x64_pp_rb_lead_lbl_p(al_tail(xs), lbl);
      }
    } else if ((op == int64_t{51}) || (op == int64_t{191}) || (op == int64_t{267})) {
      return xa_be_x64_pp_rb_lead_lbl_p(al_tail(xs), lbl);
    } else {
      return false;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_skip_aln_cnt(auto xs, int64_t k) {
  if (al_is_pair(xs) &&
    ((al_head(al_head(xs)) == int64_t{51}) ||
      (al_head(al_head(xs)) == int64_t{191}) ||
      (al_head(al_head(xs)) == int64_t{267}))) {
    return xa_be_x64_pp_rb_skip_aln_cnt(al_tail(xs), al_fx_add(k, int64_t{1}));
  } else {
    return al_cons(xs, k);
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_find_site(auto xs, int64_t idx, auto cm) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if ((al_head(ins) == int64_t{7}) && al_has(cm, al_nth(int64_t{1}, ins))) {
      const auto ent = al_get(cm, al_nth(int64_t{1}, ins));
      const auto s = al_nth(int64_t{0}, ent);
      const auto e = al_nth(int64_t{1}, ent);
      const auto f = al_nth(int64_t{4}, ent);
      if (((idx < s) || (idx >= e)) &&
        xa_be_x64_pp_rb_lead_lbl_p(r1, f) &&
        (!(xa_be_x64_pp_rb_lead_lbl_p(r1, al_nth(int64_t{1}, ins))))) {
        return al_cons(idx, ent);
      } else {
        return xa_be_x64_pp_rb_find_site(r1, al_fx_add(idx, int64_t{1}), cm);
      }
    } else {
      return xa_be_x64_pp_rb_find_site(r1, al_fx_add(idx, int64_t{1}), cm);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_apply(auto xs, int64_t idx, int64_t site, int64_t s, int64_t e, auto lbls, auto body, bool ft, int64_t has_s, auto acc) {
  if (al_is_null(xs)) {
    if (has_s == int64_t{0}) {
      return al_reverse(acc);
    } else {
      return xa_be_x64_pp_abl_widen_rev(acc, nullptr);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto hs1 = (((op == int64_t{6}) || (op == int64_t{8})) ? int64_t{1} : has_s);
    if (idx == site) {
      const auto sr = xa_be_x64_pp_rb_skip_aln_cnt(al_tail(xs), int64_t{0});
      return xa_be_x64_pp_rb_apply(
        al_head(sr),
        al_fx_add(idx, al_fx_add(int64_t{1}, al_tail(sr))),
        site,
        s,
        e,
        lbls,
        body,
        ft,
        hs1,
        xa_rev_prepend(body, xa_rev_prepend(lbls, acc))
      );
    } else if (idx == s) {
      return xa_be_x64_pp_rb_apply(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        site,
        s,
        e,
        lbls,
        body,
        ft,
        hs1,
        al_if(ft, [&]() { return al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, al_head(lbls))), acc); }, [&]() { return acc; })
      );
    } else if ((idx > s) && (idx < e)) {
      return xa_be_x64_pp_rb_apply(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        site,
        s,
        e,
        lbls,
        body,
        ft,
        hs1,
        acc
      );
    } else {
      return xa_be_x64_pp_rb_apply(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        site,
        s,
        e,
        lbls,
        body,
        ft,
        hs1,
        al_cons(ins, acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_rb_rounds(auto ir, int64_t rem) {
  if (rem <= int64_t{0}) {
    return ir;
  } else {
    const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
    const auto cm = xa_be_x64_pp_rb_scan(ir, int64_t{0}, int64_t{-1}, ref_m, AlMap{});
    const auto hit = al_if((al_len(cm) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_x64_pp_rb_find_site(ir, int64_t{0}, cm); });
    if (al_is_null(hit)) {
      return ir;
    } else {
      const auto ent = al_tail(hit);
      return xa_be_x64_pp_rb_rounds(
        xa_be_x64_pp_rb_apply(
          ir,
          int64_t{0},
          al_head(hit),
          al_nth(int64_t{0}, ent),
          al_nth(int64_t{1}, ent),
          al_nth(int64_t{2}, ent),
          al_nth(int64_t{3}, ent),
          al_truthy(al_nth(int64_t{5}, ent)),
          int64_t{0},
          nullptr
        ),
        al_fx_sub(rem, int64_t{1})
      );
    }
  }
}

/// R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
///   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
///    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
///   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
///   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
// local
[[nodiscard]] bool xa_be_x64_pp_csf_flags_dead_p(auto xs, auto lt_m) {
  return (al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(xs, lt_m, int64_t{16})) ||
    (al_is_pair(xs) &&
      al_is_pair(al_tail(xs)) &&
      (al_head(al_head(xs)) == int64_t{263}) &&
      (al_head(al_head(al_tail(xs))) == int64_t{5}) &&
      (al_equal(al_nth(int64_t{1}, al_head(al_tail(xs))), "b") ||
        al_equal(al_nth(int64_t{1}, al_head(al_tail(xs))), "ae")) &&
      al_truthy([&]() -> AlVal {
        const auto tl = al_get(lt_m, al_nth(int64_t{2}, al_head(al_tail(xs))));
        return al_and(
          (!al_is_null(tl)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_pp_r2_flags_dead_lt_p(al_tail(al_tail(xs)), lt_m, int64_t{16}),
              [&]() -> AlVal {
                return xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, int64_t{16});
              }
            );
          }
        );
      }())));
}

// local
[[nodiscard]] bool xa_be_x64_pp_csf_last_nft_p(auto xs, int64_t last_op) {
  if (al_is_null(xs)) {
    return ((last_op == int64_t{7}) ||
      (last_op == int64_t{8}) ||
      (last_op == int64_t{21}) ||
      (last_op == int64_t{60}));
  } else {
    return xa_be_x64_pp_csf_last_nft_p(al_tail(xs), al_head(al_head(xs)));
  }
}

/// Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
/// or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
/// this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
[[nodiscard]] bool xa_be_x64_pp_csf_frame_split_p(auto xs, bool seen) {
  if (al_is_null(xs)) {
    return false;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (seen && (op == int64_t{18}) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      return true;
    } else if ((op == int64_t{0}) ||
      (op == int64_t{21}) ||
      (op == int64_t{60}) ||
      (((op == int64_t{5}) || (op == int64_t{6})) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) ||
      (((op == int64_t{7}) || (op == int64_t{8})) &&
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins))))) {
      return xa_be_x64_pp_csf_frame_split_p(al_tail(xs), true);
    } else {
      return xa_be_x64_pp_csf_frame_split_p(al_tail(xs), seen);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_csf_fresh_pair(std::string pfx, int64_t k, auto lt_m, auto ref_m) {
  const auto ls = al_cat(".Lr24cs_", pfx, "_", al_str(k));
  const auto lj = al_cat(".Lr24cj_", pfx, "_", al_str(k));
  if (al_has(lt_m, ls) || al_has(ref_m, ls) || al_has(lt_m, lj) || al_has(ref_m, lj)) {
    return xa_be_x64_pp_csf_fresh_pair(pfx, al_fx_add(k, int64_t{1}), lt_m, ref_m);
  } else {
    return al_list(ls, lj, al_fx_add(k, int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_csf_upd_shl(auto ins, auto pshl) {
  const auto op = al_head(ins);
  if ((op == int64_t{1}) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{2}, ins) == int64_t{5}))) {
    return al_list(al_sym("pend"), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
  } else if ((op == int64_t{34}) &&
    al_is_pair(pshl) &&
    al_eq(al_head(pshl), al_sym("pend")) &&
    (al_nth(int64_t{1}, ins) == al_nth(int64_t{1}, pshl)) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (!(al_is_f64(al_nth(int64_t{2}, ins)))) &&
    (al_nth(int64_t{2}, ins) >= int64_t{1}) &&
    (al_nth(int64_t{2}, ins) <= int64_t{4})) {
    return al_list(al_nth(int64_t{1}, pshl), al_nth(int64_t{2}, pshl), al_nth(int64_t{2}, ins));
  } else if (al_is_null(pshl) || al_eq(al_head(pshl), al_sym("pend"))) {
    return nullptr;
  } else if ((op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{10}) ||
    (op == int64_t{13}) ||
    (op == int64_t{22}) ||
    (op == int64_t{28}) ||
    (op == int64_t{263}) ||
    (op == int64_t{3}) ||
    (op == int64_t{39}) ||
    (op == int64_t{41}) ||
    (op == int64_t{43}) ||
    (op == int64_t{45}) ||
    (op == int64_t{136})) {
    return pshl;
  } else if (((op == int64_t{2}) ||
      (op == int64_t{4}) ||
      (op == int64_t{14}) ||
      (op == int64_t{40}) ||
      (op == int64_t{42}) ||
      (op == int64_t{44}) ||
      (op == int64_t{120}) ||
      (op == int64_t{135}) ||
      (op == int64_t{261})) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{0}, pshl))) &&
    (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{1}, pshl)))) {
    return pshl;
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] bool xa_be_x64_pp_has_n_p(auto xs, int64_t n) {
  if (n <= int64_t{0}) {
    return true;
  } else if (al_is_null(xs)) {
    return false;
  } else {
    return xa_be_x64_pp_has_n_p(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_csf_v1_try(auto xs, std::string pfx, auto lt_m, auto ref_m, auto no_mv_ret_p, auto lv_ctx, int64_t kid) {
  if (!(xa_be_x64_pp_has_n_p(xs, int64_t{12}))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto i4 = al_nth(int64_t{4}, xs);
    const auto i5 = al_nth(int64_t{5}, xs);
    const auto i6 = al_nth(int64_t{6}, xs);
    const auto i7 = al_nth(int64_t{7}, xs);
    const auto i8 = al_nth(int64_t{8}, xs);
    const auto i9 = al_nth(int64_t{9}, xs);
    const auto i10 = al_nth(int64_t{10}, xs);
    const auto i11 = al_nth(int64_t{11}, xs);
    const auto r12 = al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(xs))))))))))));
    if ((al_head(i0) == int64_t{135}) &&
      ((al_head(i1) == int64_t{31}) ||
        (al_head(i1) == int64_t{32}) ||
        (al_head(i1) == int64_t{33})) &&
      (al_head(i2) == int64_t{136}) &&
      (al_head(i3) == int64_t{261}) &&
      (al_head(i4) == int64_t{120}) &&
      (al_head(i5) == int64_t{36}) &&
      (al_head(i6) == int64_t{22}) &&
      (al_head(i7) == int64_t{4}) &&
      (al_head(i8) == int64_t{76}) &&
      (al_head(i9) == int64_t{136}) &&
      (al_head(i10) == int64_t{34}) &&
      (al_head(i11) == int64_t{42})) {
      const auto d = al_nth(int64_t{1}, i0);
      const auto b = al_nth(int64_t{2}, i0);
      const auto o1 = al_nth(int64_t{3}, i0);
      const auto m = al_nth(int64_t{2}, i1);
      const auto r2 = al_nth(int64_t{1}, i4);
      const auto idx = al_nth(int64_t{3}, i4);
      const auto sh = al_nth(int64_t{2}, i5);
      const auto cc = al_nth(int64_t{1}, i8);
      const auto tk = al_nth(int64_t{1}, i7);
      const auto kv = al_nth(int64_t{2}, i7);
      const auto o2 = al_nth(int64_t{2}, i9);
      const auto vd = al_nth(int64_t{1}, i11);
      const auto d_ld = xa_idx_disp(i11);
      if ((!(d == int64_t{4})) &&
        (!(d == int64_t{5})) &&
        (!(b == int64_t{4})) &&
        (!(b == int64_t{5})) &&
        (!(idx == int64_t{4})) &&
        (!(idx == int64_t{5})) &&
        (!(idx == b)) &&
        (!(r2 == int64_t{4})) &&
        (!(r2 == int64_t{5})) &&
        (!(tk == int64_t{4})) &&
        (!(tk == int64_t{5})) &&
        (!(vd == int64_t{4})) &&
        (!(vd == int64_t{5})) &&
        (!(d == b)) &&
        (!(d == idx)) &&
        (!(r2 == b)) &&
        (!(r2 == idx)) &&
        (!(r2 == d)) &&
        (!(tk == b)) &&
        (!(tk == idx)) &&
        (!(tk == d)) &&
        (!(tk == r2)) &&
        (!(vd == b)) &&
        (!(vd == idx)) &&
        (al_nth(int64_t{1}, i1) == d) &&
        al_is_int(m) &&
        (!al_is_f64(m)) &&
        (m >= int64_t{0}) &&
        (m <= int64_t{2147483647}) &&
        (al_nth(int64_t{1}, i2) == b) &&
        (al_nth(int64_t{2}, i2) == o1) &&
        (al_nth(int64_t{3}, i2) == d) &&
        (al_nth(int64_t{1}, i3) == d) &&
        (al_nth(int64_t{2}, i3) == b) &&
        (al_nth(int64_t{2}, i4) == b) &&
        (al_nth(int64_t{1}, i5) == idx) &&
        al_is_int(sh) &&
        (!al_is_f64(sh)) &&
        (sh >= int64_t{1}) &&
        (sh <= int64_t{4}) &&
        (al_nth(int64_t{1}, i6) == d) &&
        (al_nth(int64_t{2}, i6) == r2) &&
        al_is_int(kv) &&
        (!al_is_f64(kv)) &&
        (kv >= int64_t{0}) &&
        (kv <= int64_t{1048576}) &&
        al_truthy(xa_be_x64_invertible_cc_p(cc)) &&
        (al_nth(int64_t{2}, i8) == idx) &&
        (al_nth(int64_t{3}, i8) == tk) &&
        (al_nth(int64_t{1}, i9) == b) &&
        (al_nth(int64_t{3}, i9) == idx) &&
        (o1 >= int64_t{0}) &&
        (o1 <= int64_t{1073741824}) &&
        (o2 >= int64_t{0}) &&
        (o2 <= int64_t{1073741824}) &&
        al_truthy(((o1 <= o2) ? (al_fx_sub(o2, o1) >= int64_t{4}) : (al_fx_sub(o1, o2) >= int64_t{4}))) &&
        (al_nth(int64_t{1}, i10) == idx) &&
        (al_nth(int64_t{2}, i10) == sh) &&
        (al_nth(int64_t{2}, i11) == b) &&
        (al_nth(int64_t{3}, i11) == idx) &&
        (d_ld >= int64_t{0}) &&
        (d_ld <= int64_t{1073741824}) &&
        (al_fx_add(d_ld, al_fx_mul(int64_t{4}, al_shl(kv, sh))) == o1) &&
        xa_be_x64_pp_csf_flags_dead_p(r12, lt_m)) {
        const auto fm0 = (al_shl(int64_t{1}, b) | (al_shl(int64_t{1}, d) | (al_shl(int64_t{1}, idx) | (al_shl(int64_t{1}, r2) | (al_shl(int64_t{1}, tk) | al_shl(int64_t{1}, vd))))));
        const auto fm1 = al_if(((!al_is_null(lv_ctx)) && (al_nth(int64_t{3}, lv_ctx) >= int64_t{0})), [&]() { return (fm0 | al_shl(int64_t{1}, al_nth(int64_t{3}, lv_ctx))); }, [&]() { return fm0; });
        const auto tr = xa_be_x64_pp_pick_dead_cs(
          sexp(
            int64_t{10},
            int64_t{9},
            int64_t{8},
            int64_t{7},
            int64_t{6},
            int64_t{2},
            int64_t{1},
            int64_t{0}
          ),
          fm1,
          xs,
          lt_m,
          no_mv_ret_p,
          lv_ctx
        );
        if (tr < int64_t{0}) {
          return nullptr;
        } else {
          const auto fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m);
          const auto ls = al_nth(int64_t{0}, fp);
          const auto lj = al_nth(int64_t{1}, fp);
          const auto nk = al_nth(int64_t{2}, fp);
          const auto fast = al_list(
            al_list(int64_t{135}, tr, b, o1),
            al_list(al_head(i1), tr, m),
            al_list(int64_t{136}, b, o1, tr),
            i3,
            i4,
            i6,
            i7,
            al_list(int64_t{5}, xa_be_x64_invert_cc(cc), ls),
            al_list(int64_t{136}, b, o2, tk),
            al_list(int64_t{4}, idx, al_shl(kv, sh)),
            al_list(int64_t{1}, vd, tr),
            al_list(int64_t{0}, lj)
          );
          const auto slow = al_list(al_list(int64_t{0}, ls), i5, i9, i10, i11, al_list(int64_t{7}, lj));
          return al_list(fast, slow, r12, nk);
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_csf_v2_try(auto xs, std::string pfx, auto pshl, auto lt_m, auto ref_m, auto no_mv_ret_p, auto lv_ctx, int64_t kid) {
  if (al_is_null(pshl) || (!(xa_be_x64_pp_has_n_p(xs, int64_t{11})))) {
    return nullptr;
  } else {
    const auto i0 = al_nth(int64_t{0}, xs);
    const auto i1 = al_nth(int64_t{1}, xs);
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    const auto i4 = al_nth(int64_t{4}, xs);
    const auto i5 = al_nth(int64_t{5}, xs);
    const auto i6 = al_nth(int64_t{6}, xs);
    const auto i7 = al_nth(int64_t{7}, xs);
    const auto i8 = al_nth(int64_t{8}, xs);
    const auto i9 = al_nth(int64_t{9}, xs);
    const auto i10 = al_nth(int64_t{10}, xs);
    const auto r11 = al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(xs)))))))))));
    if ((al_head(i0) == int64_t{42}) &&
      ((al_head(i1) == int64_t{31}) ||
        (al_head(i1) == int64_t{32}) ||
        (al_head(i1) == int64_t{33})) &&
      (al_head(i2) == int64_t{43}) &&
      (al_head(i3) == int64_t{120}) &&
      (al_head(i4) == int64_t{120}) &&
      (al_head(i5) == int64_t{22}) &&
      (al_head(i6) == int64_t{1}) &&
      (al_head(i7) == int64_t{76}) &&
      (al_head(i8) == int64_t{136}) &&
      (al_head(i9) == int64_t{34}) &&
      (al_head(i10) == int64_t{42})) {
      const auto d = al_nth(int64_t{1}, i0);
      const auto b = al_nth(int64_t{2}, i0);
      const auto rtb = al_nth(int64_t{3}, i0);
      const auto d_ld = xa_idx_disp(i0);
      const auto m = al_nth(int64_t{2}, i1);
      const auto r1 = al_nth(int64_t{1}, i3);
      const auto r2 = al_nth(int64_t{1}, i4);
      const auto idx = al_nth(int64_t{3}, i4);
      const auto rcur = al_nth(int64_t{2}, i6);
      const auto cc = al_nth(int64_t{1}, i7);
      const auto rtid = al_nth(int64_t{3}, i7);
      const auto o2 = al_nth(int64_t{2}, i8);
      const auto sh = al_nth(int64_t{2}, i9);
      const auto vd = al_nth(int64_t{1}, i10);
      const auto s = al_shl(int64_t{4}, sh);
      const auto rem_m = (al_fx_sub(d_ld, o2) & al_fx_sub(s, int64_t{1}));
      const auto need_t = ((d == r1) || (d == r2));
      if ((rtb == al_nth(int64_t{0}, pshl)) &&
        (rtid == al_nth(int64_t{1}, pshl)) &&
        (sh == al_nth(int64_t{2}, pshl)) &&
        (!(d == int64_t{4})) &&
        (!(d == int64_t{5})) &&
        (!(b == int64_t{4})) &&
        (!(b == int64_t{5})) &&
        (!(idx == int64_t{4})) &&
        (!(idx == int64_t{5})) &&
        (!(idx == b)) &&
        (!(vd == int64_t{4})) &&
        (!(vd == int64_t{5})) &&
        (!(r1 == int64_t{4})) &&
        (!(r1 == int64_t{5})) &&
        (!(r2 == int64_t{4})) &&
        (!(r2 == int64_t{5})) &&
        (!(rcur == int64_t{4})) &&
        (!(rcur == int64_t{5})) &&
        (!(d == b)) &&
        (!(d == rtb)) &&
        (!(d == idx)) &&
        (!(d == rcur)) &&
        (!(d == rtid)) &&
        (!(rtid == r1)) &&
        (!(rtid == r2)) &&
        (!(rtid == b)) &&
        (!(rtid == idx)) &&
        (!(rcur == r1)) &&
        (!(rcur == r2)) &&
        (!(rcur == b)) &&
        (!(rcur == idx)) &&
        (!(r1 == r2)) &&
        (!(r1 == b)) &&
        (!(r2 == b)) &&
        (!(vd == b)) &&
        (!(vd == idx)) &&
        (al_nth(int64_t{1}, i1) == d) &&
        al_is_int(m) &&
        (!al_is_f64(m)) &&
        (m >= int64_t{0}) &&
        (m <= int64_t{2147483647}) &&
        (al_nth(int64_t{1}, i2) == b) &&
        (al_nth(int64_t{2}, i2) == rtb) &&
        (al_nth(int64_t{3}, i2) == d) &&
        (xa_idx_disp(i2) == d_ld) &&
        (al_nth(int64_t{2}, i3) == b) &&
        (al_nth(int64_t{3}, i3) == rtb) &&
        (al_nth(int64_t{2}, i4) == b) &&
        (al_nth(int64_t{1}, i5) == r1) &&
        (al_nth(int64_t{2}, i5) == r2) &&
        (al_nth(int64_t{1}, i6) == idx) &&
        al_truthy(xa_be_x64_invertible_cc_p(cc)) &&
        (al_nth(int64_t{2}, i7) == idx) &&
        (al_nth(int64_t{1}, i8) == b) &&
        (al_nth(int64_t{3}, i8) == idx) &&
        (al_nth(int64_t{1}, i9) == idx) &&
        (al_nth(int64_t{2}, i10) == b) &&
        (al_nth(int64_t{3}, i10) == idx) &&
        (xa_idx_disp(i10) == d_ld) &&
        (d_ld >= int64_t{0}) &&
        (d_ld <= int64_t{1073741824}) &&
        (o2 >= int64_t{0}) &&
        (o2 <= int64_t{1073741824}) &&
        (s >= int64_t{8}) &&
        (rem_m >= int64_t{4}) &&
        (rem_m <= al_fx_sub(s, int64_t{4})) &&
        xa_be_x64_pp_csf_flags_dead_p(r11, lt_m)) {
        const auto fm0 = (al_shl(int64_t{1}, b) | (al_shl(int64_t{1}, d) | (al_shl(int64_t{1}, rtb) | (al_shl(int64_t{1}, idx) | (al_shl(int64_t{1}, r1) | (al_shl(int64_t{1}, r2) | (al_shl(int64_t{1}, rcur) | (al_shl(int64_t{1}, rtid) | al_shl(int64_t{1}, vd)))))))));
        const auto fm1 = al_if(((!al_is_null(lv_ctx)) && (al_nth(int64_t{3}, lv_ctx) >= int64_t{0})), [&]() { return (fm0 | al_shl(int64_t{1}, al_nth(int64_t{3}, lv_ctx))); }, [&]() { return fm0; });
        const auto tr = [&]() -> AlVal {
          if (!al_truthy(need_t)) {
            return d;
          } else {
            return xa_be_x64_pp_pick_dead_cs(
              sexp(
                int64_t{11},
                int64_t{10},
                int64_t{9},
                int64_t{8},
                int64_t{7},
                int64_t{6},
                int64_t{2},
                int64_t{1},
                int64_t{0}
              ),
              fm1,
              xs,
              lt_m,
              no_mv_ret_p,
              lv_ctx
            );
          }
        }();
        if (tr < int64_t{0}) {
          return nullptr;
        } else {
          const auto fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m);
          const auto ls = al_nth(int64_t{0}, fp);
          const auto lj = al_nth(int64_t{1}, fp);
          const auto nk = al_nth(int64_t{2}, fp);
          const auto ni0 = al_if(al_truthy(need_t), [&]() { return al_list(int64_t{42}, tr, b, rtb, d_ld); }, [&]() { return i0; });
          const auto ni1 = al_if(al_truthy(need_t), [&]() { return al_list(al_head(i1), tr, m); }, [&]() { return i1; });
          const auto ni2 = [&]() -> AlVal {
            if (al_truthy(need_t)) {
              if (xa_list_len(i2) == int64_t{5}) {
                return al_list(int64_t{43}, b, rtb, tr, al_nth(int64_t{4}, i2));
              } else {
                return al_list(int64_t{43}, b, rtb, tr);
              }
            } else {
              return i2;
            }
          }();
          const auto set_idx = [&]() -> AlVal {
            if ((!(rtb == r1)) && (!(rtb == r2))) {
              if (idx == rtb) {
                return nullptr;
              } else {
                return al_list(al_list(int64_t{1}, idx, rtb));
              }
            } else {
              return al_list(al_list(int64_t{1}, idx, rtid), al_list(int64_t{34}, idx, sh));
            }
          }();
          const auto mv_vd = al_if((vd == tr), [&]() { return al_list(al_list(int64_t{0}, lj)); }, [&]() { return al_list(al_list(int64_t{1}, vd, tr), al_list(int64_t{0}, lj)); });
          const auto fast = xa_append_fast(
            al_list(
              ni0,
              ni1,
              ni2,
              i3,
              i4,
              i5,
              al_list(int64_t{5}, xa_be_x64_invert_cc(cc), ls),
              al_list(int64_t{136}, b, o2, rtid)
            ),
            xa_append_fast(set_idx, mv_vd)
          );
          const auto slow = al_list(al_list(int64_t{0}, ls), i6, i8, i9, i10, al_list(int64_t{7}, lj));
          return al_list(fast, slow, r11, nk);
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_csf_rw(auto xs, std::string pfx, auto pshl, auto lt_m, auto ref_m, auto no_mv_ret_p, auto lv_ctx, int64_t kid, int64_t has_s, auto acc, auto stubs) {
  if (al_is_null(xs)) {
    if (al_is_null(stubs)) {
      return nullptr;
    } else {
      const auto rev_all = xa_rev_prepend(al_reverse(stubs), acc);
      if (has_s == int64_t{0}) {
        return al_reverse(rev_all);
      } else {
        return xa_be_x64_pp_abl_widen_rev(rev_all, nullptr);
      }
    }
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto hs1 = (((op == int64_t{6}) || (op == int64_t{8})) ? int64_t{1} : has_s);
    const auto h1 = al_if((op == int64_t{135}), [&]() { return xa_be_x64_pp_csf_v1_try(xs, pfx, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid); }, [&]() { return nullptr; });
    const auto h2 = [&]() -> AlVal {
      if (al_is_null(h1) &&
        (op == int64_t{42}) &&
        al_is_pair(pshl) &&
        (!(al_eq(al_head(pshl), al_sym("pend"))))) {
        return xa_be_x64_pp_csf_v2_try(xs, pfx, pshl, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid);
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_if(al_is_null(h1), [&]() { return h2; }, [&]() { return h1; });
    if (!al_is_null(hit)) {
      return xa_be_x64_pp_csf_rw(
        al_nth(int64_t{2}, hit),
        pfx,
        nullptr,
        lt_m,
        ref_m,
        no_mv_ret_p,
        lv_ctx,
        al_nth(int64_t{3}, hit),
        hs1,
        xa_rev_prepend(al_nth(int64_t{0}, hit), acc),
        xa_rev_prepend(al_nth(int64_t{1}, hit), stubs)
      );
    } else {
      return xa_be_x64_pp_csf_rw(
        r1,
        pfx,
        xa_be_x64_pp_csf_upd_shl(ins, pshl),
        lt_m,
        ref_m,
        no_mv_ret_p,
        lv_ctx,
        kid,
        hs1,
        al_cons(ins, acc),
        stubs
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_cmov_stlf_fwd(auto ir, auto no_mv_ret_p, auto lv_ctx) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir)) ||
    (!(xa_be_x64_pp_csf_last_nft_p(ir, int64_t{-1}))) ||
    xa_be_x64_pp_csf_frame_split_p(al_tail(ir), false)) {
    return ir;
  } else {
    const auto pfx = al_if(((al_head(al_head(ir)) == int64_t{0}) && al_is_str(al_nth(int64_t{1}, al_head(ir)))), [&]() { return al_nth(int64_t{1}, al_head(ir)); }, [&]() { return "fn"; });
    const auto lt_m = xa_be_x64_pp_dm120_lbl_map(ir, AlMap{});
    const auto ref_m = xa_be_x64_collect_ref_lbls(ir, AlMap{});
    const auto r = xa_be_x64_pp_csf_rw(
      ir,
      pfx,
      nullptr,
      lt_m,
      ref_m,
      no_mv_ret_p,
      lv_ctx,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr
    );
    if (al_is_null(r)) {
      return ir;
    } else {
      return r;
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_reloc_bridge(auto ir) {
  if (al_is_null(ir) || al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir))) {
    return ir;
  } else {
    return xa_be_x64_pp_rb_rounds(ir, int64_t{4});
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_demote_movsxd_rx32_ex(auto ir0, auto no_mv_ret_p, auto lv_ctx) {
  const auto lt_m = xa_be_x64_pp_dm120_lbl_map(ir0, AlMap{});
  return xa_be_x64_pp_dm120_rw(
    ir0,
    lt_m,
    xa_be_x64_collect_ref_lbls(ir0, AlMap{}),
    al_truthy(xa_be_x64_pp_has_indirect_lbl_p(ir0)),
    no_mv_ret_p,
    lv_ctx,
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_x64_pp_demote_movsxd_rx32(auto ir, auto no_mv_ret_p) {
  return xa_be_x64_pp_demote_movsxd_rx32_ex(
    xa_be_x64_pp_inv_br_rw(ir, nullptr),
    no_mv_ret_p,
    nullptr
  );
}

/// General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
/// When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
/// replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
/// eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
// local
[[nodiscard]] AlVal xa_be_x64_pp_tcj_scan(auto xs, auto m) {
  if (al_is_null(xs) ||
    al_is_null(al_tail(xs)) ||
    al_is_null(al_tail(al_tail(xs))) ||
    al_is_null(al_tail(al_tail(al_tail(xs))))) {
    return m;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto i3 = al_nth(int64_t{3}, xs);
    if ((al_head(i0) == int64_t{0}) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, i0))) &&
      ((al_head(i1) == int64_t{10}) ||
        (al_head(i1) == int64_t{22}) ||
        (al_head(i1) == int64_t{28}) ||
        (al_head(i1) == int64_t{263})) &&
      (al_head(i2) == int64_t{5}) &&
      (al_head(i3) == int64_t{7}) &&
      (!(al_equal(al_nth(int64_t{2}, i2), al_nth(int64_t{1}, i0)))) &&
      (!(al_equal(al_nth(int64_t{1}, i3), al_nth(int64_t{1}, i0))))) {
      return xa_be_x64_pp_tcj_scan(
        al_tail(xs),
        al_put(m, al_nth(int64_t{1}, i0), al_list(i1, i2, i3))
      );
    } else {
      return xa_be_x64_pp_tcj_scan(al_tail(xs), m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_tcj_rw(auto xs, auto m, int64_t rem, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((rem > int64_t{0}) && (op == int64_t{7}) && al_has(m, al_nth(int64_t{1}, ins))) {
      const auto tri = al_get(m, al_nth(int64_t{1}, ins));
      return xa_be_x64_pp_tcj_rw(
        al_tail(xs),
        m,
        al_fx_sub(rem, int64_t{1}),
        al_cons(al_nth(int64_t{2}, tri), al_cons(al_nth(int64_t{1}, tri), al_cons(al_nth(int64_t{0}, tri), acc)))
      );
    } else {
      return xa_be_x64_pp_tcj_rw(al_tail(xs), m, rem, al_cons(ins, acc));
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_thread_cmp_jmp(auto ir) {
  const auto m = xa_be_x64_pp_tcj_scan(ir, AlMap{});
  if (al_len(m) == int64_t{0}) {
    return ir;
  } else {
    return xa_be_x64_pp_tcj_rw(ir, m, int64_t{32}, nullptr);
  }
}

/// General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
/// Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
/// branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
/// so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
[[nodiscard]] AlVal xa_be_x64_pp_abl_scan(auto xs, int64_t idx, auto pos_m, auto back_m) {
  if (al_is_null(xs)) {
    return back_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_x64_pp_abl_scan(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        al_put(pos_m, al_nth(int64_t{1}, ins), idx),
        back_m
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) && al_has(pos_m, al_nth(int64_t{2}, ins))) {
      return xa_be_x64_pp_abl_scan(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        pos_m,
        al_put(back_m, al_nth(int64_t{2}, ins), true)
      );
    } else {
      return xa_be_x64_pp_abl_scan(al_tail(xs), al_fx_add(idx, int64_t{1}), pos_m, back_m);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_abl_widen_rev(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    return xa_be_x64_pp_abl_widen_rev(
      al_tail(xs),
      al_cons([&]() -> AlVal {
        if (op == int64_t{6}) {
          return al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
        } else if (op == int64_t{8}) {
          return al_list(int64_t{7}, al_nth(int64_t{1}, ins));
        } else {
          return ins;
        }
      }(), acc)
    );
  }
}

// local
[[nodiscard]] AlVal xa_be_x64_pp_abl_rw(auto xs, auto back_m, int64_t prev_op, int64_t chg, int64_t has_s, auto tight_aln, auto acc) {
  if (al_is_null(xs)) {
    if (chg == int64_t{0}) {
      return nullptr;
    } else if (has_s == int64_t{0}) {
      return al_reverse(acc);
    } else {
      return xa_be_x64_pp_abl_widen_rev(acc, nullptr);
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto hs1 = (((op == int64_t{6}) || (op == int64_t{8})) ? int64_t{1} : has_s);
    if ((op == int64_t{0}) &&
      al_has(back_m, al_nth(int64_t{1}, ins)) &&
      ((prev_op == int64_t{7}) ||
        (prev_op == int64_t{8}) ||
        (prev_op == int64_t{21}) ||
        (prev_op == int64_t{60}))) {
      const auto aln = al_if(al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(int64_t{1}, ins), al_tail(xs), int64_t{42})), [&]() { return tight_aln; }, [&]() { return sexp(int64_t{51}); });
      return xa_be_x64_pp_abl_rw(
        al_tail(xs),
        back_m,
        int64_t{0},
        int64_t{1},
        hs1,
        tight_aln,
        al_cons(ins, al_cons(aln, acc))
      );
    } else if ((op == int64_t{0}) &&
      al_has(back_m, al_nth(int64_t{1}, ins)) &&
      ((prev_op == int64_t{51}) ||
        ((al_head(tight_aln) == int64_t{267}) && (prev_op == int64_t{191}))) &&
      al_is_pair(acc) &&
      al_is_pair(al_tail(acc)) &&
      al_truthy([&]() -> AlVal {
        const auto pop = al_head(al_head(al_tail(acc)));
        return ((pop == int64_t{7}) || (pop == int64_t{8}) || (pop == int64_t{21}) || (pop == int64_t{60}));
      }()) &&
      al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(int64_t{1}, ins), al_tail(xs), int64_t{42}))) {
      return xa_be_x64_pp_abl_rw(
        al_tail(xs),
        back_m,
        int64_t{0},
        int64_t{1},
        hs1,
        tight_aln,
        al_cons(ins, al_cons(tight_aln, al_tail(acc)))
      );
    } else {
      return xa_be_x64_pp_abl_rw(al_tail(xs), back_m, op, chg, hs1, tight_aln, al_cons(ins, acc));
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_align_back_loops_ex(auto ir, auto align64_p) {
  const auto bm = xa_be_x64_pp_abl_scan(ir, int64_t{0}, AlMap{}, AlMap{});
  if (al_len(bm) == int64_t{0}) {
    return ir;
  } else {
    const auto r = xa_be_x64_pp_abl_rw(
      ir,
      bm,
      int64_t{-1},
      int64_t{0},
      int64_t{0},
      al_if(al_truthy(align64_p), [&]() { return sexp(int64_t{267}); }, [&]() { return sexp(int64_t{191}); }),
      nullptr
    );
    if (al_is_null(r)) {
      return ir;
    } else {
      return r;
    }
  }
}

[[nodiscard]] AlVal xa_be_x64_pp_align_back_loops(auto ir) {
  return xa_be_x64_pp_align_back_loops_ex(ir, nullptr);
}

