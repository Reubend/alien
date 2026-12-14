// [Alien pure view (cpp) | 122 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_be_wasm_diet_val_params(auto ps, auto acc);
[[nodiscard]] AlVal xa_be_wasm_diet_vec_stores(auto ps, auto off, auto acc);
[[nodiscard]] AlVal xa_be_wasm_strip_eb_step(auto x, auto strip_eb, auto strip_mb, auto k);
[[nodiscard]] AlVal xa_be_wasm_strip_eb_list(auto xs, auto acc, auto or_p, auto strip_eb, auto strip_mb, auto k);
[[nodiscard]] AlVal xa_be_wasm_strip_eb_cont(auto v, auto strip_eb, auto strip_mb, auto k);
[[nodiscard]] AlVal xa_be_wasm_eb_zb_loop(auto nms, auto base_fmap, auto ovrmap, auto strip_eb, auto strip_mb, auto acc);
[[nodiscard]] AlVal xa_be_wasm_find_fn(auto nm, auto fns);
[[nodiscard]] AlVal xa_be_wasm_build_rt_general(auto td, auto cmod, auto roots, auto own_base, auto bclo_refs0, auto bclo_tbl, auto caps0, auto ffi_fix_p, auto mcu_p);
[[nodiscard]] AlVal xa_be_wasm_insts_has_ps_p(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_be_wasm_blk_tag0_var(auto insts, auto i, auto n, auto cond_nm, auto bm, auto am, auto em);
[[nodiscard]] AlVal xa_be_wasm_insts_has_f64_p(auto insts, auto i, auto n);

/// Compact Wasm32 no-op Linux/multicore GC hook overrides, tight MCU old-gen sizing, and 2-gen weak-symbol sweeper.
/// Preserves the portable 2-generation GC so peak linear memory, large-live-heap churn, and `alien_wasm_gc_stress` match.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_gc_hooks(auto uses_syms, auto rt_set, auto compact_p) {
  const auto h0 = al_list(
    [&]() -> AlVal {
      if (al_truthy(uses_syms)) {
        return sexp(
          al_sym("routine"),
          "rt_w1s_gc_sweep_syms_2gen",
          sexp(
            sexp(al_sym("tc"), al_sym("i64")),
            sexp(al_sym("ns"), al_sym("i64")),
            sexp(al_sym("ne"), al_sym("i64")),
            sexp(al_sym("os"), al_sym("i64")),
            sexp(al_sym("oe"), al_sym("i64")),
            sexp(al_sym("is_maj"), al_sym("i64"))
          ),
          al_sym("->"),
          nullptr,
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("dirty"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_maj"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("dirty"), int64_t{1}), int64_t{0}),
                sexp(al_sym("ret"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("dirty"), int64_t{3}), int64_t{0}),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bkts"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("bkts"), int64_t{0}), sexp(al_sym("ret"))),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nsz"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                      ),
                      sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("osz"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                      ),
                      sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("bp"), al_sym("i64"), al_sym("bkts")),
                  sexp(al_sym("bend"), al_sym("i64"), sexp(al_sym("+"), al_sym("bkts"), int64_t{131072})),
                  sexp(al_sym("any_surv"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), al_sym("bp"), al_sym("bend")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cur"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("pa"), al_sym("i64"), al_sym("bp"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("nxt"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                                  int64_t{24}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("cur"), al_sym("ns")), al_sym("nsz")),
                                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("cur"), al_sym("os")), al_sym("osz"))
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("hdr"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(sexp(al_sym("mv"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}))),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("pa")),
                                      int64_t{0},
                                      al_sym("mv")
                                    ),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("mv")),
                                      int64_t{24},
                                      al_sym("nxt")
                                    ),
                                    sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("mv"), int64_t{24})),
                                    sexp(al_sym("set!"), al_sym("any_surv"), int64_t{1})
                                  ),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pa")),
                                    int64_t{0},
                                    al_sym("nxt")
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
                            ),
                            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("+"), al_sym("bp"), int64_t{8}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(
                    al_sym("tc-store"),
                    al_sym("weak-sym-dirty"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                      int64_t{2},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("weak-sym-dirty"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("weak-sym-dirty"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("any_surv"), int64_t{0}),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dirty"), int64_t{2}), int64_t{0})
                        ),
                        int64_t{2},
                        int64_t{0}
                      )
                    )
                  )
                )
              )
            )
          )
        );
      } else {
        return sexp(
          al_sym("routine"),
          "rt_w1s_gc_sweep_syms_2gen",
          sexp(
            sexp(al_sym("tc"), al_sym("i64")),
            sexp(al_sym("ns"), al_sym("i64")),
            sexp(al_sym("ne"), al_sym("i64")),
            sexp(al_sym("os"), al_sym("i64")),
            sexp(al_sym("oe"), al_sym("i64")),
            sexp(al_sym("is_maj"), al_sym("i64"))
          ),
          al_sym("->"),
          nullptr,
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(al_sym("ret"))
        );
      }
    }(),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_sweep",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_sweep",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_pool_op",
      sexp(
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_drop_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_worker_slab_alloc",
      sexp(
        sexp(al_sym("totb"), al_sym("i64")),
        sexp(al_sym("sub"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_mark",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_mark_in",
      sexp(sexp(al_sym("tab"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_ok",
      sexp(sexp(al_sym("ns"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_pfree_large_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_alloc", al_sym("sz"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_leave",
      sexp(sexp(al_sym("os"), al_sym("i64")), sexp(al_sym("oe"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ring_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_thp_hint",
      sexp(
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("skip"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_thp_hint_heap",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_env_old_va_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_max_heap_cap_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_max_heap_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_soft0",
      sexp(sexp(al_sym("nsz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), al_sym("nsz"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_soft_end",
      sexp(sexp(al_sym("ns"), al_sym("i64")), sexp(al_sym("ne"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), al_sym("ne"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_next_end",
      sexp(
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("surv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), al_sym("ne"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_lift",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_unsoft",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), sexp(al_sym("hl-get")))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_grow_pf",
      sexp(sexp(al_sym("lo"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_unmap",
      sexp(sexp(al_sym("ns"), al_sym("i64")), sexp(al_sym("ne"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("munmap"),
          al_sym("ns"),
          sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_soft_oe",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), al_sym("oe"))
    ),
    [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return sexp(
          al_sym("routine"),
          "rt_w1s_old_init_sz",
          sexp(sexp(al_sym("sz"), al_sym("i64")), sexp(al_sym("nsz"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("need_sz"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sz"), int64_t{4095}), int64_t{-4096})
              ),
              sexp(al_sym("b0"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nsz"), int64_t{1})),
              sexp(
                al_sym("base_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("b0"), int64_t{131072}),
                  al_sym("b0"),
                  int64_t{131072}
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("base_sz"), al_sym("need_sz")),
                al_sym("need_sz"),
                al_sym("base_sz")
              )
            )
          )
        );
      } else {
        return sexp(
          al_sym("routine"),
          "rt_w1s_old_init_sz",
          sexp(sexp(al_sym("sz"), al_sym("i64")), sexp(al_sym("nsz"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("need_sz"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sz"), int64_t{4095}), int64_t{-4096})
              ),
              sexp(
                al_sym("base_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("nsz"), int64_t{1048576}),
                  al_sym("nsz"),
                  int64_t{1048576}
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("base_sz"), al_sym("need_sz")),
                al_sym("need_sz"),
                al_sym("base_sz")
              )
            )
          )
        );
      }
    }(),
    [&]() -> AlVal {
      if (al_truthy(compact_p)) {
        return sexp(
          al_sym("routine"),
          "rt_w1s_req_room",
          sexp(sexp(al_sym("req"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(al_sym("ret"), al_sym("req"))
        );
      } else {
        return sexp(
          al_sym("routine"),
          "rt_w1s_req_room",
          sexp(sexp(al_sym("req"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(al_sym("ret"), sexp(al_sym("shl"), al_sym("req"), int64_t{2}))
        );
      }
    }(),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_keep",
      sexp(
        sexp(al_sym("new_sz"), al_sym("i64")),
        sexp(al_sym("live_o"), al_sym("i64")),
        sexp(al_sym("req"), al_sym("i64")),
        sexp(al_sym("young"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("yz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("young"), al_sym("nsz")),
              al_sym("young"),
              al_sym("nsz")
            )
          ),
          sexp(
            al_sym("k0"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shl"), al_sym("live_o"), int64_t{1}),
                sexp(al_sym("call"), "rt_w1s_req_room", al_sym("req"))
              ),
              int64_t{4096}
            )
          ),
          sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("semi-size"))),
          sexp(
            al_sym("k1"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("semi"), al_sym("k0")),
                al_sym("semi"),
                al_sym("k0")
              ),
              al_sym("yz")
            )
          ),
          sexp(
            al_sym("keep0"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("k1"), int64_t{4095}), int64_t{-4096})
          ),
          sexp(
            al_sym("min_k"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("live_o"), al_sym("req")), int64_t{4095}),
              int64_t{-4096}
            )
          ),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("keep0"), al_sym("min_k")),
              al_sym("min_k"),
              al_sym("keep0")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("keep"), al_sym("new_sz")),
            al_sym("keep"),
            al_sym("new_sz")
          )
        )
      )
    )
  );
  if (!(al_is_null(al_get(rt_set, "rt_w1s_gc_scan_major_loop")))) {
    return al_cons(sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_major_loop_sbin",
      sexp(
        sexp(al_sym("scan_s"), al_sym("i64")),
        sexp(al_sym("to_p_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_gc_scan_major_loop",
        al_sym("scan_s"),
        al_sym("to_p_in"),
        al_sym("ns"),
        al_sym("nsz"),
        al_sym("os"),
        al_sym("osz")
      )
    ), h0);
  } else {
    return h0;
  }
}

/// Compact single-threaded Wasm32 symbol interner core routines (hash, hit probe, arena-safe old-gen alloc, `rt_intern_buf*`).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_sym_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_sym_hash",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                )
              ),
              sexp(
                al_sym("c"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("c0"), int64_t{65}),
                    sexp(al_sym("<="), al_sym("c0"), int64_t{90})
                  ),
                  sexp(al_sym("+"), al_sym("c0"), int64_t{32}),
                  al_sym("c0")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h"), al_sym("c")),
                int64_t{1099511628211LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("xor"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{33}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_intern_hit",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bkts"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("bkts"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{16383}), int64_t{3})
                )
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{16}
              ),
              al_sym("h")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                    int64_t{2}
                  )
                ),
                sexp(
                  al_sym("nlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("nm")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nlen"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("eqp"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("c0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("k"))
                          )
                        ),
                        sexp(
                          al_sym("c"),
                          al_sym("i64"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym(">="), al_sym("c0"), int64_t{65}),
                              sexp(al_sym("<="), al_sym("c0"), int64_t{90})
                            ),
                            sexp(al_sym("+"), al_sym("c0"), int64_t{32}),
                            al_sym("c0")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          al_sym("c"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("nm"), int64_t{16})),
                              al_sym("k")
                            )
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("eqp"), int64_t{0}),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("eqp"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{3}))
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{24}
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_str_wasm",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_str_alloc", al_sym("n"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), int64_t{16}), int64_t{7}),
              int64_t{-8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_old_alloc", al_sym("sz"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sz"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_link_wasm",
      sexp(sexp(al_sym("nm"), al_sym("val")), sexp(al_sym("h"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("in_ar"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("in_ar"), int64_t{0}),
              sexp(al_sym("call"), "rt_old_alloc", int64_t{32}),
              sexp(al_sym("call"), "rt_alloc", int64_t{32})
            )
          ),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("slot_a"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0}
              ),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{16383}), int64_t{3})
            )
          ),
          sexp(
            al_sym("head"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot_a")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8216}),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("nm")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("h")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("head")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot_a")),
          int64_t{0},
          al_sym("p")
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("weak-sym-dirty"),
          sexp(
            al_sym("or"),
            sexp(al_sym("tc-load"), al_sym("weak-sym-dirty")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("in_ar"), int64_t{0}),
              int64_t{2},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_buf_ptr",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_wasm_sym_hash", al_sym("buf"), al_sym("n"))
          ),
          sexp(
            al_sym("hit"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_wasm_intern_hit", al_sym("buf"), al_sym("n"), al_sym("h"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("hit")), int64_t{7}),
          sexp(al_sym("ret"), al_sym("hit"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_intern_link_wasm",
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
              int64_t{0}
            ),
            al_sym("h")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("n"), int64_t{512}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                    )
                  ),
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("c0"), int64_t{65}),
                        sexp(al_sym("<="), al_sym("c0"), int64_t{90})
                      ),
                      sexp(al_sym("+"), al_sym("c0"), int64_t{32}),
                      al_sym("c0")
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("tmp"),
                  al_sym("i"),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_intern_str_wasm", al_sym("n"))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                al_sym("tmp"),
                al_sym("n")
              ),
              sexp(al_sym("tailcall"), "rt_intern_link_wasm", al_sym("nm"), al_sym("h"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nm"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_intern_str_wasm", al_sym("n"))
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("c0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("i"))
                  )
                ),
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("c0"), int64_t{65}),
                      sexp(al_sym("<="), al_sym("c0"), int64_t{90})
                    ),
                    sexp(al_sym("+"), al_sym("c0"), int64_t{32}),
                    al_sym("c0")
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                al_sym("i"),
                sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(al_sym("tailcall"), "rt_intern_link_wasm", al_sym("nm"), al_sym("h"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_intern_buf",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_intern_buf_ptr", al_sym("buf"), al_sym("n"))
    )
  );
}

/// Compact single-threaded Wasm32 symbol string/range entrypoints and startup blob initializers.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_sym_routines(auto has_cstr_num) {
  const auto tail = sexp(
    sexp(
      al_sym("routine"),
      "rt_b_string_to_symbol",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("slen"), int64_t{512}),
            sexp(
              al_sym("tailcall"),
              "rt_intern_buf_ptr",
              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16}),
              al_sym("slen")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_sym_hash",
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16}),
                  al_sym("slen")
                )
              ),
              sexp(
                al_sym("hit"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_wasm_intern_hit",
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16}),
                  al_sym("slen"),
                  al_sym("h")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("hit")), int64_t{7}),
              sexp(al_sym("ret"), al_sym("hit"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nm"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_intern_str_wasm", al_sym("slen"))
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("src"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nm")), int64_t{2}),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("c0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("src")), al_sym("i"))
                        )
                      ),
                      sexp(
                        al_sym("c"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("c0"), int64_t{65}),
                            sexp(al_sym("<="), al_sym("c0"), int64_t{90})
                          ),
                          sexp(al_sym("+"), al_sym("c0"), int64_t{32}),
                          al_sym("c0")
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("dst")),
                      al_sym("i"),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_intern_link_wasm", al_sym("nm"), al_sym("h"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_str_range_to_sym",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("i"), al_sym("val")),
        sexp(al_sym("j"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
          sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
            sexp(al_sym("bstr"), al_sym("val"), al_sym("s")),
            sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("slen"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("slen"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("bstr"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("off"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("slen"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
              sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rlen"), int64_t{512}),
              sexp(
                al_sym("tailcall"),
                "rt_intern_buf_ptr",
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                    sexp(al_sym("+"), int64_t{16}, al_sym("off"))
                  ),
                  al_sym("si")
                ),
                al_sym("rlen")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tmp"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("rlen")))),
              sexp(
                al_sym("memcpy"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tmp")), int64_t{2}),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                      sexp(al_sym("+"), int64_t{16}, al_sym("off"))
                    ),
                    al_sym("si")
                  )
                ),
                al_sym("rlen")
              ),
              sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("tmp"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_init_syms_wasm",
      sexp(
        sexp(al_sym("slots"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("blob"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("p"), al_sym("i64"), al_sym("blob"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                )
              ),
              sexp(
                al_sym("sv"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_intern_buf_ptr",
                  sexp(al_sym("+"), al_sym("p"), int64_t{4}),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
              ),
              int64_t{0},
              al_sym("sv")
            ),
            sexp(
              al_sym("set!"),
              al_sym("p"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p"), int64_t{4}), al_sym("n"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    )
  );
  return xa_append_fast(
    xa_be_wasm_diet_sym_core(),
    [&]() -> AlVal {
      if (al_truthy(has_cstr_num)) {
        return al_cons(sexp(
          al_sym("routine"),
          "rt_init_bigs_wasm",
          sexp(
            sexp(al_sym("slots"), al_sym("i64")),
            sexp(al_sym("cnt"), al_sym("i64")),
            sexp(al_sym("blob"), al_sym("i64"))
          ),
          al_sym("->"),
          nullptr,
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("p"), al_sym("i64"), al_sym("blob"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("bv"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_cstr_to_num",
                      sexp(al_sym("+"), al_sym("p"), int64_t{4}),
                      al_sym("n")
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("slots"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  int64_t{0},
                  al_sym("bv")
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("p"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p"), int64_t{4}), al_sym("n"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ), tail);
      } else {
        return tail;
      }
    }()
  );
}

/// Compact Wasm32 `rt_init_main_tc` routine: skips `rt_sym_buckets`/`rt_intern_buf` when `uses-syms` is nil,
/// skips unused nursery mmap when `uses-heap` is nil, and skips high-TC (>4 KiB) FFI slots in 1-page MCU mode.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_init_tc_routine(auto uses_syms, auto uses_heap, auto mcu_p) {
  return xa_append_fast(
    al_list(
      al_sym("routine"),
      "rt_init_main_tc",
      sexp(
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv"), al_sym("i64")),
        sexp(al_sym("nursery_bytes"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      [&]() -> AlVal {
        if (al_truthy(uses_heap)) {
          return sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nur"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon_raw", al_sym("nursery_bytes"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("nur"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("nur"), int64_t{-4096})
              ),
              sexp(al_sym("call-void"), "rt_pal_exit", int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
              int64_t{0},
              al_sym("nursery_bytes")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("end"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("nur"), al_sym("nursery_bytes"))
                )
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("nur")),
              sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("end")),
              sexp(al_sym("tc-store"), al_sym("nursery-size"), al_sym("nursery_bytes")),
              sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("nursery_bytes")),
              sexp(al_sym("tc-store"), al_sym("ffi-saved-hp"), al_sym("nur")),
              sexp(al_sym("tc-store"), al_sym("ffi-saved-hl"), al_sym("end")),
              sexp(al_sym("hp-set"), al_sym("nur")),
              sexp(al_sym("hl-set"), al_sym("end"))
            )
          );
        } else {
          return sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
            int64_t{0},
            al_sym("nursery_bytes")
          );
        }
      }(),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
        int64_t{0},
        int64_t{-7046029254386353131LL}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
        int64_t{0},
        sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_str_empty"), int64_t{2})
      ),
      [&]() -> AlVal {
        if (al_truthy(uses_syms)) {
          return sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tab"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_pal_mmap_anon_raw", int64_t{135168})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("tab"), int64_t{-4096})
                ),
                sexp(al_sym("call-void"), "rt_pal_exit", int64_t{1})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
                int64_t{0},
                al_sym("tab")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tv"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_intern_buf_ptr",
                    sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_wasm_static_str_t"), int64_t{16}),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
                int64_t{0},
                al_sym("tv")
              )
            )
          );
        } else {
          return sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_wasm_static_sym_t")),
              int64_t{8},
              sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_wasm_static_str_t"), int64_t{2})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
              int64_t{0},
              sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_wasm_static_sym_t"), int64_t{3})
            )
          );
        }
      }()
    ),
    [&]() -> AlVal {
      if (al_truthy(mcu_p)) {
        return nullptr;
      } else {
        return sexp(
          sexp(al_sym("tc-store"), al_sym("ffi-saved-hp"), sexp(al_sym("hp-get"))),
          sexp(al_sym("tc-store"), al_sym("ffi-saved-hl"), sexp(al_sym("hl-get"))),
          sexp(al_sym("tc-store"), al_sym("ffi-tramp-prev"), int64_t{1})
        );
      }
    }()
  );
}

/// Compact `rt_b_number_to_string` (dropping the 2.4 KiB `rt_d_w1n_i100_strs` table and pruning `rt_w1n_fmt_big` when
/// `has-big` is false), plus a compact loop `rt_w1n_fmt_u64` under `--wasm-compact` (dropping ~4.4 KiB of unrolled helpers).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_fmt_num_routines(auto has_big, auto compact_p) {
  const auto n2s = al_list(
    al_sym("routine"),
    "rt_b_number_to_string",
    sexp(sexp(al_sym("n"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{63})),
            sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1n_fmt_u64",
            sexp(al_sym("-"), sexp(al_sym("xor"), al_sym("x"), al_sym("mask")), al_sym("mask")),
            sexp(al_sym("and"), al_sym("mask"), int64_t{1})
          )
        )
      ),
      [&]() -> AlVal {
        if (al_truthy(has_big)) {
          return sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{6}),
            sexp(al_sym("tailcall"), "rt_w1n_fmt_big", al_sym("n"))
          );
        } else {
          return sexp(al_sym("set!"), al_sym("w"), al_sym("w"));
        }
      }(),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  );
  if (!al_truthy(compact_p)) {
    return al_list(n2s);
  } else {
    return al_list(
      n2s,
      sexp(
        al_sym("routine"),
        "rt_w1n_fmt_u64",
        sexp(sexp(al_sym("u"), al_sym("i64")), sexp(al_sym("neg"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tmp"), al_sym("i64"), al_sym("u")),
            sexp(
              al_sym("nd"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                int64_t{2},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("tmp"), int64_t{10}),
            sexp(al_sym("set!"), al_sym("nd"), sexp(al_sym("+"), al_sym("nd"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("tmp"), sexp(al_sym("udiv"), al_sym("tmp"), int64_t{10}))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("nd"))),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(al_sym("rem"), al_sym("i64"), al_sym("u")),
              sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nd"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>="), al_sym("rem"), int64_t{10}),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                al_sym("idx"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i8"),
                  sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("rem"), int64_t{10}), int64_t{48})
                )
              ),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("udiv"), al_sym("rem"), int64_t{10})),
              sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
              al_sym("idx"),
              sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("rem"), int64_t{48}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    );
  }
}

/// Compact Wasm32 `rt_crc32c_sw` building its 4x256 slice-by-4 Castagnoli table lazily in BSS (0 B in `.data`, full speed).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_crc32c_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_crc32c_sw",
      sexp(
        sexp(al_sym("seed"), al_sym("i64")),
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("len"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_wasm_crc32c_tab"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_wasm_crc32c_init")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("c"), al_sym("i64"), al_sym("i")),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), int64_t{8}),
                  sexp(
                    al_sym("set!"),
                    al_sym("c"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("c"), int64_t{1}), int64_t{0}),
                      sexp(al_sym("xor"), sexp(al_sym("shr"), al_sym("c"), int64_t{1}), int64_t{2197175160LL}),
                      sexp(al_sym("shr"), al_sym("c"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("tab")),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("c"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), int64_t{256}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("c0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("tab")),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{2})
                      )
                    )
                  ),
                  sexp(
                    al_sym("c1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("shr"), al_sym("c0"), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("tab")),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("c0"), int64_t{255}), int64_t{2})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("c2"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("shr"), al_sym("c1"), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("tab")),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("c1"), int64_t{255}), int64_t{2})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("c3"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("shr"), al_sym("c2"), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("tab")),
                          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("c2"), int64_t{255}), int64_t{2})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{1024})),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("c1"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{2048})),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("c2"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{3072})),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{2}),
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("c3"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_wasm_crc32c_init")),
              int64_t{0},
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("crc"),
              al_sym("i64"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("and"), al_sym("seed"), int64_t{4294967295LL}),
                int64_t{4294967295LL}
              )
            ),
            sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), int64_t{3}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("lim4")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    al_sym("crc"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("base")),
                        al_sym("pos")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("t3"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{3072})),
                      sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("w"), int64_t{255}), int64_t{2})
                    )
                  )
                ),
                sexp(
                  al_sym("t2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{2048})),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{8}), int64_t{255}),
                        int64_t{2}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("t1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{1024})),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{16}), int64_t{255}),
                        int64_t{2}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("t0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("tab")),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("w"), int64_t{24}), int64_t{255}),
                        int64_t{2}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("crc"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("xor"), al_sym("t3"), al_sym("t2")),
                  sexp(al_sym("xor"), al_sym("t1"), al_sym("t0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{4}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("len")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("base")),
                      al_sym("pos")
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("crc"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("crc"), int64_t{8}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("tab")),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("and"), sexp(al_sym("xor"), al_sym("crc"), al_sym("b")), int64_t{255}),
                        int64_t{2}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("and"), al_sym("crc"), int64_t{4294967295LL}),
              int64_t{4294967295LL}
            )
          )
        )
      )
    )
  );
}

/// Compact Wasm32 `rt_b_error` formatting multi-argument user errors without native actor/JIT sandbox hooks,
/// plus `rt_wasm_error_str` and compact outlined guard helpers.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_error_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_error_str",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_err_pfx")
      ),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
      sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_tag2",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
          int64_t{2}
        ),
        sexp(al_sym("call-void"), "rt_err_type")
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_pair",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_err_pair")
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_sub",
      sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("sub"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              al_sym("sub")
            )
          ),
          sexp(al_sym("call-void"), "rt_err_type")
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_vref0",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
              int64_t{248}
            ),
            int64_t{104}
          ),
          sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("p"), int64_t{16})),
          sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("p"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_vref1",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_b_vec_ref",
        al_sym("v"),
        sexp(al_sym("i64->val"), int64_t{8})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_match_adt2",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("vlen"), al_sym("val")),
        sexp(al_sym("t0"), al_sym("i64")),
        sexp(al_sym("t1"), al_sym("i64")),
        sexp(al_sym("ma"), al_sym("val")),
        sexp(al_sym("mf"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("lf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vlen")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("lf"), int64_t{8}),
          sexp(al_sym("call-void"), "rt_wasm_error_str", al_sym("mf"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tg"),
              al_sym("i64"),
              sexp(al_sym("val->i64"), sexp(al_sym("call"), "rt_wasm_vref0", al_sym("v")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), al_sym("t0")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("lf"), int64_t{16}),
                sexp(al_sym("call-void"), "rt_wasm_error_str", al_sym("ma"))
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), al_sym("t1")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("lf"), int64_t{16}),
                sexp(al_sym("call-void"), "rt_wasm_error_str", al_sym("ma"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("call-void"), "rt_wasm_error_str", al_sym("mf")),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_i64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_err_i64_val", al_sym("v"))
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_int",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_err_not_num")
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_tag_msg",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("tg"), al_sym("i64")),
        sexp(al_sym("msg"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
          al_sym("tg")
        ),
        sexp(al_sym("call-void"), "rt_wasm_error_str", al_sym("msg"))
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_struct",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("len_fx"), al_sym("i64")),
        sexp(al_sym("sym"), al_sym("val"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{104}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{8}
                ),
                int64_t{3}
              ),
              al_sym("len_fx")
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{16}
                )
              ),
              sexp(al_sym("val->i64"), al_sym("sym"))
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_sym("call-void"), "rt_wasm_error_str", sexp(al_sym("data"), "rt_d_msg_type")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_chk_adt",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo_w"), al_sym("i64")),
        sexp(al_sym("hi_w"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{104}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("lfx"),
                al_sym("i64"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{8}
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("lfx"), int64_t{8}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("t0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                        int64_t{16}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("t0"), int64_t{7}), int64_t{0}),
                    sexp(al_sym(">="), al_sym("t0"), al_sym("lo_w")),
                    sexp(al_sym("<"), al_sym("t0"), al_sym("hi_w"))
                  ),
                  sexp(al_sym("ret"), al_sym("lfx"))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_wasm_error_str", sexp(al_sym("data"), "rt_d_msg_type")),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_f64_from_num",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(al_sym("i64->f64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                ),
                int64_t{216}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("ret"), al_sym("x"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("f"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("x")))),
            sexp(al_sym("tailcall"), "rt_f64_box", al_sym("f"))
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_error",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_restore_heap_regs"),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          int64_t{2},
          sexp(al_sym("data"), "rt_d_err_pfx")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_msg_error")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("i"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_sp"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("a"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{7}),
                    int64_t{2}
                  ),
                  al_sym("a"),
                  sexp(al_sym("call"), "rt_b_format_sexp", al_sym("a"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("s"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_err_vsz",
      sexp(sexp(al_sym("mx"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_restore_heap_regs"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("not"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("mx"), int64_t{33554432}),
            sexp(al_sym("=="), al_sym("mx"), int64_t{134217724}),
            sexp(al_sym("=="), al_sym("mx"), int64_t{268435456})
          )
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob")
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_err_pfx")
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_ef_vsz1")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("idx"), al_sym("i64"), int64_t{16}),
          sexp(al_sym("u"), al_sym("i64"), al_sym("mx"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("u"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("-"), al_sym("idx"), int64_t{1})),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("buf"),
            al_sym("idx"),
            sexp(
              al_sym("trunc"),
              al_sym("i8"),
              sexp(al_sym("+"), sexp(al_sym("urem"), al_sym("u"), int64_t{10}), int64_t{48})
            )
          ),
          sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("udiv"), al_sym("u"), int64_t{10}))
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_all",
          int64_t{2},
          sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("buf")), al_sym("idx")),
          sexp(al_sym("-"), int64_t{16}, al_sym("idx"))
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_write_cstr",
        int64_t{2},
        sexp(al_sym("data"), "rt_d_ef_vsz2")
      ),
      sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
      sexp(al_sym("ret"))
    )
  );
}

/// Build one subtype branch for `rt_err_i64_msg` when `caps` has `k`, else a no-op.
// local
[[nodiscard]] AlVal xa_be_wasm_i64_sub_arms(auto spec, auto caps, auto acc) {
  if (al_is_null(spec)) {
    return al_reverse(al_cons(sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_obj")), acc));
  } else {
    const auto e = al_head(spec);
    return xa_be_wasm_i64_sub_arms(
      al_tail(spec),
      caps,
      [&]() -> AlVal {
        if (al_truthy(al_get(caps, al_nth(int64_t{0}, e)))) {
          return al_cons(al_list(
            al_sym("if"),
            al_list(al_sym("=="), al_sym("sub"), al_nth(int64_t{1}, e)),
            al_list(al_sym("ret"), al_list(al_sym("data"), al_nth(int64_t{2}, e)))
          ), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Subtype-pruned `rt_err_i64_msg` omitting unconstructible subtype error strings from closed-world `.data`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_err_i64_routine(auto caps) {
  const auto st_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-f64s")) || al_truthy(al_get(caps, "has-i64s"))) {
      return sexp(
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152})
          ),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_struct"))
        )
      );
    } else {
      return nullptr;
    }
  }();
  const auto subs = xa_be_wasm_i64_sub_arms(
    sexp(
      sexp("has-vec", int64_t{104}, "rt_d_msg_i64ty_vec"),
      sexp("has-f32v", int64_t{88}, "rt_d_msg_i64ty_f32v"),
      sexp("has-i64v", int64_t{136}, "rt_d_msg_i64ty_i64v"),
      sexp("has-map", int64_t{168}, "rt_d_msg_i64ty_map"),
      sexp("has-i32v", int64_t{184}, "rt_d_msg_i64ty_i32v"),
      sexp("has-slice", int64_t{200}, "rt_d_msg_i64ty_slice"),
      sexp("has-f64", int64_t{216}, "rt_d_msg_i64ty_f64"),
      sexp("has-u8v", int64_t{248}, "rt_d_msg_i64ty_u8v"),
      sexp("has-f64v", int64_t{56}, "rt_d_msg_i64ty_f64v"),
      sexp("has-pid", int64_t{72}, "rt_d_msg_i64ty_pid")
    ),
    caps,
    st_arm
  );
  return al_list(
    al_sym("routine"),
    "rt_err_i64_msg",
    sexp(sexp(al_sym("w"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
      [&]() -> AlVal {
        if (al_truthy(al_get(caps, "has-big"))) {
          return sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ovf"))
          );
        } else {
          return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
        }
      }(),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_int"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_pair"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_str"))
      ),
      [&]() -> AlVal {
        if (al_truthy(al_get(caps, "uses-syms"))) {
          return sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_sym"))
          );
        } else {
          return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
        }
      }(),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_fn"))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
        al_list(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("w"), int64_t{4096}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_obj")),
          al_cons(al_sym("let"), al_cons(sexp(
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              )
            )
          ), subs))
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_i64ty_nil"))
    )
  );
}

/// Compact Wasm32 `rt_w1d_has_nan` (returns 0 when no float subtypes exist; DAG/cycle-safe compact scan otherwise).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_has_nan_routines(auto has_flt) {
  if (!al_truthy(has_flt)) {
    return sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_has_nan",
        sexp(sexp(al_sym("root_w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_self_fast",
        sexp(sexp(al_sym("w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"), int64_t{1})
      )
    );
  } else {
    return sexp(
      sexp(
        al_sym("routine"),
        "rt_wasm_nan_vis",
        sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("st"), al_sym("ptr"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("vp"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
            ),
            sexp(
              al_sym("vc"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            ),
            sexp(
              al_sym("vl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("+"), al_sym("vl"), al_sym("vl")), al_sym("vc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("vc"), int64_t{64}),
                    int64_t{512},
                    sexp(al_sym("shl"), al_sym("vc"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("nv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    sexp(al_sym("shl"), al_sym("nc"), int64_t{3}),
                    int64_t{3},
                    int64_t{34},
                    int64_t{-1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("nv"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("nv"), int64_t{-4096})
                ),
                sexp(al_sym("ret"), int64_t{-1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("nm"), al_sym("i64"), sexp(al_sym("-"), al_sym("nc"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("vc")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("k"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("vp")),
                          al_sym("j"),
                          int64_t{8},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("k"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("sl"),
                            al_sym("i64"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("*"),
                                sexp(al_sym("shr"), al_sym("k"), int64_t{3}),
                                int64_t{-7046029254386353131LL}
                              ),
                              al_sym("nm")
                            )
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("nv")),
                              al_sym("sl"),
                              int64_t{8},
                              int64_t{0}
                            ),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("sl"),
                            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sl"), int64_t{1}), al_sym("nm"))
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("nv")),
                          al_sym("sl"),
                          int64_t{8},
                          int64_t{0},
                          al_sym("k")
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("vc"), int64_t{64}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("vp"),
                  sexp(al_sym("shl"), al_sym("vc"), int64_t{3})
                )
              ),
              sexp(al_sym("set!"), al_sym("vp"), al_sym("nv")),
              sexp(al_sym("set!"), al_sym("vc"), al_sym("nc")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{0}, al_sym("vp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{8}, al_sym("vc"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("msk"), al_sym("i64"), sexp(al_sym("-"), al_sym("vc"), int64_t{1})),
              sexp(
                al_sym("sl"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("shr"), al_sym("w"), int64_t{3}),
                    int64_t{-7046029254386353131LL}
                  ),
                  al_sym("msk")
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("vp")),
                      al_sym("sl"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("e"), al_sym("w")),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("e"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("vp")),
                      al_sym("sl"),
                      int64_t{8},
                      int64_t{0},
                      al_sym("w")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("st"),
                      int64_t{16},
                      sexp(al_sym("+"), al_sym("vl"), int64_t{1})
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("sl"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sl"), int64_t{1}), al_sym("msk"))
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_wasm_nan_push",
        sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("st"), al_sym("ptr"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{1}),
              sexp(al_sym("!="), al_sym("tg"), int64_t{5})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
              ),
              sexp(
                al_sym("sc"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
              ),
              sexp(
                al_sym("sl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("sl"), al_sym("sc")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("nc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sc"), int64_t{64}),
                      int64_t{512},
                      sexp(al_sym("shl"), al_sym("sc"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("ns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      sexp(al_sym("shl"), al_sym("nc"), int64_t{3}),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("ns")),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  sexp(al_sym("shl"), al_sym("sl"), int64_t{3})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("sc"), int64_t{64}),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("sp"),
                    sexp(al_sym("shl"), al_sym("sc"), int64_t{3})
                  )
                ),
                sexp(al_sym("set!"), al_sym("sp"), al_sym("ns")),
                sexp(al_sym("set!"), al_sym("sc"), al_sym("nc")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{24}, al_sym("sp")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{32}, al_sym("sc"))
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              al_sym("sl"),
              int64_t{8},
              int64_t{0},
              al_sym("w")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{40},
              sexp(al_sym("+"), al_sym("sl"), int64_t{1})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_has_nan",
        sexp(sexp(al_sym("root_w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tg0"), al_sym("i64"), sexp(al_sym("and"), al_sym("root_w"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tg0"), int64_t{1}),
              sexp(al_sym("!="), al_sym("tg0"), int64_t{5})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("vbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
              sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(al_sym("res"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("memset"),
              al_sym("vbuf"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{512}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("vbuf"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{8}, int64_t{64}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{16}, int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("st"),
              int64_t{24},
              sexp(al_sym("ptr->i64"), al_sym("sbuf"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{32}, int64_t{64}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{40}, int64_t{1}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sbuf"), int64_t{0}, al_sym("root_w")),
            sexp(
              al_sym("while"),
              sexp(
                al_sym(">"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40}),
                int64_t{0}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sl"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{40}),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})),
                      al_sym("sl"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("cur"), int64_t{7}))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{40}, al_sym("sl")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("vr"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_wasm_nan_vis", al_sym("cur"), al_sym("st"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("vr"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("vr"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("pp"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("call"),
                                "rt_wasm_nan_push",
                                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16}),
                                al_sym("st")
                              ),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("call"),
                                "rt_wasm_nan_push",
                                sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8}),
                                al_sym("st")
                              ),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                            sexp(al_sym("break"))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("op"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("hdr"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
                        ),
                        sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fv"),
                              al_sym("f64"),
                              sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                              sexp(al_sym("break"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{120})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("vr"),
                                al_sym("i64"),
                                sexp(al_sym("call"), "rt_wasm_nan_vis", al_sym("cur"), al_sym("st"))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("vr"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                                sexp(al_sym("break"))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("vr"), int64_t{0}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("n"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                                      sexp(
                                        al_sym("shr"),
                                        sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                                        int64_t{3}
                                      ),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                    )
                                  ),
                                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                                    sexp(
                                      al_sym("!="),
                                      sexp(
                                        al_sym("call"),
                                        "rt_wasm_nan_push",
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8}),
                                        al_sym("st")
                                      ),
                                      int64_t{0}
                                    )
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                                    sexp(al_sym("break"))
                                  )
                                ),
                                sexp(
                                  al_sym("while"),
                                  sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("fv"),
                                        al_sym("f64"),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                                          sexp(
                                            al_sym("f32->f64"),
                                            sexp(al_sym("loadx"), al_sym("f32"), al_sym("op"), al_sym("k"), int64_t{4}, int64_t{16})
                                          ),
                                          sexp(al_sym("loadx"), al_sym("f64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                                        sexp(al_sym("break"))
                                      )
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                                ),
                                sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break")))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("rh"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym(">"),
                                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8}),
                                    int64_t{0}
                                  ),
                                  sexp(al_sym("!="), al_sym("rh"), int64_t{7})
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("!="),
                                    sexp(al_sym("call"), "rt_wasm_nan_push", al_sym("rh"), al_sym("st")),
                                    int64_t{0}
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                                    sexp(al_sym("break"))
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                                sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("vr"),
                                    al_sym("i64"),
                                    sexp(al_sym("call"), "rt_wasm_nan_vis", al_sym("cur"), al_sym("st"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("<"), al_sym("vr"), int64_t{0}),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                                    sexp(al_sym("break"))
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), al_sym("vr"), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("n"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8}),
                                          sexp(
                                            al_sym("shr"),
                                            sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                                            int64_t{3}
                                          )
                                        )
                                      ),
                                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                                    ),
                                    sexp(
                                      al_sym("while"),
                                      sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                                      sexp(
                                        al_sym("if"),
                                        sexp(
                                          al_sym("!="),
                                          sexp(
                                            al_sym("call"),
                                            "rt_wasm_nan_push",
                                            sexp(al_sym("loadx"), al_sym("i64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16}),
                                            al_sym("st")
                                          ),
                                          int64_t{0}
                                        ),
                                        sexp(
                                          al_sym("progn"),
                                          sexp(al_sym("set!"), al_sym("res"), int64_t{4}),
                                          sexp(al_sym("break"))
                                        )
                                      ),
                                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                                    ),
                                    sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break")))
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8}),
                int64_t{64}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0}),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
                int64_t{64}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24}),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("res"), int64_t{4}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_self_fast",
        sexp(sexp(al_sym("w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{1}),
              sexp(al_sym("!="), al_sym("tg"), int64_t{5})
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan", al_sym("w")), int64_t{0}),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      )
    );
  }
}

/// Prepend `form` to `acc` when `cond-p` holds and runtime routine `rnm` exists in `rt-set`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_arm(auto cond_p, auto rt_set, auto rnm, auto form, auto acc) {
  if (al_truthy(cond_p) && (!(al_is_null(al_get(rt_set, rnm))))) {
    return al_cons(form, acc);
  } else {
    return acc;
  }
}

/// Build a subtype-guarded `rt_w1d_fmt_tag_len` arm when `cap-k` is set in `caps`, else a no-op.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_fmt_tag_arm(auto caps, auto cap_k, auto sub_id, auto pfx_lbl, auto off) {
  if (al_truthy(al_get(caps, cap_k))) {
    return al_list(
      al_sym("if"),
      al_list(al_sym("=="), al_sym("sub"), sub_id),
      al_list(
        al_sym("tailcall"),
        "rt_w1d_fmt_tag_len",
        al_list(al_sym("data"), pfx_lbl),
        al_list(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("op_i")), off)
      )
    );
  } else {
    return sexp(al_sym("set!"), al_sym("sub"), al_sym("sub"));
  }
}

/// Subtype-pruned `rt_b_put` omitting unreachable typed-vector / map arms proven unconstructible in `caps`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_put_routine(auto caps, auto rt_set) {
  const auto a0 = xa_be_wasm_diet_arm(
    al_get(caps, "has-u8v"),
    rt_set,
    "rt_b_u8_vec_set",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
      sexp(al_sym("tailcall"), "rt_b_u8_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    nullptr
  );
  const auto a1 = xa_be_wasm_diet_arm(
    al_get(caps, "has-i32v"),
    rt_set,
    "rt_b_i32_vec_set",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
      sexp(al_sym("tailcall"), "rt_b_i32_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    a0
  );
  const auto a2 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f32v"),
    rt_set,
    "rt_b_f32_vec_set",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
      sexp(al_sym("tailcall"), "rt_b_f32_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    a1
  );
  const auto a3 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f64v"),
    rt_set,
    "rt_b_f64_vec_set",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
      sexp(al_sym("tailcall"), "rt_b_f64_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    a2
  );
  const auto a4 = xa_be_wasm_diet_arm(
    al_get(caps, "has-i64v"),
    rt_set,
    "rt_b_i64_vec_set",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
      sexp(al_sym("tailcall"), "rt_b_i64_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    a3
  );
  const auto a5 = xa_be_wasm_diet_arm(
    al_or(
      al_get(caps, "has-vec"),
      [&]() -> AlVal {
        return al_or(al_get(caps, "has-f64s"), [&]() -> AlVal { return al_get(caps, "has-i64s"); });
      }
    ),
    rt_set,
    "rt_b_vec_set",
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
        sexp(al_sym("=="), al_sym("sub"), int64_t{152})
      ),
      sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
    ),
    a4
  );
  const auto a6 = xa_be_wasm_diet_arm(
    al_get(caps, "has-map"),
    rt_set,
    "rt_w1d_map_put_unchecked",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_put_unchecked",
        al_sym("col"),
        al_sym("k"),
        al_sym("v")
      )
    ),
    a5
  );
  return al_list(
    al_sym("routine"),
    "rt_b_put",
    sexp(
      sexp(al_sym("col"), al_sym("val")),
      sexp(al_sym("k"), al_sym("val")),
      sexp(al_sym("v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      [&]() -> AlVal {
        if (al_is_null(a6)) {
          return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
        } else {
          return al_list(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            al_cons(al_sym("let"), al_cons(sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ), a6))
          );
        }
      }(),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_err_expects_val",
        sexp(al_sym("data"), "rt_d_ef_put"),
        al_sym("w")
      )
    )
  );
}

/// Subtype-pruned `rt_b_at` omitting unreachable typed-vector / slice / raw-struct arms proven unconstructible in `caps`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_at_routine(auto caps, auto rt_set) {
  const auto a0 = xa_be_wasm_diet_arm(
    al_get(caps, "has-u8v"),
    rt_set,
    "rt_b_u8_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
      sexp(al_sym("tailcall"), "rt_b_u8_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    nullptr
  );
  const auto a1 = xa_be_wasm_diet_arm(
    al_get(caps, "has-i32v"),
    rt_set,
    "rt_b_i32_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
      sexp(al_sym("tailcall"), "rt_b_i32_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    a0
  );
  const auto a2 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f32v"),
    rt_set,
    "rt_b_f32_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
      sexp(al_sym("tailcall"), "rt_b_f32_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    a1
  );
  const auto a3 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f64v"),
    rt_set,
    "rt_b_f64_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
      sexp(al_sym("tailcall"), "rt_b_f64_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    a2
  );
  const auto a4 = xa_be_wasm_diet_arm(
    al_get(caps, "has-i64v"),
    rt_set,
    "rt_b_i64_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
      sexp(al_sym("tailcall"), "rt_b_i64_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    a3
  );
  const auto a5 = xa_be_wasm_diet_arm(
    al_get(caps, "has-slice"),
    rt_set,
    "rt_b_slice_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
      sexp(al_sym("tailcall"), "rt_b_slice_ref", al_sym("col"), al_sym("idx"))
    ),
    a4
  );
  const auto a6 = xa_be_wasm_diet_arm(
    al_get(caps, "has-i64s"),
    rt_set,
    "rt_w1d_raws_at",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
      sexp(al_sym("tailcall"), "rt_w1d_raws_at", al_sym("col"), al_sym("idx"), int64_t{1})
    ),
    a5
  );
  const auto a7 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f64s"),
    rt_set,
    "rt_w1d_raws_at",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
      sexp(al_sym("tailcall"), "rt_w1d_raws_at", al_sym("col"), al_sym("idx"), int64_t{0})
    ),
    a6
  );
  const auto a8 = xa_be_wasm_diet_arm(
    al_get(caps, "has-vec"),
    rt_set,
    "rt_b_vec_ref",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
      sexp(al_sym("tailcall"), "rt_b_vec_ref", al_sym("col"), al_sym("idx"))
    ),
    a7
  );
  return al_list(
    al_sym("routine"),
    "rt_b_at",
    sexp(sexp(al_sym("col"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_b_char_code_at", al_sym("col"), al_sym("idx"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("=="), al_sym("w"), int64_t{7})
        ),
        sexp(al_sym("tailcall"), "rt_b_nth", al_sym("idx"), al_sym("col"))
      ),
      [&]() -> AlVal {
        if (al_is_null(a8)) {
          return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
        } else {
          return al_list(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            al_cons(al_sym("let"), al_cons(sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ), a8))
          );
        }
      }(),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_err_expects_val",
        sexp(al_sym("data"), "rt_d_ef_at"),
        al_sym("w")
      )
    )
  );
}

/// Subtype-pruned `rt_b_str` omitting `rt_b_f64_to_str` and `rt_b_slice_to_string` when unconstructible.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_str_routine(auto caps, auto rt_set) {
  const auto a0 = xa_be_wasm_diet_arm(
    al_get(caps, "has-f64"),
    rt_set,
    "rt_b_f64_to_str",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
      sexp(al_sym("tailcall"), "rt_b_f64_to_str", al_sym("x"))
    ),
    nullptr
  );
  const auto a1 = xa_be_wasm_diet_arm(
    al_get(caps, "has-slice"),
    rt_set,
    "rt_b_slice_to_string",
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
      sexp(al_sym("tailcall"), "rt_b_slice_to_string", al_sym("x"))
    ),
    a0
  );
  return al_list(
    al_sym("routine"),
    "rt_b_str",
    sexp(sexp(al_sym("x"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6})
        ),
        sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(al_sym("=="), al_sym("w"), int64_t{7})
        ),
        sexp(al_sym("tailcall"), "rt_b_symbol_to_string", al_sym("x"))
      ),
      [&]() -> AlVal {
        if (al_is_null(a1)) {
          return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
        } else {
          return al_list(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            al_cons(al_sym("let"), al_cons(sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ), a1))
          );
        }
      }(),
      sexp(al_sym("tailcall"), "rt_b_format_sexp", al_sym("x"))
    )
  );
}

/// Subtype-pruned `rt_w1d_fmt_inner` omitting unreachable float, symbol, slice, typed-vec, map, pid, and vec arms.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_fmt_inner_routine(auto caps, auto rt_set) {
  const auto noop = sexp(al_sym("set!"), al_sym("sub"), al_sym("sub"));
  const auto f64_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-f64")) && (!(al_is_null(al_get(rt_set, "rt_b_f64_to_str"))))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
        sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_b_f64_to_str", al_sym("x")))
      );
    } else {
      return noop;
    }
  }();
  const auto sym_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "uses-syms"))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
        sexp(al_sym("tailcall"), "rt_w1d_fmt_sym", al_sym("x"))
      );
    } else {
      return sexp(al_sym("set!"), al_sym("tg"), al_sym("tg"));
    }
  }();
  const auto slc_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-slice"))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
        sexp(al_sym("tailcall"), "rt_w1d_quote_bytes", al_sym("x"), int64_t{1})
      );
    } else {
      return noop;
    }
  }();
  const auto map_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-map",
    int64_t{168},
    "rt_d_fmt_map_pfx",
    int64_t{8}
  );
  const auto i64v_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-i64v",
    int64_t{136},
    "rt_d_fmt_i64v_pfx",
    int64_t{8}
  );
  const auto f64v_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-f64v",
    int64_t{56},
    "rt_d_fmt_f64v_pfx",
    int64_t{8}
  );
  const auto f32v_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-f32v",
    int64_t{88},
    "rt_d_fmt_f32v_pfx",
    int64_t{8}
  );
  const auto i32v_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-i32v",
    int64_t{184},
    "rt_d_fmt_i32v_pfx",
    int64_t{8}
  );
  const auto u8v_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-u8v",
    int64_t{248},
    "rt_d_fmt_u8v_pfx",
    int64_t{8}
  );
  const auto pid_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-pid"))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pv"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("op_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("ns"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w1d_u64_to_str",
                sexp(al_sym("shr"), al_sym("pv"), int64_t{32})
              )
            ),
            sexp(
              al_sym("ls"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w1d_u64_to_str",
                sexp(al_sym("and"), al_sym("pv"), int64_t{4294967295LL})
              )
            ),
            sexp(
              al_sym("s1"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_str_append2",
                sexp(al_sym("data"), "rt_d_fmt_pid_pfx"),
                al_sym("ns")
              )
            ),
            sexp(
              al_sym("s2"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_str_append2",
                al_sym("s1"),
                sexp(al_sym("data"), "rt_d_fmt_dotch")
              )
            ),
            sexp(
              al_sym("s3"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_append2", al_sym("s2"), al_sym("ls"))
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_str_append2",
            al_sym("s3"),
            sexp(al_sym("data"), "rt_d_fmt_gt")
          )
        )
      );
    } else {
      return noop;
    }
  }();
  const auto eb_arm = xa_be_wasm_diet_fmt_tag_arm(
    caps,
    "has-ext-bytes",
    int64_t{64},
    "rt_d_fmt_eb_pfx",
    int64_t{24}
  );
  const auto mb_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-mut-bytes"))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_fmt_mb"))
      );
    } else {
      return noop;
    }
  }();
  const auto vec_arm = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "has-vec"))) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("op_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("rchunks"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_vec_open"), sexp(nullptr))
            ),
            sexp(al_sym("tot"), al_sym("i64"), int64_t{2}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("i"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("rchunks"),
                  sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_sp"), al_sym("rchunks"))
                ),
                sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("es"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_format_sexp", al_sym("el"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("rchunks"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("es"), al_sym("rchunks"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  al_sym("tot"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("es")), int64_t{2})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("rchunks"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              sexp(al_sym("data"), "rt_d_rparen"),
              al_sym("rchunks")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_join_rev_chunks",
            al_sym("rchunks"),
            sexp(al_sym("+"), al_sym("tot"), int64_t{1})
          )
        )
      );
    } else {
      return noop;
    }
  }();
  const auto raws_arm = [&]() -> AlVal {
    if ((al_truthy(al_get(caps, "has-f64s")) || al_truthy(al_get(caps, "has-i64s"))) &&
      (!(al_is_null(al_get(rt_set, "rt_w1d_i64_to_val"))))) {
      return al_list(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
          sexp(al_sym("=="), al_sym("sub"), int64_t{152})
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("rchunks"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_vec_open"), sexp(nullptr))
            ),
            sexp(al_sym("tot"), al_sym("i64"), int64_t{2}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          al_list(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("i"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("rchunks"),
                  sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_sp"), al_sym("rchunks"))
                ),
                sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), int64_t{1}))
              )
            ),
            al_list(
              al_sym("let*"),
              al_list(
                sexp(
                  al_sym("oc"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
                ),
                al_list(
                  al_sym("el"),
                  al_sym("val"),
                  al_list(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("i"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("oc")), int64_t{8}),
                    [&]() -> AlVal {
                      if (al_truthy(al_get(caps, "has-f64s")) && (!(al_is_null(al_get(rt_set, "rt_f64_box"))))) {
                        return sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                          sexp(
                            al_sym("call"),
                            "rt_f64_box",
                            sexp(
                              al_sym("loadx"),
                              al_sym("f64"),
                              sexp(al_sym("i64->ptr"), al_sym("oc")),
                              al_sym("i"),
                              int64_t{8},
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_i64_to_val",
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("oc")),
                              al_sym("i"),
                              int64_t{8},
                              int64_t{8}
                            )
                          )
                        );
                      } else {
                        return sexp(
                          al_sym("call"),
                          "rt_w1d_i64_to_val",
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("oc")),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{8}
                          )
                        );
                      }
                    }()
                  )
                ),
                sexp(
                  al_sym("es"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_format_sexp", al_sym("el"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("rchunks"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("es"), al_sym("rchunks"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("tot"),
                sexp(
                  al_sym("+"),
                  al_sym("tot"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("es")), int64_t{2})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("rchunks"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              sexp(al_sym("data"), "rt_d_rparen"),
              al_sym("rchunks")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_join_rev_chunks",
            al_sym("rchunks"),
            sexp(al_sym("+"), al_sym("tot"), int64_t{1})
          )
        )
      );
    } else {
      return noop;
    }
  }();
  return al_list(
    al_sym("routine"),
    "rt_w1d_fmt_inner",
    sexp(sexp(al_sym("x"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_nil"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), sexp(al_sym("val->i64"), sexp(al_sym("true")))),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_t"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6})
        ),
        sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_w1d_quote_bytes", al_sym("x"), int64_t{0})
      ),
      sym_arm,
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_clo_str"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
        sexp(al_sym("tailcall"), "rt_w1d_fmt_list", al_sym("x"))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(al_sym("op_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("op_i")),
                int64_t{0}
              )
            ),
            sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
          ),
          f64_arm,
          slc_arm,
          map_arm,
          i64v_arm,
          f64v_arm,
          f32v_arm,
          i32v_arm,
          u8v_arm,
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_fmt_fut"))
          ),
          eb_arm,
          mb_arm,
          pid_arm,
          vec_arm,
          raws_arm
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_obj_str"))
    )
  );
}

/// Build one zero-float stub routine `(a val) (b val) -> val` raising `rt_err_not_num`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_no_f64_one(auto nm) {
  return al_list(
    al_sym("routine"),
    nm,
    sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_err_not_num"),
    sexp(al_sym("ret"), sexp(nullptr))
  );
}

/// Zero-float stubs for `rt_b_f64_{add,sub,mul,div}` when `has-f64` is provably false.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_no_f64_arith(auto rt_set) {
  const auto r0 = al_if((!(al_is_null(al_get(rt_set, "rt_b_f64_div")))), [&]() { return al_list(xa_be_wasm_diet_no_f64_one("rt_b_f64_div")); }, [&]() { return nullptr; });
  const auto r1 = al_if((!(al_is_null(al_get(rt_set, "rt_b_f64_mul")))), [&]() { return al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_mul"), r0); }, [&]() { return r0; });
  const auto r2 = al_if((!(al_is_null(al_get(rt_set, "rt_b_f64_sub")))), [&]() { return al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_sub"), r1); }, [&]() { return r1; });
  if (!(al_is_null(al_get(rt_set, "rt_b_f64_add")))) {
    return al_cons(xa_be_wasm_diet_no_f64_one("rt_b_f64_add"), r2);
  } else {
    return r2;
  }
}

/// Compact HAMT map entrypoints delegating to the generic `rt_w1d_map_put_slow` / `rt_w1d_map_find_slow` routines,
/// dropping ~16 KiB of duplicated 2-level unrolled native-x64 HAMT specializations while keeping exact semantics.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_hamt_routines(auto rt_set) {
  const auto has_err = (!(al_is_null(al_get(rt_set, "rt_w1d_err_not_map_val"))));
  const auto p0 = [&]() -> AlVal {
    if (al_truthy(has_err) && (!(al_is_null(al_get(rt_set, "rt_w1d_map_put_slow"))))) {
      return sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_map_put_unchecked",
          sexp(
            sexp(al_sym("m"), al_sym("val")),
            sexp(al_sym("k"), al_sym("val")),
            sexp(al_sym("v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
        ),
        sexp(
          al_sym("routine"),
          "rt_b_map_put",
          sexp(
            sexp(al_sym("m"), al_sym("val")),
            sexp(al_sym("k"), al_sym("val")),
            sexp(al_sym("v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{168}
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
            ),
            sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_fbip_map_put",
          sexp(
            sexp(al_sym("m"), al_sym("val")),
            sexp(al_sym("k"), al_sym("val")),
            sexp(al_sym("v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(al_sym("tailcall"), "rt_b_map_put", al_sym("m"), al_sym("k"), al_sym("v"))
        )
      );
    } else {
      return nullptr;
    }
  }();
  const auto g0 = [&]() -> AlVal {
    if (al_truthy(has_err) && (!(al_is_null(al_get(rt_set, "rt_w1d_map_find_slow"))))) {
      return sexp(
        sexp(
          al_sym("routine"),
          "rt_b_map_get_raw",
          sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("r")), int64_t{7}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(al_sym("tailcall"), "rt_w1d_map_find_slow", al_sym("r"), al_sym("k"), int64_t{1})
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_map_has_raw",
          sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("r")), int64_t{7}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(al_sym("tailcall"), "rt_w1d_map_find_slow", al_sym("r"), al_sym("k"), int64_t{2})
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_map_get",
          sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{168}
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
            ),
            sexp(al_sym("tailcall"), "rt_b_map_get_raw", al_sym("m"), al_sym("k"))
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_map_has",
          sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
                    int64_t{248}
                  ),
                  int64_t{168}
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
            ),
            sexp(al_sym("tailcall"), "rt_b_map_has_raw", al_sym("m"), al_sym("k"))
          )
        )
      );
    } else {
      return nullptr;
    }
  }();
  return xa_append_fast(p0, g0);
}

/// Build one typed-vector comparison arm for `rt_w1d_key_cmp_atom` (gated on `cap-k` in `caps`).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_cmp_vec_arm(auto caps, auto cap_k, auto rank, auto step) {
  if (!(al_truthy(al_get(caps, cap_k)))) {
    return sexp(al_sym("set!"), al_sym("ra"), al_sym("ra"));
  } else {
    return al_list(
      al_sym("if"),
      al_list(al_sym("=="), al_sym("ra"), rank),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
            )
          ),
          sexp(
            al_sym("ob"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
            )
          ),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        al_list(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          al_list(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("la")),
            step,
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    );
  }
}

/// Subtype-pruned `rt_w1d_key_cmp_atom` omitting unconstructible vector/slice/float/symbol arms and avoiding `rt_b_str`
/// on rank-10 atoms when `has-pid` is false (`#<fn>` < `#<future>` < `#<obj>` matches `rt_b_str` order exactly).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_key_cmp_atom_routine(auto caps) {
  const auto noop = sexp(al_sym("set!"), al_sym("ra"), al_sym("ra"));
  return al_list(
    al_sym("routine"),
    "rt_w1d_key_cmp_atom",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("ra"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{0}),
      sexp(al_sym("tailcall"), "rt_w1d_cmp_num", al_sym("a"), al_sym("b"))
    ),
    [&]() -> AlVal {
      if (al_truthy(al_get(caps, "has-f64"))) {
        return sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{1}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_cmp_f64",
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
              ),
              int64_t{8}
            ),
            sexp(
              al_sym("load"),
              al_sym("f64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
              ),
              int64_t{8}
            )
          )
        );
      } else {
        return noop;
      }
    }(),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{2}),
      sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("a"), al_sym("b"))
    ),
    [&]() -> AlVal {
      if (al_truthy(al_get(caps, "uses-syms"))) {
        return sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{3}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sa"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("a"))
              ),
              sexp(
                al_sym("sb"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("b"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("sa"), al_sym("sb"))
          )
        );
      } else {
        return noop;
      }
    }(),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ra"), int64_t{4}),
      sexp(al_sym("ret"), int64_t{0})
    ),
    [&]() -> AlVal {
      if (al_truthy(al_get(caps, "has-slice"))) {
        return sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ra"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("oa"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
                )
              ),
              sexp(
                al_sym("ob"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
                )
              ),
              sexp(
                al_sym("sa"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("oa"), int64_t{8})
              ),
              sexp(
                al_sym("sb"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("ob"), int64_t{8})
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_cmp_bytes",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sa")), int64_t{2}),
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{16})
                )
              ),
              sexp(al_sym("load"), al_sym("i64"), al_sym("oa"), int64_t{24}),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{2}),
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{16})
                )
              ),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ob"), int64_t{24})
            )
          )
        );
      } else {
        return noop;
      }
    }(),
    xa_be_wasm_diet_cmp_vec_arm(
      caps,
      "has-i64v",
      int64_t{9},
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("va"),
            al_sym("i64"),
            sexp(al_sym("loadx"), al_sym("i64"), al_sym("oa"), al_sym("i"), int64_t{8}, int64_t{16})
          ),
          sexp(
            al_sym("vb"),
            al_sym("i64"),
            sexp(al_sym("loadx"), al_sym("i64"), al_sym("ob"), al_sym("i"), int64_t{8}, int64_t{16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    xa_be_wasm_diet_cmp_vec_arm(
      caps,
      "has-f64v",
      int64_t{11},
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cf"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_cmp_f64",
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("oa"), al_sym("i"), int64_t{8}, int64_t{16}),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("ob"), al_sym("i"), int64_t{8}, int64_t{16})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cf"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cf"))
        )
      )
    ),
    xa_be_wasm_diet_cmp_vec_arm(
      caps,
      "has-f32v",
      int64_t{12},
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cf"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_cmp_f64",
              sexp(
                al_sym("f32->f64"),
                sexp(al_sym("loadx"), al_sym("f32"), al_sym("oa"), al_sym("i"), int64_t{4}, int64_t{16})
              ),
              sexp(
                al_sym("f32->f64"),
                sexp(al_sym("loadx"), al_sym("f32"), al_sym("ob"), al_sym("i"), int64_t{4}, int64_t{16})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cf"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cf"))
        )
      )
    ),
    xa_be_wasm_diet_cmp_vec_arm(
      caps,
      "has-i32v",
      int64_t{13},
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("va"),
            al_sym("i64"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("loadx"), al_sym("i32"), al_sym("oa"), al_sym("i"), int64_t{4}, int64_t{16})
            )
          ),
          sexp(
            al_sym("vb"),
            al_sym("i64"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("loadx"), al_sym("i32"), al_sym("ob"), al_sym("i"), int64_t{4}, int64_t{16})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    xa_be_wasm_diet_cmp_vec_arm(
      caps,
      "has-u8v",
      int64_t{14},
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("va"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("loadx"), al_sym("i8"), al_sym("oa"), al_sym("i"), int64_t{1}, int64_t{16})
            )
          ),
          sexp(
            al_sym("vb"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("loadx"), al_sym("i8"), al_sym("ob"), al_sym("i"), int64_t{1}, int64_t{16})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("va"), al_sym("vb")),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    [&]() -> AlVal {
      if (al_truthy(al_get(caps, "has-pid"))) {
        return sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sa"), al_sym("val"), sexp(al_sym("call"), "rt_b_str", al_sym("a"))),
            sexp(al_sym("sb"), al_sym("val"), sexp(al_sym("call"), "rt_b_str", al_sym("b")))
          ),
          sexp(al_sym("tailcall"), "rt_w1d_cmp_str", al_sym("sa"), al_sym("sb"))
        );
      } else {
        return sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
            sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
            sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
            sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
            sexp(
              al_sym("ka"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{4}),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                          int64_t{0}
                        ),
                        int64_t{248}
                      ),
                      int64_t{176}
                    )
                  ),
                  int64_t{1},
                  int64_t{2}
                )
              )
            ),
            sexp(
              al_sym("kb"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tb"), int64_t{4}),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tb"), int64_t{5}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                          int64_t{0}
                        ),
                        int64_t{248}
                      ),
                      int64_t{176}
                    )
                  ),
                  int64_t{1},
                  int64_t{2}
                )
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ka"), al_sym("kb")),
              int64_t{-1},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("ka"), al_sym("kb")),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        );
      }
    }()
  );
}

/// Compact Wasm32 f32 dot/sum kernels without software FMA, preserving exact 16-acc tiled reduction parity for m >= 8.
/// Exact IEEE-754 parity: f32->f64(a)*f32->f64(b) has at most 48 significand bits (exact in f64), so fadd(fmul) == fma.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_f32_dot_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_red_chunk",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("has_avx"), al_sym("i64")),
        sexp(al_sym("dot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pa"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5}),
                  int64_t{16}
                ),
                sexp(al_sym("shl"), al_sym("start"), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("pb"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5}),
                  int64_t{16}
                ),
                sexp(al_sym("shl"), al_sym("start"), int64_t{2})
              )
            )
          ),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("acc"), al_sym("f64"), sexp(al_sym("f"), 0.0))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("m"), int64_t{8}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ys"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{16}),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("ys"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{16}),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    al_sym("ys"),
                    al_sym("j"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(
                          al_sym("f32->f64"),
                          sexp(al_sym("loadx"), al_sym("f32"), al_sym("pa"), al_sym("j"), int64_t{4}, int64_t{0})
                        ),
                        sexp(
                          al_sym("f32->f64"),
                          sexp(al_sym("loadx"), al_sym("f32"), al_sym("pb"), al_sym("j"), int64_t{4}, int64_t{0})
                        )
                      ),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("ys"), al_sym("j"), int64_t{8}, int64_t{0})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), int64_t{16}),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    al_sym("ys"),
                    al_sym("j"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("ys"), al_sym("j"), int64_t{8}, int64_t{0}),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(al_sym("loadx"), al_sym("f32"), al_sym("pa"), al_sym("j"), int64_t{4}, int64_t{0})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("y0"),
                  al_sym("f64"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{32})
                    ),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{64}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{96})
                    )
                  )
                ),
                sexp(
                  al_sym("y1"),
                  al_sym("f64"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{8}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{40})
                    ),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{72}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{104})
                    )
                  )
                ),
                sexp(
                  al_sym("y2"),
                  al_sym("f64"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{16}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{48})
                    ),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{80}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{112})
                    )
                  )
                ),
                sexp(
                  al_sym("y3"),
                  al_sym("f64"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{24}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{56})
                    ),
                    sexp(
                      al_sym("fadd"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{88}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ys"), int64_t{120})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y0"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                      ),
                      al_sym("y0")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y1"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{4})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{4}))
                      ),
                      al_sym("y1")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y2"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{8})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{8}))
                      ),
                      al_sym("y2")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y3"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{12})),
                        sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{12}))
                      ),
                      al_sym("y3")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("y0"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y0"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y1"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y1"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{4}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y2"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y2"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{8}))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("y3"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("y3"),
                      sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{12}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("fadd"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("fadd"), sexp(al_sym("fadd"), al_sym("acc"), al_sym("y0")), al_sym("y1")),
                    al_sym("y2")
                  ),
                  al_sym("y3")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("dot"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("m")),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                al_sym("acc"),
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0})),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pb"), int64_t{0}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pb"), sexp(al_sym("ptr+"), al_sym("pb"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("m")),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(
                al_sym("fadd"),
                al_sym("acc"),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
              )
            ),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_f32_dot32_sc",
      sexp(
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("rp"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
          sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
          sexp(al_sym("pr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
          sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("d"), al_sym("f64"), sexp(al_sym("f"), 0.0))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{16}),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            al_sym("acc"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            sexp(al_sym("f"), 0.0)
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
          sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), int64_t{16}),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("acc"),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              sexp(
                al_sym("f32->f64"),
                sexp(
                  al_sym("f64->f32"),
                  sexp(
                    al_sym("fadd"),
                    sexp(
                      al_sym("fmul"),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(al_sym("loadx"), al_sym("f32"), al_sym("pq"), al_sym("j"), int64_t{4}, int64_t{0})
                      ),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(al_sym("loadx"), al_sym("f32"), al_sym("pr"), al_sym("j"), int64_t{4}, int64_t{0})
                      )
                    ),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{64})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{8}),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                al_sym("acc"),
                al_sym("j"),
                int64_t{8},
                int64_t{0},
                sexp(
                  al_sym("f32->f64"),
                  sexp(
                    al_sym("f64->f32"),
                    sexp(
                      al_sym("fadd"),
                      sexp(
                        al_sym("fmul"),
                        sexp(
                          al_sym("f32->f64"),
                          sexp(al_sym("loadx"), al_sym("f32"), al_sym("pq"), al_sym("j"), int64_t{4}, int64_t{0})
                        ),
                        sexp(
                          al_sym("f32->f64"),
                          sexp(al_sym("loadx"), al_sym("f32"), al_sym("pr"), al_sym("j"), int64_t{4}, int64_t{0})
                        )
                      ),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
          )
        ),
        sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), int64_t{8}),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            al_sym("acc"),
            al_sym("j"),
            int64_t{8},
            int64_t{0},
            sexp(
              al_sym("f32->f64"),
              sexp(
                al_sym("f64->f32"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("loadx"), al_sym("f64"), al_sym("acc"), al_sym("j"), int64_t{8}, int64_t{0}),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("acc"),
                    al_sym("j"),
                    int64_t{8},
                    int64_t{64}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("set!"),
          al_sym("d"),
          sexp(
            al_sym("fadd"),
            sexp(
              al_sym("fadd"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{0}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{32})
              ),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{16}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{48})
              )
            ),
            sexp(
              al_sym("fadd"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{8}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{40})
              ),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{24}),
                sexp(al_sym("load"), al_sym("f64"), al_sym("acc"), int64_t{56})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
          sexp(
            al_sym("set!"),
            al_sym("d"),
            sexp(
              al_sym("fadd"),
              al_sym("d"),
              sexp(
                al_sym("fmul"),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0})),
                sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pr"), int64_t{0}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
          sexp(al_sym("set!"), al_sym("pr"), sexp(al_sym("ptr+"), al_sym("pr"), int64_t{4})),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("d"))
      )
    )
  );
}

/// Compact multi-block Wasm32 SHA-256 compressor (4x-unrolled rotr32 fused schedule, single exit wbuf wipe).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_sha256_routine() {
  const auto stvars = sexp(
    al_sym("a"),
    al_sym("b"),
    al_sym("c"),
    al_sym("d"),
    al_sym("e"),
    al_sym("f"),
    al_sym("g"),
    al_sym("h")
  );
  const auto r0_3 = xa_air_rt_w1d_sha_rounds_loop(int64_t{0}, int64_t{4}, nullptr, stvars, nullptr);
  const auto r_sched4 = xa_air_rt_w1d_sha_rounds_loop(int64_t{0}, int64_t{4}, true, stvars, nullptr);
  const auto swap4 = sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("ta"), al_sym("i64"), al_sym("a")),
      sexp(al_sym("tb"), al_sym("i64"), al_sym("b")),
      sexp(al_sym("tc"), al_sym("i64"), al_sym("c")),
      sexp(al_sym("td"), al_sym("i64"), al_sym("d"))
    ),
    sexp(al_sym("set!"), al_sym("a"), al_sym("e")),
    sexp(al_sym("set!"), al_sym("b"), al_sym("f")),
    sexp(al_sym("set!"), al_sym("c"), al_sym("g")),
    sexp(al_sym("set!"), al_sym("d"), al_sym("h")),
    sexp(al_sym("set!"), al_sym("e"), al_sym("ta")),
    sexp(al_sym("set!"), al_sym("f"), al_sym("tb")),
    sexp(al_sym("set!"), al_sym("g"), al_sym("tc")),
    sexp(al_sym("set!"), al_sym("h"), al_sym("td"))
  );
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_w1d_sha256_blocks_scalar",
      sexp(
        sexp(al_sym("st"), al_sym("ptr")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("nblks"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("if"), sexp(al_sym("<="), al_sym("nblks"), int64_t{0}), sexp(al_sym("ret"))),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("wbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{256})),
          sexp(
            al_sym("kbase"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_k64")))
          ),
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
          sexp(al_sym("nrem"), al_sym("i64"), al_sym("nblks")),
          sexp(
            al_sym("h0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0})
            )
          ),
          sexp(
            al_sym("h1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{4})
            )
          ),
          sexp(
            al_sym("h2"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{8})
            )
          ),
          sexp(
            al_sym("h3"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{12})
            )
          ),
          sexp(
            al_sym("h4"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{16})
            )
          ),
          sexp(
            al_sym("h5"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{20})
            )
          ),
          sexp(
            al_sym("h6"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{24})
            )
          ),
          sexp(
            al_sym("h7"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{28})
            )
          )
        ),
        al_list(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("nrem"), int64_t{0}),
          al_list(
            al_sym("let"),
            sexp(
              sexp(al_sym("kptr"), al_sym("ptr"), al_sym("kbase")),
              sexp(al_sym("wp"), al_sym("ptr"), al_sym("wbuf")),
              sexp(al_sym("a"), al_sym("i64"), al_sym("h0")),
              sexp(al_sym("b"), al_sym("i64"), al_sym("h1")),
              sexp(al_sym("c"), al_sym("i64"), al_sym("h2")),
              sexp(al_sym("d"), al_sym("i64"), al_sym("h3")),
              sexp(al_sym("e"), al_sym("i64"), al_sym("h4")),
              sexp(al_sym("f"), al_sym("i64"), al_sym("h5")),
              sexp(al_sym("g"), al_sym("i64"), al_sym("h6")),
              sexp(al_sym("h"), al_sym("i64"), al_sym("h7")),
              sexp(al_sym("rem"), al_sym("i64"), int64_t{4})
            ),
            al_list(
              al_sym("progn"),
              al_list(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                al_list(
                  al_sym("progn"),
                  al_cons(al_sym("let"), al_cons(sexp(
                    sexp(
                      al_sym("q01"),
                      al_sym("i64"),
                      sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}))
                    ),
                    sexp(
                      al_sym("q23"),
                      al_sym("i64"),
                      sexp(al_sym("bswap64"), sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8}))
                    )
                  ), r0_3)),
                  swap4,
                  sexp(al_sym("set!"), al_sym("bp"), sexp(al_sym("ptr+"), al_sym("bp"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("ptr+"), al_sym("wp"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("kptr"), sexp(al_sym("ptr+"), al_sym("kptr"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
                )
              ),
              sexp(al_sym("set!"), al_sym("rem"), int64_t{12}),
              al_list(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                al_cons(al_sym("progn"), al_append(r_sched4, al_list(
                  swap4,
                  sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("ptr+"), al_sym("wp"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("kptr"), sexp(al_sym("ptr+"), al_sym("kptr"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
                )))
              ),
              sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("+"), al_sym("h0"), al_sym("a"))),
              sexp(al_sym("set!"), al_sym("h1"), sexp(al_sym("+"), al_sym("h1"), al_sym("b"))),
              sexp(al_sym("set!"), al_sym("h2"), sexp(al_sym("+"), al_sym("h2"), al_sym("c"))),
              sexp(al_sym("set!"), al_sym("h3"), sexp(al_sym("+"), al_sym("h3"), al_sym("d"))),
              sexp(al_sym("set!"), al_sym("h4"), sexp(al_sym("+"), al_sym("h4"), al_sym("e"))),
              sexp(al_sym("set!"), al_sym("h5"), sexp(al_sym("+"), al_sym("h5"), al_sym("f"))),
              sexp(al_sym("set!"), al_sym("h6"), sexp(al_sym("+"), al_sym("h6"), al_sym("g"))),
              sexp(al_sym("set!"), al_sym("h7"), sexp(al_sym("+"), al_sym("h7"), al_sym("h"))),
              sexp(al_sym("set!"), al_sym("nrem"), sexp(al_sym("-"), al_sym("nrem"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h0"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h1"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h2"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h3"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{16},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h4"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{20},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h5"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{24},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h6"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("st"),
          int64_t{28},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("h7"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wbase"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("wbuf"))),
            sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("wi"), int64_t{256}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wbase"), al_sym("wi"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
          )
        ),
        sexp(al_sym("fence")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Compact Wasm32 `rt_w1d_heap_down_max` and `rt_b_bytes_concat` under `--wasm-compact`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_heap_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_wasm_pair_lt",
      sexp(
        sexp(al_sym("k1"), al_sym("f64")),
        sexp(al_sym("p1"), al_sym("f64")),
        sexp(al_sym("k2"), al_sym("f64")),
        sexp(al_sym("p2"), al_sym("f64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("f<"), al_sym("k1"), al_sym("k2")),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("f<"), al_sym("k2"), al_sym("k1")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("f-ord"), al_sym("k1"), al_sym("k1")),
              sexp(al_sym("f64->bits"), al_sym("k1")),
              int64_t{9223372036854775807LL}
            )
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(al_sym("f-ord"), al_sym("k2"), al_sym("k2")),
              sexp(al_sym("f64->bits"), al_sym("k2")),
              int64_t{9223372036854775807LL}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(
            al_sym("xor"),
            al_sym("a"),
            sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("a"), int64_t{63}), int64_t{1})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("b"),
          sexp(
            al_sym("xor"),
            al_sym("b"),
            sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("b"), int64_t{63}), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("a"), al_sym("b")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("a"), al_sym("b")),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(
            al_sym("select"),
            sexp(al_sym("f-ord"), al_sym("p1"), al_sym("p1")),
            sexp(al_sym("f64->bits"), al_sym("p1")),
            int64_t{9223372036854775807LL}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("b"),
          sexp(
            al_sym("select"),
            sexp(al_sym("f-ord"), al_sym("p2"), al_sym("p2")),
            sexp(al_sym("f64->bits"), al_sym("p2")),
            int64_t{9223372036854775807LL}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(
            al_sym("xor"),
            al_sym("a"),
            sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("a"), int64_t{63}), int64_t{1})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("b"),
          sexp(
            al_sym("xor"),
            al_sym("b"),
            sexp(al_sym("shr"), sexp(al_sym("sar"), al_sym("b"), int64_t{63}), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("a"), al_sym("b")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("a"), al_sym("b")),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("f64->bits"), al_sym("k1"))),
        sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("f64->bits"), al_sym("k2"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("a"), al_sym("b")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("select"),
              sexp(al_sym("<"), al_sym("a"), al_sym("b")),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("<"),
              sexp(al_sym("f64->bits"), al_sym("p1")),
              sexp(al_sym("f64->bits"), al_sym("p2"))
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_heap_down_max",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("key"), al_sym("f64")),
        sexp(al_sym("pay"), al_sym("f64")),
        sexp(al_sym("e"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pe"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
          ),
          sexp(al_sym("dh"), al_sym("i64"), sexp(al_sym("-"), int64_t{16}, al_sym("h"))),
          sexp(
            al_sym("pj"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
          ),
          sexp(
            al_sym("pl"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pj"), al_sym("pj")), al_sym("dh"))
          ),
          sexp(al_sym("x"), al_sym("f64"), al_sym("key")),
          sexp(al_sym("y"), al_sym("f64"), al_sym("pay")),
          sexp(al_sym("left"), al_sym("i64"), al_sym("e"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("pl"), al_sym("pe")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pc"), al_sym("i64"), al_sym("pl"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("pl"), int64_t{16}), al_sym("pe")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_wasm_pair_lt",
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{8}),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{16}),
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pl")), int64_t{24})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("pc"), sexp(al_sym("+"), al_sym("pl"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ck"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{0})
                  ),
                  sexp(
                    al_sym("cp"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pc")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_wasm_pair_lt",
                      al_sym("x"),
                      al_sym("y"),
                      al_sym("ck"),
                      al_sym("cp")
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{0},
                      al_sym("ck")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{8},
                      al_sym("cp")
                    ),
                    sexp(al_sym("set!"), al_sym("pj"), al_sym("pc")),
                    sexp(
                      al_sym("set!"),
                      al_sym("pl"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("pc"), al_sym("pc")), al_sym("dh"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pl"), al_sym("pe"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("pj")),
            int64_t{0},
            al_sym("x")
          ),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("pj")),
            int64_t{8},
            al_sym("y")
          ),
          sexp(al_sym("set!"), al_sym("left"), sexp(al_sym("-"), al_sym("left"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("left"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("pe"), sexp(al_sym("-"), al_sym("pe"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("pj"), sexp(al_sym("-"), int64_t{16}, al_sym("dh"))),
              sexp(
                al_sym("set!"),
                al_sym("x"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("y"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pe")), int64_t{8})
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pe")),
                int64_t{0},
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pj")), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pe")),
                int64_t{8},
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pj")), int64_t{8})
              ),
              sexp(al_sym("set!"), al_sym("pl"), sexp(al_sym("+"), al_sym("pj"), int64_t{16}))
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_concat",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur"), int64_t{7}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_pair"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
              int64_t{16}
            ),
            int64_t{7}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hd"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("hd")))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_pair"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hd"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("tot"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("hd"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tot"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_str_big_val"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_empty_str")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
            sexp(
              al_sym("dp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(al_sym("c2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c2"), int64_t{7}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c2"), int64_t{1})),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("sl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("hd"), int64_t{2})),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("sl"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dp")),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("hd"), int64_t{2}), int64_t{16})
                  ),
                  al_sym("sl")
                )
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("+"), al_sym("dp"), al_sym("sl"))),
              sexp(
                al_sym("set!"),
                al_sym("c2"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c2"), int64_t{1})),
                  int64_t{16}
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    )
  );
}

/// Build one `rt_alloc_vecK_wasm` routine form for `k` slots (`params` = `(a b ...)`).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_mk_alloc_vec_rt(auto k, auto params) {
  const auto sz = al_fx_add(int64_t{16}, al_fx_mul(int64_t{8}, k));
  const auto hdr = (al_shl(sz, int64_t{8}) | int64_t{104});
  const auto pds = xa_be_wasm_diet_val_params(params, nullptr);
  const auto sts = xa_be_wasm_diet_vec_stores(params, int64_t{16}, nullptr);
  return al_list(
    al_sym("routine"),
    al_cat("rt_alloc_vec", al_cat(al_str(k), "_wasm")),
    pds,
    al_sym("->"),
    sexp(al_sym("val")),
    al_cons(al_sym("let*"), al_cons(al_list(
      al_list(al_sym("p"), al_sym("i64"), al_list(al_sym("call"), "rt_alloc", sz)),
      sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
    ), al_cons(al_list(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, hdr), al_cons(al_list(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, k), xa_append_fast(
      sts,
      sexp(
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )))))
  );
}

/// Wrap parameter symbol list `ps` into `((p val) ...)` declarations.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_val_params(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_diet_val_params(
      al_tail(ps),
      al_cons(al_list(al_head(ps), al_sym("val")), acc)
    );
  }
}

/// Emit `(store val pp off p)` forms for each symbol in `ps`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_vec_stores(auto ps, auto off, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_diet_vec_stores(
      al_tail(ps),
      al_fx_add(off, int64_t{8}),
      al_cons(al_list(al_sym("store"), al_sym("val"), al_sym("pp"), off, al_head(ps)), acc)
    );
  }
}

/// Build deduplicated `rt_tvec_set_<tag>_wasm` + `rt_b_<tag>_vec_set` + `rt_fbip_<tag>_vec_set` routines.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_mk_tvec_set(auto tag, auto sub, auto err_fn, auto conv_ty, auto conv_fn, auto st_ty, auto stride, auto st_expr) {
  const auto wnm = al_cat("rt_tvec_set_", al_cat(tag, "_wasm"));
  return al_list(
    al_list(
      al_sym("routine"),
      wnm,
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val")),
        sexp(al_sym("uniq"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        al_list(
          al_sym("if"),
          al_list(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            al_list(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              sub
            )
          ),
          al_list(al_sym("tailcall"), err_fn, al_sym("w"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        al_list(
          al_sym("let"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          al_list(
            al_sym("let*"),
            al_list(
              al_list(al_sym("cv"), conv_ty, al_list(al_sym("call"), conv_fn, al_sym("val_v"))),
              sexp(
                al_sym("c"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("uniq"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_vec_writable",
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                      ),
                      int64_t{0}
                    )
                  ),
                  al_sym("v"),
                  sexp(al_sym("call"), "rt_tvec_copy_wasm", al_sym("v"))
                )
              )
            ),
            al_list(
              al_sym("storex"),
              st_ty,
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c")), int64_t{5})
              ),
              al_sym("i"),
              stride,
              int64_t{16},
              st_expr
            ),
            sexp(al_sym("ret"), al_sym("c"))
          )
        )
      )
    ),
    al_list(
      al_sym("routine"),
      al_cat("rt_b_", al_cat(tag, "_vec_set")),
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("tailcall"),
        wnm,
        al_sym("v"),
        al_sym("idx"),
        al_sym("val_v"),
        int64_t{0}
      )
    ),
    al_list(
      al_sym("routine"),
      al_cat("rt_fbip_", al_cat(tag, "_vec_set")),
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("tailcall"),
        wnm,
        al_sym("v"),
        al_sym("idx"),
        al_sym("val_v"),
        int64_t{1}
      )
    )
  );
}

/// Compact Wasm32 fixed-size vec allocators and deduplicated `rt_b_*` / `rt_fbip_*` typed-vector setters under `--wasm-compact`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_vec_routines() {
  return xa_append_fast(
    al_list(
      xa_be_wasm_diet_mk_alloc_vec_rt(int64_t{1}, sexp(al_sym("a"))),
      xa_be_wasm_diet_mk_alloc_vec_rt(int64_t{2}, sexp(al_sym("a"), al_sym("b"))),
      xa_be_wasm_diet_mk_alloc_vec_rt(int64_t{3}, sexp(al_sym("a"), al_sym("b"), al_sym("c"))),
      xa_be_wasm_diet_mk_alloc_vec_rt(
        int64_t{4},
        sexp(al_sym("a"), al_sym("b"), al_sym("c"), al_sym("d"))
      ),
      xa_be_wasm_diet_mk_alloc_vec_rt(
        int64_t{5},
        sexp(al_sym("a"), al_sym("b"), al_sym("c"), al_sym("d"), al_sym("e"))
      ),
      xa_be_wasm_diet_mk_alloc_vec_rt(
        int64_t{6},
        sexp(al_sym("a"), al_sym("b"), al_sym("c"), al_sym("d"), al_sym("e"), al_sym("f"))
      ),
      xa_be_wasm_diet_mk_alloc_vec_rt(
        int64_t{7},
        sexp(
          al_sym("a"),
          al_sym("b"),
          al_sym("c"),
          al_sym("d"),
          al_sym("e"),
          al_sym("f"),
          al_sym("g")
        )
      ),
      xa_be_wasm_diet_mk_alloc_vec_rt(
        int64_t{8},
        sexp(
          al_sym("a"),
          al_sym("b"),
          al_sym("c"),
          al_sym("d"),
          al_sym("e"),
          al_sym("f"),
          al_sym("g"),
          al_sym("h")
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_tvec_copy_wasm",
        sexp(sexp(al_sym("v"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  int64_t{0}
                ),
                int64_t{8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb")))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            ),
            al_sym("totb")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            int64_t{0},
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
              int64_t{-5}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          )
        )
      )
    ),
    xa_append_fast(
      xa_be_wasm_diet_mk_tvec_set(
        "f32",
        int64_t{88},
        "rt_w1d_err_not_f32v_val",
        al_sym("i32"),
        "rt_w1d_val_to_f32_bits",
        al_sym("i32"),
        int64_t{4},
        al_sym("cv")
      ),
      xa_append_fast(
        xa_be_wasm_diet_mk_tvec_set(
          "i32",
          int64_t{184},
          "rt_w1d_err_not_i32v_val",
          al_sym("i64"),
          "rt_w1d_val_to_i32",
          al_sym("i32"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("cv"))
        ),
        xa_be_wasm_diet_mk_tvec_set(
          "u8",
          int64_t{248},
          "rt_w1d_err_not_u8v_val",
          al_sym("i64"),
          "rt_w1d_val_to_u8",
          al_sym("i8"),
          int64_t{1},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("cv"))
        )
      )
    )
  );
}

/// Compact deduplicated FBIP beam and vector-batch entrypoints (in-place when unique, copy otherwise without pulling `rt_b_*`).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_fbip_beam_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_beam_reset",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("beam_v"), al_sym("val")),
        sexp(al_sym("k_v"), al_sym("val")),
        sexp(al_sym("a_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_beam_reset_chk",
            al_sym("s"),
            al_sym("beam_v"),
            al_sym("k_v"),
            al_sym("a_v")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
              al_sym("s"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_beam_reset_run",
          sexp(al_sym("val->i64"), al_sym("c")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("k_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a_v")), int64_t{3})
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_beam_merge",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("ko_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("io_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("beam_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_beam_merge_chk",
            al_sym("s"),
            al_sym("ko_v"),
            al_sym("ids"),
            al_sym("io_v"),
            al_sym("cnt_v"),
            al_sym("beam_v"),
            al_sym("skip")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
              al_sym("s"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_beam_merge_run",
          sexp(al_sym("val->i64"), al_sym("c")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ko_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("ids")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("io_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("skip"))
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f64_beam_sort",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("beam_v"), al_sym("val")),
        sexp(al_sym("m_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("beam_v")),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("<"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_prim_oob_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
              al_sym("s"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_beam_sort_run",
          sexp(al_sym("val->i64"), al_sym("c")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{3})
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_beam_step",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val")),
        sexp(al_sym("sl_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_beam_step_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("v"),
              al_sym("off_v"),
              al_sym("cnt_v"),
              al_sym("skip"),
              al_sym("sl_v")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("lim"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
                al_sym("s"),
                sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_beam_step_run",
            sexp(al_sym("val->i64"), al_sym("c")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("q")),
            sexp(al_sym("val->i64"), al_sym("fl")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("v")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("skip")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3})
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_beam_search",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("gb_v"), al_sym("val")),
        sexp(al_sym("gs_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val")),
        sexp(al_sym("sl_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_beam_search_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("g"),
              al_sym("gb_v"),
              al_sym("gs_v"),
              al_sym("skip"),
              al_sym("sl_v")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("lim"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("c"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
                al_sym("s"),
                sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_beam_search_run",
                sexp(al_sym("val->i64"), al_sym("c")),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
                sexp(al_sym("val->i64"), al_sym("q")),
                sexp(al_sym("val->i64"), al_sym("fl")),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
                sexp(al_sym("val->i64"), al_sym("g")),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gb_v")), int64_t{3}),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gs_v")), int64_t{3}),
                sexp(al_sym("val->i64"), al_sym("skip")),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3}),
                al_sym("lim")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_vec_dot_batch",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_f32_dots_chk",
            al_sym("q"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("cnt_v"),
            al_sym("out")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_f32_dot_ids_chk",
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
                int64_t{0}
              ),
              al_sym("out"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("out"))
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_f32_dots",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("fl")), int64_t{11}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ids")), int64_t{11}),
            sexp(
              al_sym("shl"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
              int64_t{2}
            )
          ),
          int64_t{0},
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("c")), int64_t{11})
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_ext_bytes_f32_dot_batch",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("bo_v"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("ids"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_f32_dots_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("bo_v"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("ids"),
            al_sym("off_v"),
            al_sym("cnt_v"),
            al_sym("out")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
                int64_t{0}
              ),
              al_sym("out"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("out"))
            )
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("call-void"),
            "rt_w1d_f32_dots",
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
            sexp(
              al_sym("+"),
              al_sym("base"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("bo_v")), int64_t{3})
            ),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("ids")), int64_t{11}),
              sexp(
                al_sym("shl"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
                int64_t{2}
              )
            ),
            int64_t{0},
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("c")), int64_t{11})
          )
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_ext_bytes_f32_beam_search",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("meta"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_beam_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("meta"),
            al_sym("s")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
              al_sym("s"),
              sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s"))
            )
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_eb_beam_run",
                sexp(al_sym("val->i64"), al_sym("q")),
                al_sym("base"),
                sexp(al_sym("val->i64"), al_sym("meta")),
                sexp(al_sym("val->i64"), al_sym("c"))
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_vec_rng_select",
      sexp(
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("ob_v"), al_sym("val")),
        sexp(al_sym("mt_v"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("qadd"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("mc_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_rng_chk",
            al_sym("g"),
            al_sym("ob_v"),
            al_sym("mt_v"),
            al_sym("s"),
            al_sym("b_v"),
            al_sym("qadd"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("mc_v")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_vec_writable",
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("g")), int64_t{5})
                  ),
                  int64_t{0}
                )
              ),
              al_sym("g"),
              sexp(al_sym("call"), "rt_tvec_copy_wasm", al_sym("g"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_rng_run",
              sexp(al_sym("val->i64"), al_sym("c")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ob_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mt_v")), int64_t{3}),
              sexp(al_sym("val->i64"), al_sym("s")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("qadd"))),
                int64_t{3}
              ),
              sexp(al_sym("val->i64"), al_sym("fl")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mc_v")), int64_t{3})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    )
  );
}

/// Compact deduplicated 2-gen Wasm32 GC scanners under `--wasm-compact`: replaces 6 unrolled SIMD copy ladders,
/// duplicate minor/major root/frame/remset walkers, and dead Linux JIT root chains while keeping exact 2-gen GC semantics.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_gc_loops() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_copy_2gen",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg"))),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                ),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("osz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz"))
              )
            ),
            sexp(al_sym("ret"), al_sym("v"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                sexp(
                  al_sym("dst"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                al_sym("totb")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{0},
                sexp(al_sym("or"), al_sym("dst"), int64_t{1})
              ),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_range_2gen",
      sexp(
        sexp(al_sym("s_i"), al_sym("i64")),
        sexp(al_sym("e_i"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("s_i"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("cur"), al_sym("e_i")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ov"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("nv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1s_gc_copy_2gen",
                      al_sym("ov"),
                      al_sym("ns"),
                      al_sym("ne"),
                      al_sym("os"),
                      al_sym("oe"),
                      al_sym("to_slot"),
                      al_sym("is_maj")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nv"), al_sym("ov")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{0},
                    al_sym("nv")
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_wasm_gc_scan_fp",
      sexp(
        sexp(al_sym("fp_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("fp"), al_sym("i64"), al_sym("fp_in"))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("fp"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fp"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nsl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("fp"), int64_t{8})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("nsl"), int64_t{0}),
                sexp(al_sym("<"), al_sym("nsl"), int64_t{65536})
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_scan_range_2gen",
                sexp(
                  al_sym("-"),
                  al_sym("fp"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("nsl"), int64_t{1}), int64_t{3})
                ),
                sexp(al_sym("-"), al_sym("fp"), int64_t{8}),
                al_sym("ns"),
                al_sym("ne"),
                al_sym("os"),
                al_sym("oe"),
                al_sym("to_slot"),
                al_sym("is_maj")
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("fp"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_all_roots",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64")),
        sexp(al_sym("scan_rem"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("call-void"),
        "rt_wasm_gc_scan_fp",
        sexp(al_sym("fp-get")),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("seg"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-saved-fp")))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("seg"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("seg"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("call-void"),
            "rt_wasm_gc_scan_fp",
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{8}),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          ),
          sexp(
            al_sym("set!"),
            al_sym("seg"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("seg")), int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{232}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{264}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{65480}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{65488}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1s_gc_scan_range_2gen",
        sexp(al_sym("+"), al_sym("tc"), int64_t{69744}),
        sexp(al_sym("+"), al_sym("tc"), int64_t{69800}),
        al_sym("ns"),
        al_sym("ne"),
        al_sym("os"),
        al_sym("oe"),
        al_sym("to_slot"),
        al_sym("is_maj")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("eargc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("extra-argc")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("eargc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            sexp(al_sym("+"), al_sym("tc"), int64_t{512}),
            sexp(
              al_sym("+"),
              al_sym("tc"),
              sexp(al_sym("+"), int64_t{512}, sexp(al_sym("shl"), al_sym("eargc"), int64_t{3}))
            ),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("sr_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_start")),
          sexp(al_sym("sr_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_static_roots_end")),
          sexp(al_sym("mg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_start")),
          sexp(al_sym("mg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_mut_globals_end"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("sr_s"), al_sym("sr_e")),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            al_sym("sr_s"),
            al_sym("sr_e"),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("mg_s"), al_sym("mg_e")),
          sexp(
            al_sym("call-void"),
            "rt_w1s_gc_scan_range_2gen",
            al_sym("mg_s"),
            al_sym("mg_e"),
            al_sym("ns"),
            al_sym("ne"),
            al_sym("os"),
            al_sym("oe"),
            al_sym("to_slot"),
            al_sym("is_maj")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_const_frozen")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cg_s"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_start")),
            sexp(al_sym("cg_e"), al_sym("i64"), sexp(al_sym("sym-addr"), "xa_const_globals_end"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("cg_s"), al_sym("cg_e")),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_scan_range_2gen",
              al_sym("cg_s"),
              al_sym("cg_e"),
              al_sym("ns"),
              al_sym("ne"),
              al_sym("os"),
              al_sym("oe"),
              al_sym("to_slot"),
              al_sym("is_maj")
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("scan_rem"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rcnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
            sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
            sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rbuf"), int64_t{0}),
              sexp(al_sym(">"), al_sym("rcnt"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sa"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                      al_sym("ri"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sa"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("wob"), al_sym("i64"), sexp(al_sym("-"), al_sym("sa"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("is_maj"), int64_t{0}),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wob")), int64_t{0}),
                            int64_t{1}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("_nx"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1s_gc_scan_obj_2gen",
                              al_sym("wob"),
                              al_sym("ns"),
                              al_sym("ne"),
                              al_sym("os"),
                              al_sym("oe"),
                              al_sym("to_slot"),
                              al_sym("is_maj")
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("_nx"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    al_sym("sa"),
                    sexp(al_sym("+"), al_sym("sa"), int64_t{8}),
                    al_sym("ns"),
                    al_sym("ne"),
                    al_sym("os"),
                    al_sym("oe"),
                    al_sym("to_slot"),
                    al_sym("is_maj")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hmask"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{73696})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("hmask"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("hi"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{62}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("hmask"), al_sym("hi")), int64_t{1}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hs"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("tc"), int64_t{72704}),
                        sexp(al_sym("shl"), al_sym("hi"), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_gc_scan_range_2gen",
                    al_sym("hs"),
                    sexp(al_sym("+"), al_sym("hs"), int64_t{8}),
                    al_sym("ns"),
                    al_sym("ne"),
                    al_sym("os"),
                    al_sym("oe"),
                    al_sym("to_slot"),
                    al_sym("is_maj")
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("hi"), sexp(al_sym("+"), al_sym("hi"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_all_roots_minor",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_gc_scan_all_roots",
        al_sym("tc"),
        al_sym("ns"),
        sexp(al_sym("+"), al_sym("ns"), al_sym("nsz")),
        int64_t{0},
        int64_t{0},
        al_sym("to_slot"),
        int64_t{0},
        int64_t{1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_minor_loop",
      sexp(
        sexp(al_sym("scan_s"), al_sym("i64")),
        sexp(al_sym("to_p_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_gc_scan_major_loop",
        al_sym("scan_s"),
        al_sym("to_p_in"),
        al_sym("ns"),
        al_sym("nsz"),
        int64_t{0},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_major_loop",
      sexp(
        sexp(al_sym("scan_s"), al_sym("i64")),
        sexp(al_sym("to_p_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("scan"), al_sym("i64"), al_sym("scan_s")),
          sexp(al_sym("to_p"), al_sym("i64"), al_sym("to_p_in")),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("scan"), al_sym("to_p")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, al_sym("to_p")),
          sexp(
            al_sym("set!"),
            al_sym("scan"),
            sexp(
              al_sym("call"),
              "rt_w1s_gc_scan_obj_2gen",
              al_sym("scan"),
              al_sym("ns"),
              sexp(al_sym("+"), al_sym("ns"), al_sym("nsz")),
              al_sym("os"),
              sexp(al_sym("+"), al_sym("os"), al_sym("osz")),
              sexp(al_sym("ptr->i64"), al_sym("tmp")),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("to_p"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("to_p"))
      )
    )
  );
}

/// Build self-equality action for `wa == wb` (`rt_w1d_eq_self_fast` only when `has-flt`, else instant 1).
// local
[[nodiscard]] AlVal xa_be_wasm_diet_eq_self(auto has_flt, auto w, auto t) {
  if (al_truthy(has_flt)) {
    return al_list(
      al_sym("progn"),
      al_list(
        al_sym("if"),
        al_list(
          al_sym("and"),
          al_list(al_sym("!="), t, int64_t{1}),
          al_list(al_sym("!="), t, int64_t{5})
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      al_list(al_sym("tailcall"), "rt_w1d_eq_self_fast", w)
    );
  } else {
    return sexp(al_sym("ret"), int64_t{1});
  }
}

/// Build one nested element equality step for pair/vec elements in `rt_w1d_eq_rec`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_eq_elem(auto has_flt, auto ea, auto eb, auto eaw, auto ebw, auto et) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("=="), eaw, ebw),
    [&]() -> AlVal {
      if (al_truthy(has_flt)) {
        return al_list(
          al_sym("if"),
          al_list(
            al_sym("or"),
            al_list(al_sym("=="), et, int64_t{1}),
            al_list(al_sym("=="), et, int64_t{5})
          ),
          al_list(
            al_sym("let"),
            al_list(al_list(al_sym("r"), al_sym("i64"), al_list(al_sym("call"), "rt_w1d_eq_self_fast", eaw))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("r"), int64_t{1}),
              sexp(al_sym("ret"), al_sym("r"))
            )
          )
        );
      } else {
        return sexp(al_sym("set!"), al_sym("wa"), al_sym("wa"));
      }
    }(),
    al_list(
      al_sym("progn"),
      al_list(
        al_sym("if"),
        al_list(
          al_sym("or"),
          al_list(al_sym("!="), et, al_list(al_sym("and"), ebw, int64_t{7})),
          al_list(al_sym("=="), et, int64_t{0}),
          al_list(al_sym("=="), et, int64_t{3}),
          al_list(al_sym("=="), et, int64_t{4}),
          al_list(al_sym("=="), et, int64_t{7})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      al_list(
        al_sym("let"),
        al_list(
          al_list(
            al_sym("r"),
            al_sym("i64"),
            al_list(al_sym("call"), "rt_w1d_eq_rec", ea, eb, al_sym("nrem"), al_sym("slim"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("r"), int64_t{1}),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    )
  );
}

/// Build a raw-byte typed-vector equality arm `(sub, shift)` for `rt_w1d_eq_rec` when `cap-k` is set in `caps`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_eq_bvec_arm(auto caps, auto cap_k, auto sub, auto sh) {
  if (!(al_truthy(al_get(caps, cap_k)))) {
    return sexp(al_sym("set!"), al_sym("suba"), al_sym("suba"));
  } else {
    return al_list(
      al_sym("if"),
      al_list(al_sym("=="), al_sym("suba"), sub),
      al_list(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            al_sym("la"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
              int64_t{8}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        al_list(
          al_sym("tailcall"),
          "rt_w1d_eq_bytes",
          sexp(al_sym("+"), al_sym("pa_i"), int64_t{16}),
          sexp(al_sym("+"), al_sym("pb_i"), int64_t{16}),
          al_if((sh == int64_t{0}), [&]() { return al_sym("la"); }, [&]() { return al_list(al_sym("shl"), al_sym("la"), sh); })
        )
      )
    );
  }
}

/// Closed-world subtype-pruned Wasm32 `rt_w1d_eq_rec`, `rt_w1d_eq_rec_top`, `rt_w1d_equal_slow`, `rt_equal_bool`, and `rt_w1d_eq_bytes*`.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_eq_routines(auto caps, auto has_flt, auto compact_p) {
  const auto noop = sexp(al_sym("set!"), al_sym("suba"), al_sym("suba"));
  const auto dchk = sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<"), al_sym("rem"), int64_t{2}),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
        sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
      sexp(al_sym("ret"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_depth"),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
  const auto has_raws = ((!(al_is_null(al_get(caps, "has-f64s")))) || (!(al_is_null(al_get(caps, "has-i64s")))));
  const auto neq_sub = [&]() -> AlVal {
    if (al_truthy(has_raws)) {
      return sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("suba"), al_sym("subb")),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{152}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{104})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("ca"),
              al_sym("cb"),
              int64_t{1},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{152})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("cb"),
              al_sym("ca"),
              int64_t{1},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{104})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("ca"),
              al_sym("cb"),
              int64_t{0},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{120})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("cb"),
              al_sym("ca"),
              int64_t{0},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      );
    } else {
      return sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("suba"), al_sym("subb")),
        sexp(al_sym("ret"), int64_t{0})
      );
    }
  }();
  const auto eq_rec = al_list(
    al_sym("routine"),
    "rt_w1d_eq_rec",
    sexp(
      sexp(al_sym("a"), al_sym("val")),
      sexp(al_sym("b"), al_sym("val")),
      sexp(al_sym("rem"), al_sym("i64")),
      sexp(al_sym("slim"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("wb0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
        sexp(al_sym("ta0"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("wa0"), al_sym("wb0")),
        xa_be_wasm_diet_eq_self(has_flt, al_sym("wa0"), al_sym("ta0"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), al_sym("ta0"), sexp(al_sym("and"), al_sym("wb0"), int64_t{7})),
          sexp(al_sym("=="), al_sym("ta0"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      al_list(
        al_sym("let"),
        sexp(
          sexp(al_sym("ca"), al_sym("val"), al_sym("a")),
          sexp(al_sym("cb"), al_sym("val"), al_sym("b")),
          sexp(al_sym("wa"), al_sym("i64"), al_sym("wa0")),
          sexp(al_sym("wb"), al_sym("i64"), al_sym("wb0")),
          sexp(al_sym("ta"), al_sym("i64"), al_sym("ta0")),
          sexp(al_sym("nrem"), al_sym("i64"), sexp(al_sym("-"), al_sym("rem"), int64_t{2}))
        ),
        al_list(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          al_list(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{1}),
            al_list(
              al_sym("progn"),
              dchk,
              al_list(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ha"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{1})),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("hb"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{1})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("haw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ha"))),
                  sexp(al_sym("hbw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hb"))),
                  sexp(al_sym("ht"), al_sym("i64"), sexp(al_sym("and"), al_sym("haw"), int64_t{7}))
                ),
                xa_be_wasm_diet_eq_elem(
                  has_flt,
                  al_sym("ha"),
                  al_sym("hb"),
                  al_sym("haw"),
                  al_sym("hbw"),
                  al_sym("ht")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("ca"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{1})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cb"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{1})
                  ),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("wa"), sexp(al_sym("val->i64"), al_sym("ca"))),
              sexp(al_sym("set!"), al_sym("wb"), sexp(al_sym("val->i64"), al_sym("cb"))),
              sexp(al_sym("set!"), al_sym("ta"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
              al_list(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
                xa_be_wasm_diet_eq_self(has_flt, al_sym("wa"), al_sym("ta"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ta"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
                  sexp(al_sym("=="), al_sym("ta"), int64_t{0})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(al_sym("continue"))
            )
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
            al_list(
              al_sym("let*"),
              sexp(
                sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                sexp(
                  al_sym("hdra"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("hdrb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("suba"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdra"), int64_t{248})),
                sexp(al_sym("subb"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdrb"), int64_t{248}))
              ),
              neq_sub,
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-pid"))) {
                  return sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{72}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-f64"))) {
                  return sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{216}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("f=="),
                          sexp(
                            al_sym("load"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-slice"))) {
                  return sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{200}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("la"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{24}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          al_sym("la"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{24}
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("val->i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("val"),
                                  sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                                  int64_t{8}
                                )
                              ),
                              int64_t{2}
                            ),
                            int64_t{16}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("-"),
                              sexp(
                                al_sym("val->i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("val"),
                                  sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                                  int64_t{8}
                                )
                              ),
                              int64_t{2}
                            ),
                            int64_t{16}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{16}
                          )
                        ),
                        al_sym("la")
                      )
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-map"))) {
                  return al_list(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{168}),
                    al_list(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cnt"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          al_sym("cnt"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
                        sexp(al_sym("ret"), int64_t{1})
                      ),
                      dchk,
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_hnode_eq",
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                          int64_t{16}
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                          int64_t{16}
                        ),
                        al_sym("nrem"),
                        al_sym("slim")
                      )
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              al_list(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
                al_list(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("la"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      al_sym("la"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                        int64_t{8}
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("la"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{1})
                  ),
                  dchk,
                  al_list(
                    al_sym("let"),
                    sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                    al_list(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                      al_list(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("ea"),
                            al_sym("val"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                              ),
                              al_sym("k"),
                              int64_t{8},
                              int64_t{16}
                            )
                          ),
                          sexp(
                            al_sym("eb"),
                            al_sym("val"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                              ),
                              al_sym("k"),
                              int64_t{8},
                              int64_t{16}
                            )
                          ),
                          sexp(al_sym("eaw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ea"))),
                          sexp(al_sym("ebw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("eb"))),
                          sexp(al_sym("et"), al_sym("i64"), sexp(al_sym("and"), al_sym("eaw"), int64_t{7}))
                        ),
                        xa_be_wasm_diet_eq_elem(
                          has_flt,
                          al_sym("ea"),
                          al_sym("eb"),
                          al_sym("eaw"),
                          al_sym("ebw"),
                          al_sym("et")
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              ),
              xa_be_wasm_diet_eq_bvec_arm(caps, "has-i64v", int64_t{136}, int64_t{3}),
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-f64v"))) {
                  return sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{56}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("la"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          al_sym("la"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("not"),
                            sexp(
                              al_sym("f=="),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                                al_sym("k"),
                                int64_t{8},
                                int64_t{16}
                              ),
                              sexp(
                                al_sym("loadx"),
                                al_sym("f64"),
                                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                                al_sym("k"),
                                int64_t{8},
                                int64_t{16}
                              )
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      ),
                      sexp(al_sym("ret"), int64_t{1})
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              [&]() -> AlVal {
                if (al_truthy(al_get(caps, "has-f32v"))) {
                  return sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{88}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("la"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          al_sym("la"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("la")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("not"),
                            sexp(
                              al_sym("f=="),
                              sexp(
                                al_sym("f32->f64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                                  al_sym("k"),
                                  int64_t{4},
                                  int64_t{16}
                                )
                              ),
                              sexp(
                                al_sym("f32->f64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("f32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                                  al_sym("k"),
                                  int64_t{4},
                                  int64_t{16}
                                )
                              )
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      ),
                      sexp(al_sym("ret"), int64_t{1})
                    )
                  );
                } else {
                  return noop;
                }
              }(),
              xa_be_wasm_diet_eq_bvec_arm(caps, "has-i32v", int64_t{184}, int64_t{2}),
              xa_be_wasm_diet_eq_bvec_arm(caps, "has-u8v", int64_t{248}, int64_t{0}),
              [&]() -> AlVal {
                if (al_truthy(has_raws)) {
                  return al_list(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
                      sexp(al_sym("=="), al_sym("suba"), int64_t{152})
                    ),
                    al_list(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("hdra"), al_sym("hdrb")),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      dchk,
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("n"),
                            al_sym("i64"),
                            sexp(
                              al_sym("shr"),
                              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdra"), int64_t{8}), int64_t{16}),
                              int64_t{3}
                            )
                          ),
                          sexp(
                            al_sym("s0a"),
                            al_sym("val"),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                              ),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("s0b"),
                            al_sym("val"),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                              ),
                              int64_t{8}
                            )
                          ),
                          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("val->i64"), al_sym("s0a")),
                            sexp(al_sym("val->i64"), al_sym("s0b"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("r"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("call"),
                                  "rt_w1d_eq_rec",
                                  al_sym("s0a"),
                                  al_sym("s0b"),
                                  al_sym("nrem"),
                                  al_sym("slim")
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("r"), int64_t{1}),
                              sexp(al_sym("ret"), al_sym("r"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("pa_c"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                              ),
                              sexp(
                                al_sym("pb_c"),
                                al_sym("i64"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("not"),
                                  sexp(
                                    al_sym("f=="),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("f64"),
                                      sexp(al_sym("i64->ptr"), al_sym("pa_c")),
                                      al_sym("k"),
                                      int64_t{8},
                                      int64_t{16}
                                    ),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("f64"),
                                      sexp(al_sym("i64->ptr"), al_sym("pb_c")),
                                      al_sym("k"),
                                      int64_t{8},
                                      int64_t{16}
                                    )
                                  )
                                ),
                                sexp(al_sym("ret"), int64_t{0})
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("!="),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pa_c")),
                                    al_sym("k"),
                                    int64_t{8},
                                    int64_t{16}
                                  ),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pb_c")),
                                    al_sym("k"),
                                    int64_t{8},
                                    int64_t{16}
                                  )
                                ),
                                sexp(al_sym("ret"), int64_t{0})
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    )
                  );
                } else {
                  return noop;
                }
              }()
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("la"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  al_sym("la"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes",
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wa"), int64_t{2}), int64_t{16}),
                sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wb"), int64_t{2}), int64_t{16}),
                al_sym("la")
              )
            )
          ),
          [&]() -> AlVal {
            if (al_truthy(al_get(caps, "has-big"))) {
              return sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
                    sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{6}))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("na"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("!="),
                          al_sym("na"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("na")),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                              al_sym("k"),
                              int64_t{4},
                              int64_t{24}
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                              al_sym("k"),
                              int64_t{4},
                              int64_t{24}
                            )
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  )
                )
              );
            } else {
              return sexp(al_sym("set!"), al_sym("ta"), al_sym("ta"));
            }
          }(),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
  const auto eq_bool = al_list(
    al_sym("routine"),
    "rt_equal_bool",
    sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let*"),
      sexp(
        sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
        sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
        sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7}))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
        xa_be_wasm_diet_eq_self(has_flt, al_sym("wa"), al_sym("ta"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), al_sym("ta"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
          sexp(al_sym("=="), al_sym("ta"), int64_t{0}),
          sexp(al_sym("=="), al_sym("ta"), int64_t{3}),
          sexp(al_sym("=="), al_sym("ta"), int64_t{4}),
          sexp(al_sym("=="), al_sym("ta"), int64_t{7})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              al_sym("la"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{6})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes",
            sexp(al_sym("+"), al_sym("wa"), int64_t{14}),
            sexp(al_sym("+"), al_sym("wb"), int64_t{14}),
            al_sym("la")
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w1d_equal_slow", al_sym("a"), al_sym("b"))
    )
  );
  const auto eq_bytes = sexp(
    al_sym("routine"),
    "rt_w1d_eq_bytes",
    sexp(
      sexp(al_sym("b1"), al_sym("i64")),
      sexp(al_sym("b2"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("b1"), al_sym("b2")),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("p1"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("b1"))),
        sexp(al_sym("p2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("b2"))),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), al_sym("i")),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), al_sym("i"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p1"), al_sym("i"))
            ),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p2"), al_sym("i"))
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  );
  const auto base = al_list(
    eq_rec,
    eq_bytes,
    sexp(
      al_sym("routine"),
      "rt_w1d_eq_rec_top",
      sexp(
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val")),
        sexp(al_sym("rem"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_eq_rec",
        al_sym("a"),
        al_sym("b"),
        al_sym("rem"),
        sexp(al_sym("tc-load"), al_sym("stack-limit"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_equal_slow",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_eq_rec",
        al_sym("a"),
        al_sym("b"),
        int64_t{1024},
        sexp(al_sym("tc-load"), al_sym("stack-limit"))
      )
    )
  );
  if (al_truthy(compact_p)) {
    return al_cons(eq_bool, al_cons(sexp(
      al_sym("routine"),
      "rt_w1d_key_eq",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_equal_bool", al_sym("a"), al_sym("b"))
    ), al_cons(sexp(
      al_sym("routine"),
      "rt_w1d_eq_bytes_raw",
      sexp(
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("la"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("lb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("tailcall"), "rt_w1d_eq_bytes", al_sym("a"), al_sym("b"), al_sym("la"))
    ), base)));
  } else {
    return base;
  }
}

/// Compact Wasm32 2-gen `rt_gc_run` under `--wasm-compact`: drops dead Linux sandbox/ring/THP/sbin/AArch64 branches while
/// preserving exact 2-gen minor promotion, major compaction, staged nursery swap, weak-sym sweep, and tight MCU sizing.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_compact_gc_run() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_gc_run",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("sz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sz0"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns")),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{65536}
              ),
              al_sym("sz0")
            )
          ),
          sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(
            al_sym("used_n"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("cur_hp"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("cur_hp"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
          sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
          sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
          sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
          sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
          sexp(al_sym("maj_req"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("is-major")))
        ),
        sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
        sexp(
          al_sym("tc-store"),
          al_sym("gc-bytes-alloc"),
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), al_sym("used_n"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("os"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("=="), al_sym("maj_req"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("isz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("nsz"), int64_t{65536}),
                  int64_t{65536},
                  al_sym("nsz")
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("isz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
            ),
            sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("m")),
            sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("m")),
            sexp(
              al_sym("tc-store"),
              al_sym("old-end"),
              sexp(al_sym("+"), al_sym("m"), al_sym("isz"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("semi-size")), int64_t{0}),
              sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("isz"))
            ),
            sexp(al_sym("set!"), al_sym("os"), al_sym("m")),
            sexp(al_sym("set!"), al_sym("ob"), al_sym("m")),
            sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("m"), al_sym("isz")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("os"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ns"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("to_s"), al_sym("i64"), al_sym("alt_s")),
              sexp(al_sym("to_e"), al_sym("i64"), al_sym("alt_e"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("to_s"), int64_t{0}),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s")), al_sym("nsz"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("to_s"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("to_e"), al_sym("to_s"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("to_s"),
                    sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        al_sym("nsz"),
                        int64_t{3},
                        int64_t{34},
                        int64_t{-1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                    ),
                    sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
                  ),
                  sexp(al_sym("set!"), al_sym("to_s"), al_sym("m")),
                  sexp(al_sym("set!"), al_sym("to_e"), sexp(al_sym("+"), al_sym("m"), al_sym("nsz")))
                )
              )
            ),
            sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("to_s")),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("to_e")),
            sexp(
              al_sym("tc-store"),
              al_sym("nursery-size"),
              sexp(al_sym("-"), al_sym("to_e"), al_sym("to_s"))
            ),
            sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
            sexp(
              al_sym("tc-store"),
              al_sym("gc-minor-cnt"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
            ),
            sexp(al_sym("tc-store"), al_sym("gc-bytes-live"), int64_t{0}),
            sexp(al_sym("hp-set"), al_sym("to_s")),
            sexp(al_sym("hl-set"), al_sym("to_e")),
            sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("to_s")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("maj_req"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
            sexp(al_sym("!="), al_sym("os"), int64_t{0}),
            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("ob"), al_sym("used_n")), al_sym("oe"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("to_slot"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{56})),
              sexp(al_sym("scan_s"), al_sym("i64"), al_sym("ob")),
              sexp(
                al_sym("nsz_cur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("ne"), al_sym("ns")),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_scan_all_roots",
              al_sym("tc"),
              al_sym("ns"),
              al_sym("ne"),
              int64_t{0},
              int64_t{0},
              al_sym("to_slot"),
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("new_ob"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_gc_scan_major_loop",
                    al_sym("scan_s"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                      int64_t{0}
                    ),
                    al_sym("ns"),
                    al_sym("nsz_cur"),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0},
                al_sym("new_ob")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_sweep_syms_2gen",
                al_sym("tc"),
                al_sym("ns"),
                al_sym("ne"),
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
              sexp(
                al_sym("tc-store"),
                al_sym("gc-minor-cnt"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")), int64_t{1})
              ),
              sexp(
                al_sym("tc-store"),
                al_sym("gc-bytes-live"),
                sexp(al_sym("-"), al_sym("new_ob"), al_sym("os"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
                  sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s")), al_sym("nsz")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("ns"),
                        sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
                      ),
                      sexp(al_sym("set!"), al_sym("ns"), al_sym("alt_s")),
                      sexp(al_sym("set!"), al_sym("ne"), al_sym("alt_e")),
                      sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("alt_s")),
                      sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("alt_e")),
                      sexp(
                        al_sym("tc-store"),
                        al_sym("nursery-size"),
                        sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                      )
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("alt_s"),
                      sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                    )
                  ),
                  sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                  sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
                )
              ),
              sexp(al_sym("hp-set"), al_sym("ns")),
              sexp(al_sym("hl-set"), al_sym("ne")),
              sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns")),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("old_used"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("ob"), al_sym("os")),
                sexp(al_sym("-"), al_sym("ob"), al_sym("os")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("extra_need"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("maj_req"), int64_t{1}),
                al_sym("maj_req"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("need"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("old_used"), al_sym("used_n")),
                  al_sym("extra_need")
                ),
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("min_sz"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("need"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(
              al_sym("s0"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("semi-size")), al_sym("nsz"))
            ),
            sexp(
              al_sym("new_sz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("s0"), int64_t{65536}),
                int64_t{65536},
                al_sym("s0")
              )
            ),
            sexp(al_sym("new_old"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<"), al_sym("new_sz"), al_sym("min_sz")),
              sexp(al_sym("u<"), al_sym("new_sz"), int64_t{1073741824})
            ),
            sexp(
              al_sym("set!"),
              al_sym("new_sz"),
              sexp(al_sym("shl"), al_sym("new_sz"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("new_sz"), al_sym("min_sz")),
            sexp(al_sym("set!"), al_sym("new_sz"), al_sym("min_sz"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("extra_need"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("new_sz"), sexp(al_sym("+"), al_sym("min_sz"), al_sym("nsz")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("new_sz"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("min_sz"), al_sym("nsz")), int64_t{4095}),
                int64_t{-4096}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("new_old"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("new_sz"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
              ),
              sexp(al_sym("u<"), al_sym("min_sz"), al_sym("new_sz"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("new_sz"), al_sym("min_sz")),
              sexp(
                al_sym("set!"),
                al_sym("new_old"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("new_sz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("new_old"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("new_old"), int64_t{-4096})
            ),
            sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
              sexp(al_sym("to_slot"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("tmp"))),
              sexp(
                al_sym("nsz_cur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                  ),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("osz_cur"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                  ),
                  sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, al_sym("new_old")),
            sexp(
              al_sym("call-void"),
              "rt_w1s_gc_scan_all_roots",
              al_sym("tc"),
              al_sym("ns"),
              al_sym("ne"),
              al_sym("os"),
              al_sym("oe"),
              al_sym("to_slot"),
              int64_t{1},
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("final_to"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_gc_scan_major_loop",
                    al_sym("new_old"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0}),
                    al_sym("ns"),
                    al_sym("nsz_cur"),
                    al_sym("os"),
                    al_sym("osz_cur")
                  )
                ),
                sexp(
                  al_sym("live_o"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("final_to"), al_sym("new_old"))
                ),
                sexp(al_sym("s_need"), al_sym("i64"), sexp(al_sym("shl"), al_sym("live_o"), int64_t{1})),
                sexp(
                  al_sym("s_cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("nsz"), int64_t{65536}),
                    int64_t{65536},
                    al_sym("nsz")
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1s_gc_sweep_syms_2gen",
                al_sym("tc"),
                al_sym("ns"),
                al_sym("ne"),
                al_sym("os"),
                al_sym("oe"),
                int64_t{1}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("os"),
                  sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
                )
              ),
              sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("new_old")),
              sexp(
                al_sym("tc-store"),
                al_sym("old-end"),
                sexp(al_sym("+"), al_sym("new_old"), al_sym("new_sz"))
              ),
              sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("final_to")),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<="), al_sym("s_cur"), al_sym("s_need")),
                  sexp(al_sym("u<"), al_sym("s_cur"), int64_t{1073741824})
                ),
                sexp(al_sym("set!"), al_sym("s_cur"), sexp(al_sym("shl"), al_sym("s_cur"), int64_t{1}))
              ),
              sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("s_cur")),
              sexp(al_sym("tc-store"), al_sym("gc-bytes-live"), al_sym("live_o")),
              sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
              sexp(
                al_sym("tc-store"),
                al_sym("gc-major-cnt"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-major-cnt")), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
                  sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s")), al_sym("nsz"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("ns"),
                      sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
                    ),
                    sexp(al_sym("set!"), al_sym("ns"), al_sym("alt_s")),
                    sexp(al_sym("set!"), al_sym("ne"), al_sym("alt_e")),
                    sexp(al_sym("tc-store"), al_sym("nursery-start"), al_sym("alt_s")),
                    sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("alt_e")),
                    sexp(
                      al_sym("tc-store"),
                      al_sym("nursery-size"),
                      sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                    )
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  )
                )
              ),
              sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
              sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("hp-set"), al_sym("ns")),
                  sexp(al_sym("hl-set"), al_sym("ne")),
                  sexp(al_sym("call-void"), "rt_w1s_sync_arenas", al_sym("tc"), al_sym("ns"))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1s_old_trim",
                al_sym("new_old"),
                al_sym("new_sz"),
                al_sym("live_o"),
                al_sym("extra_need"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                  int64_t{0}
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Compact no-BigInt `rt_w1n_f64_unbox_slow` and `rt_w1d_val_to_f32_bits` when BigInts are provably unconstructible.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_nobig_flt_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1n_f64_unbox_slow",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(al_sym("bits->f64"), int64_t{0}))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_val_to_f32_bits",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i32")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("v"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), int64_t{0}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("neg"),
                  al_sym("i64"),
                  sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{0}), int64_t{1}, int64_t{0})
                ),
                sexp(
                  al_sym("mag"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                    sexp(al_sym("-"), int64_t{0}, al_sym("v")),
                    al_sym("v")
                  )
                ),
                sexp(al_sym("lz"), al_sym("i64"), sexp(al_sym("clz"), al_sym("mag"))),
                sexp(al_sym("norm64"), al_sym("i64"), sexp(al_sym("shl"), al_sym("mag"), al_sym("lz"))),
                sexp(al_sym("exp"), al_sym("i64"), sexp(al_sym("-"), int64_t{63}, al_sym("lz"))),
                sexp(al_sym("mant"), al_sym("i64"), sexp(al_sym("shr"), al_sym("norm64"), int64_t{40})),
                sexp(
                  al_sym("rem40"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("norm64"), int64_t{1099511627775LL})
                ),
                sexp(al_sym("rnd"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rem40"), int64_t{39})),
                sexp(
                  al_sym("stk"),
                  al_sym("i64"),
                  sexp(al_sym("and"), al_sym("rem40"), int64_t{549755813887LL})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rnd"), int64_t{0}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("stk"), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mant"), int64_t{1}), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("+"), al_sym("mant"), int64_t{1})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("mant"), int64_t{24}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("mant"), sexp(al_sym("shr"), al_sym("mant"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("exp"), sexp(al_sym("+"), al_sym("exp"), int64_t{1}))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("fbits"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("exp"), int64_t{127}), int64_t{23}),
                      sexp(al_sym("and"), al_sym("mant"), int64_t{8388607})
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("trunc"),
                    al_sym("i32"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                      sexp(al_sym("or"), al_sym("fbits"), int64_t{2147483648LL}),
                      al_sym("fbits")
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{216}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("f32->bits"),
              sexp(
                al_sym("f64->f32"),
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{8}
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(al_sym("trunc"), al_sym("i32"), int64_t{0}))
      )
    )
  );
}

/// Zero-heap fixnum-only FFI scalar marshalers when `has-big` is nil and every `i64`/`u64`/`int` export param is guarded.
// local
[[nodiscard]] AlVal xa_be_wasm_diet_ffi_fix_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_i64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("sar"), al_sym("s"), int64_t{3}), al_sym("x")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_i64ovf")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_u64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("x"), int64_t{1152921504606846975LL}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_i64ovf")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_i64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_u64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), al_sym("n"))
          )
        ),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Assemble all compact Wasm32 runtime overrides for raw-level overlay (pruned by closed-world `caps`).
// local
[[nodiscard]] AlVal xa_be_wasm_rt_diet_overrides_for(auto caps, auto rt_set, auto compact_p, auto ffi_fix_p, auto mcu_p) {
  const auto uses_syms = (!(al_is_null(al_get(caps, "uses-syms"))));
  const auto uses_heap = (!(al_is_null(al_get(caps, "uses-heap"))));
  const auto has_big = (!(al_is_null(al_get(caps, "has-big"))));
  const auto has_flt = ((!(al_is_null(al_get(caps, "has-f64")))) ||
    (!(al_is_null(al_get(caps, "has-f64v")))) ||
    (!(al_is_null(al_get(caps, "has-f32v")))) ||
    (!(al_is_null(al_get(caps, "has-f64s")))));
  const auto r0 = al_cons(sexp(
    al_sym("routine"),
    "rt_restore_heap_regs",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("ret"))
  ), al_cons(xa_be_wasm_diet_init_tc_routine(uses_syms, uses_heap, mcu_p), xa_append_fast(
    xa_be_wasm_diet_gc_hooks(uses_syms, rt_set, compact_p),
    xa_append_fast(
      xa_be_wasm_diet_eq_routines(caps, has_flt, compact_p),
      xa_append_fast(
        xa_be_wasm_diet_hamt_routines(rt_set),
        xa_append_fast(xa_be_wasm_diet_f32_dot_routines(), xa_be_wasm_diet_sym_routines(true))
      )
    )
  )));
  const auto r0a = [&]() -> AlVal {
    if (!(al_is_null(al_get(caps, "uses-arena")))) {
      return r0;
    } else {
      return xa_append_fast(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_w1s_arena_grow",
            sexp(sexp(al_sym("need"), al_sym("i64"))),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("routine"),
            "rt_w1s_sync_arenas",
            sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("base_hp"), al_sym("i64"))),
            al_sym("->"),
            nullptr,
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"))
          )
        ),
        r0
      );
    }
  }();
  const auto r0b = [&]() -> AlVal {
    if (al_truthy(compact_p)) {
      return xa_append_fast(
        xa_be_wasm_diet_compact_gc_loops(),
        xa_append_fast(
          xa_be_wasm_diet_compact_gc_run(),
          xa_append_fast(
            xa_be_wasm_diet_compact_sha256_routine(),
            xa_append_fast(
              xa_be_wasm_diet_compact_heap_routines(),
              xa_append_fast(
                xa_be_wasm_diet_compact_vec_routines(),
                xa_append_fast(xa_be_wasm_diet_compact_fbip_beam_routines(), r0a)
              )
            )
          )
        )
      );
    } else {
      return r0a;
    }
  }();
  const auto r0c = [&]() -> AlVal {
    if (!(al_is_null(al_get(caps, "has-map")))) {
      return r0b;
    } else {
      return xa_append_fast(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_w1d_hnode_eq",
            sexp(
              sexp(al_sym("hn1"), al_sym("val")),
              sexp(al_sym("hn2"), al_sym("val")),
              sexp(al_sym("rem"), al_sym("i64")),
              sexp(al_sym("slim"), al_sym("i64"))
            ),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("routine"),
            "rt_w1d_hnode_eq_sb",
            sexp(
              sexp(al_sym("hn1"), al_sym("val")),
              sexp(al_sym("hn2"), al_sym("val")),
              sexp(al_sym("rem"), al_sym("i64")),
              sexp(al_sym("slim"), al_sym("i64"))
            ),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("routine"),
            "rt_w1d_hnode_no_nan",
            sexp(sexp(al_sym("hn"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        r0b
      );
    }
  }();
  const auto r0d = [&]() -> AlVal {
    if ((!(al_is_null(al_get(caps, "has-f64s")))) || (!(al_is_null(al_get(caps, "has-i64s"))))) {
      return r0c;
    } else {
      return xa_append_fast(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_vec_ref_raw",
            sexp(
              sexp(al_sym("col"), al_sym("val")),
              sexp(al_sym("idx"), al_sym("val")),
              sexp(al_sym("is_i64"), al_sym("i64"))
            ),
            al_sym("->"),
            sexp(al_sym("val")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("routine"),
            "rt_w1d_eq_cross_struct",
            sexp(
              sexp(al_sym("rs"), al_sym("val")),
              sexp(al_sym("bv"), al_sym("val")),
              sexp(al_sym("is_i64"), al_sym("i64")),
              sexp(al_sym("nrem"), al_sym("i64")),
              sexp(al_sym("slim"), al_sym("i64"))
            ),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        r0c
      );
    }
  }();
  const auto r1a = [&]() -> AlVal {
    if (al_truthy(has_big)) {
      return r0d;
    } else {
      return xa_append_fast(
        xa_be_wasm_diet_nobig_flt_routines(),
        al_if(al_truthy(ffi_fix_p), [&]() { return xa_append_fast(xa_be_wasm_diet_ffi_fix_routines(), r0d); }, [&]() { return r0d; })
      );
    }
  }();
  const auto r1 = al_if(al_truthy(has_flt), [&]() { return r1a; }, [&]() { return xa_append_fast(xa_be_wasm_diet_no_f64_arith(rt_set), r1a); });
  const auto r2 = al_cons(sexp(
    al_sym("routine"),
    "rt_f64_parse_fast_raw",
    sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("slen"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("tailcall"), "rt_w1n_f64_parse_general", al_sym("s"), al_sym("slen"))
  ), r1);
  const auto r3 = xa_append_fast(
    xa_be_wasm_diet_fmt_num_routines(has_big, compact_p),
    xa_append_fast(
      xa_be_wasm_diet_strbuf_i64_routines(),
      xa_append_fast(
        xa_be_wasm_diet_crc32c_routines(),
        xa_append_fast(
          xa_be_wasm_diet_error_routines(),
          xa_append_fast(
            xa_be_wasm_diet_sget_routines(),
            xa_append_fast(xa_be_wasm_diet_has_nan_routines(has_flt), r2)
          )
        )
      )
    )
  );
  return al_cons(xa_be_wasm_diet_put_routine(caps, rt_set), al_cons(xa_be_wasm_diet_at_routine(caps, rt_set), al_cons(xa_be_wasm_diet_str_routine(caps, rt_set), al_cons(xa_be_wasm_diet_fmt_inner_routine(caps, rt_set), al_cons(xa_be_wasm_diet_err_i64_routine(caps), al_cons(xa_be_wasm_diet_key_cmp_atom_routine(caps), r3))))));
}

/// True when `nm` is a generic arithmetic/formatting dispatcher whose `rt_f64_box` edge only runs if an f64 already exists.
// local
[[nodiscard]] AlVal xa_be_wasm_generic_f64_hub_p(auto nm) {
  return xa_be_wasm_str_case(
    nm,
    ("rt_add2"("rt_sub2", "rt_mul2", "rt_div2", "rt_mod2", "rt_w1n_add_slow", "rt_w1n_sub_slow", "rt_w1n_mul_slow", "rt_b_f64_add", "rt_b_f64_sub", "rt_b_f64_mul", "rt_b_f64_div", "rt_w1n_f64_add_slow", "rt_w1n_f64_sub_slow", "rt_w1n_f64_mul_slow", "rt_w1n_f64_div_slow", "rt_w1d_raws_at", "rt_w1d_fmt_inner", "rt_f64_box", "rt_w1d_f64_box", "rt_ffi_box_f64", "rt_b_f64_vec_ref", "rt_b_f32_vec_ref", "rt_vec_ref_raw"))(true),
    else_(nullptr)
  );
}

/// True when any non-hub surviving raw routine in `ks` calls `rt_f64_box` or `rt_w1d_f64_box`.
// local
[[nodiscard]] AlVal xa_be_wasm_raw_has_f64_prod_p(auto ks, auto body_m, auto td, auto bclo_tbl) {
  if (al_is_null(ks)) {
    return nullptr;
  } else {
    const auto nm = al_head(ks);
    const auto bh = al_if(al_truthy(xa_be_wasm_generic_f64_hub_p(nm)), [&]() { return nullptr; }, [&]() { return xa_sb_get(nm, body_m); });
    const auto refs = al_if(al_is_null(bh), [&]() { return nullptr; }, [&]() { return xa_air_rt_raw_scan_body(al_tail(bh), td, bclo_tbl, nullptr); });
    if (al_truthy(xa_air_v_in_list_p("rt_f64_box", refs)) ||
      al_truthy(xa_air_v_in_list_p("rt_w1d_f64_box", refs))) {
      return true;
    } else {
      return xa_be_wasm_raw_has_f64_prod_p(al_tail(ks), body_m, td, bclo_tbl);
    }
  }
}

/// Set capability key `k` in `m` when already set or any runtime producer in `prods` survived in `rt-set`.
// local
[[nodiscard]] AlVal xa_be_wasm_cap_or_rt(auto m, auto k, auto prods, auto rt_set) {
  if ((!(al_is_null(al_get(m, k)))) || al_truthy(xa_be_wasm_blk_live_p(prods, rt_set))) {
    return al_put(m, k, true);
  } else {
    return m;
  }
}

/// Refine closed-world capability flags from raw shaken `visited` + `body-m` before lowering, ensuring
/// runtime-constructed BigInts, typed vectors, slices, pids, symbols, arenas, heap, and floats are never missed.
// local
[[nodiscard]] AlVal xa_be_wasm_refine_caps_raw(auto caps0, auto visited, auto body_m, auto td, auto bclo_tbl) {
  const auto c1 = xa_be_wasm_cap_or_rt(
    caps0,
    "has-big",
    sexp(
      "rt_alloc_big",
      "rt_w1n_alloc_big_raw",
      "rt_i64_to_val",
      "rt_u64_to_val",
      "rt_w1d_i64_to_val",
      "rt_w1d_u64_to_val",
      "rt_w1d_alloc_big2",
      "rt_w1d_i128_to_val",
      "rt_big_norm",
      "rt_cstr_to_num"
    ),
    visited
  );
  const auto c2 = xa_be_wasm_cap_or_rt(
    c1,
    "has-u8v",
    sexp(
      "rt_b_u8_vec_make",
      "rt_b_u8_vec_from_list",
      "rt_w1d_u8_vec_make_slow",
      "rt_b_f64_vec_mask_filter",
      "rt_b_i32_vec_mask_range",
      "rt_b_sys_fd_read_bytes",
      "rt_b_fd_pread_u8",
      "rt_ffi_read_bytes"
    ),
    visited
  );
  const auto c3 = xa_be_wasm_cap_or_rt(
    c2,
    "has-i32v",
    sexp(
      "rt_b_i32_vec_make",
      "rt_b_i32_vec_from_list",
      "rt_w1d_i32_vec_make_slow",
      "rt_b_f64_vec_filter_sel",
      "rt_b_i32_vec_filter_range",
      "rt_b_i32_vec_filter_sel",
      "rt_b_i32_vec_pack_cond",
      "rt_b_i32_vec_add"
    ),
    visited
  );
  const auto c4 = xa_be_wasm_cap_or_rt(
    c3,
    "has-i64v",
    sexp(
      "rt_b_i64_vec_make",
      "rt_b_i64_vec_from_list",
      "rt_w1d_i64_vec_make_slow",
      "rt_b_i32_vec_hist",
      "rt_b_i64_vec_radix_part8",
      "rt_ffi_read_i64_vec"
    ),
    visited
  );
  const auto c5 = xa_be_wasm_cap_or_rt(
    c4,
    "has-f32v",
    sexp(
      "rt_b_f32_vec_make",
      "rt_b_f32_vec_from_list",
      "rt_w1d_f32_vec_make_slow",
      "rt_b_f32_vec_add",
      "rt_b_f32_vec_scale"
    ),
    visited
  );
  const auto c6 = xa_be_wasm_cap_or_rt(
    c5,
    "has-f64v",
    sexp(
      "rt_b_f64_vec_make",
      "rt_b_f64_vec_from_list",
      "rt_w1d_f64_vec_make_slow",
      "rt_b_f32_vec_dot_batch",
      "rt_b_f32_vec_dot_rows",
      "rt_b_i64_vec_hash_sum",
      "rt_b_i64_vec_radix_part8",
      "rt_ffi_read_f64_vec",
      "rt_b_fd_mmap_read_f64_vec"
    ),
    visited
  );
  const auto c7 = xa_be_wasm_cap_or_rt(
    c6,
    "has-slice",
    sexp("rt_b_slice", "rt_w1d_slice_alloc_slow"),
    visited
  );
  const auto c7b = xa_be_wasm_cap_or_rt(
    c7,
    "has-pid",
    sexp("rt_b_spawn", "rt_b_self", "rt_b_make_pid"),
    visited
  );
  const auto c7c = xa_be_wasm_cap_or_rt(
    c7b,
    "has-ext-bytes",
    sexp("rt_ext_bytes_from_str", "rt_ext_bytes_slice", "rt_ffi_ext_bytes_wrap"),
    visited
  );
  const auto c7d = xa_be_wasm_cap_or_rt(
    c7c,
    "has-mut-bytes",
    sexp(
      "rt_mut_bytes_wrap",
      "rt_mut_bytes_len",
      "rt_mut_bytes_u8_at",
      "rt_mut_bytes_u16_at",
      "rt_mut_bytes_u32_at",
      "rt_mut_bytes_u8_set",
      "rt_mut_bytes_u16_set",
      "rt_mut_bytes_u32_set",
      "rt_mut_bytes_copy_from",
      "rt_mut_bytes_resolve"
    ),
    visited
  );
  const auto c8 = xa_be_wasm_cap_or_rt(
    c7d,
    "uses-syms",
    sexp(
      "rt_intern_buf",
      "rt_intern_buf_ptr",
      "rt_b_string_to_symbol",
      "rt_str_range_to_sym",
      "rt_init_syms_wasm"
    ),
    visited
  );
  const auto c9 = xa_be_wasm_cap_or_rt(
    c8,
    "uses-arena",
    sexp("rt_arena_enter", "rt_arena_exit", "rt_arena_exit_mv", "rt_w2p_wasm_arena_unwind"),
    visited
  );
  const auto c10 = xa_be_wasm_cap_or_rt(
    c9,
    "uses-heap",
    sexp(
      "rt_alloc",
      "rt_alloc_slow",
      "rt_str_alloc",
      "rt_old_alloc",
      "rt_gc_run",
      "rt_b_cons",
      "rt_b_vec",
      "rt_b_map_from_pairs",
      "rt_intern_buf_ptr"
    ),
    visited
  );
  const auto c11 = al_if(al_truthy(al_get(c10, "uses-syms")), [&]() { return al_put(c10, "uses-heap", true); }, [&]() { return c10; });
  const auto has_f64 = al_or(
    (!(al_is_null(al_get(c11, "has-f64")))),
    [&]() -> AlVal {
      return al_or(
        (!(al_is_null(al_get(c11, "has-f64v")))),
        [&]() -> AlVal {
          return al_or(
            (!(al_is_null(al_get(c11, "has-f32v")))),
            [&]() -> AlVal {
              return al_and(
                ((!(al_is_null(al_get(visited, "rt_f64_box")))) ||
                  (!(al_is_null(al_get(visited, "rt_w1d_f64_box"))))),
                [&]() -> AlVal {
                  return xa_be_wasm_raw_has_f64_prod_p(al_map_keys(visited), body_m, td, bclo_tbl);
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(has_f64)) {
    return al_put(c11, "has-f64", true);
  } else {
    return c11;
  }
}

/// Overlay Alien-S routine forms `forms` onto `(list body-m alias-m sigs lbl-m form-m ovr-set)`.
// local
[[nodiscard]] AlVal xa_be_wasm_overlay_forms(auto forms, auto st, auto mark_ovr) {
  if (al_is_null(forms)) {
    return st;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto hdr = xa_air_rt_parse_routine_hdr(f);
      const auto nm = al_nth(int64_t{0}, hdr);
      const auto ps = al_nth(int64_t{1}, hdr);
      const auto rs = al_nth(int64_t{2}, hdr);
      const auto ats = al_nth(int64_t{3}, hdr);
      const auto bd = al_nth(int64_t{4}, hdr);
      const auto ar = al_if(al_truthy(xa_air_rt_variadic_rt_p(nm)), [&]() { return int64_t{-1}; }, [&]() { return xa_list_len(ps); });
      return xa_be_wasm_overlay_forms(
        al_tail(forms),
        al_list(
          xa_sb_put(nm, bd, al_nth(int64_t{0}, st)),
          xa_air_rt_shake_reg_attr_aliases(ats, nm, xa_sb_put(nm, nm, al_nth(int64_t{1}, st))),
          xa_sb_put(nm, rs, al_nth(int64_t{2}, st)),
          xa_air_rt_reg_entry_aliases(
            ats,
            ar,
            xa_sb_put(nm, al_list(nm, nullptr, ar), al_nth(int64_t{3}, st))
          ),
          al_put(al_nth(int64_t{4}, st), nm, f),
          al_if(al_truthy(mark_ovr), [&]() { return al_put(al_nth(int64_t{5}, st), nm, true); }, [&]() { return al_nth(int64_t{5}, st); })
        ),
        mark_ovr
      );
    } else {
      return xa_be_wasm_overlay_forms(al_tail(forms), st, mark_ovr);
    }
  }
}

/// Collect exact Wasm32 runtime roots from user AIR operands `ops` (`const-p` true only for `h.const`).
// local
[[nodiscard]] AlVal xa_be_wasm_root_ops(auto ops, auto dm, auto const_p, auto acc) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    const auto op = al_head(ops);
    const auto tg = xa_air_v_op_tag(op);
    const auto a1 = xa_air_v_op_arg1(op);
    const auto acc1 = [&]() -> AlVal {
      if (al_truthy(const_p) &&
        al_eq(tg, al_sym("imm-sym")) &&
        (!(al_equal(al_string_downcase(al_str(a1)), "t")))) {
        return al_cons("rt_init_syms_wasm", al_cons("rt_intern_buf_ptr", acc));
      } else if (al_truthy(const_p) &&
        al_eq(tg, al_sym("imm-i")) &&
        al_is_int(a1) &&
        (!al_is_f64(a1)) &&
        (!al_truthy(xa_be_a64_fixnum_fits(a1)))) {
        return al_cons("rt_init_bigs_wasm", al_cons("rt_cstr_to_num", acc));
      } else if (al_eq(tg, al_sym("imm-data"))) {
        const auto e = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, a1); });
        const auto kd = al_if(al_is_null(e), [&]() { return ""; }, [&]() { return al_nth(int64_t{0}, e); });
        if (al_equal(kd, "symbol")) {
          return al_cons("rt_init_syms_wasm", al_cons("rt_intern_buf_ptr", acc));
        } else if (al_equal(kd, "bigint")) {
          return al_cons("rt_init_bigs_wasm", al_cons("rt_cstr_to_num", acc));
        } else if (al_equal(kd, "pair") || al_equal(kd, "vec") || al_equal(kd, "map")) {
          return al_cons("rt_b_cons", al_cons("rt_b_vec", al_cons("rt_w2p_alloc_vec_nil", al_cons("rt_rem_slot", al_cons("rt_b_map_from_pairs", al_cons("rt_init_syms_wasm", al_cons("rt_intern_buf_ptr", acc)))))));
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xa_be_wasm_root_ops(al_tail(ops), dm, const_p, acc1);
  }
}

/// Collect exact Wasm32 runtime roots from user AIR instructions `i..n-1` onto `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_root_insts(auto insts, auto i, auto n, auto dm, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto a0 = xa_be_wasm_root_ops(args, dm, al_equal(op, "h.const"), acc);
    const auto a1 = [&]() -> AlVal {
      if (al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) {
        const auto cn = xa_air_v_callee_name(args);
        if (al_is_str(cn) && al_string_eq_at(cn, int64_t{0}, "rt_")) {
          return al_cons(cn, a0);
        } else {
          return a0;
        }
      } else if (al_equal(op, "l.sym.addr")) {
        const auto sn = al_str(xa_air_v_op_arg1(al_head(args)));
        if (al_string_eq_at(sn, int64_t{0}, "rt_")) {
          return al_cons(sn, a0);
        } else {
          return a0;
        }
      } else if (al_equal(op, "l.alloc")) {
        return al_cons("rt_cons_slow", al_cons("rt_alloc_slow", al_cons("rt_alloc", al_cons("rt_gc_run", a0))));
      } else if (al_equal(op, "l.alloc.fill")) {
        return al_cons("rt_alloc_slow", al_cons("rt_alloc", al_cons("rt_gc_run", al_cons("rt_wasm_alloc_fill", al_cons("rt_rem_slot", a0)))));
      } else if (al_equal(op, "l.store.wb")) {
        return al_cons("rt_rem_slot", a0);
      } else if (al_equal(op, "h.clo.new")) {
        if (xa_list_len(args) > int64_t{1}) {
          return al_cons("rt_alloc_clo", al_cons("rt_rem_slot", al_cons("rt_alloc_slow", al_cons("rt_gc_run", al_cons("rt_err_arity_clo", a0)))));
        } else {
          return al_cons("rt_err_arity_clo", a0);
        }
      } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
        return al_cons("rt_err_notfn", al_cons("rt_err_arity_clo", a0));
      } else if (al_equal(op, "l.sdiv") ||
        al_equal(op, "l.udiv") ||
        al_equal(op, "l.srem") ||
        al_equal(op, "l.urem")) {
        return al_cons("rt_div_zero", a0);
      } else if (al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit")) {
        return al_cons("rt_arena_enter", al_cons("rt_arena_exit", al_cons("rt_arena_exit_mv", al_cons("rt_arena_unwind_to_depth", al_cons("rt_w2p_wasm_arena_unwind", a0)))));
      } else if (al_equal(op, "l.bswap")) {
        return al_cons("rt_wasm_bswap64", a0);
      } else if (al_equal(op, "l.mulh")) {
        return al_cons("rt_wasm_mulh", a0);
      } else if (al_equal(op, "l.umulh")) {
        return al_cons("rt_wasm_umulh", a0);
      } else if (al_equal(op, "l.sys")) {
        return al_cons(al_cat("rt_wasm_sys_", al_str(xa_air_v_op_arg1(al_head(args)))), a0);
      } else if (al_equal(op, "l.fma") || al_equal(op, "v.fma")) {
        return al_cons("rt_fma_soft_f64", al_cons("rt_fma_soft_f32", a0));
      } else if (al_equal(op, "l.fmsub") || al_equal(op, "v.fmsub")) {
        return al_cons("rt_fmsub_soft_f64", al_cons("rt_fmsub_soft_f32", a0));
      } else if (al_equal(op, "l.f16.widen") || al_equal(op, "v.f16.widen")) {
        return al_cons("rt_f16_to_f32", a0);
      } else if (al_equal(op, "l.f16.narrow") || al_equal(op, "v.f16.narrow")) {
        return al_cons("rt_f32_to_f16", a0);
      } else {
        return a0;
      }
    }();
    return xa_be_wasm_root_insts(insts, al_fx_add(i, int64_t{1}), n, dm, a1);
  }
}

/// Collect exact Wasm32 runtime roots across blocks `bi..nb-1` of a user function (including `unreachable` -> `rt_err_type`).
// local
[[nodiscard]] AlVal xa_be_wasm_root_blks(auto blks, auto bi, auto nb, auto dm, auto acc) {
  if (bi >= nb) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto a0 = xa_be_wasm_root_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), dm, acc);
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto a1 = xa_be_wasm_root_ops(targs, dm, nullptr, a0);
    const auto rg = al_if(((!al_is_null(tm)) && (!al_is_null(xa_be_wasm_retguard(xa_air_term_attrs(tm))))), [&]() { return al_cons("rt_wasm_retguard", al_cons("rt_wasm_retguard_state", al_cons("rt_err_i64_val", al_cons("rt_err_type", a1)))); }, [&]() { return a1; });
    const auto a2 = [&]() -> AlVal {
      if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u") || al_equal(top, "tailcall.rt")) {
        const auto cn = xa_air_v_callee_name(targs);
        if (al_is_str(cn) && al_string_eq_at(cn, int64_t{0}, "rt_")) {
          return al_cons(cn, rg);
        } else {
          return rg;
        }
      } else if (al_equal(top, "tailcall.clo")) {
        return al_cons("rt_err_notfn", al_cons("rt_err_arity_clo", rg));
      } else if (al_equal(top, "trap")) {
        const auto k = al_str(xa_air_v_op_arg1(al_head(targs)));
        return al_cons([&]() -> AlVal {
          if (al_equal(k, "user")) {
            return "rt_b_error";
          } else if (al_equal(k, "user_str")) {
            return "rt_wasm_error_str";
          } else {
            return xa_air_rt_trap_label(k);
          }
        }(), rg);
      } else if (al_equal(top, "unreachable")) {
        return al_cons("rt_err_type", rg);
      } else {
        return rg;
      }
    }();
    return xa_be_wasm_root_blks(blks, al_fx_add(bi, int64_t{1}), nb, dm, a2);
  }
}

/// Collect exact Wasm32 runtime roots across all user functions `fns`.
// local
[[nodiscard]] AlVal xa_be_wasm_root_fns(auto fns, auto dm, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto blks = xa_air_fn_blocks(al_head(fns));
    return xa_be_wasm_root_fns(
      al_tail(fns),
      dm,
      xa_be_wasm_root_blks(blks, int64_t{0}, xa_air_v_nblks(blks), dm, acc)
    );
  }
}

/// True when `s` is a built-in Wasm32 backend intrinsic or unconditionally emitted Wasm static data cell (safe on the
/// zero-portable fast path without overlaying `xa-be-wasm-rt-diet-overrides-for`).
// local
[[nodiscard]] AlVal xa_be_wasm_fast_builtin_p(auto s) {
  return (al_equal(s, "rt_wasm_memory_size") ||
    al_equal(s, "rt_wasm_memory_grow") ||
    al_equal(s, "rt_wasm_host_write") ||
    al_equal(s, "rt_wasm_host_read") ||
    al_equal(s, "rt_wasm_host_exit") ||
    al_equal(s, "rt_wasm_clock_ns") ||
    al_equal(s, "rt_wasm_wall_ns") ||
    al_equal(s, "rt_wasm_stack_trap") ||
    al_equal(s, "rt_wasm_oob_trap") ||
    al_equal(s, "rt_wasm_sync_memlim") ||
    al_equal(s, "rt_wasm_host_return") ||
    al_equal(s, "rt_wasm_reset_state") ||
    al_equal(s, "rt_wasm_leaf_cold") ||
    al_equal(s, "rt_wasm_msg_i64ovf") ||
    al_equal(s, "rt_wasm_restore_state") ||
    al_equal(s, "rt_wasm_image_end") ||
    al_equal(s, "rt_wasm_mmap_base") ||
    al_equal(s, "rt_wasm_mm_brk") ||
    al_equal(s, "rt_wasm_mm_free") ||
    al_equal(s, "rt_wasm_ffi_base") ||
    al_equal(s, "rt_wasm_ffi_extent") ||
    al_equal(s, "rt_wasm_ffi_free_head") ||
    al_equal(s, "rt_wasm_ffi_limit") ||
    al_equal(s, "rt_wasm_msg_oob") ||
    al_equal(s, "rt_wasm_msg_stk") ||
    al_equal(s, "rt_wasm_sp_nl") ||
    al_equal(s, "rt_wasm_tail_argv") ||
    al_equal(s, "rt_wasm_scratch_cells") ||
    al_equal(s, "rt_wasm_static_str_t") ||
    al_equal(s, "rt_wasm_static_sym_t") ||
    al_equal(s, "rt_semi_size") ||
    al_equal(s, "rt_hash_seed") ||
    al_equal(s, "rt_val_empty_str") ||
    al_equal(s, "rt_str_empty") ||
    al_equal(s, "rt_val_t") ||
    al_equal(s, "rt_main_stk_limit"));
}

/// True when every symbol in `ks` is either in `own-alias` or a built-in Wasm32 intrinsic/static data cell.
// local
[[nodiscard]] AlVal xa_be_wasm_all_fast_ok_p(auto ks, auto own_alias) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto s = al_head(ks);
    if (al_truthy(xa_sb_has_p(s, own_alias)) || al_truthy(xa_be_wasm_fast_builtin_p(s))) {
      return xa_be_wasm_all_fast_ok_p(al_tail(ks), own_alias);
    } else {
      return nullptr;
    }
  }
}

/// Filter routine forms in `forms` to those visited in `vis` and matching `want-ovr` membership in `ovr-set`.
// local
[[nodiscard]] AlVal xa_be_wasm_pick_forms(auto forms, auto vis, auto ovr_set, auto want_ovr, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_equal(xa_air_rt_kw_str(al_head(f)), "routine")) {
      const auto nm = xa_air_rt_routine_name(f);
      const auto keep = ((!(al_is_null(al_get(vis, nm)))) && al_eq((!(al_is_null(al_get(ovr_set, nm)))), want_ovr));
      return xa_be_wasm_pick_forms(
        al_tail(forms),
        vis,
        ovr_set,
        want_ovr,
        al_if(al_truthy(keep), [&]() { return al_cons(f, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_be_wasm_pick_forms(al_tail(forms), vis, ovr_set, want_ovr, acc);
    }
  }
}

/// Collect visited own/override forms from `form-m` in deterministic order `names` (deduplicated via `seen`).
// local
[[nodiscard]] AlVal xa_be_wasm_pick_own(auto names, auto vis, auto form_m, auto seen, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    if (al_is_null(al_get(vis, nm)) || (!(al_is_null(al_get(seen, nm))))) {
      return xa_be_wasm_pick_own(al_tail(names), vis, form_m, seen, acc);
    } else {
      const auto f = al_get(form_m, nm);
      return xa_be_wasm_pick_own(
        al_tail(names),
        vis,
        form_m,
        al_put(seen, nm, true),
        al_if(al_is_null(f), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
      );
    }
  }
}

/// True when maps `m1` and `m2` contain the exact same key set (used for monotonic fixpoint convergence).
// local
[[nodiscard]] AlVal xa_be_wasm_map_eq_p(auto m1, auto m2) {
  return al_and(
    (al_len(m1) == al_len(m2)),
    [&]() -> AlVal {
      return xa_be_wasm_nf_all_in_p(al_map_keys(m1), m2);
    }
  );
}

/// Compute exact raw-shaking roots for one fixpoint iteration given base `roots`, current `caps`, and previous `vis`.
// local
[[nodiscard]] AlVal xa_be_wasm_rt_iter_roots(auto roots, auto caps, auto vis) {
  const auto w0 = [&]() -> AlVal {
    if (al_truthy(al_get(caps, "uses-heap"))) {
      return xa_append_fast(
        sexp("rt_gc_run", "rt_alloc_slow", "rt_rem_slot", "rt_wasm_alloc_fill"),
        roots
      );
    } else {
      return roots;
    }
  }();
  const auto w1 = al_if(al_truthy(al_get(caps, "uses-arena")), [&]() { return xa_append_fast(sexp("rt_arena_unwind_to_depth", "rt_w2p_wasm_arena_unwind"), w0); }, [&]() { return w0; });
  const auto w2 = al_if(al_truthy(al_get(caps, "uses-syms")), [&]() { return al_cons("rt_init_syms_wasm", al_cons("rt_intern_buf_ptr", w1)); }, [&]() { return w1; });
  const auto w3 = al_if(al_truthy(al_get(caps, "has-big")), [&]() { return al_cons("rt_init_bigs_wasm", al_cons("rt_cstr_to_num", w2)); }, [&]() { return w2; });
  const auto w4 = al_if(((!al_is_null(vis)) && al_truthy(al_get(vis, "rt_call_clo"))), [&]() { return al_cons("rt_err_notfn", w3); }, [&]() { return w3; });
  if ((!al_is_null(vis)) && al_truthy(al_get(vis, "rt_call_clo_vec"))) {
    return al_cons("rt_err_notfn", al_cons("rt_err_not_vec", al_cons("rt_prim_oob", w4)));
  } else {
    return w4;
  }
}

/// True when S-expr `x` is a strippable ext-bytes (`sub`/`kind` 64, `code` 22) or mut-bytes (`sub`/`kind` 96, `code` 23)
/// atomic equality test under `(strip-eb strip-mb)`.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_atom_test_p(auto x, auto strip_eb, auto strip_mb) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_head(x), al_sym("==")),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(x)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(al_tail(x))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(al_tail(al_tail(x)))),
                    [&]() -> AlVal {
                      return al_or(
                        al_and(
                          strip_eb,
                          [&]() -> AlVal {
                            return (((al_eq(al_nth(int64_t{1}, x), al_sym("sub")) ||
                                  al_eq(al_nth(int64_t{1}, x), al_sym("kind"))) &&
                                al_equal(al_nth(int64_t{2}, x), int64_t{64})) ||
                              (al_eq(al_nth(int64_t{1}, x), al_sym("code")) &&
                                al_equal(al_nth(int64_t{2}, x), int64_t{22})));
                          }
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            strip_mb,
                            [&]() -> AlVal {
                              return (((al_eq(al_nth(int64_t{1}, x), al_sym("sub")) ||
                                    al_eq(al_nth(int64_t{1}, x), al_sym("kind"))) &&
                                  al_equal(al_nth(int64_t{2}, x), int64_t{96})) ||
                                (al_eq(al_nth(int64_t{1}, x), al_sym("code")) &&
                                  al_equal(al_nth(int64_t{2}, x), int64_t{23})));
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True when every element of `xs` satisfies `xa-be-wasm-eb-atom-test-p`.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_all_atoms_p(auto xs, auto strip_eb, auto strip_mb) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_truthy(xa_be_wasm_eb_atom_test_p(al_head(xs), strip_eb, strip_mb)))) {
    return nullptr;
  } else {
    return xa_be_wasm_eb_all_atoms_p(al_tail(xs), strip_eb, strip_mb);
  }
}

/// True when S-expr `x` is a strippable test (single equality or `(or ...)` whose arms are all strippable).
// local
[[nodiscard]] AlVal xa_be_wasm_eb_test_p(auto x, auto strip_eb, auto strip_mb) {
  return al_or(
    xa_be_wasm_eb_atom_test_p(x, strip_eb, strip_mb),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(x),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(x), al_sym("or")),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(x)),
                [&]() -> AlVal {
                  return xa_be_wasm_eb_all_atoms_p(al_tail(x), strip_eb, strip_mb);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Strip unreachable ext-bytes/mut-bytes arms and revert ext-bytes GC bitmasks in one Alien-S expression.
/// Uses explicit continuation stack so Stage-0 compliance holds (zero non-tail direct self-recursion).
// local
[[nodiscard]] AlVal xa_be_wasm_strip_eb_expr(auto expr, auto strip_eb, auto strip_mb) {
  return xa_be_wasm_strip_eb_step(expr, strip_eb, strip_mb, nullptr);
}

/// Continuation trampoline for `xa-be-wasm-strip-eb-expr`.
// local
[[nodiscard]] AlVal xa_be_wasm_strip_eb_step(auto x, auto strip_eb, auto strip_mb, auto k) {
  if (al_truthy(strip_eb) && al_equal(x, int64_t{38306088})) {
    return xa_be_wasm_strip_eb_cont(int64_t{38305832}, strip_eb, strip_mb, k);
  } else if (al_truthy(strip_eb) && al_equal(x, int64_t{577282360})) {
    return xa_be_wasm_strip_eb_cont(int64_t{577282104}, strip_eb, strip_mb, k);
  } else if (al_truthy(strip_eb) && al_equal(x, int64_t{577282362})) {
    return xa_be_wasm_strip_eb_cont(int64_t{577282106}, strip_eb, strip_mb, k);
  } else if (!al_is_pair(x)) {
    return xa_be_wasm_strip_eb_cont(x, strip_eb, strip_mb, k);
  } else if (al_eq(al_head(x), al_sym("if")) &&
    al_is_pair(al_tail(x)) &&
    al_truthy(xa_be_wasm_eb_test_p(al_nth(int64_t{1}, x), strip_eb, strip_mb)) &&
    al_is_null(al_tail(al_tail(al_tail(x))))) {
    return xa_be_wasm_strip_eb_cont(sexp(al_sym("progn")), strip_eb, strip_mb, k);
  } else {
    return xa_be_wasm_strip_eb_list(
      x,
      nullptr,
      al_eq(al_head(x), al_sym("or")),
      strip_eb,
      strip_mb,
      k
    );
  }
}

/// Strip elements of list `xs`, dropping strippable tests from `(or ...)` forms and unwrapping 1-arm `(or a)`.
// local
[[nodiscard]] AlVal xa_be_wasm_strip_eb_list(auto xs, auto acc, auto or_p, auto strip_eb, auto strip_mb, auto k) {
  if (al_is_null(xs)) {
    const auto res = al_reverse(acc);
    const auto v = [&]() -> AlVal {
      if (al_truthy(or_p) &&
        al_is_pair(res) &&
        al_is_pair(al_tail(res)) &&
        al_is_null(al_tail(al_tail(res)))) {
        return al_head(al_tail(res));
      } else {
        return res;
      }
    }();
    return xa_be_wasm_strip_eb_cont(v, strip_eb, strip_mb, k);
  } else if (al_truthy(or_p) && al_truthy(xa_be_wasm_eb_test_p(al_head(xs), strip_eb, strip_mb))) {
    return xa_be_wasm_strip_eb_list(al_tail(xs), acc, or_p, strip_eb, strip_mb, k);
  } else {
    return xa_be_wasm_strip_eb_step(
      al_head(xs),
      strip_eb,
      strip_mb,
      al_cons(al_list(acc, al_tail(xs), or_p), k)
    );
  }
}

/// Apply one continuation frame of `xa-be-wasm-strip-eb-step`.
// local
[[nodiscard]] AlVal xa_be_wasm_strip_eb_cont(auto v, auto strip_eb, auto strip_mb, auto k) {
  if (al_is_null(k)) {
    return v;
  } else {
    const auto fr = al_head(k);
    return xa_be_wasm_strip_eb_list(
      al_nth(int64_t{1}, fr),
      al_cons(v, al_nth(int64_t{0}, fr)),
      al_nth(int64_t{2}, fr),
      strip_eb,
      strip_mb,
      al_tail(k)
    );
  }
}

/// Shared routine names stripped of ext-bytes/mut-bytes arms when those types are absent.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_names() {
  return sexp(
    "rt_type_name",
    "rt_w1d_hash_d",
    "rt_wasm_retguard",
    "rt_gc_scan_obj",
    "rt_w1s_gc_scan_major_loop",
    "rt_w1s_gc_scan_minor_loop",
    "rt_w1s_arena_evac_val",
    "rt_w1s_evac_slots",
    "rt_w1s_remset_ptr_obj_p",
    "rt_w1s_gc_scan_obj_2gen",
    "rt_w1s_gc_scan_obj_minor"
  );
}

/// Collect routine forms matching `xa-be-wasm-eb-names` into a name -> form map for zero-bloat Wasm32 pruning.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_collect_forms(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xa_be_wasm_eb_collect_forms(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_equal(xa_air_rt_kw_str(al_head(f)), "routine") &&
          al_is_pair(al_tail(f)) &&
          al_is_str(al_nth(int64_t{1}, f)) &&
          al_truthy(xa_tgt_impl_has_p(xa_be_wasm_eb_names(), al_nth(int64_t{1}, f)))) {
          return al_put(acc, al_nth(int64_t{1}, f), f);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Produce stripped Wasm32 overrides for shared routines containing kind-64/96 / code-22/23 arms when absent.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_zero_bloat_overrides(auto caps, auto eb_fmap, auto st_base) {
  const auto strip_eb = (!(al_truthy(al_get(caps, "has-ext-bytes"))));
  const auto strip_mb = (!(al_truthy(al_get(caps, "has-mut-bytes"))));
  if ((!al_truthy(strip_eb)) && (!al_truthy(strip_mb))) {
    return nullptr;
  } else {
    return xa_be_wasm_eb_zb_loop(
      xa_be_wasm_eb_names(),
      eb_fmap,
      al_nth(int64_t{4}, st_base),
      strip_eb,
      strip_mb,
      nullptr
    );
  }
}

/// Lookup and strip each named routine in `nms` from `ovrmap` (preferred) or `base-fmap`, prepending to `acc`.
// local
[[nodiscard]] AlVal xa_be_wasm_eb_zb_loop(auto nms, auto base_fmap, auto ovrmap, auto strip_eb, auto strip_mb, auto acc) {
  if (al_is_null(nms)) {
    return acc;
  } else {
    const auto nm = al_head(nms);
    const auto f0 = al_get(ovrmap, nm);
    const auto f = al_if(al_is_null(f0), [&]() { return al_get(base_fmap, nm); }, [&]() { return f0; });
    return xa_be_wasm_eb_zb_loop(
      al_tail(nms),
      base_fmap,
      ovrmap,
      strip_eb,
      strip_mb,
      al_if(al_is_null(f), [&]() { return acc; }, [&]() { return al_cons(xa_be_wasm_strip_eb_expr(f, strip_eb, strip_mb), acc); })
    );
  }
}

/// Run monotonic capability-refinement and raw runtime shaking to a genuine fixpoint (fails closed if `rem` exhausts).
// local
[[nodiscard]] AlVal xa_be_wasm_rt_fixpoint(auto rem, auto caps, auto vis, auto st0, auto rt_full_set, auto own_base, auto base_roots, auto td, auto bclo_tbl, auto compact_p, auto eb_fmap, auto ffi_fix_p, auto mcu_p) {
  const auto ovrs0 = xa_append_fast(
    own_base,
    xa_append_fast(
      xa_be_wasm_rt_override_routines(),
      xa_append_fast(
        xa_be_wasm_bulk_rt_overrides(),
        xa_append_fast(
          xa_be_wasm_r5_png_overrides(),
          xa_be_wasm_rt_diet_overrides_for(caps, rt_full_set, compact_p, ffi_fix_p, mcu_p)
        )
      )
    )
  );
  const auto st_pre = xa_be_wasm_overlay_forms(ovrs0, st0, true);
  const auto zb = xa_be_wasm_eb_zero_bloat_overrides(caps, eb_fmap, st_pre);
  const auto st = al_if(al_is_null(zb), [&]() { return st_pre; }, [&]() { return xa_be_wasm_overlay_forms(zb, st_pre, true); });
  const auto w = xa_be_wasm_rt_iter_roots(base_roots, caps, vis);
  const auto vis_next = xa_air_rt_raw_worklist_indexed(
    w,
    AlMap{},
    al_nth(int64_t{1}, st),
    al_nth(int64_t{0}, st),
    td,
    bclo_tbl,
    nullptr
  );
  const auto caps_next = xa_be_wasm_refine_caps_raw(caps, vis_next, al_nth(int64_t{0}, st), td, bclo_tbl);
  if ((!al_is_null(vis)) &&
    al_truthy(xa_be_wasm_map_eq_p(caps, caps_next)) &&
    al_truthy(xa_be_wasm_map_eq_p(vis, vis_next))) {
    return al_list(caps_next, vis_next, st);
  } else if (rem <= int64_t{1}) {
    throw std::runtime_error(al_str("xa-be-wasm: runtime capability/shaking fixpoint did not converge"));
  } else {
    return xa_be_wasm_rt_fixpoint(
      al_fx_sub(rem, int64_t{1}),
      caps_next,
      vis_next,
      st0,
      rt_full_set,
      own_base,
      base_roots,
      td,
      bclo_tbl,
      compact_p,
      eb_fmap,
      ffi_fix_p,
      mcu_p
    );
  }
}

/// Collect exact `rt_ffi_*` param marshalers for export-c parameter list `ps`.
// local
[[nodiscard]] AlVal xa_be_wasm_exp_proots(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_be_wasm_exp_proots(
      al_tail(ps),
      xa_be_wasm_str_case(
        al_str(al_tail(al_head(ps))),
        ("i64"("int", "i32"))(al_cons("rt_ffi_i64_to_val", acc)),
        ("u64"("u32", "c-ptr"))(al_cons("rt_ffi_u64_to_val", acc)),
        "bool"(al_cons("rt_ffi_bool_to_val", acc)),
        "f64"("f32")(al_cons("rt_ffi_box_f64", acc)),
        "c-str"(al_cons("rt_ffi_cstr_to_val", acc)),
        "c-bytes"(al_cons("rt_ffi_cbytes_to_val", acc)),
        "c-mut-bytes"(al_cons("rt_ffi_cmutbytes_to_val", acc)),
        else_(acc)
      )
    );
  }
}

/// Collect exact `rt_ffi_*` param and return marshalers required across all export-c descriptors `exps`.
// local
[[nodiscard]] AlVal xa_be_wasm_exp_roots(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    const auto d = al_head(exps);
    const auto a0 = xa_be_wasm_exp_proots(xa_ffi_exp_params(d), acc);
    return xa_be_wasm_exp_roots(
      al_tail(exps),
      xa_be_wasm_str_case(
        al_str(xa_ffi_exp_ret(d)),
        "i64"("int")(al_cons("rt_ffi_val_to_i64", a0)),
        "u64"(al_cons("rt_ffi_val_to_u64", a0)),
        "i32"(al_cons("rt_ffi_val_to_i32", a0)),
        "u32"("c-ptr")(al_cons("rt_ffi_val_to_u32", a0)),
        "bool"(al_cons("rt_ffi_val_to_bool", a0)),
        "f64"(al_cons("rt_ffi_val_to_f64", a0)),
        "f32"(al_cons("rt_ffi_val_to_f32", a0)),
        else_(a0)
      )
    );
  }
}

/// Scan instructions `i..n-1` of an entry guard block, recording `rt_wasm_chk_i64` vars until the first non-guard op.
// local
[[nodiscard]] AlVal xa_be_wasm_fn_fix_insts(auto insts, auto i, auto n, auto ok) {
  if (i >= n) {
    return al_cons(true, ok);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    if (al_equal(op, "call.rt") &&
      al_equal(xa_air_v_callee_name(args), "rt_wasm_chk_i64") &&
      al_is_pair(al_tail(args)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
      return xa_be_wasm_fn_fix_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(ok, xa_air_v_op_arg1(al_nth(int64_t{1}, args)), true)
      );
    } else if (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "h.const") ||
      al_equal(op, "h.refine")) {
      return xa_be_wasm_fn_fix_insts(insts, al_fx_add(i, int64_t{1}), n, ok);
    } else {
      return al_cons(nullptr, ok);
    }
  }
}

/// Walk entry fixnum-guard blocks of `fn` (supporting both outlined `rt_wasm_chk_i64` and raw `br` -> `trap i64` diamonds).
// local
[[nodiscard]] AlVal xa_be_wasm_fn_fix_walk(auto blks, auto bidx, auto bi, auto rem, auto ok) {
  if (al_is_null(bi) || (rem <= int64_t{0})) {
    return ok;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto sr = xa_be_wasm_fn_fix_insts(insts, int64_t{0}, ni, ok);
    const auto ok1 = al_tail(sr);
    const auto tm = xa_air_blk_term(b);
    if (al_is_null(al_head(sr)) || al_is_null(tm)) {
      return ok1;
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto ta = xa_air_term_args(tm);
      if (al_equal(top, "jump") &&
        al_is_pair(ta) &&
        al_eq(al_head(al_head(ta)), al_sym("blk-ref")) &&
        al_is_null(al_nth(int64_t{2}, al_head(ta)))) {
        return xa_be_wasm_fn_fix_walk(
          blks,
          bidx,
          al_get(bidx, al_nth(int64_t{1}, al_head(ta))),
          al_fx_sub(rem, int64_t{1}),
          ok1
        );
      } else if (al_equal(top, "br") &&
        (xa_list_len(ta) >= int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")) &&
        al_eq(al_head(al_nth(int64_t{1}, ta)), al_sym("blk-ref")) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{1}, ta))) &&
        al_eq(al_head(al_nth(int64_t{2}, ta)), al_sym("blk-ref")) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ta)))) {
        const auto gv = xa_be_wasm_blk_tag0_var(
          insts,
          int64_t{0},
          ni,
          xa_air_v_op_arg1(al_head(ta)),
          AlMap{},
          AlMap{},
          AlMap{}
        );
        if (al_is_null(gv)) {
          return ok1;
        } else {
          const auto ok_bn = al_nth(int64_t{1}, al_if(al_truthy(al_tail(gv)), [&]() { return al_nth(int64_t{1}, ta); }, [&]() { return al_nth(int64_t{2}, ta); }));
          const auto tr_bi = al_get(bidx, al_nth(int64_t{1}, al_if(al_truthy(al_tail(gv)), [&]() { return al_nth(int64_t{2}, ta); }, [&]() { return al_nth(int64_t{1}, ta); })));
          const auto tb = al_if(al_is_null(tr_bi), [&]() { return nullptr; }, [&]() { return xa_air_v_blk_at(blks, tr_bi); });
          const auto ttm = al_if(al_is_null(tb), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(tb); });
          const auto tta = al_if(al_is_null(ttm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ttm); });
          if ((!al_is_null(tb)) &&
            (xa_air_v_ninsts(xa_air_blk_insts(tb)) == int64_t{0}) &&
            (!al_is_null(ttm)) &&
            al_equal(al_str(xa_air_term_op(ttm)), "trap") &&
            (xa_list_len(tta) == int64_t{2}) &&
            al_equal(al_str(xa_air_v_op_arg1(al_head(tta))), "i64") &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tta)), al_sym("var")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, tta)), al_head(gv))) {
            return xa_be_wasm_fn_fix_walk(
              blks,
              bidx,
              al_get(bidx, ok_bn),
              al_fx_sub(rem, int64_t{1}),
              al_put(ok1, al_head(gv), true)
            );
          } else {
            return ok1;
          }
        }
      } else {
        return ok1;
      }
    }
  }
}

/// Verify every export-c parameter in `eps` fits in fixnum/imm or is entry-guarded as `i64` in `ok`.
// local
[[nodiscard]] AlVal xa_be_wasm_exp_pfix_p(auto eps, auto fps, auto ok) {
  if (al_is_null(eps)) {
    return true;
  } else if (al_is_null(fps)) {
    return nullptr;
  } else {
    const auto ty = al_str(al_tail(al_head(eps)));
    const auto pn = xa_air_v_param_name(al_head(fps));
    if (al_equal(ty, "i32") ||
      al_equal(ty, "u32") ||
      al_equal(ty, "c-ptr") ||
      al_equal(ty, "bool")) {
      return xa_be_wasm_exp_pfix_p(al_tail(eps), al_tail(fps), ok);
    } else if ((al_equal(ty, "i64") || al_equal(ty, "int") || al_equal(ty, "u64")) &&
      (!(al_is_null(al_get(ok, pn))))) {
      return xa_be_wasm_exp_pfix_p(al_tail(eps), al_tail(fps), ok);
    } else {
      return nullptr;
    }
  }
}

/// True when every export in `exps` has zero heap-allocating params and entry-guards all 64-bit integer params as `i64`.
// local
[[nodiscard]] AlVal xa_be_wasm_exps_fix_p(auto exps, auto fns) {
  if (al_is_null(exps)) {
    return true;
  } else {
    const auto d = al_head(exps);
    const auto fn = xa_be_wasm_find_fn(al_str(xa_ffi_exp_alien_fn(d)), fns);
    if (al_is_null(fn) || (xa_air_v_nblks(xa_air_fn_blocks(fn)) <= int64_t{0})) {
      return nullptr;
    } else {
      const auto blks = xa_air_fn_blocks(fn);
      const auto ep = xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0}));
      const auto fps = al_if(al_is_null(ep), [&]() { return xa_air_fn_params(fn); }, [&]() { return ep; });
      const auto ok = xa_be_wasm_fn_fix_walk(blks, xa_air_fn_blkidx(fn), int64_t{0}, int64_t{32}, AlMap{});
      if (al_truthy(xa_be_wasm_exp_pfix_p(xa_ffi_exp_params(d), fps, ok))) {
        return xa_be_wasm_exps_fix_p(al_tail(exps), fns);
      } else {
        return nullptr;
      }
    }
  }
}

/// Find AIR-L function named `nm` in list `fns`, or nil.
[[nodiscard]] AlVal xa_be_wasm_find_fn(auto nm, auto fns) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_fn_name(al_head(fns))), nm)) {
    return al_head(fns);
  } else {
    return xa_be_wasm_find_fn(nm, al_tail(fns));
  }
}

/// Build and tree-shake the Wasm runtime with optional MCU zero-pointer-FFI shaking (`allow-mcu`).
[[nodiscard]] AlVal xa_be_wasm_build_rt_mode(auto td, auto lmod, auto cmod, auto dm, auto bclo_flbls, auto bclo_refs0, auto exps, auto exts, auto caps0, auto lib_p, auto allow_mcu) {
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto ufns = xa_air_mod_funcs(lmod);
  const auto ffi_fix_p = al_and(al_is_pair(exps), [&]() -> AlVal { return xa_be_wasm_exps_fix_p(exps, ufns); });
  const auto caps_in = al_if(al_truthy(ffi_fix_p), [&]() { return xa_be_wasm_analyze_caps(lmod, dm, nullptr, exts, bclo_flbls); }, [&]() { return caps0; });
  const auto mcu_p = al_and(
    allow_mcu,
    [&]() -> AlVal {
      return xa_be_wasm_mcu_cand_p(td, lib_p, caps_in, exps, exts, bclo_flbls, ufns);
    }
  );
  const auto seed_rt = al_if(al_truthy(mcu_p), [&]() { return sexp("rt_init_main_tc"); }, [&]() { return sexp("rt_init_main_tc", "rt_wasm_ffi_alloc", "rt_wasm_ffi_free"); });
  const auto r0 = xa_be_wasm_root_fns(ufns, dm, xa_append_fast(bclo_flbls, seed_rt));
  const auto r1 = al_if(al_is_pair(bclo_flbls), [&]() { return al_cons("rt_err_arity_clo", r0); }, [&]() { return r0; });
  const auto r2 = al_if(al_is_pair(exps), [&]() { return xa_be_wasm_exp_roots(exps, r1); }, [&]() { return r1; });
  const auto r3a = al_if((al_is_pair(exts) || al_truthy(al_get(caps_in, "uses-ffi-cleanup"))), [&]() { return al_cons("rt_ffi_cleanup_unwind", r2); }, [&]() { return r2; });
  const auto r3 = [&]() -> AlVal {
    if (al_truthy(xa_tgt_impl_has_p(r0, "rt_ffi_handle_take")) ||
      al_truthy(xa_tgt_impl_has_p(r0, "rt_ffi_handle_new"))) {
      return al_cons("rt_ffi_handle_poison_busy", r3a);
    } else {
      return r3a;
    }
  }();
  const auto r4 = [&]() -> AlVal {
    if (al_truthy(al_get(caps_in, "uses-arena"))) {
      return xa_append_fast(
        sexp(
          "rt_arena_unwind_to_depth",
          "rt_w2p_wasm_arena_unwind",
          "rt_arena_enter",
          "rt_arena_exit",
          "rt_arena_exit_mv"
        ),
        r3
      );
    } else {
      return r3;
    }
  }();
  const auto r5 = al_if(al_truthy(al_get(caps_in, "uses-syms")), [&]() { return al_cons("rt_init_syms_wasm", al_cons("rt_intern_buf_ptr", r4)); }, [&]() { return r4; });
  const auto r6 = al_if(al_truthy(al_get(caps_in, "has-big")), [&]() { return al_cons("rt_init_bigs_wasm", al_cons("rt_cstr_to_num", r5)); }, [&]() { return r5; });
  const auto own_base = xa_append_fast(
    xa_be_wasm_rt_sys_routines(),
    xa_append_fast(xa_be_wasm_rt_helper_routines(), xa_be_wasm_rt_ffi_routines())
  );
  const auto fast_try = (al_is_null(al_get(caps_in, "uses-heap")) &&
    al_is_null(al_get(caps_in, "uses-syms")) &&
    al_is_null(al_get(caps_in, "uses-arena")) &&
    al_is_null(al_get(caps_in, "uses-ffi-cleanup")) &&
    al_is_null(exps) &&
    al_is_null(exts) &&
    al_is_null(bclo_flbls));
  const auto fast_forms = [&]() -> AlVal {
    if (al_truthy(fast_try)) {
      return al_cons(xa_be_wasm_diet_init_tc_routine(nullptr, nullptr, nullptr), al_cons(sexp(
        al_sym("routine"),
        "rt_restore_heap_regs",
        nullptr,
        al_sym("->"),
        nullptr,
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(al_sym("ret"))
      ), al_cons(sexp(
        al_sym("routine"),
        "rt_sb_stack_err",
        nullptr,
        al_sym("->"),
        nullptr,
        sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
        sexp(al_sym("call-void"), "rt_wasm_stack_trap"),
        sexp(al_sym("ret"))
      ), own_base)));
    } else {
      return nullptr;
    }
  }();
  const auto fst = [&]() -> AlVal {
    if (al_truthy(fast_try)) {
      return xa_be_wasm_overlay_forms(
        fast_forms,
        al_list(
          AlMap{},
          AlMap{},
          xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
          AlMap{},
          AlMap{},
          AlMap{}
        ),
        true
      );
    } else {
      return nullptr;
    }
  }();
  const auto fvis = [&]() -> AlVal {
    if (al_truthy(fast_try)) {
      return xa_air_rt_raw_worklist_indexed(
        r6,
        AlMap{},
        al_nth(int64_t{1}, fst),
        al_nth(int64_t{0}, fst),
        td,
        bclo_tbl,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(fast_try) &&
    al_truthy(xa_be_wasm_all_fast_ok_p(al_map_keys(fvis), al_nth(int64_t{1}, fst)))) {
    const auto ofrms = xa_be_wasm_pick_own(
      al_map_keys(al_nth(int64_t{5}, fst)),
      fvis,
      al_nth(int64_t{4}, fst),
      AlMap{},
      nullptr
    );
    const auto ofns = xa_air_rt_lower_routines(ofrms, td, al_nth(int64_t{2}, fst));
    return al_list(nullptr, ofns, AlMap{}, AlMap{}, nullptr, caps_in, bclo_refs0, nullptr);
  } else {
    return xa_be_wasm_build_rt_general(
      td,
      cmod,
      r6,
      own_base,
      bclo_refs0,
      bclo_tbl,
      caps_in,
      ffi_fix_p,
      mcu_p
    );
  }
}

/// General single-pass Wasm32 runtime builder when at least one portable runtime routine is reachable.
// local
[[nodiscard]] AlVal xa_be_wasm_build_rt_general(auto td, auto cmod, auto roots, auto own_base, auto bclo_refs0, auto bclo_tbl, auto caps0, auto ffi_fix_p, auto mcu_p) {
  const auto wo = al_nth(int64_t{8}, td);
  const auto compact_p = ((!al_is_null(wo)) && (!(al_is_null(al_get(wo, "compact")))));
  const auto forms = xa_air_rt_full_merged_forms_for(td);
  const auto maps = xa_air_rt_raw_build_maps_and_lbls(
    forms,
    AlMap{},
    AlMap{},
    xa_be_wasm_intrinsic_sigs(xa_air_rt_default_sigs()),
    nullptr,
    AlMap{}
  );
  const auto st0 = al_list(
    al_nth(int64_t{0}, maps),
    al_nth(int64_t{1}, maps),
    al_nth(int64_t{2}, maps),
    al_nth(int64_t{4}, maps),
    AlMap{},
    AlMap{}
  );
  const auto rt_full_set = al_nth(int64_t{0}, maps);
  const auto sys_roots = sexp(
    "rt_sb_stack_err",
    "rt_wasm_sys_mmap",
    "rt_wasm_sys_munmap",
    "rt_wasm_sys_write",
    "rt_wasm_sys_read",
    "rt_wasm_sys_exit_group",
    "rt_wasm_sys_exit",
    "rt_wasm_sys_clock_gettime",
    "rt_wasm_bswap64",
    "rt_wasm_umulh",
    "rt_wasm_mulh"
  );
  const auto base_roots = xa_append_fast(sys_roots, roots);
  const auto eb_fmap = xa_be_wasm_eb_collect_forms(forms, AlMap{});
  const auto fp = xa_be_wasm_rt_fixpoint(
    int64_t{16},
    caps0,
    nullptr,
    st0,
    rt_full_set,
    own_base,
    base_roots,
    td,
    bclo_tbl,
    compact_p,
    eb_fmap,
    ffi_fix_p,
    mcu_p
  );
  const auto caps = al_nth(int64_t{0}, fp);
  const auto vis = al_nth(int64_t{1}, fp);
  const auto st = al_nth(int64_t{2}, fp);
  const auto dr = xa_air_rt_split_mod_items(forms, nullptr, nullptr);
  const auto rt_mod_data = xa_air_rt_raw_live_data(al_head(dr), vis, nullptr);
  const auto rfns_raw = xa_be_wasm_pick_forms(al_tail(dr), vis, al_nth(int64_t{5}, st), nullptr, nullptr);
  const auto own_raw = xa_be_wasm_pick_own(
    al_map_keys(al_nth(int64_t{5}, st)),
    vis,
    al_nth(int64_t{4}, st),
    AlMap{},
    nullptr
  );
  const auto rfns = xa_air_rt_lower_routines(rfns_raw, td, al_nth(int64_t{2}, st));
  const auto own_fns = xa_air_rt_lower_routines(own_raw, td, al_nth(int64_t{2}, st));
  const auto rt_mod = xa_air_mk_mod(
    "xa_rt_full",
    rt_mod_data,
    xa_append_fast(rfns, own_fns),
    al_list("privileged")
  );
  const auto bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod));
  const auto rt_dm = xa_air_build_data_map_loop(rt_mod_data, AlMap{});
  const auto rt_lbl_map = xa_air_rt_add_tramp_lbls(al_nth(int64_t{3}, st));
  return al_list(rfns, own_fns, rt_dm, rt_lbl_map, rt_mod_data, caps, bclo_refs1, mcu_p);
}

/// Return the first missing runtime dependency name for stub `nm` in `mc`, or nil when all required helpers exist.
[[nodiscard]] AlVal xa_be_wasm_stub_missing_dep(auto nm, auto mc) {
  return xa_be_wasm_str_case(
    nm,
    "rt_gc_entry"(al_if(al_is_null(xa_be_wasm_fn_info("rt_gc_run", mc)), [&]() { return "rt_gc_run"; }, [&]() { return nullptr; })),
    "rt_call_clo"(al_if(al_is_null(xa_be_wasm_fn_info("rt_err_notfn", mc)), [&]() { return "rt_err_notfn"; }, [&]() { return nullptr; })),
    "rt_call_clo_vec"([&]() -> AlVal {
      if (al_is_null(xa_be_wasm_fn_info("rt_err_notfn", mc))) {
        return "rt_err_notfn";
      } else if (al_is_null(xa_be_wasm_fn_info("rt_err_not_vec", mc))) {
        return "rt_err_not_vec";
      } else if (al_is_null(xa_be_wasm_fn_info("rt_prim_oob", mc))) {
        return "rt_prim_oob";
      } else {
        return nullptr;
      }
    }()),
    "__wasm_alloc_hdr"(al_if(al_is_null(xa_be_wasm_fn_info("rt_alloc_slow", mc)), [&]() { return "rt_alloc_slow"; }, [&]() { return nullptr; })),
    ("__wasm_sdiv"("__wasm_udiv", "__wasm_srem", "__wasm_urem"))(al_if(al_is_null(xa_be_wasm_fn_info("rt_div_zero", mc)), [&]() { return "rt_div_zero"; }, [&]() { return nullptr; })),
    else_(nullptr)
  );
}

/// Fail closed at build time if any reachable stub in `live-seen` is missing a required runtime dependency.
[[nodiscard]] AlVal xa_be_wasm_verify_live_stubs(auto specs, auto live_seen, auto mc) {
  if (al_is_null(specs)) {
    return true;
  } else {
    const auto nm = al_nth(int64_t{0}, al_head(specs));
    const auto idx = xa_be_wasm_fidx(nm, mc);
    const auto dep = al_if(al_is_null(al_get(live_seen, idx)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_stub_missing_dep(nm, mc); });
    if (!al_is_null(dep)) {
      throw std::runtime_error(al_str(al_cat("xa-be-wasm: reachable stub ", nm, " missing required runtime helper ", dep)));
    } else {
      return xa_be_wasm_verify_live_stubs(al_tail(specs), live_seen, mc);
    }
  }
}

/// True when runtime builtin `nm` always returns a tagged string (tag 2).
// local
[[nodiscard]] AlVal xa_be_wasm_str_rt_p(auto nm) {
  return xa_be_wasm_str_case(
    nm,
    ("rt_b_str"("rt_str_append2", "rt_b_string_append", "rt_b_string_join", "rt_b_substring", "rt_b_string_downcase", "rt_b_symbol_to_string", "rt_b_number_to_string", "rt_b_format_sexp", "rt_b_f64_to_str", "rt_b_slice_to_string", "rt_b_strbuf_to_str", "rt_b_bytes_concat", "rt_b_read_file", "rt_b_mmap_file", "rt_wasm_print_str_fd"))(true),
    else_(nullptr)
  );
}

/// True when `fn` mentions any `rt_b_print`, `rt_b_print_err`, `rt_b_str`, or single-arg `trap user`.
// local
[[nodiscard]] AlVal xa_be_wasm_fn_has_ps_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tn = al_if(al_equal(top, "tailcall.rt"), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return nullptr; });
    const auto is_uerr = (al_equal(top, "trap") &&
      (xa_list_len(targs) == int64_t{2}) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), "user"));
    if (al_equal(tn, "rt_b_print") ||
      al_equal(tn, "rt_b_print_err") ||
      al_equal(tn, "rt_b_str") ||
      al_truthy(is_uerr) ||
      al_truthy(xa_be_wasm_insts_has_ps_p(
        xa_air_blk_insts(b),
        int64_t{0},
        xa_air_v_ninsts(xa_air_blk_insts(b))
      ))) {
      return true;
    } else {
      return xa_be_wasm_fn_has_ps_p(blks, al_fx_add(bi, int64_t{1}), nb);
    }
  }
}

/// Helper for `xa-be-wasm-fn-has-ps-p` over block instructions `i..n-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_insts_has_ps_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto cn = al_if(al_equal(al_str(xa_air_inst_op(ins)), "call.rt"), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
    if (al_equal(cn, "rt_b_print") || al_equal(cn, "rt_b_print_err") || al_equal(cn, "rt_b_str")) {
      return true;
    } else {
      return xa_be_wasm_insts_has_ps_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Collect direct string-typed and fixnum-typed SSA defs across instructions `i..n-1` into `(cons sm fm)`.
// local
[[nodiscard]] AlVal xa_be_wasm_sf_insts(auto insts, auto i, auto n, auto dm, auto sm, auto fm) {
  if (i >= n) {
    return al_cons(sm, fm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_null(ds) || al_is_pair(al_tail(ds))) {
      return xa_be_wasm_sf_insts(insts, al_fx_add(i, int64_t{1}), n, dm, sm, fm);
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto args = xa_air_inst_args(ins);
      const auto fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins));
      const auto is_s = al_or(
        al_equal(fk, "string"),
        [&]() -> AlVal {
          return al_or(
            al_and(
              al_equal(op, "h.const"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(args),
                  [&]() -> AlVal {
                    return al_or(
                      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-str")),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-data")),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto e = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, xa_air_v_op_arg1(al_head(args))); });
                              return (al_is_pair(e) && al_equal(al_nth(int64_t{0}, e), "string"));
                            }();
                          }
                        );
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_or(
                (al_equal(op, "l.tag") &&
                  al_is_pair(al_tail(args)) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{2})),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(op, "call.rt"),
                    [&]() -> AlVal {
                      return xa_be_wasm_str_rt_p(xa_air_v_callee_name(args));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto is_f = al_or(
        al_equal(fk, "fix"),
        [&]() -> AlVal {
          return al_or(
            al_equal(op, "l.fix.word"),
            [&]() -> AlVal {
              return al_and(
                al_equal(op, "h.const"),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(args),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-i")),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_int(xa_air_v_op_arg1(al_head(args))),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_is_f64(xa_air_v_op_arg1(al_head(args)))),
                                [&]() -> AlVal {
                                  return xa_be_a64_fixnum_fits(xa_air_v_op_arg1(al_head(args)));
                                }
                              );
                            }
                          );
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
      return xa_be_wasm_sf_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        dm,
        al_if(al_truthy(is_s), [&]() { return al_put(sm, dn, true); }, [&]() { return sm; }),
        al_if(al_truthy(is_f), [&]() { return al_put(fm, dn, true); }, [&]() { return fm; })
      );
    }
  }
}

/// Collect `(blk-ref name args)` nodes from an operand worklist `stk` onto `acc` (100% tail-recursive).
// local
[[nodiscard]] AlVal xa_be_wasm_collect_brefs(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_be_wasm_collect_brefs(rem, acc);
    } else if (al_eq(al_head(x), al_sym("blk-ref"))) {
      return xa_be_wasm_collect_brefs(rem, al_cons(x, acc));
    } else if (al_eq(al_head(x), al_sym("var"))) {
      return xa_be_wasm_collect_brefs(rem, acc);
    } else if (al_is_sym(al_head(x))) {
      return xa_be_wasm_collect_brefs(al_cons(al_tail(x), rem), acc);
    } else {
      return xa_be_wasm_collect_brefs(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    }
  }
}

/// Collect `(blk-ref ...)` nodes from block instructions `i..n-1` (covers `h.catch.enter` handler edges).
// local
[[nodiscard]] AlVal xa_be_wasm_inst_brefs(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    return xa_be_wasm_inst_brefs(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_wasm_collect_brefs(xa_air_inst_args(ins), acc)
    );
  }
}

/// Collect direct `(sm fm)` facts and per-block outgoing `(blk-ref ...)` edges (instructions + terminators).
// local
[[nodiscard]] AlVal xa_be_wasm_sf_blks(auto blks, auto bi, auto nb, auto dm, auto sm, auto fm, auto bmap, auto raw_edges) {
  if (bi >= nb) {
    return al_list(sm, fm, bmap, raw_edges);
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto insts = xa_air_blk_insts(b);
    const auto ni = xa_air_v_ninsts(insts);
    const auto sf = xa_be_wasm_sf_insts(insts, int64_t{0}, ni, dm, sm, fm);
    const auto tm = xa_air_blk_term(b);
    const auto eb0 = xa_be_wasm_inst_brefs(insts, int64_t{0}, ni, nullptr);
    const auto ebs = al_if(al_is_null(tm), [&]() { return eb0; }, [&]() { return xa_be_wasm_collect_brefs(xa_air_term_args(tm), eb0); });
    return xa_be_wasm_sf_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      dm,
      al_head(sf),
      al_tail(sf),
      al_put(bmap, bn, b),
      al_put(raw_edges, bn, ebs)
    );
  }
}

/// Compute the exact set of block names reachable from entry worklist `wl` over `raw-edges`.
// local
[[nodiscard]] AlVal xa_be_wasm_cfg_reach(auto wl, auto reach, auto raw_edges) {
  if (al_is_null(wl)) {
    return reach;
  } else if (!(al_is_null(al_get(reach, al_head(wl))))) {
    return xa_be_wasm_cfg_reach(al_tail(wl), reach, raw_edges);
  } else {
    const auto bn = al_head(wl);
    return xa_be_wasm_cfg_reach(
      xa_air_ipa_fwd_names(al_get(raw_edges, bn), al_tail(wl)),
      al_put(reach, bn, true),
      raw_edges
    );
  }
}

/// Record reachable outgoing edges `brs` from `src-bn` into `(list in-cnt rpreds rincs)` (counting multiplicity).
// local
[[nodiscard]] AlVal xa_be_wasm_add_reach_edges(auto brs, auto src_bn, auto in_cnt, auto rpreds, auto rincs) {
  if (al_is_null(brs)) {
    return al_list(in_cnt, rpreds, rincs);
  } else {
    const auto br = al_head(brs);
    const auto tn = al_nth(int64_t{1}, br);
    const auto as = al_nth(int64_t{2}, br);
    const auto c = al_get(in_cnt, tn);
    return xa_be_wasm_add_reach_edges(
      al_tail(brs),
      src_bn,
      al_put(in_cnt, tn, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); })),
      al_put(rpreds, tn, al_cons(src_bn, al_get(rpreds, tn))),
      al_if(al_is_null(as), [&]() { return rincs; }, [&]() { return al_put(rincs, tn, al_cons(al_cons(src_bn, as), al_get(rincs, tn))); })
    );
  }
}

/// Build `(list in-cnt rpreds rincs)` restricted to edges leaving reachable blocks in `reach`.
// local
[[nodiscard]] AlVal xa_be_wasm_build_reach_cfg(auto blks, auto bi, auto nb, auto reach, auto raw_edges, auto in_cnt, auto rpreds, auto rincs) {
  if (bi >= nb) {
    return al_list(in_cnt, rpreds, rincs);
  } else {
    const auto bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi));
    if (al_is_null(al_get(reach, bn))) {
      return xa_be_wasm_build_reach_cfg(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        reach,
        raw_edges,
        in_cnt,
        rpreds,
        rincs
      );
    } else {
      const auto st = xa_be_wasm_add_reach_edges(al_get(raw_edges, bn), bn, in_cnt, rpreds, rincs);
      return xa_be_wasm_build_reach_cfg(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        reach,
        raw_edges,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st)
      );
    }
  }
}

/// Scan block instructions for `(l.eq (l.and (l.val.bits v) 7) 2)` tag-2 guard on `cond-nm`; return `v` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_blk_tag2_var(auto insts, auto i, auto n, auto cond_nm, auto bm, auto am, auto em) {
  if (i >= n) {
    return al_get(em, cond_nm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto bm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return al_put(bm, dn, xa_air_v_op_arg1(al_head(args)));
      } else {
        return bm;
      }
    }();
    const auto am1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{7}) &&
        al_truthy(al_get(bm1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(am, dn, al_get(bm1, xa_air_v_op_arg1(al_head(args))));
      } else {
        return am;
      }
    }();
    const auto em1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{2}) &&
        al_truthy(al_get(am1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(em, dn, al_get(am1, xa_air_v_op_arg1(al_head(args))));
      } else {
        return em;
      }
    }();
    return xa_be_wasm_blk_tag2_var(insts, al_fx_add(i, int64_t{1}), n, cond_nm, bm1, am1, em1);
  }
}

/// Attach tag-2 guard var `gv` strictly to single-predecessor true-branch targets (`in-cnt[tn] == 1`, `tn != entry`,
/// `tn != g`, `tn != fn-blk`), never to the guard block `g` itself or any block before it.
// local
[[nodiscard]] AlVal xa_be_wasm_seed_guards(auto blks, auto bi, auto nb, auto entry, auto reach, auto in_cnt, auto sg) {
  if (bi >= nb) {
    return sg;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    if (al_is_null(al_get(reach, bn))) {
      return xa_be_wasm_seed_guards(blks, al_fx_add(bi, int64_t{1}), nb, entry, reach, in_cnt, sg);
    } else {
      const auto tm = xa_air_blk_term(b);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto sg1 = [&]() -> AlVal {
        if (al_equal(top, "br") &&
          (xa_list_len(targs) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
          al_eq(al_head(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
          al_eq(al_head(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
          const auto tn = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
          const auto fn = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
          const auto ic = [&]() -> AlVal {
            const auto v = al_get(in_cnt, tn);
            if (al_is_null(v)) {
              return int64_t{0};
            } else {
              return v;
            }
          }();
          if ((!(al_equal(tn, entry))) &&
            (!(al_equal(tn, bn))) &&
            (!(al_equal(tn, fn))) &&
            (ic == int64_t{1})) {
            const auto gv = xa_be_wasm_blk_tag2_var(
              xa_air_blk_insts(b),
              int64_t{0},
              xa_air_v_ninsts(xa_air_blk_insts(b)),
              xa_air_v_op_arg1(al_head(targs)),
              AlMap{},
              AlMap{},
              AlMap{}
            );
            if (al_is_null(gv)) {
              return sg;
            } else {
              return al_put(sg, tn, gv);
            }
          } else {
            return sg;
          }
        } else {
          return sg;
        }
      }();
      return xa_be_wasm_seed_guards(blks, al_fx_add(bi, int64_t{1}), nb, entry, reach, in_cnt, sg1);
    }
  }
}

/// Intersect key sets of map `m1` (keys `ks`) and map `m2` into `acc`.
[[nodiscard]] AlVal xa_be_wasm_map_inter(auto ks, auto m2, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xa_be_wasm_map_inter(
      al_tail(ks),
      m2,
      al_if(al_is_null(al_get(m2, k)), [&]() { return acc; }, [&]() { return al_put(acc, k, true); })
    );
  }
}

/// Intersect predecessor guard maps across `preds` in `eff` (missing entry = `'top`).
// local
[[nodiscard]] AlVal xa_be_wasm_pred_inter(auto preds, auto eff, auto acc) {
  if (al_is_null(preds)) {
    return acc;
  } else {
    const auto pv = al_get(eff, al_head(preds));
    if (al_is_null(pv)) {
      return xa_be_wasm_pred_inter(al_tail(preds), eff, acc);
    } else if (al_eq(acc, al_sym("top"))) {
      return xa_be_wasm_pred_inter(al_tail(preds), eff, pv);
    } else {
      return xa_be_wasm_pred_inter(
        al_tail(preds),
        eff,
        xa_be_wasm_map_inter(al_map_keys(acc), pv, AlMap{})
      );
    }
  }
}

/// One forward must-analysis pass computing per-block guard-proven string vars `eff` (intersection of preds union seed).
// local
[[nodiscard]] AlVal xa_be_wasm_eff_pass(auto blks, auto bi, auto nb, auto entry, auto reach, auto rpreds, auto sg, auto eff, auto changed) {
  if (bi >= nb) {
    return al_cons(eff, changed);
  } else {
    const auto bn = xa_air_blk_name(xa_air_v_blk_at(blks, bi));
    if (al_equal(bn, entry) || al_is_null(al_get(reach, bn))) {
      return xa_be_wasm_eff_pass(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        rpreds,
        sg,
        eff,
        changed
      );
    } else {
      const auto inter = xa_be_wasm_pred_inter(al_get(rpreds, bn), eff, al_sym("top"));
      if (al_eq(inter, al_sym("top"))) {
        return xa_be_wasm_eff_pass(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          entry,
          reach,
          rpreds,
          sg,
          eff,
          changed
        );
      } else {
        const auto gv = al_get(sg, bn);
        const auto nxt = al_if(al_is_null(gv), [&]() { return inter; }, [&]() { return al_put(inter, gv, true); });
        const auto old = al_get(eff, bn);
        const auto diff = (al_is_null(old) || (!(al_truthy(xa_be_wasm_map_eq_p(old, nxt)))));
        return xa_be_wasm_eff_pass(
          blks,
          al_fx_add(bi, int64_t{1}),
          nb,
          entry,
          reach,
          rpreds,
          sg,
          al_if(al_truthy(diff), [&]() { return al_put(eff, bn, nxt); }, [&]() { return eff; }),
          al_or(changed, [&]() -> AlVal { return diff; })
        );
      }
    }
  }
}

/// Iterate forward must-analysis to fixed point, returning `eff` mapping each reachable block to its guarded string vars.
// local
[[nodiscard]] AlVal xa_be_wasm_eff_loop(auto blks, auto nb, auto entry, auto reach, auto rpreds, auto sg, auto eff) {
  const auto pr = xa_be_wasm_eff_pass(blks, int64_t{0}, nb, entry, reach, rpreds, sg, eff, nullptr);
  if (al_truthy(al_tail(pr))) {
    return xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, al_head(pr));
  } else {
    return al_head(pr);
  }
}

/// Compute flow-sensitive per-block guarded string-var maps `eff` (empty map when no tag-2 guards exist).
// local
[[nodiscard]] AlVal xa_be_wasm_compute_eff(auto blks, auto nb, auto entry, auto reach, auto rpreds, auto sg) {
  if (al_len(sg) == int64_t{0}) {
    return AlMap{};
  } else {
    return xa_be_wasm_eff_loop(blks, nb, entry, reach, rpreds, sg, al_put(AlMap{}, entry, AlMap{}));
  }
}

/// Look up guard-proven string map for block `bn` (nil when absent or unreachable).
// local
[[nodiscard]] AlVal xa_be_wasm_blk_gm(auto bn, auto eff) {
  const auto v = al_get(eff, bn);
  if (al_is_map(v)) {
    return v;
  } else {
    return nullptr;
  }
}

/// True when SSA var `v` is proven a string either unconditionally (`sm`) or on entry to the current block (`gm`).
// local
[[nodiscard]] AlVal xa_be_wasm_is_str_var_p(auto v, auto sm, auto gm) {
  return ((!(al_is_null(al_get(sm, v)))) || ((!al_is_null(gm)) && (!(al_is_null(al_get(gm, v))))));
}

/// True when every reachable incoming `(pred . args)` edge in `iedges` passes a string-proven var at index `k`.
// local
[[nodiscard]] AlVal xa_be_wasm_all_inc_str_p(auto iedges, auto k, auto sm, auto eff) {
  if (al_is_null(iedges)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto ie = al_head(iedges);
    const auto op = al_nth(k, al_tail(ie));
    return al_and(
      al_is_pair(op),
      [&]() -> AlVal {
        return al_and(
          al_eq(xa_air_v_op_tag(op), al_sym("var")),
          [&]() -> AlVal {
            return xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(op), sm, xa_be_wasm_blk_gm(al_head(ie), eff));
          }
        );
      }
    );
  }())) {
    return xa_be_wasm_all_inc_str_p(al_tail(iedges), k, sm, eff);
  } else {
    return nullptr;
  }
}

/// Check block parameters `ps` from index `k` against reachable incoming `iedges` and add all-string params to `sm`.
// local
[[nodiscard]] AlVal xa_be_wasm_bparam_loop(auto ps, auto k, auto iedges, auto sm, auto eff) {
  if (al_is_null(ps)) {
    return sm;
  } else {
    const auto pn = xa_air_v_param_name(al_head(ps));
    return xa_be_wasm_bparam_loop(
      al_tail(ps),
      al_fx_add(k, int64_t{1}),
      iedges,
      al_if((al_is_null(al_get(sm, pn)) && al_truthy(xa_be_wasm_all_inc_str_p(iedges, k, sm, eff))), [&]() { return al_put(sm, pn, true); }, [&]() { return sm; }),
      eff
    );
  }
}

/// One pass marking block parameters of reachable non-entry, non-handler blocks whose every incoming edge carries a proven string.
// local
[[nodiscard]] AlVal xa_be_wasm_bparam_pass(auto blks, auto bi, auto nb, auto reach, auto in_cnt, auto rincs, auto eff, auto sm) {
  if (bi >= nb) {
    return sm;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto ps = xa_air_blk_params(b);
    const auto ic = al_get(in_cnt, bn);
    const auto iedges = [&]() -> AlVal {
      if ((bi == int64_t{0}) ||
        al_is_null(ps) ||
        al_is_null(al_get(reach, bn)) ||
        al_is_null(ic) ||
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler"))) {
        return nullptr;
      } else {
        const auto es = al_get(rincs, bn);
        if ((!al_is_null(es)) && (xa_list_len(es) == ic)) {
          return es;
        } else {
          return nullptr;
        }
      }
    }();
    return xa_be_wasm_bparam_pass(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      reach,
      in_cnt,
      rincs,
      eff,
      al_if(al_is_null(iedges), [&]() { return sm; }, [&]() { return xa_be_wasm_bparam_loop(ps, int64_t{0}, iedges, sm, eff); })
    );
  }
}

/// Propagate string-proven block parameters across reachable blocks to fixed point.
// local
[[nodiscard]] AlVal xa_be_wasm_bparam_strs(auto blks, auto nb, auto reach, auto in_cnt, auto rincs, auto eff, auto sm) {
  const auto sm1 = xa_be_wasm_bparam_pass(blks, int64_t{0}, nb, reach, in_cnt, rincs, eff, sm);
  if (al_len(sm1) > al_len(sm)) {
    return xa_be_wasm_bparam_strs(blks, nb, reach, in_cnt, rincs, eff, sm1);
  } else {
    return sm1;
  }
}

/// True when every operand in `ops` is a var proven string in `(sm, gm)`.
// local
[[nodiscard]] AlVal xa_be_wasm_all_str_ops_p(auto ops, auto sm, auto gm) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_eq(xa_air_v_op_tag(al_head(ops)), al_sym("var")) &&
    al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_head(ops)), sm, gm))) {
    return xa_be_wasm_all_str_ops_p(al_tail(ops), sm, gm);
  } else {
    return nullptr;
  }
}

/// Emit prefix `rt_wasm_print_str_sp` calls for `ops[0..len-2]` onto reversed `acc`, returning `(cons last-op acc)`.
// local
[[nodiscard]] AlVal xa_be_wasm_emit_print_sp_pfx(auto fd, auto ops, auto src, auto attrs, auto acc) {
  if (al_is_null(al_tail(ops))) {
    return al_cons(al_head(ops), acc);
  } else {
    return xa_be_wasm_emit_print_sp_pfx(
      fd,
      al_tail(ops),
      src,
      attrs,
      al_cons(xa_air_mk_inst(
        nullptr,
        "call.rt",
        al_list(
          al_list(al_sym("imm-sym"), "rt_wasm_print_str_sp"),
          al_list(al_sym("imm-i"), fd),
          al_head(ops)
        ),
        nullptr,
        src,
        attrs
      ), acc)
    );
  }
}

/// Detect a tag-0 fixnum guard `((l.and (l.val.bits x) 7) == 0)` or `(!= 0)` in block `insts` for `cond-nm`.
/// Returns `(cons var eq-p)` (`eq-p` true when `cond-nm` true implies fixnum, false when `cond-nm` false implies fixnum).
// local
[[nodiscard]] AlVal xa_be_wasm_blk_tag0_var(auto insts, auto i, auto n, auto cond_nm, auto bm, auto am, auto em) {
  if (i >= n) {
    return al_get(em, cond_nm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto bm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return al_put(bm, dn, xa_air_v_op_arg1(al_head(args)));
      } else {
        return bm;
      }
    }();
    const auto am1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{7}) &&
        al_truthy(al_get(bm1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(am, dn, al_get(bm1, xa_air_v_op_arg1(al_head(args))));
      } else {
        return am;
      }
    }();
    const auto em1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{0}) &&
        al_truthy(al_get(am1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(em, dn, al_cons(al_get(am1, xa_air_v_op_arg1(al_head(args))), al_equal(op, "l.eq")));
      } else {
        return em;
      }
    }();
    return xa_be_wasm_blk_tag0_var(insts, al_fx_add(i, int64_t{1}), n, cond_nm, bm1, am1, em1);
  }
}

/// Attach tag-0 fixnum guard vars strictly to single-predecessor guarded targets (`in-cnt[t] == 1`).
// local
[[nodiscard]] AlVal xa_be_wasm_seed_fix_guards(auto blks, auto bi, auto nb, auto entry, auto reach, auto in_cnt, auto fg) {
  if (bi >= nb) {
    return fg;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    if (al_is_null(al_get(reach, bn))) {
      return xa_be_wasm_seed_fix_guards(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        in_cnt,
        fg
      );
    } else {
      const auto tm = xa_air_blk_term(b);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto fg1 = [&]() -> AlVal {
        if (al_equal(top, "br") &&
          (xa_list_len(targs) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
          al_eq(al_head(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
          al_eq(al_head(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
          const auto gv = xa_be_wasm_blk_tag0_var(
            xa_air_blk_insts(b),
            int64_t{0},
            xa_air_v_ninsts(xa_air_blk_insts(b)),
            xa_air_v_op_arg1(al_head(targs)),
            AlMap{},
            AlMap{},
            AlMap{}
          );
          if (al_is_null(gv)) {
            return fg;
          } else {
            const auto tgt = al_nth(int64_t{1}, al_if(al_truthy(al_tail(gv)), [&]() { return al_nth(int64_t{1}, targs); }, [&]() { return al_nth(int64_t{2}, targs); }));
            const auto oth = al_nth(int64_t{1}, al_if(al_truthy(al_tail(gv)), [&]() { return al_nth(int64_t{2}, targs); }, [&]() { return al_nth(int64_t{1}, targs); }));
            const auto ic = [&]() -> AlVal {
              const auto v = al_get(in_cnt, tgt);
              if (al_is_null(v)) {
                return int64_t{0};
              } else {
                return v;
              }
            }();
            if ((!(al_equal(tgt, entry))) &&
              (!(al_equal(tgt, bn))) &&
              (!(al_equal(tgt, oth))) &&
              (ic == int64_t{1})) {
              return al_put(fg, tgt, al_head(gv));
            } else {
              return fg;
            }
          }
        } else {
          return fg;
        }
      }();
      return xa_be_wasm_seed_fix_guards(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        in_cnt,
        fg1
      );
    }
  }
}

/// Rewrite string-proven `rt_b_print`/`rt_b_print_err` and string/fixnum `rt_b_str` calls in block instructions `i..n-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_insts(auto insts, auto i, auto n, auto sm, auto gm, auto fm, auto fgm, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto nm = al_if(al_equal(op, "call.rt"), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
    const auto cargs = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return al_tail(args); });
    const auto src = xa_air_inst_src(ins);
    const auto at = xa_air_inst_attrs(ins);
    if (al_equal(nm, "rt_b_str") &&
      (xa_list_len(cargs) == int64_t{1}) &&
      al_truthy(xa_be_wasm_all_str_ops_p(cargs, sm, gm))) {
      return xa_be_wasm_spec_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sm,
        gm,
        fm,
        fgm,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "h.refine",
          cargs,
          xa_air_inst_facts(ins),
          src,
          at
        ), acc)
      );
    } else if (al_equal(nm, "rt_b_str") &&
      (xa_list_len(cargs) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var")) &&
      (al_truthy(al_get(fm, xa_air_v_op_arg1(al_head(cargs)))) ||
        ((!al_is_null(fgm)) && al_truthy(al_get(fgm, xa_air_v_op_arg1(al_head(cargs))))))) {
      return xa_be_wasm_spec_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sm,
        gm,
        fm,
        fgm,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call.rt",
          al_cons(al_list(al_sym("imm-sym"), "rt_b_number_to_string"), cargs),
          xa_air_inst_facts(ins),
          src,
          at
        ), acc)
      );
    } else if ((al_equal(nm, "rt_b_print") || al_equal(nm, "rt_b_print_err")) &&
      al_truthy(xa_be_wasm_all_str_ops_p(cargs, sm, gm))) {
      const auto fd = (al_equal(nm, "rt_b_print") ? int64_t{1} : int64_t{2});
      if (al_is_null(cargs)) {
        return xa_be_wasm_spec_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          sm,
          gm,
          fm,
          fgm,
          al_cons(xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call.rt",
            al_list(al_list(al_sym("imm-sym"), "rt_wasm_print_nl_fd"), al_list(al_sym("imm-i"), fd)),
            xa_air_inst_facts(ins),
            src,
            at
          ), acc)
        );
      } else {
        const auto pr = xa_be_wasm_emit_print_sp_pfx(fd, cargs, src, at, acc);
        return xa_be_wasm_spec_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          sm,
          gm,
          fm,
          fgm,
          al_cons(xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "call.rt",
            al_list(
              al_list(al_sym("imm-sym"), "rt_wasm_print_str_fd"),
              al_list(al_sym("imm-i"), fd),
              al_head(pr)
            ),
            xa_air_inst_facts(ins),
            src,
            at
          ), al_tail(pr))
        );
      }
    } else {
      return xa_be_wasm_spec_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sm,
        gm,
        fm,
        fgm,
        al_cons(ins, acc)
      );
    }
  }
}

/// Rewrite all blocks of one function for flow-sensitive string-print and string/fixnum-`str` specialization.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_blks(auto blks, auto bi, auto nb, auto reach, auto eff, auto feff, auto sm, auto fm, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto gm = al_if(al_is_null(al_get(reach, bn)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_blk_gm(bn, eff); });
    const auto fgm = al_if(al_is_null(al_get(reach, bn)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_blk_gm(bn, feff); });
    const auto insts = xa_air_blk_insts(b);
    const auto irev = xa_be_wasm_spec_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      sm,
      gm,
      fm,
      fgm,
      nullptr
    );
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tnm = al_if(al_equal(top, "tailcall.rt"), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return nullptr; });
    const auto tcargs = al_if(al_is_null(tnm), [&]() { return nullptr; }, [&]() { return al_tail(targs); });
    const auto tat = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_attrs(tm); });
    const auto tsrc = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_src(tm); });
    const auto pair = [&]() -> AlVal {
      if (al_equal(top, "trap") &&
        (xa_list_len(targs) == int64_t{2}) &&
        al_equal(al_str(xa_air_v_op_arg1(al_head(targs))), "user") &&
        al_truthy(xa_be_wasm_all_str_ops_p(al_tail(targs), sm, gm))) {
        return al_cons(irev, xa_air_mk_term(
          "trap",
          al_list(al_list(al_sym("imm-sym"), "user_str"), al_nth(int64_t{1}, targs)),
          tsrc,
          tat
        ));
      } else if (al_equal(tnm, "rt_b_str") &&
        (xa_list_len(tcargs) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(tcargs)), al_sym("var")) &&
        (al_truthy(al_get(fm, xa_air_v_op_arg1(al_head(tcargs)))) ||
          ((!al_is_null(fgm)) && al_truthy(al_get(fgm, xa_air_v_op_arg1(al_head(tcargs))))))) {
        return al_cons(irev, xa_air_mk_term(
          "tailcall.rt",
          al_cons(al_list(al_sym("imm-sym"), "rt_b_number_to_string"), tcargs),
          tsrc,
          tat
        ));
      } else if ((al_equal(tnm, "rt_b_print") || al_equal(tnm, "rt_b_print_err")) &&
        al_truthy(xa_be_wasm_all_str_ops_p(tcargs, sm, gm))) {
        const auto fd = (al_equal(tnm, "rt_b_print") ? int64_t{1} : int64_t{2});
        if (al_is_null(tcargs)) {
          return al_cons(irev, xa_air_mk_term(
            "tailcall.rt",
            al_list(al_list(al_sym("imm-sym"), "rt_wasm_print_nl_fd"), al_list(al_sym("imm-i"), fd)),
            tsrc,
            tat
          ));
        } else {
          const auto pr = xa_be_wasm_emit_print_sp_pfx(fd, tcargs, tsrc, nullptr, irev);
          return al_cons(al_tail(pr), xa_air_mk_term(
            "tailcall.rt",
            al_list(
              al_list(al_sym("imm-sym"), "rt_wasm_print_str_fd"),
              al_list(al_sym("imm-i"), fd),
              al_head(pr)
            ),
            tsrc,
            tat
          ));
        }
      } else {
        return al_cons(irev, tm);
      }
    }();
    return xa_be_wasm_spec_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      reach,
      eff,
      feff,
      sm,
      fm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(b),
        bn,
        xa_air_blk_params(b),
        xa_air_list_to_vec(al_reverse(al_head(pair))),
        al_tail(pair),
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// Seed `sm` and `fm` from proven closed-world parameter facts (`(kind string)` and `"fix"`) on `ps`.
// local
[[nodiscard]] AlVal xa_be_wasm_sf_seed_params(auto ps, auto sm, auto fm) {
  if (al_is_null(ps)) {
    return al_cons(sm, fm);
  } else {
    const auto p = al_head(ps);
    const auto pn = xa_air_v_param_name(p);
    const auto fs = xa_air_v_param_facts(p);
    const auto kf = xa_air_v_get_fact(fs, "kind");
    const auto is_s = (al_is_pair(kf) && al_equal(al_str(al_tail(kf)), "string"));
    const auto is_f = xa_air_v_has_fact_p(fs, "fix");
    return xa_be_wasm_sf_seed_params(
      al_tail(ps),
      al_if(al_truthy(is_s), [&]() { return al_put(sm, pn, true); }, [&]() { return sm; }),
      al_if(al_truthy(is_f), [&]() { return al_put(fm, pn, true); }, [&]() { return fm; })
    );
  }
}

/// Apply flow-sensitive string-print and string/fixnum-`str` specialization across function list `fns`.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_print_fns(auto fns, auto dm, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks);
    return xa_be_wasm_spec_print_fns(
      al_tail(fns),
      dm,
      al_cons([&]() -> AlVal {
        if ((nb <= int64_t{0}) || (!(al_truthy(xa_be_wasm_fn_has_ps_p(blks, int64_t{0}, nb))))) {
          return fn;
        } else {
          const auto entry = xa_air_blk_name(xa_air_v_blk_at(blks, int64_t{0}));
          const auto p0 = xa_be_wasm_sf_seed_params(xa_air_fn_params(fn), AlMap{}, AlMap{});
          const auto p1 = xa_be_wasm_sf_seed_params(
            xa_air_blk_params(xa_air_v_blk_at(blks, int64_t{0})),
            al_head(p0),
            al_tail(p0)
          );
          const auto st = xa_be_wasm_sf_blks(blks, int64_t{0}, nb, dm, al_head(p1), al_tail(p1), AlMap{}, AlMap{});
          const auto reach = xa_be_wasm_cfg_reach(al_list(entry), AlMap{}, al_nth(int64_t{3}, st));
          const auto rcfg = xa_be_wasm_build_reach_cfg(
            blks,
            int64_t{0},
            nb,
            reach,
            al_nth(int64_t{3}, st),
            AlMap{},
            AlMap{},
            AlMap{}
          );
          const auto sg = xa_be_wasm_seed_guards(
            blks,
            int64_t{0},
            nb,
            entry,
            reach,
            al_nth(int64_t{0}, rcfg),
            AlMap{}
          );
          const auto eff = xa_be_wasm_compute_eff(blks, nb, entry, reach, al_nth(int64_t{1}, rcfg), sg);
          const auto fg = xa_be_wasm_seed_fix_guards(
            blks,
            int64_t{0},
            nb,
            entry,
            reach,
            al_nth(int64_t{0}, rcfg),
            AlMap{}
          );
          const auto feff = xa_be_wasm_compute_eff(blks, nb, entry, reach, al_nth(int64_t{1}, rcfg), fg);
          const auto sm = xa_be_wasm_bparam_strs(
            blks,
            nb,
            reach,
            al_nth(int64_t{0}, rcfg),
            al_nth(int64_t{2}, rcfg),
            eff,
            al_nth(int64_t{0}, st)
          );
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_be_wasm_spec_blks(
              blks,
              int64_t{0},
              nb,
              reach,
              eff,
              feff,
              sm,
              al_nth(int64_t{1}, st),
              nullptr
            ),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
          );
        }
      }(), acc)
    );
  }
}

/// Specialize statically-proven all-string `rt_b_print`/`rt_b_print_err` and fixnum `rt_b_str` calls in user `lmod`.
[[nodiscard]] AlVal xa_be_wasm_spec_print_mod(auto lmod, auto dm) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_be_wasm_spec_print_fns(xa_air_mod_funcs(lmod), dm, nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// True when `fn` mentions any `rt_b_f64` direct call or tail call.
// local
[[nodiscard]] AlVal xa_be_wasm_fn_has_f64_p(auto blks, auto bi, auto nb) {
  if (bi >= nb) {
    return nullptr;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto tm = xa_air_blk_term(b);
    const auto tn = al_if(((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "tailcall.rt")), [&]() { return xa_air_v_callee_name(xa_air_term_args(tm)); }, [&]() { return nullptr; });
    if (al_equal(tn, "rt_b_f64") ||
      al_truthy(xa_be_wasm_insts_has_f64_p(
        xa_air_blk_insts(b),
        int64_t{0},
        xa_air_v_ninsts(xa_air_blk_insts(b))
      ))) {
      return true;
    } else {
      return xa_be_wasm_fn_has_f64_p(blks, al_fx_add(bi, int64_t{1}), nb);
    }
  }
}

/// Helper for `xa-be-wasm-fn-has-f64-p` over block instructions `i..n-1`.
// local
[[nodiscard]] AlVal xa_be_wasm_insts_has_f64_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto cn = al_if(al_equal(al_str(xa_air_inst_op(ins)), "call.rt"), [&]() { return xa_air_v_callee_name(xa_air_inst_args(ins)); }, [&]() { return nullptr; });
    if (al_equal(cn, "rt_b_f64")) {
      return true;
    } else {
      return xa_be_wasm_insts_has_f64_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Scan block instructions for a tag-0 fixnum guard (`(l.eq (l.and (l.val.bits v) 7) 0)`), returning `v` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_blk_num_guard(auto insts, auto i, auto n, auto cond_nm, auto bm, auto am, auto em) {
  if (i >= n) {
    return al_get(em, cond_nm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_name(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto bm1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.val.bits") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var"))) {
        return al_put(bm, dn, xa_air_v_op_arg1(al_head(args)));
      } else {
        return bm;
      }
    }();
    const auto am1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.and") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{7}) &&
        al_truthy(al_get(bm1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(am, dn, al_get(bm1, xa_air_v_op_arg1(al_head(args))));
      } else {
        return am;
      }
    }();
    const auto em1 = [&]() -> AlVal {
      if (al_truthy(dn) &&
        al_equal(op, "l.eq") &&
        al_is_pair(al_tail(args)) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, args)), int64_t{0}) &&
        al_truthy(al_get(am1, xa_air_v_op_arg1(al_head(args))))) {
        return al_put(em, dn, al_get(am1, xa_air_v_op_arg1(al_head(args))));
      } else {
        return em;
      }
    }();
    return xa_be_wasm_blk_num_guard(insts, al_fx_add(i, int64_t{1}), n, cond_nm, bm1, am1, em1);
  }
}

/// True when a runtime callee name is one of the trapping fixnum comparison helpers (`rt_b_fx_eq/lt/gt/le/ge`).
// local
[[nodiscard]] AlVal xa_be_wasm_fx_cmp_rt_p(auto cn) {
  return (al_equal(cn, "rt_b_fx_eq") ||
    al_equal(cn, "rt_b_fx_lt") ||
    al_equal(cn, "rt_b_fx_gt") ||
    al_equal(cn, "rt_b_fx_le") ||
    al_equal(cn, "rt_b_fx_ge"));
}

/// Scan block instructions for a `call.rt rt_b_fx_eq/lt/gt/le/ge` whose argument `v` is proven fixnum on normal return.
// local
[[nodiscard]] AlVal xa_be_wasm_blk_fxcall_var(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto cn = al_if(al_equal(op, "call.rt"), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
    if ((!al_is_null(cn)) &&
      al_truthy(xa_be_wasm_fx_cmp_rt_p(cn)) &&
      (xa_list_len(args) >= int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var"))) {
      return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
    } else {
      return xa_be_wasm_blk_fxcall_var(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Seed single-predecessor successor `sn` with fixnum var `fxv` if not entry/self and not already guarded.
// local
[[nodiscard]] AlVal xa_be_wasm_seed_succ_fx(auto fg, auto sn, auto entry, auto bn, auto in_cnt, auto fxv) {
  if (al_is_null(fxv) ||
    al_equal(sn, entry) ||
    al_equal(sn, bn) ||
    (!(al_is_null(al_get(fg, sn))))) {
    return fg;
  } else {
    const auto ic = [&]() -> AlVal {
      const auto v = al_get(in_cnt, sn);
      if (al_is_null(v)) {
        return int64_t{0};
      } else {
        return v;
      }
    }();
    if (ic == int64_t{1}) {
      return al_put(fg, sn, fxv);
    } else {
      return fg;
    }
  }
}

/// Seed single-predecessor true-branch targets with tag-0 fixnum guards (`fg`), plus single-predecessor
/// successors of blocks calling trapping `rt_b_fx_*` comparisons (never the block entry itself).
// local
[[nodiscard]] AlVal xa_be_wasm_seed_num_guards(auto blks, auto bi, auto nb, auto entry, auto reach, auto in_cnt, auto fg) {
  if (bi >= nb) {
    return fg;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    if (al_is_null(al_get(reach, bn))) {
      return xa_be_wasm_seed_num_guards(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        in_cnt,
        fg
      );
    } else {
      const auto insts = xa_air_blk_insts(b);
      const auto ni = xa_air_v_ninsts(insts);
      const auto fxv = xa_be_wasm_blk_fxcall_var(insts, int64_t{0}, ni);
      const auto tm = xa_air_blk_term(b);
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto fg_next = [&]() -> AlVal {
        if (al_equal(top, "br") &&
          (xa_list_len(targs) >= int64_t{3}) &&
          al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("var")) &&
          al_eq(al_head(al_nth(int64_t{1}, targs)), al_sym("blk-ref")) &&
          al_eq(al_head(al_nth(int64_t{2}, targs)), al_sym("blk-ref"))) {
          const auto tn = al_nth(int64_t{1}, al_nth(int64_t{1}, targs));
          const auto fn = al_nth(int64_t{1}, al_nth(int64_t{2}, targs));
          const auto ic = [&]() -> AlVal {
            const auto v = al_get(in_cnt, tn);
            if (al_is_null(v)) {
              return int64_t{0};
            } else {
              return v;
            }
          }();
          const auto fg0 = [&]() -> AlVal {
            if ((!(al_equal(tn, entry))) &&
              (!(al_equal(tn, bn))) &&
              (!(al_equal(tn, fn))) &&
              (ic == int64_t{1})) {
              const auto g = xa_be_wasm_blk_num_guard(
                insts,
                int64_t{0},
                ni,
                xa_air_v_op_arg1(al_head(targs)),
                AlMap{},
                AlMap{},
                AlMap{}
              );
              if (al_is_null(g)) {
                return fg;
              } else {
                return al_put(fg, tn, g);
              }
            } else {
              return fg;
            }
          }();
          const auto fg1 = xa_be_wasm_seed_succ_fx(fg0, tn, entry, bn, in_cnt, fxv);
          return xa_be_wasm_seed_succ_fx(fg1, fn, entry, bn, in_cnt, fxv);
        } else if (al_equal(top, "jump") &&
          al_is_pair(targs) &&
          al_eq(al_head(al_head(targs)), al_sym("blk-ref"))) {
          return xa_be_wasm_seed_succ_fx(fg, al_nth(int64_t{1}, al_head(targs)), entry, bn, in_cnt, fxv);
        } else {
          return fg;
        }
      }();
      return xa_be_wasm_seed_num_guards(
        blks,
        al_fx_add(bi, int64_t{1}),
        nb,
        entry,
        reach,
        in_cnt,
        fg_next
      );
    }
  }
}

/// Collect runtime-proven numeric SSA defs (`fix`/`bigint`/`f64` facts and `l.fix.word`) in block instructions into `nm`.
// local
[[nodiscard]] AlVal xa_be_wasm_nm_insts(auto insts, auto i, auto n, auto nm) {
  if (i >= n) {
    return nm;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_null(ds) || al_is_pair(al_tail(ds))) {
      return xa_be_wasm_nm_insts(insts, al_fx_add(i, int64_t{1}), n, nm);
    } else {
      const auto dn = xa_air_v_dst_name(al_head(ds));
      const auto op = al_str(xa_air_inst_op(ins));
      const auto fk = xa_air_h2l_extract_fact_kind(xa_air_inst_facts(ins));
      const auto is_n = (al_equal(fk, "fix") ||
        al_equal(fk, "bigint") ||
        al_equal(fk, "f64") ||
        al_equal(op, "l.fix.word"));
      return xa_be_wasm_nm_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_if(al_truthy(is_n), [&]() { return al_put(nm, dn, true); }, [&]() { return nm; })
      );
    }
  }
}

/// Collect runtime-proven numeric SSA defs across all reachable blocks into `nm`.
// local
[[nodiscard]] AlVal xa_be_wasm_nm_blks(auto blks, auto bi, auto nb, auto reach, auto nm) {
  if (bi >= nb) {
    return nm;
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto nm1 = [&]() -> AlVal {
      if (al_is_null(al_get(reach, bn))) {
        return nm;
      } else {
        return xa_be_wasm_nm_insts(
          xa_air_blk_insts(b),
          int64_t{0},
          xa_air_v_ninsts(xa_air_blk_insts(b)),
          nm
        );
      }
    }();
    return xa_be_wasm_nm_blks(blks, al_fx_add(bi, int64_t{1}), nb, reach, nm1);
  }
}

/// Rewrite `call.rt rt_b_f64 v` -> `call.rt rt_wasm_f64_from_num v` in instructions `i..n-1` when `v` is proven numeric.
/// Adds trapping `rt_b_fx_*` fixnum facts to `fgm` strictly AFTER visiting the call so earlier `(f64 x)` never sees them.
/// Returns `(cons rev-insts fgm-out)`.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_f64_insts(auto insts, auto i, auto n, auto nm, auto fgm, auto acc) {
  if (i >= n) {
    return al_cons(acc, fgm);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto cn = al_if(al_equal(op, "call.rt"), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
    const auto cargs = al_if(al_is_null(cn), [&]() { return nullptr; }, [&]() { return al_tail(args); });
    const auto fgm1 = [&]() -> AlVal {
      if ((!al_is_null(cn)) &&
        al_truthy(xa_be_wasm_fx_cmp_rt_p(cn)) &&
        al_is_pair(cargs) &&
        al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var"))) {
        return al_put(al_if(al_is_null(fgm), [&]() { return AlMap{}; }, [&]() { return fgm; }), xa_air_v_op_arg1(al_head(cargs)), true);
      } else {
        return fgm;
      }
    }();
    if (al_equal(cn, "rt_b_f64") &&
      (xa_list_len(cargs) == int64_t{1}) &&
      al_eq(xa_air_v_op_tag(al_head(cargs)), al_sym("var")) &&
      al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_head(cargs)), nm, fgm))) {
      return xa_be_wasm_spec_f64_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nm,
        fgm1,
        al_cons(xa_air_mk_inst(
          xa_air_inst_dsts(ins),
          "call.rt",
          al_cons(al_list(al_sym("imm-sym"), "rt_wasm_f64_from_num"), cargs),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        ), acc)
      );
    } else {
      return xa_be_wasm_spec_f64_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nm,
        fgm1,
        al_cons(ins, acc)
      );
    }
  }
}

/// Rewrite all blocks of one function for numeric `(f64 x)` specialization.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_f64_blks(auto blks, auto bi, auto nb, auto reach, auto fg_eff, auto nm, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto bn = xa_air_blk_name(b);
    const auto fgm = al_if(al_is_null(al_get(reach, bn)), [&]() { return nullptr; }, [&]() { return xa_be_wasm_blk_gm(bn, fg_eff); });
    const auto insts = xa_air_blk_insts(b);
    const auto pr = xa_be_wasm_spec_f64_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), nm, fgm, nullptr);
    const auto irev = al_head(pr);
    const auto fgm_out = al_tail(pr);
    const auto tm = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto targs = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tnm = al_if(al_equal(top, "tailcall.rt"), [&]() { return xa_air_v_callee_name(targs); }, [&]() { return nullptr; });
    const auto tcargs = al_if(al_is_null(tnm), [&]() { return nullptr; }, [&]() { return al_tail(targs); });
    const auto tm1 = [&]() -> AlVal {
      if (al_equal(tnm, "rt_b_f64") &&
        (xa_list_len(tcargs) == int64_t{1}) &&
        al_eq(xa_air_v_op_tag(al_head(tcargs)), al_sym("var")) &&
        al_truthy(xa_be_wasm_is_str_var_p(xa_air_v_op_arg1(al_head(tcargs)), nm, fgm_out))) {
        return xa_air_mk_term(
          "tailcall.rt",
          al_cons(al_list(al_sym("imm-sym"), "rt_wasm_f64_from_num"), tcargs),
          xa_air_term_src(tm),
          xa_air_term_attrs(tm)
        );
      } else {
        return tm;
      }
    }();
    return xa_be_wasm_spec_f64_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      reach,
      fg_eff,
      nm,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(b),
        bn,
        xa_air_blk_params(b),
        xa_air_list_to_vec(al_reverse(irev)),
        tm1,
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// Apply flow-sensitive runtime-proven numeric `(f64 x)` specialization across function list `fns`.
// local
[[nodiscard]] AlVal xa_be_wasm_spec_f64_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks);
    return xa_be_wasm_spec_f64_fns(
      al_tail(fns),
      al_cons([&]() -> AlVal {
        if ((nb <= int64_t{0}) || (!(al_truthy(xa_be_wasm_fn_has_f64_p(blks, int64_t{0}, nb))))) {
          return fn;
        } else {
          const auto entry = xa_air_blk_name(xa_air_v_blk_at(blks, int64_t{0}));
          const auto st = xa_be_wasm_sf_blks(blks, int64_t{0}, nb, nullptr, AlMap{}, AlMap{}, AlMap{}, AlMap{});
          const auto reach = xa_be_wasm_cfg_reach(al_list(entry), AlMap{}, al_nth(int64_t{3}, st));
          const auto rcfg = xa_be_wasm_build_reach_cfg(
            blks,
            int64_t{0},
            nb,
            reach,
            al_nth(int64_t{3}, st),
            AlMap{},
            AlMap{},
            AlMap{}
          );
          const auto fg = xa_be_wasm_seed_num_guards(
            blks,
            int64_t{0},
            nb,
            entry,
            reach,
            al_nth(int64_t{0}, rcfg),
            AlMap{}
          );
          const auto fg_eff = xa_be_wasm_compute_eff(blks, nb, entry, reach, al_nth(int64_t{1}, rcfg), fg);
          const auto nm0 = xa_be_wasm_nm_blks(blks, int64_t{0}, nb, reach, al_nth(int64_t{1}, st));
          const auto nm = xa_be_wasm_bparam_strs(
            blks,
            nb,
            reach,
            al_nth(int64_t{0}, rcfg),
            al_nth(int64_t{2}, rcfg),
            fg_eff,
            nm0
          );
          return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_be_wasm_spec_f64_blks(blks, int64_t{0}, nb, reach, fg_eff, nm, nullptr),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
          );
        }
      }(), acc)
    );
  }
}

/// Apply flow-sensitive numeric `(f64 x)` specialization (and `--wasm-compact` diamond/guard/alloc outlining) across `lmod`.
[[nodiscard]] AlVal xa_be_wasm_spec_f64_mod(auto lmod, [[maybe_unused]] auto cmod, auto td) {
  const auto m1 = xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_be_wasm_spec_f64_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
  const auto wo = al_if(al_is_null(td), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{8}, td); });
  const auto dbg_p = ((!al_is_null(wo)) && (!(al_is_null(al_get(wo, "dbg")))));
  if ((!al_is_null(wo)) && (!(al_is_null(al_get(wo, "compact"))))) {
    const auto m2 = xa_air_mk_mod(
      xa_air_mod_name(m1),
      xa_air_mod_data(m1),
      xa_be_wasm_diet_diamonds_fns(xa_air_mod_funcs(m1), nullptr),
      xa_air_mod_attrs(m1)
    );
    return xa_be_wasm_diet_guards_mod(
      m2,
      xa_air_build_data_map_loop(xa_air_mod_data(m2), AlMap{}),
      dbg_p
    );
  } else {
    return m1;
  }
}

