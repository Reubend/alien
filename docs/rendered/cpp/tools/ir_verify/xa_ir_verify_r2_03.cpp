// [Alien pure view (cpp) | 49 fns, 0 structs | 0 effectful]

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
template <typename T> inline int64_t al_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);
  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);
  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;
  else { (void)x; return 0; }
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }

/// Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts)))
// macro
[[nodiscard]] AlVal xav_amir_neg(auto name, auto fn_lbl, auto meta_ngc, auto noguard, const std::vector<AlVal>& insts) {
  return al_quasiquote(sexp(
    al_sym("cons"),
    al_unquote(name),
    sexp(
      al_sym("list"),
      sexp(al_sym("quote"), al_sym("xa-air-mir-dump")),
      "neg",
      nullptr,
      nullptr,
      sexp(
        al_sym("list"),
        sexp(
          al_sym("list"),
          al_unquote(fn_lbl),
          al_unquote(meta_ngc),
          int64_t{80},
          al_unquote(noguard),
          sexp(al_sym("list"), al_unquote_splice(insts))
        )
      )
    )
  ));
}

/// Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
/// Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
// macro
[[nodiscard]] AlVal xav_cd_adr(auto cd) {
  return al_quasiquote(sexp(
    al_sym("fxand"),
    sexp(al_sym("fxshr"), al_unquote(cd), int64_t{21}),
    int64_t{65535}
  ));
}

/// Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_ptr60(auto cd) {
  return al_quasiquote(sexp(
    al_sym("fxand"),
    sexp(al_sym("fxshr"), al_unquote(cd), int64_t{37}),
    int64_t{65535}
  ));
}

/// Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_k57_p(auto cd) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(al_sym("fxand"), al_unquote(cd), int64_t{9007199254740992LL}),
      int64_t{0}
    )
  ));
}

/// Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_k58_p(auto cd) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(al_sym("fxand"), al_unquote(cd), int64_t{18014398509481984LL}),
      int64_t{0}
    )
  ));
}

/// Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_k59_p(auto cd) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(al_sym("fxand"), al_unquote(cd), int64_t{36028797018963968LL}),
      int64_t{0}
    )
  ));
}

/// Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it.
// macro
[[nodiscard]] AlVal xav_cd_np60_p(auto cd) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(al_sym("fxand"), al_unquote(cd), int64_t{72057594037927936LL}),
      int64_t{0}
    )
  ));
}

/// Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_clr_adr(auto cd, auto mask) {
  return al_quasiquote(sexp(
    al_sym("fxand"),
    al_unquote(cd),
    sexp(al_sym("fxxor"), sexp(al_sym("fxshl"), al_unquote(mask), int64_t{21}), int64_t{-1})
  ));
}

/// Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`.
// macro
[[nodiscard]] AlVal xav_cd_clr_ptr60(auto cd, auto mask) {
  return al_quasiquote(sexp(
    al_sym("fxand"),
    al_unquote(cd),
    sexp(al_sym("fxxor"), sexp(al_sym("fxshl"), al_unquote(mask), int64_t{37}), int64_t{-1})
  ));
}

/// True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
/// pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
// macro
[[nodiscard]] AlVal xav_nilm_p(auto nfx, auto r) {
  return al_quasiquote(sexp(
    al_sym("not"),
    sexp(
      al_sym("fx="),
      sexp(
        al_sym("fxand"),
        sexp(al_sym("fxshr"), al_unquote(nfx), int64_t{16}),
        sexp(al_sym("xav-bitm"), al_unquote(r))
      ),
      int64_t{0}
    )
  ));
}

/// Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0.
// local
[[nodiscard]] int64_t xav_nilsm_bit(int64_t roff) {
  if (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16}) && (roff >= int64_t{-232})) {
    return al_shl(int64_t{1}, al_fx_add(int64_t{32}, al_shr(al_fx_sub(int64_t{-16}, roff), int64_t{3})));
  } else {
    return int64_t{0};
  }
}

/// True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59).
[[nodiscard]] bool xav_nilsm_p(int64_t nfx, int64_t roff) {
  const auto b = xav_nilsm_bit(roff);
  return ((!(b == int64_t{0})) && (!((nfx & b) == int64_t{0})));
}

/// Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5).
[[nodiscard]] int64_t xav_nilm_put(int64_t nfx, int64_t r, bool flag) {
  const auto b = al_shl(xav_bitm(r), int64_t{16});
  if (flag && (!(r == int64_t{4})) && (!(r == int64_t{5}))) {
    return (nfx | b);
  } else {
    return (nfx & (b ^ int64_t{-1}));
  }
}

/// Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`.
[[nodiscard]] int64_t xav_nilsm_put(int64_t nfx, int64_t roff, bool flag) {
  const auto b = xav_nilsm_bit(roff);
  if (b == int64_t{0}) {
    return nfx;
  } else if (flag) {
    return (nfx | b);
  } else {
    return (nfx & (b ^ int64_t{-1}));
  }
}

/// Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`.
// local
[[nodiscard]] int64_t xav_nilsm_clr_range_loop(int64_t nfx, int64_t o, int64_t hi) {
  if ((o >= hi) || (o > int64_t{-16})) {
    return nfx;
  } else {
    return xav_nilsm_clr_range_loop(
      (nfx & (xav_nilsm_bit(o) ^ int64_t{-1})),
      al_fx_add(o, int64_t{8}),
      hi
    );
  }
}

/// Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`.
[[nodiscard]] int64_t xav_nilsm_clr_range(int64_t nfx, int64_t lo, int64_t hi) {
  if ((al_shr(nfx, int64_t{32}) == int64_t{0}) ||
    (lo >= hi) ||
    (lo >= int64_t{-8}) ||
    (hi <= int64_t{-232})) {
    return nfx;
  } else {
    const auto o0 = xav_align_down_8(lo);
    return xav_nilsm_clr_range_loop(
      nfx,
      al_if((o0 < int64_t{-232}), [&]() { return int64_t{-232}; }, [&]() { return o0; }),
      hi
    );
  }
}

/// Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`).
[[nodiscard]] int64_t xav_nilsm_clr_slots(XaiIntList slots, int64_t nfx) {
  if (al_is_null(slots) || (al_shr(nfx, int64_t{32}) == int64_t{0})) {
    return nfx;
  } else {
    return xav_nilsm_clr_slots(al_tail(slots), xav_nilsm_put(nfx, al_head(slots), false));
  }
}

/// Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59).
[[nodiscard]] int64_t xav_nfx_clr_mask(int64_t nfx, int64_t m) {
  const auto m16 = (m & int64_t{65535});
  return (nfx & ((m16 | al_shl(m16, int64_t{16})) ^ int64_t{-1}));
}

/// Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`).
[[nodiscard]] int64_t xav_nfx_merge(int64_t a, int64_t b) {
  return (((a & int64_t{65535}) | (b & int64_t{65535})) | ((a & b) & int64_t{-65536}));
}

/// Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`).
[[nodiscard]] int64_t xav_nilm_step_pop(int64_t nfx, int64_t r, bool framed, int64_t poff, auto rtag) {
  const auto n0 = xav_nfx_put(
    nfx,
    r,
    al_and(
      framed,
      [&]() -> AlVal {
        return ((!(r == int64_t{5})) &&
          (poff <= int64_t{-16}) &&
          (al_eq(rtag, al_sym("nfx")) || al_eq(rtag, al_sym("nfx-nil"))));
      }
    )
  );
  if (r == int64_t{5}) {
    return (n0 & int64_t{4294967295LL});
  } else {
    return xav_nilsm_put(
      xav_nilm_put(n0, r, (framed && (poff <= int64_t{-16}) && xav_nilsm_p(nfx, poff))),
      poff,
      false
    );
  }
}

/// Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
/// Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
/// only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
[[nodiscard]] int64_t xav_amir_step_nilm(std::vector<AlVal> ins, XaiAmirSt st, int64_t wmask, int64_t nfx0) {
  const auto op = al_head(ins);
  const auto old = al_at_c<9>(st);
  if ((al_shr(old, int64_t{16}) == int64_t{0}) &&
    (!((op == int64_t{4}) && al_equal(xav_i2(ins), int64_t{7}))) &&
    (!((op == int64_t{142}) && al_equal(xav_i3(ins), int64_t{7})))) {
    return (nfx0 & int64_t{65535});
  } else {
    const auto rsp = al_at_c<0>(st);
    const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
    const auto fpm = al_at_c<10>(st);
    const auto base = ((nfx0 & int64_t{65535}) | (old & ((int64_t{65535} | al_shl((wmask & int64_t{65535}), int64_t{16})) ^ int64_t{-1})));
    const auto xar_case_k = op;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{4}:
        {
          if (al_equal(xav_i2(ins), int64_t{7})) {
            return xav_nilm_put(base, xav_i1(ins), true);
          } else {
            return base;
          }
        }
        case int64_t{1}:
        {
          return xav_nilm_put(base, xav_i1(ins), al_truthy(xav_nilm_p(old, xav_i2(ins))));
        }
        case int64_t{2}:
        {
          const auto be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
          if (al_truthy(framed) && al_is_int(be)) {
            return xav_nilm_put(
              base,
              xav_i1(ins),
              xav_nilsm_p(old, al_fx_add(al_fx_add(be, xav_i3(ins)), int64_t{8}))
            );
          } else {
            return base;
          }
        }
        case int64_t{3}:
        case int64_t{142}:
        {
          const auto be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
          if (al_eq(be, al_sym("raw")) || ((!al_truthy(framed)) && (!al_is_null(be)))) {
            return (base & int64_t{4294967295LL});
          } else if (al_truthy(framed) && al_is_int(be)) {
            const auto roff = al_fx_add(al_fx_add(be, xav_i2(ins)), int64_t{8});
            if (!(xav_nilsm_bit(roff) == int64_t{0})) {
              return xav_nilsm_put(
                base,
                roff,
                al_if((op == int64_t{142}), [&]() { return al_equal(xav_i3(ins), int64_t{7}); }, [&]() { return xav_nilm_p(old, xav_i3(ins)); })
              );
            } else {
              return xav_nilsm_clr_range(base, roff, al_fx_add(roff, int64_t{8}));
            }
          } else {
            return base;
          }
        }
        case int64_t{76}:
        {
          return xav_nilm_put(
            base,
            xav_i2(ins),
            (al_truthy(xav_nilm_p(old, xav_i2(ins))) && al_truthy(xav_nilm_p(old, xav_i3(ins))))
          );
        }
        case int64_t{11}:
        case int64_t{12}:
        case int64_t{32}:
        case int64_t{33}:
        {
          if (al_equal(xav_i2(ins), int64_t{0})) {
            return xav_nilm_put(base, xav_i1(ins), al_truthy(xav_nilm_p(old, xav_i1(ins))));
          } else {
            return base;
          }
        }
        case int64_t{34}:
        case int64_t{35}:
        case int64_t{36}:
        {
          if (al_if((op == int64_t{34}), [&]() { return (xav_i2(ins) & int64_t{63}); }, [&]() { return xav_i2(ins); }) == int64_t{0}) {
            return xav_nilm_put(base, xav_i1(ins), al_truthy(xav_nilm_p(old, xav_i1(ins))));
          } else {
            return base;
          }
        }
        case int64_t{14}:
        {
          if (al_equal(xav_i3(ins), int64_t{0})) {
            return xav_nilm_put(base, xav_i1(ins), al_truthy(xav_nilm_p(old, xav_i2(ins))));
          } else {
            return base;
          }
        }
        case int64_t{63}:
        case int64_t{64}:
        {
          return (base & int64_t{4294967295LL});
        }
        default: break;
      }
    }
    const auto [mkind, mb, md, mw] = xav_amir_mem_info(ins);
    if (mkind == int64_t{7}) {
      return (base & int64_t{4294967295LL});
    } else if ((mkind == int64_t{4}) || (mkind == int64_t{5})) {
      const auto be = xav_fp_base_ea(mb, rsp, framed, fpm);
      if (al_eq(be, al_sym("raw")) || ((!al_truthy(framed)) && (!al_is_null(be)))) {
        return (base & int64_t{4294967295LL});
      } else if (al_truthy(framed) && al_is_int(be)) {
        const auto roff = al_fx_add(al_fx_add(be, md), int64_t{8});
        return xav_nilsm_clr_range(base, roff, al_fx_add(roff, mw));
      } else {
        return base;
      }
    } else {
      return base;
    }
  }
}

/// Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
/// (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
/// so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
[[nodiscard]] int64_t xav_amir_fixed_adr_mask(XaiFpMap fpm) {
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return int64_t{12336};
  } else {
    const auto nhr = al_map_get_or(fpm, int64_t{39}, int64_t{0});
    return (int64_t{48} | ((((nhr & int64_t{1}) == int64_t{0}) ? int64_t{4096} : int64_t{0}) | (((nhr & int64_t{2}) == int64_t{0}) ? int64_t{8192} : int64_t{0})));
  }
}

/// True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
/// `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
// local
[[nodiscard]] bool xav_amir_adr_reg_p(int64_t r, int64_t amask, int64_t aux, XaiFpMap fpm, int64_t cd) {
  const auto b = xav_bitm(r);
  if (al_truthy(xav_fpm_bare_p(fpm))) {
    return (!(((int64_t{12336} | (amask | ((al_shr(aux, int64_t{32}) & int64_t{65535}) | xav_cd_adr(cd)))) & b) == int64_t{0}));
  } else {
    return ((!(((xav_amir_fixed_adr_mask(fpm) | (amask | ((al_shr(aux, int64_t{32}) & int64_t{65535}) | xav_cd_adr(cd)))) & b) == int64_t{0})) ||
      al_has(fpm, r) ||
      al_has(fpm, al_fx_add(r, int64_t{16})) ||
      (!(((al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})) & b) == int64_t{0})));
  }
}

/// Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`.
// local
[[nodiscard]] bool xav_amir_adr_fpm_any_p(int64_t mask, XaiFpMap fpm, int64_t r) {
  if ((r >= int64_t{16}) || (mask == int64_t{0})) {
    return false;
  } else if ((!((mask & xav_bitm(r)) == int64_t{0})) &&
    (al_has(fpm, r) || al_has(fpm, al_fx_add(r, int64_t{16})))) {
    return true;
  } else {
    return xav_amir_adr_fpm_any_p(mask, fpm, al_fx_add(r, int64_t{1}));
  }
}

/// True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first.
// local
[[nodiscard]] bool xav_amir_adr_any_p(int64_t mask, int64_t amask, int64_t aux, XaiFpMap fpm, int64_t cd, int64_t r) {
  if (mask == int64_t{0}) {
    return false;
  } else {
    const auto empty_p = xav_fpm_bare_p(fpm);
    const auto fast_mask = (al_if(al_truthy(empty_p), [&]() { return int64_t{12336}; }, [&]() { return xav_amir_fixed_adr_mask(fpm); }) | (amask | ((al_shr(aux, int64_t{32}) & int64_t{65535}) | (xav_cd_adr(cd) | al_if(al_truthy(empty_p), [&]() { return int64_t{0}; }, [&]() { return (al_map_get_or(fpm, int64_t{36}, int64_t{0}) | al_map_get_or(fpm, int64_t{37}, int64_t{0})); })))));
    if (!((mask & fast_mask) == int64_t{0})) {
      return true;
    } else if (al_truthy(empty_p)) {
      return false;
    } else {
      return xav_amir_adr_fpm_any_p(mask, fpm, r);
    }
  }
}

/// True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
/// as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
[[nodiscard]] bool xav_amir_nfx_ptr_p(int64_t nfx, int64_t cd, int64_t r) {
  return (!(((nfx & xav_cd_ptr60(cd)) & xav_bitm(r)) == int64_t{0}));
}

/// True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot.
// local
[[nodiscard]] bool xav_amir_adr_xmm_words_p(int64_t o, int64_t end, XaiRslotsMap rslots) {
  if (o >= end) {
    return false;
  } else if (((o >= int64_t{-8}) && (o < int64_t{16})) ||
    al_truthy([&]() -> AlVal {
      const auto rt = xav_rs_get(rslots, o);
      return (al_eq(rt, al_sym("adr")) || al_eq(rt, al_sym("clob")) || al_eq(rt, al_sym("nfx")));
    }())) {
    return true;
  } else {
    return xav_amir_adr_xmm_words_p(al_fx_add(o, int64_t{8}), end, rslots);
  }
}

/// True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM.
// local
[[nodiscard]] bool xav_amir_adr_xmm_ld_be_p(auto be, int64_t off, int64_t w, bool framed, XaiRslotsMap rslots) {
  return ((!al_is_null(be)) &&
    (al_eq(be, al_sym("raw")) ||
      (!framed) ||
      al_truthy([&]() -> AlVal {
        const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
        return ((!((roff & int64_t{7}) == int64_t{0})) ||
          xav_amir_adr_xmm_words_p(roff, al_fx_add(roff, w), rslots));
      }())));
}

/// Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
/// keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
/// is marked raw and `cd.adr` while `cd.k57` is set).
[[nodiscard]] XaiRslotsMap xav_amir_adr_store_range(int64_t o, int64_t hi, XaiRslotsMap rslots) {
  if ((o >= hi) || (o >= int64_t{-8})) {
    return rslots;
  } else if (al_truthy([&]() -> AlVal {
    const auto rt = xav_rs_get(rslots, o);
    return (al_eq(rt, al_sym("uninit")) || al_eq(rt, al_sym("clob")));
  }())) {
    return xav_amir_adr_store_range(al_fx_add(o, int64_t{8}), hi, rslots);
  } else {
    return xav_amir_adr_store_range(
      al_fx_add(o, int64_t{8}),
      hi,
      xav_rs_put(rslots, o, al_sym("adr"))
    );
  }
}

/// Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
/// keeping `'clob` dead spills at the top of the lattice.
[[nodiscard]] XaiRslotsMap xav_amir_adr_store_range_all(int64_t o, int64_t hi, XaiRslotsMap rslots) {
  if ((o >= hi) || (o >= int64_t{-8})) {
    return rslots;
  } else if (al_eq(xav_rs_get(rslots, o), al_sym("clob"))) {
    return xav_amir_adr_store_range_all(al_fx_add(o, int64_t{8}), hi, rslots);
  } else {
    return xav_amir_adr_store_range_all(
      al_fx_add(o, int64_t{8}),
      hi,
      xav_rs_put(rslots, o, al_sym("adr"))
    );
  }
}

/// True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
/// multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
// local
[[nodiscard]] bool xav_amir_tc_any_word_p(int64_t off, int64_t w) {
  const auto end = al_fx_add(off, w);
  return (((off < int64_t{232}) && (end > int64_t{216})) ||
    ((off < int64_t{336}) && (end > int64_t{328})));
}

/// True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word.
// local
[[nodiscard]] bool xav_amir_tcb_any_word_p(int64_t base, int64_t off, int64_t w, XaiFpMap fpm) {
  const auto p = xav_fpm_tc_prov(fpm, base);
  return (al_is_pair(p) &&
    al_eq(al_head(p), al_sym("tcb")) &&
    al_is_int(al_tail(p)) &&
    al_is_int(off) &&
    (off >= int64_t{-1000000000}) &&
    (off <= int64_t{1000000000}) &&
    xav_amir_tc_any_word_p(al_fx_add(al_tail(p), off), w));
}

/// True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
/// pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
// local
[[nodiscard]] bool xav_amir_adr_taint_src_p(int64_t r, int64_t rsp, bool framed, int64_t amask, int64_t aux, int64_t nfx, XaiFpMap fpm, int64_t cd) {
  return ((xav_amir_adr_reg_p(r, amask, aux, fpm, cd) || xav_amir_nfx_ptr_p(nfx, cd, r)) &&
    al_is_null(xav_fp_base_ea(r, rsp, framed, fpm)) &&
    al_is_null(xav_fpm_tc_prov(fpm, r)));
}

/// True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
/// (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
// local
[[nodiscard]] bool xav_amir_adr_span_bad_p(int64_t o, int64_t end, XaiRslotsMap rslots) {
  if (o >= end) {
    return false;
  } else if (o > int64_t{-16}) {
    return true;
  } else {
    const auto rt = xav_rs_get(rslots, o);
    if (al_eq(rt, true) || al_eq(rt, al_sym("fx")) || al_eq(rt, al_sym("nfx-nil"))) {
      return xav_amir_adr_span_bad_p(al_fx_add(o, int64_t{8}), end, rslots);
    } else {
      return true;
    }
  }
}

/// Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup.
// local
[[nodiscard]] int64_t xav_amir_adr_cd_load(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, int64_t cd, int64_t wmask) {
  const auto rsp = al_at_c<0>(st);
  const auto flags = al_at_c<2>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto rc_frame = xav_flag_pm(flags, int64_t{1024});
  const auto rslots = al_at_c<6>(st);
  const auto fpm = al_at_c<10>(st);
  const auto be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
  const auto clr = (al_shl(wmask, int64_t{21}) | al_shl(wmask, int64_t{37}));
  if (al_is_null(be) && (!al_truthy(xav_cd_k59_p(cd)))) {
    if ((cd & clr) == int64_t{0}) {
      return cd;
    } else {
      return (cd & (clr ^ int64_t{-1}));
    }
  } else if (al_is_null(be)) {
    const auto w = [&]() -> AlVal {
      const auto xar_case_k = op;
      switch (al_int(xar_case_k)) {
        case int64_t{38}:
        {
          return int64_t{1};
        }
        case int64_t{143}:
        case int64_t{245}:
        {
          return int64_t{2};
        }
        case int64_t{135}:
        case int64_t{261}:
        {
          return int64_t{4};
        }
        default: {
          return int64_t{8};
        }
      }
    }();
    if ((!al_truthy(xav_fpm_bare_p(fpm))) &&
      xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm)) {
      return ((cd & (clr ^ int64_t{-1})) | al_shl((wmask & int64_t{65487}), int64_t{21}));
    } else if ((cd & clr) == int64_t{0}) {
      return cd;
    } else {
      return (cd & (clr ^ int64_t{-1}));
    }
  } else if (al_eq(be, al_sym("raw")) || (!al_truthy(framed))) {
    return ((cd & (clr ^ int64_t{-1})) | al_shl((wmask & int64_t{65487}), int64_t{21}));
  } else {
    const auto roff = al_fx_add(al_fx_add(be, xav_i3(ins)), int64_t{8});
    const auto db = (wmask & int64_t{65487});
    if ((roff >= int64_t{-8}) && (roff < int64_t{16})) {
      return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{21}));
    } else if (!((roff & int64_t{7}) == int64_t{0})) {
      const auto w = [&]() -> AlVal {
        const auto xar_case_k = op;
        switch (al_int(xar_case_k)) {
          case int64_t{38}:
          {
            return int64_t{1};
          }
          case int64_t{143}:
          case int64_t{245}:
          {
            return int64_t{2};
          }
          case int64_t{135}:
          case int64_t{261}:
          {
            return int64_t{4};
          }
          default: {
            return int64_t{8};
          }
        }
      }();
      if (xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_fx_add(roff, w), rslots)) {
        return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{21}));
      } else if ((cd & clr) == int64_t{0}) {
        return cd;
      } else {
        return (cd & (clr ^ int64_t{-1}));
      }
    } else {
      const auto rt = xav_rs_get(rslots, roff);
      const auto bad_ld = al_or(
        al_eq(rt, al_sym("adr")),
        [&]() -> AlVal {
          return al_or(
            al_eq(rt, al_sym("clob")),
            [&]() -> AlVal {
              return al_and(
                al_eq(rt, al_sym("uninit")),
                [&]() -> AlVal {
                  return al_or((!al_truthy(rc_frame)), [&]() -> AlVal { return xav_cd_k57_p(cd); });
                }
              );
            }
          );
        }
      );
      const auto is_nfx = al_and(
        (op == int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            xav_cd_np60_p(cd),
            [&]() -> AlVal {
              return ((roff <= int64_t{-16}) && al_eq(rt, al_sym("nfx")));
            }
          );
        }
      );
      if (al_truthy(bad_ld)) {
        return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{21}));
      } else if (al_truthy(is_nfx)) {
        return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{37}));
      } else {
        if ((cd & clr) == int64_t{0}) {
          return cd;
        } else {
          return (cd & (clr ^ int64_t{-1}));
        }
      }
    }
  }
}

/// Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments.
// local
[[nodiscard]] int64_t xav_amir_adr_cd_rmw(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, int64_t cd, int64_t wmask) {
  const auto rsp = al_at_c<0>(st);
  const auto flags = al_at_c<2>(st);
  const auto framed = xav_flag_pm(flags, int64_t{1});
  const auto rc_frame = xav_flag_pm(flags, int64_t{1024});
  const auto amask = al_at_c<3>(st);
  const auto rslots = al_at_c<6>(st);
  const auto aux = al_at_c<8>(st);
  const auto nfx = al_at_c<9>(st);
  const auto fpm = al_at_c<10>(st);
  const auto base = xav_i1(ins);
  const auto off = xav_i2(ins);
  const auto src = xav_i3(ins);
  const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
  const auto dst = al_if((op == int64_t{74}), [&]() { return int64_t{0}; }, [&]() { return src; });
  const auto db = (xav_bitm(dst) & int64_t{65487});
  const auto clr = (al_shl(wmask, int64_t{21}) | al_shl(wmask, int64_t{37}));
  const auto bad_ld = [&]() -> AlVal {
    if (!al_is_null(be)) {
      return al_or(
        al_eq(be, al_sym("raw")),
        [&]() -> AlVal {
          return al_or(
            (!al_truthy(framed)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
                return al_or(
                  (!((roff & int64_t{7}) == int64_t{0})),
                  [&]() -> AlVal {
                    return al_or(
                      ((roff >= int64_t{-8}) && (roff < int64_t{16})),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto rt = xav_rs_get(rslots, roff);
                          return al_or(
                            al_eq(rt, al_sym("adr")),
                            [&]() -> AlVal {
                              return al_or(
                                al_eq(rt, al_sym("clob")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(rt, al_sym("uninit")),
                                    [&]() -> AlVal {
                                      return al_or((!al_truthy(rc_frame)), [&]() -> AlVal { return xav_cd_k57_p(cd); });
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
              }();
            }
          );
        }
      );
    } else if (al_truthy(xav_cd_k59_p(cd)) && (!al_truthy(xav_fpm_bare_p(fpm)))) {
      return xav_amir_tcb_any_word_p(base, off, int64_t{8}, fpm);
    } else {
      return nullptr;
    }
  }();
  const auto keep_rax = ((op == int64_t{74}) && xav_amir_adr_reg_p(int64_t{0}, amask, aux, fpm, cd));
  const auto set_adr = al_if((al_truthy(bad_ld) || al_truthy(keep_rax)), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
  const auto set_p60 = al_if(((op == int64_t{74}) && (!((xav_cd_ptr60(cd) & int64_t{1}) == int64_t{0}))), [&]() { return al_shl(int64_t{1}, int64_t{37}); }, [&]() { return int64_t{0}; });
  const auto set_k59 = [&]() -> AlVal {
    if ((!al_truthy(xav_cd_k59_p(cd))) &&
      (!al_truthy(xav_fpm_bare_p(fpm))) &&
      xav_amir_tcb_any_word_p(base, off, int64_t{8}, fpm) &&
      xav_amir_adr_taint_src_p(src, rsp, al_truthy(framed), amask, aux, nfx, fpm, cd)) {
      return int64_t{36028797018963968LL};
    } else {
      return int64_t{0};
    }
  }();
  return ((cd & (clr ^ int64_t{-1})) | (set_adr | (set_p60 | set_k59)));
}

/// Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`.
// local
[[nodiscard]] int64_t xav_amir_adr_cd_pop(std::vector<AlVal> ins, XaiAmirSt st, int64_t cd) {
  const auto dst = xav_i1(ins);
  if ((dst == int64_t{4}) || (dst == int64_t{5})) {
    return cd;
  } else {
    const auto rsp = al_at_c<0>(st);
    const auto flags = al_at_c<2>(st);
    const auto framed = xav_flag_pm(flags, int64_t{1});
    const auto rc_frame = xav_flag_pm(flags, int64_t{1024});
    const auto rslots = al_at_c<6>(st);
    const auto db = xav_bitm(dst);
    const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
    const auto poff = al_fx_add(rsp, int64_t{8});
    const auto rtag = al_if((al_truthy(framed) && (poff <= int64_t{-16})), [&]() { return xav_rs_get(rslots, poff); }, [&]() { return nullptr; });
    const auto bad_pop = al_or(
      (!al_truthy(framed)),
      [&]() -> AlVal {
        return al_or(
          (poff > int64_t{-16}),
          [&]() -> AlVal {
            return al_or(
              al_eq(rtag, al_sym("adr")),
              [&]() -> AlVal {
                return al_or(
                  al_eq(rtag, al_sym("clob")),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(rtag, al_sym("uninit")),
                      [&]() -> AlVal {
                        return al_or((!al_truthy(rc_frame)), [&]() -> AlVal { return xav_cd_k57_p(cd); });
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
    if (al_truthy(bad_pop)) {
      return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{21}));
    } else if (al_truthy(framed) &&
      al_truthy(xav_cd_np60_p(cd)) &&
      (poff <= int64_t{-16}) &&
      al_eq(rtag, al_sym("nfx"))) {
      return ((cd & (clr ^ int64_t{-1})) | al_shl(db, int64_t{37}));
    } else {
      if ((cd & clr) == int64_t{0}) {
        return cd;
      } else {
        return (cd & (clr ^ int64_t{-1}));
      }
    }
  }
}

/// True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
/// stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
// local
[[nodiscard]] bool xav_amir_adr_lane_clear_p(int64_t d, int64_t cnt, auto prev_ins, XaiAmirSt st) {
  return ((!al_is_null(prev_ins)) &&
    (al_head(prev_ins) == int64_t{2}) &&
    al_equal(xav_i1(prev_ins), d) &&
    (!(al_equal(xav_i2(prev_ins), d))) &&
    al_truthy(fixnump(cnt)) &&
    (cnt > int64_t{0}) &&
    (cnt < int64_t{64}) &&
    ((cnt & int64_t{7}) == int64_t{0}) &&
    al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})) &&
    al_truthy([&]() -> AlVal {
      const auto be = xav_fp_base_ea(xav_i2(prev_ins), al_at_c<0>(st), true, al_at_c<10>(st));
      return al_and(
        al_is_int(be),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto roff = al_fx_add(al_fx_add(be, xav_i3(prev_ins)), int64_t{8});
            const auto keep = al_fx_sub(int64_t{8}, al_shr(cnt, int64_t{3}));
            return ((roff <= int64_t{-16}) &&
              (!(xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_fx_add(roff, keep), al_at_c<6>(st)))));
          }();
        }
      );
    }()));
}

/// Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`).
// local
[[nodiscard]] int64_t xav_amir_adr_cd_add_lea(std::vector<AlVal> ins, auto prev_ins, int64_t op, XaiAmirSt st, int64_t cd, XaiStrSet code_lbls) {
  const auto d = xav_i1(ins);
  if ((d == int64_t{4}) || (d == int64_t{5})) {
    return cd;
  } else {
    const auto amask = al_at_c<3>(st);
    const auto vk = al_at_c<5>(st);
    const auto aux = al_at_c<8>(st);
    const auto fpm = al_at_c<10>(st);
    const auto db = xav_bitm(d);
    const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
    const auto base_cd = al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); });
    const auto xar_case_k = op;
    switch (al_int(xar_case_k)) {
      case int64_t{11}:
      {
        const auto imm = xav_i2(ins);
        const auto tag_a = ((!((amask & db) == int64_t{0})) && (imm >= int64_t{1}) && (imm <= int64_t{6}));
        const auto tag_s = xav_amir_static_tag_p(prev_ins, d, imm, code_lbls);
        if (al_truthy(tag_a) || al_truthy(tag_s)) {
          if (al_truthy(xav_cd_np60_p(cd))) {
            return (base_cd | al_shl(db, int64_t{37}));
          } else {
            return base_cd;
          }
        } else if (xav_amir_adr_reg_p(d, amask, aux, fpm, cd)) {
          return (base_cd | al_shl(db, int64_t{21}));
        } else if (al_equal(imm, int64_t{0}) &&
          (!(xav_vk_get(vk, d) == int64_t{2})) &&
          (!((xav_cd_ptr60(cd) & db) == int64_t{0}))) {
          return (base_cd | al_shl(db, int64_t{37}));
        } else {
          return base_cd;
        }
      }
      case int64_t{14}:
      {
        const auto b = xav_i2(ins);
        const auto disp = xav_i3(ins);
        const auto bb = xav_bitm(b);
        const auto tag_a = ((!((amask & bb) == int64_t{0})) && (!((disp & int64_t{7}) == int64_t{0})));
        const auto tag_s = xav_amir_static_tag_p(prev_ins, b, disp, code_lbls);
        if (al_truthy(tag_a) || al_truthy(tag_s)) {
          if (al_truthy(xav_cd_np60_p(cd))) {
            return (base_cd | al_shl(db, int64_t{37}));
          } else {
            return base_cd;
          }
        } else if (xav_amir_adr_reg_p(b, amask, aux, fpm, cd)) {
          return (base_cd | al_shl(db, int64_t{21}));
        } else if (al_equal(disp, int64_t{0}) &&
          ((amask & bb) == int64_t{0}) &&
          (!(xav_vk_get(vk, b) == int64_t{2})) &&
          (!((xav_cd_ptr60(cd) & bb) == int64_t{0}))) {
          return (base_cd | al_shl(db, int64_t{37}));
        } else {
          return base_cd;
        }
      }
      case int64_t{12}:
      case int64_t{32}:
      case int64_t{33}:
      {
        if (xav_amir_adr_reg_p(d, amask, aux, fpm, cd)) {
          return (base_cd | al_shl(db, int64_t{21}));
        } else if (al_equal(xav_i2(ins), int64_t{0}) &&
          (!(xav_vk_get(vk, d) == int64_t{2})) &&
          (!((xav_cd_ptr60(cd) & db) == int64_t{0}))) {
          return (base_cd | al_shl(db, int64_t{37}));
        } else {
          return base_cd;
        }
      }
      default: {
        const auto cnt = xav_i2(ins);
        const auto keep_p60 = ((op == int64_t{34}) ? ((cnt & int64_t{63}) == int64_t{0}) : (cnt == int64_t{0}));
        const auto lane_clr = ((op == int64_t{34}) && xav_amir_adr_lane_clear_p(d, cnt, prev_ins, st));
        const auto set_adr = al_if(((!al_truthy(lane_clr)) && xav_amir_adr_reg_p(d, amask, aux, fpm, cd)), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
        const auto set_p60 = al_if((al_truthy(keep_p60) && (!((xav_cd_ptr60(cd) & db) == int64_t{0}))), [&]() { return al_shl(db, int64_t{37}); }, [&]() { return int64_t{0}; });
        return (base_cd | (set_adr | set_p60));
      }
    }
  }
}

/// Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0).
// local
[[nodiscard]] int64_t xav_amir_adr_cd_xmm_ld(std::vector<AlVal> ins, int64_t op, XaiAmirSt st, int64_t cd) {
  const auto rsp = al_at_c<0>(st);
  const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
  const auto rslots = al_at_c<6>(st);
  const auto fpm = al_at_c<10>(st);
  const auto be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
  const auto w = [&]() -> AlVal {
    const auto xar_case_k = op;
    switch (al_int(xar_case_k)) {
      case int64_t{114}:
      case int64_t{126}:
      {
        return int64_t{4};
      }
      case int64_t{95}:
      case int64_t{111}:
      {
        return int64_t{8};
      }
      case int64_t{81}:
      case int64_t{97}:
      case int64_t{134}:
      case int64_t{171}:
      {
        return int64_t{16};
      }
      default: {
        return int64_t{32};
      }
    }
  }();
  if (xav_amir_adr_xmm_ld_be_p(be, xav_i3(ins), w, al_truthy(framed), rslots) ||
    (al_truthy(xav_cd_k59_p(cd)) &&
      (!al_truthy(xav_fpm_bare_p(fpm))) &&
      xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm))) {
    return (cd | int64_t{9007199254740992LL});
  } else {
    return cd;
  }
}

/// General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear).
// local
[[nodiscard]] int64_t xav_amir_adr_cd_alu(std::vector<AlVal> ins, auto prev_ins, int64_t op, XaiAmirSt st, int64_t cd, int64_t rw) {
  const auto wmask = al_shr(rw, int64_t{16});
  if (wmask == int64_t{0}) {
    return cd;
  } else {
    const auto rmask = (rw & int64_t{65535});
    const auto clr = (al_shl(wmask, int64_t{21}) | al_shl(wmask, int64_t{37}));
    const auto base_cd = al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); });
    if ((((op == int64_t{24}) || (op == int64_t{27}) || (op == int64_t{163})) &&
        al_equal(xav_i1(ins), xav_i2(ins))) ||
      ((op == int64_t{141}) && al_truthy(xav_amir_setcc_zext_p(ins, prev_ins))) ||
      (!(xav_amir_adr_any_p(
        rmask,
        al_at_c<3>(st),
        al_at_c<8>(st),
        al_at_c<10>(st),
        cd,
        int64_t{0}
      )))) {
      return base_cd;
    } else {
      return (base_cd | al_shl((wmask & int64_t{65487}), int64_t{21}));
    }
  }
}

/// Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
/// (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
/// 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
// macro
[[nodiscard]] AlVal xav_amir_adr_cd_fast(auto ins, auto prev_ins, auto op, auto mkind, auto base, auto st, auto cd0, auto fpm, auto amask, auto aux, auto rmask, auto wmask, auto code_lbls) {
  return al_quasiquote(sexp(
    al_sym("cond"),
    sexp(
      sexp(
        al_sym("and"),
        sexp(al_sym("fx="), al_unquote(wmask), int64_t{0}),
        sexp(al_sym("fx="), sexp(al_sym("map-len"), al_unquote(fpm)), int64_t{0}),
        sexp(al_sym("not"), sexp(al_sym("fx="), al_unquote(mkind), int64_t{2})),
        sexp(
          al_sym("not"),
          sexp(
            al_sym("or"),
            sexp(al_sym("fx="), al_unquote(op), int64_t{17}),
            sexp(al_sym("fx="), al_unquote(op), int64_t{71}),
            sexp(al_sym("fx="), al_unquote(op), int64_t{79}),
            sexp(al_sym("fx="), al_unquote(op), int64_t{92}),
            sexp(al_sym("fx="), al_unquote(op), int64_t{259})
          )
        )
      ),
      al_unquote(cd0)
    ),
    sexp(
      sexp(
        al_sym("or"),
        sexp(al_sym("fx="), al_unquote(op), int64_t{9}),
        sexp(al_sym("fx="), al_unquote(op), int64_t{18}),
        sexp(al_sym("fx="), al_unquote(op), int64_t{20}),
        sexp(al_sym("fx="), al_unquote(op), int64_t{59})
      ),
      al_unquote(cd0)
    ),
    sexp(
      sexp(
        al_sym("or"),
        sexp(al_sym("fx="), al_unquote(op), int64_t{4}),
        sexp(al_sym("fx="), al_unquote(op), int64_t{15}),
        sexp(al_sym("fx="), al_unquote(op), int64_t{53}),
        sexp(
          al_sym("and"),
          sexp(al_sym("fx="), al_unquote(op), int64_t{2}),
          sexp(al_sym("fx="), sexp(al_sym("map-len"), al_unquote(fpm)), int64_t{0}),
          sexp(al_sym("not"), sexp(al_sym("fx="), al_unquote(base), int64_t{4})),
          sexp(al_sym("not"), sexp(al_sym("fx="), al_unquote(base), int64_t{5})),
          sexp(al_sym("not"), sexp(al_sym("xav-cd-k59-p"), al_unquote(cd0)))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("_clr"),
            sexp(
              al_sym("fxor"),
              sexp(al_sym("fxshl"), al_unquote(wmask), int64_t{21}),
              sexp(al_sym("fxshl"), al_unquote(wmask), int64_t{37})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("fx="), sexp(al_sym("fxand"), al_unquote(cd0), al_sym("_clr")), int64_t{0}),
          al_unquote(cd0),
          sexp(
            al_sym("fxand"),
            al_unquote(cd0),
            sexp(al_sym("fxxor"), al_sym("_clr"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      sexp(
        al_sym("and"),
        sexp(al_sym("fx="), al_unquote(op), int64_t{1}),
        sexp(al_sym("fx="), sexp(al_sym("map-len"), al_unquote(fpm)), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("_d"), sexp(al_sym("xav-i1"), al_unquote(ins))),
          sexp(al_sym("_s"), sexp(al_sym("xav-i2"), al_unquote(ins)))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("fx="), al_sym("_d"), int64_t{4}),
            sexp(al_sym("fx="), al_sym("_d"), int64_t{5})
          ),
          al_unquote(cd0),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("_db"), sexp(al_sym("xav-bitm"), al_sym("_d"))),
              sexp(al_sym("_sb"), sexp(al_sym("xav-bitm"), al_sym("_s"))),
              sexp(
                al_sym("_clr"),
                sexp(
                  al_sym("fxor"),
                  sexp(al_sym("fxshl"), al_sym("_db"), int64_t{21}),
                  sexp(al_sym("fxshl"), al_sym("_db"), int64_t{37})
                )
              ),
              sexp(
                al_sym("_sa"),
                sexp(
                  al_sym("not"),
                  sexp(
                    al_sym("fx="),
                    sexp(
                      al_sym("fxand"),
                      sexp(
                        al_sym("fxor"),
                        int64_t{12336},
                        sexp(
                          al_sym("fxor"),
                          al_unquote(amask),
                          sexp(
                            al_sym("fxor"),
                            sexp(
                              al_sym("fxand"),
                              sexp(al_sym("fxshr"), al_unquote(aux), int64_t{32}),
                              int64_t{65535}
                            ),
                            sexp(al_sym("xav-cd-adr"), al_unquote(cd0))
                          )
                        )
                      ),
                      al_sym("_sb")
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("_sp"),
                sexp(
                  al_sym("not"),
                  sexp(
                    al_sym("fx="),
                    sexp(al_sym("fxand"), sexp(al_sym("xav-cd-ptr60"), al_unquote(cd0)), al_sym("_sb")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("fxor"),
              sexp(
                al_sym("if"),
                sexp(al_sym("fx="), sexp(al_sym("fxand"), al_unquote(cd0), al_sym("_clr")), int64_t{0}),
                al_unquote(cd0),
                sexp(
                  al_sym("fxand"),
                  al_unquote(cd0),
                  sexp(al_sym("fxxor"), al_sym("_clr"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("fxor"),
                sexp(
                  al_sym("if"),
                  al_sym("_sa"),
                  sexp(al_sym("fxshl"), al_sym("_db"), int64_t{21}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  al_sym("_sp"),
                  sexp(al_sym("fxshl"), al_sym("_db"), int64_t{37}),
                  int64_t{0}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      true,
      sexp(
        al_sym("xav-amir-adr-cd-step"),
        al_unquote(ins),
        al_unquote(prev_ins),
        al_unquote(st),
        al_unquote(cd0),
        sexp(
          al_sym("fxor"),
          al_unquote(rmask),
          sexp(al_sym("fxshl"), al_unquote(wmask), int64_t{16})
        ),
        al_unquote(code_lbls)
      )
    )
  ));
}

/// Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
/// non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
// local
[[nodiscard]] int64_t xav_amir_adr_cd_step(std::vector<AlVal> ins, auto prev_ins, XaiAmirSt st, int64_t cd, int64_t rw, XaiStrSet code_lbls) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{9}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{18}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{46}:
      case int64_t{47}:
      case int64_t{48}:
      case int64_t{49}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{59}:
      case int64_t{60}:
      case int64_t{75}:
      case int64_t{82}:
      case int64_t{83}:
      case int64_t{85}:
      case int64_t{86}:
      case int64_t{87}:
      case int64_t{88}:
      case int64_t{89}:
      case int64_t{90}:
      case int64_t{91}:
      case int64_t{94}:
      case int64_t{99}:
      case int64_t{100}:
      case int64_t{101}:
      case int64_t{102}:
      case int64_t{105}:
      case int64_t{108}:
      case int64_t{109}:
      case int64_t{110}:
      case int64_t{112}:
      case int64_t{113}:
      case int64_t{116}:
      case int64_t{117}:
      case int64_t{118}:
      case int64_t{119}:
      case int64_t{123}:
      case int64_t{124}:
      case int64_t{125}:
      case int64_t{129}:
      case int64_t{130}:
      case int64_t{131}:
      case int64_t{133}:
      case int64_t{142}:
      case int64_t{150}:
      case int64_t{152}:
      case int64_t{153}:
      case int64_t{154}:
      case int64_t{155}:
      case int64_t{156}:
      case int64_t{157}:
      case int64_t{158}:
      case int64_t{159}:
      case int64_t{160}:
      case int64_t{161}:
      case int64_t{162}:
      case int64_t{164}:
      case int64_t{165}:
      case int64_t{166}:
      case int64_t{167}:
      case int64_t{168}:
      case int64_t{169}:
      case int64_t{170}:
      case int64_t{172}:
      case int64_t{173}:
      case int64_t{174}:
      case int64_t{175}:
      case int64_t{176}:
      case int64_t{178}:
      case int64_t{179}:
      case int64_t{180}:
      case int64_t{181}:
      case int64_t{184}:
      case int64_t{185}:
      case int64_t{186}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{191}:
      case int64_t{267}:
      case int64_t{239}:
      case int64_t{240}:
      case int64_t{241}:
      case int64_t{242}:
      case int64_t{248}:
      case int64_t{249}:
      case int64_t{250}:
      case int64_t{251}:
      case int64_t{252}:
      case int64_t{253}:
      case int64_t{254}:
      case int64_t{255}:
      case int64_t{256}:
      case int64_t{257}:
      case int64_t{258}:
      case int64_t{262}:
      case int64_t{264}:
      case int64_t{265}:
      case int64_t{268}:
      case int64_t{269}:
      case int64_t{270}:
      {
        return cd;
      }
      case int64_t{3}:
      case int64_t{39}:
      case int64_t{136}:
      case int64_t{144}:
      {
        const auto fpm = al_at_c<10>(st);
        if (al_truthy(xav_fpm_bare_p(fpm)) || al_truthy(xav_cd_k59_p(cd))) {
          return cd;
        } else if (xav_amir_tcb_any_word_p(
            xav_i1(ins),
            xav_i2(ins),
            [&]() -> AlVal {
              const auto xar_case_k_2 = op;
              if (al_is_int(xar_case_k_2)) {
                switch (al_int(xar_case_k_2)) {
                  case int64_t{39}:
                  {
                    return int64_t{1};
                  }
                  case int64_t{144}:
                  {
                    return int64_t{2};
                  }
                  case int64_t{136}:
                  {
                    return int64_t{4};
                  }
                  default: break;
                }
              }
              return int64_t{8};
            }(),
            fpm
          ) &&
          xav_amir_adr_taint_src_p(
            xav_i3(ins),
            al_at_c<0>(st),
            al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})),
            al_at_c<3>(st),
            al_at_c<8>(st),
            al_at_c<9>(st),
            fpm,
            cd
          )) {
          return (cd | int64_t{36028797018963968LL});
        } else {
          return cd;
        }
      }
      case int64_t{4}:
      case int64_t{15}:
      case int64_t{53}:
      {
        const auto wmask = al_shr(rw, int64_t{16});
        const auto clr = (al_shl(wmask, int64_t{21}) | al_shl(wmask, int64_t{37}));
        if ((cd & clr) == int64_t{0}) {
          return cd;
        } else {
          return (cd & (clr ^ int64_t{-1}));
        }
      }
      case int64_t{1}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        if ((d == int64_t{4}) || (d == int64_t{5})) {
          return cd;
        } else {
          const auto db = xav_bitm(d);
          const auto sb = xav_bitm(s);
          const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
          const auto set_a = al_if(xav_amir_adr_reg_p(s, al_at_c<3>(st), al_at_c<8>(st), al_at_c<10>(st), cd), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
          const auto set_p = al_if(((xav_cd_ptr60(cd) & sb) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_shl(db, int64_t{37}); });
          return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | (set_a | set_p));
        }
      }
      case int64_t{2}:
      case int64_t{38}:
      case int64_t{135}:
      case int64_t{143}:
      case int64_t{245}:
      case int64_t{261}:
      {
        return xav_amir_adr_cd_load(ins, op, st, cd, al_shr(rw, int64_t{16}));
      }
      case int64_t{72}:
      case int64_t{73}:
      case int64_t{74}:
      {
        return xav_amir_adr_cd_rmw(ins, op, st, cd, al_shr(rw, int64_t{16}));
      }
      case int64_t{19}:
      {
        return xav_amir_adr_cd_pop(ins, st, cd);
      }
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      {
        return xav_amir_adr_cd_add_lea(ins, prev_ins, op, st, cd, code_lbls);
      }
      case int64_t{16}:
      {
        const auto d = xav_i1(ins);
        const auto lbl = xav_i2(ins);
        const auto db = xav_bitm(d);
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = [&]() -> AlVal {
          if (al_truthy(xav_cd_k58_p(cd)) &&
            al_is_str(lbl) &&
            al_truthy(xav_str_starts_with_p(lbl, "xpc_"))) {
            return al_shl(db, int64_t{21});
          } else {
            return int64_t{0};
          }
        }();
        const auto set_p = [&]() -> AlVal {
          if (al_truthy(xav_cd_np60_p(cd)) &&
            al_truthy(xav_amir_rrip_val_lbl_p(lbl, code_lbls)) &&
            al_truthy(xav_rrip_nonfx_lbl_p(lbl))) {
            return al_shl(db, int64_t{37});
          } else {
            return int64_t{0};
          }
        }();
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | (set_a | set_p));
      }
      case int64_t{70}:
      {
        const auto d = xav_i1(ins);
        const auto off = xav_i2(ins);
        const auto db = xav_bitm(d);
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = al_if((al_truthy(xav_cd_k59_p(cd)) && al_is_int(off) && xav_amir_tc_any_word_p(off, int64_t{8})), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | set_a);
      }
      case int64_t{26}:
      {
        const auto d = xav_i1(ins);
        const auto s = xav_i2(ins);
        const auto db = xav_bitm(d);
        const auto amask = al_at_c<3>(st);
        const auto aux = al_at_c<8>(st);
        const auto nfx = al_at_c<9>(st);
        const auto fpm = al_at_c<10>(st);
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = [&]() -> AlVal {
          if (xav_amir_adr_reg_p(d, amask, aux, fpm, cd) ||
            xav_amir_adr_reg_p(s, amask, aux, fpm, cd) ||
            ((xav_amir_nfx_ptr_p(nfx, cd, d) || xav_amir_nfx_ptr_p(nfx, cd, s)) &&
              (al_truthy(xav_amir_fx_has_p(aux, d)) || al_truthy(xav_amir_fx_has_p(aux, s))))) {
            return al_shl(db, int64_t{21});
          } else {
            return int64_t{0};
          }
        }();
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | set_a);
      }
      case int64_t{31}:
      {
        const auto d = xav_i1(ins);
        const auto imm = xav_i2(ins);
        const auto db = xav_bitm(d);
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = [&]() -> AlVal {
          if ((!(al_equal(imm, int64_t{0}))) &&
            (!((imm >= int64_t{0}) && (imm <= int64_t{7}))) &&
            (xav_amir_nfx_ptr_p(al_at_c<9>(st), cd, d) ||
              xav_amir_adr_reg_p(d, al_at_c<3>(st), al_at_c<8>(st), al_at_c<10>(st), cd))) {
            return al_shl(db, int64_t{21});
          } else {
            return int64_t{0};
          }
        }();
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | set_a);
      }
      case int64_t{78}:
      case int64_t{139}:
      {
        if (al_truthy(xav_amir_bsx_nz_p(ins, al_at_c<10>(st)))) {
          const auto d = xav_i1(ins);
          const auto s = xav_i2(ins);
          const auto db = xav_bitm(d);
          const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
          const auto set_a = al_if(xav_amir_adr_reg_p(s, al_at_c<3>(st), al_at_c<8>(st), al_at_c<10>(st), cd), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
          return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | set_a);
        } else {
          return xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw);
        }
      }
      case int64_t{76}:
      {
        const auto d = xav_i2(ins);
        const auto s = xav_i3(ins);
        const auto db = xav_bitm(d);
        const auto sb = xav_bitm(s);
        const auto bsx_p = xav_amir_bsx_cmove_p(ins, prev_ins);
        const auto a0 = al_if(al_truthy(bsx_p), [&]() { return xav_i2(prev_ins); }, [&]() { return d; });
        const auto a0b = xav_bitm(a0);
        const auto amask = al_at_c<3>(st);
        const auto aux = al_at_c<8>(st);
        const auto fpm = al_at_c<10>(st);
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = al_if((xav_amir_adr_reg_p(a0, amask, aux, fpm, cd) || xav_amir_adr_reg_p(s, amask, aux, fpm, cd)), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; });
        const auto set_p = al_if(((xav_cd_ptr60(cd) & (a0b | sb)) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_shl(db, int64_t{37}); });
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | (set_a | set_p));
      }
      case int64_t{40}:
      case int64_t{42}:
      case int64_t{44}:
      case int64_t{120}:
      case int64_t{187}:
      case int64_t{246}:
      case int64_t{247}:
      {
        const auto rsp = al_at_c<0>(st);
        const auto framed = xav_flag_pm(al_at_c<2>(st), int64_t{1});
        const auto fpm = al_at_c<10>(st);
        const auto db = (xav_bitm(xav_i1(ins)) & int64_t{65487});
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        const auto set_a = [&]() -> AlVal {
          if ((!(al_is_null(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)))) ||
            (!(al_is_null(xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm))))) {
            return al_shl(db, int64_t{21});
          } else {
            return int64_t{0};
          }
        }();
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | set_a);
      }
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{132}:
      case int64_t{260}:
      case int64_t{271}:
      case int64_t{272}:
      {
        const auto db = (xav_bitm(xav_i1(ins)) & int64_t{65487});
        const auto clr = (al_shl(db, int64_t{21}) | al_shl(db, int64_t{37}));
        return (al_if(((cd & clr) == int64_t{0}), [&]() { return cd; }, [&]() { return (cd & (clr ^ int64_t{-1})); }) | al_if(al_truthy(xav_cd_k57_p(cd)), [&]() { return al_shl(db, int64_t{21}); }, [&]() { return int64_t{0}; }));
      }
      case int64_t{79}:
      case int64_t{92}:
      case int64_t{259}:
      {
        if ((!al_truthy(xav_cd_k57_p(cd))) &&
          (xav_amir_adr_reg_p(xav_i2(ins), al_at_c<3>(st), al_at_c<8>(st), al_at_c<10>(st), cd) ||
            xav_amir_nfx_ptr_p(al_at_c<9>(st), cd, xav_i2(ins)))) {
          return (cd | int64_t{9007199254740992LL});
        } else {
          return cd;
        }
      }
      case int64_t{81}:
      case int64_t{95}:
      case int64_t{97}:
      case int64_t{106}:
      case int64_t{111}:
      case int64_t{114}:
      case int64_t{121}:
      case int64_t{126}:
      case int64_t{127}:
      case int64_t{134}:
      case int64_t{171}:
      {
        if (al_truthy(xav_cd_k57_p(cd))) {
          return cd;
        } else {
          return xav_amir_adr_cd_xmm_ld(ins, op, st, cd);
        }
      }
      case int64_t{96}:
      case int64_t{98}:
      case int64_t{107}:
      case int64_t{115}:
      case int64_t{122}:
      case int64_t{128}:
      case int64_t{151}:
      {
        const auto fpm = al_at_c<10>(st);
        if (al_truthy(xav_cd_k57_p(cd)) &&
          (!al_truthy(xav_cd_k59_p(cd))) &&
          (!al_truthy(xav_fpm_bare_p(fpm))) &&
          xav_amir_tcb_any_word_p(xav_i1(ins), xav_i2(ins), int64_t{1}, fpm)) {
          return (cd | int64_t{36028797018963968LL});
        } else {
          return cd;
        }
      }
      case int64_t{17}:
      {
        if ((!al_truthy(xav_cd_k58_p(cd))) &&
          al_is_str(xav_i1(ins)) &&
          al_truthy(xav_str_starts_with_p(xav_i1(ins), "xpc_")) &&
          (xav_amir_adr_reg_p(xav_i2(ins), al_at_c<3>(st), al_at_c<8>(st), al_at_c<10>(st), cd) ||
            xav_amir_nfx_ptr_p(al_at_c<9>(st), cd, xav_i2(ins)))) {
          return (cd | int64_t{18014398509481984LL});
        } else {
          return cd;
        }
      }
      case int64_t{71}:
      {
        if ((!al_truthy(xav_cd_k59_p(cd))) &&
          al_is_int(xav_i1(ins)) &&
          xav_amir_tc_any_word_p(xav_i1(ins), int64_t{8}) &&
          xav_amir_adr_taint_src_p(
            xav_i2(ins),
            al_at_c<0>(st),
            al_truthy(xav_flag_pm(al_at_c<2>(st), int64_t{1})),
            al_at_c<3>(st),
            al_at_c<8>(st),
            al_at_c<9>(st),
            al_at_c<10>(st),
            cd
          )) {
          return (cd | int64_t{36028797018963968LL});
        } else {
          return cd;
        }
      }
      default: break;
    }
  }
  return xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw);
}

/// Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_vk_mov_mr(std::vector<AlVal> ins, int64_t rsp, bool framed, int64_t amask, int64_t aux, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiFpMap fpm, int64_t cd) {
  const auto base = xav_i1(ins);
  const auto off = xav_i2(ins);
  const auto src = xav_i3(ins);
  const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
  if (framed && al_is_int(be)) {
    const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
    if (((roff & int64_t{7}) == int64_t{0}) && (roff <= int64_t{-16})) {
      const auto sk = xav_vk_get(vk, src);
      if (!((xav_cd_dead(cd) & xav_bitm(src)) == int64_t{0})) {
        return std::make_tuple(vk, xav_rs_put(rslots, roff, al_sym("clob")), nfx);
      } else if (xav_amir_adr_reg_p(src, amask, aux, fpm, cd)) {
        return std::make_tuple(vk, xav_rs_put(rslots, roff, al_sym("adr")), nfx);
      } else if ((sk == int64_t{1}) && al_truthy(xav_amir_fx_has_p(aux, src))) {
        return std::make_tuple(vk, xav_rs_put(rslots, roff, al_sym("fx")), nfx);
      } else if ((sk == int64_t{2}) || (sk == int64_t{0})) {
        return std::make_tuple(vk, xav_rs_put(rslots, roff, true), nfx);
      } else if (al_truthy(xav_nfx_p(nfx, src))) {
        return std::make_tuple(vk, xav_rs_put(
          rslots,
          roff,
          (((!al_truthy(xav_cd_np60_p(cd))) || xav_amir_nfx_ptr_p(nfx, cd, src)) ? al_sym("nfx") : al_sym("nfx-nil"))
        ), nfx);
      } else {
        return std::make_tuple(vk, xav_rs_del(rslots, roff), nfx);
      }
    } else {
      const auto r1 = xav_amir_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots);
      return std::make_tuple(vk, al_if(xav_amir_adr_reg_p(src, amask, aux, fpm, cd), [&]() { return xav_amir_adr_store_range_all(xav_align_down_8(roff), al_fx_add(roff, int64_t{8}), r1); }, [&]() { return r1; }), nfx);
    }
  } else {
    return std::make_tuple(vk, rslots, nfx);
  }
}

/// Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
/// partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_vk_partial_mr(std::vector<AlVal> ins, int64_t width, int64_t rsp, bool framed, int64_t amask, int64_t aux, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiFpMap fpm, int64_t cd) {
  const auto base = xav_i1(ins);
  const auto off = xav_i2(ins);
  const auto src = xav_i3(ins);
  const auto be = xav_fp_base_ea(base, rsp, framed, fpm);
  if (framed && al_is_int(be)) {
    const auto roff = al_fx_add(al_fx_add(be, off), int64_t{8});
    const auto r1 = xav_amir_taint_store_range(roff, al_fx_add(roff, width), rslots);
    return std::make_tuple(vk, al_if(xav_amir_adr_reg_p(src, amask, aux, fpm, cd), [&]() { return xav_amir_adr_store_range_all(xav_align_down_8(roff), al_fx_add(roff, width), r1); }, [&]() { return r1; }), nfx);
  } else {
    return std::make_tuple(vk, rslots, nfx);
  }
}

/// Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
/// and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
[[nodiscard]] XaiRslotsMap xav_amir_rmw_rslots(int64_t op, int64_t roff, int64_t src, int64_t amask, int64_t aux, int64_t nfx, XaiRslotsMap rslots, XaiFpMap fpm, int64_t cd) {
  const auto r1 = xav_amir_taint_store_range(roff, al_fx_add(roff, int64_t{8}), rslots);
  const auto src_adr = (xav_amir_adr_reg_p(src, amask, aux, fpm, cd) || xav_amir_nfx_ptr_p(nfx, cd, src));
  const auto keep_old_adr = (((op == int64_t{72}) || (op == int64_t{74})) &&
    ((roff & int64_t{7}) == int64_t{0}) &&
    (roff <= int64_t{-16}) &&
    al_eq(xav_rs_get(rslots, roff), al_sym("adr")));
  if (al_truthy(src_adr)) {
    return xav_amir_adr_store_range_all(xav_align_down_8(roff), al_fx_add(roff, int64_t{8}), r1);
  } else if (al_truthy(keep_old_adr)) {
    return xav_rs_put(r1, roff, al_sym("adr"));
  } else {
    return r1;
  }
}

/// Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
/// treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_amir_vk_lea_borrowed_r12(int64_t dst, int64_t disp, auto prev_ins, int64_t vk, XaiRslotsMap rslots, int64_t nfx, XaiStrSet code_lbls) {
  const auto lo = (disp & int64_t{7});
  const auto bk = xav_vk_get(vk, int64_t{12});
  const auto bnfx = xav_nfx_p(nfx, int64_t{12});
  const auto is_static_tag = xav_amir_static_tag_p(prev_ins, int64_t{12}, disp, code_lbls);
  const auto k = [&]() -> AlVal {
    if (al_truthy(is_static_tag)) {
      return int64_t{1};
    } else if (bk == int64_t{2}) {
      return int64_t{2};
    } else if (!(lo == int64_t{0})) {
      return int64_t{2};
    } else if (al_truthy(bnfx) && (!(disp == int64_t{0}))) {
      return int64_t{2};
    } else if (bk == int64_t{1}) {
      return int64_t{1};
    } else {
      return int64_t{3};
    }
  }();
  const auto dnfx = al_or(
    is_static_tag,
    [&]() -> AlVal {
      return al_and(bnfx, [&]() -> AlVal { return ((disp == int64_t{0}) && (!(k == int64_t{2}))); });
    }
  );
  return std::make_tuple(xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx));
}

/// Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r2_03() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-adr-shr3-shl3-imul1-rbp",
      "xfn_n3r49_673",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_673"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{4}, int64_t{11}, int64_t{1}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr3-shl3-rbp",
      "xfn_n3r49_674",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_674"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr3-shl3-guard-rbp",
      "xfn_n3r49_675",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_675"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr3-imul8-tcbase",
      "xfn_n3r49_676",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_676"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{4}, int64_t{11}, int64_t{8}),
      al_list(int64_t{37}, int64_t{0}, int64_t{11}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr3-imulrri8-rbp",
      "xfn_n3r49_677",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_677"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{77}, int64_t{3}, int64_t{0}, int64_t{8}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-andri-rbp",
      "xfn_n3r49_678",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_678"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-andri-retaddr",
      "xfn_n3r49_679",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_679"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-andri-fresh-ptr",
      "xfn_n3r49_680",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_680"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{1}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sub-neg-shr-shl-rbp",
      "xfn_n3r49_681",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_681"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{24}, int64_t{1}, int64_t{0}),
      al_list(int64_t{61}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-push-pop-r12",
      "xfn_n3r49_682",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r49_682"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{12}),
      al_list(int64_t{18}, int64_t{0}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-leasib-scale3-rbp-shr",
      "xfn_n3r61_683",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_683"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{148}, int64_t{3}, int64_t{1}, int64_t{0}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-leasib-scale3-rbp",
      "xfn_n3r61_684",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_684"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{148}, int64_t{3}, int64_t{1}, int64_t{0}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-leasib-scale3-rbp-d8",
      "xfn_n3r61_685",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_685"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{148}, int64_t{3}, int64_t{1}, int64_t{0}, int64_t{3}, int64_t{8}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-leasib-scale3-r12",
      "xfn_n3r61_686",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_686"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{148}, int64_t{3}, int64_t{1}, int64_t{12}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-leasib-scale3-retaddr",
      "xfn_n3r61_687",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_687"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{148}, int64_t{3}, int64_t{1}, int64_t{0}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr4-shl4-rbp",
      "xfn_n3r61_688",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_688"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{4}),
      al_list(int64_t{34}, int64_t{0}, int64_t{4}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-shr3-imulrri16-rbp",
      "xfn_n3r61_689",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_689"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{77}, int64_t{3}, int64_t{0}, int64_t{16}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-andrr-rbp",
      "xfn_n3r61_690",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_690"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{4}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-andrr-fresh-ptr",
      "xfn_n3r61_691",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r61_691"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{1}),
      al_list(int64_t{4}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{1}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r2_03_sib_xmm() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-adr-sib44-retaddr-shr-shl",
      "xfn_n3r63_692",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_692"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-savedrbp-andri",
      "xfn_n3r63_693",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_693"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-savedrbp-andrr",
      "xfn_n3r63_694",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_694"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{2}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-retaddr-leasib3",
      "xfn_n3r63_695",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_695"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{24}, int64_t{2}, int64_t{2}),
      al_list(int64_t{148}, int64_t{3}, int64_t{2}, int64_t{0}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-retaddr-imul8",
      "xfn_n3r63_696",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_696"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{77}, int64_t{3}, int64_t{0}, int64_t{8}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-xmm95-retaddr-shr-shl",
      "xfn_n3r63_697",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_697"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-xmm95-savedrbp-andrr",
      "xfn_n3r63_698",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_698"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{0}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{2}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-rspbase-retaddr",
      "xfn_n3r63_699",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_699"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{4}, int64_t{1}, int64_t{88}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-r12spill-sib44-shr-shl",
      "xfn_n3r63_700",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_700"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{12}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib120-retaddr-shl3",
      "xfn_n3r63_701",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_701"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{120}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-rbpcopy-retaddr",
      "xfn_n3r63_702",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_702"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{2}, int64_t{5}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{2}, int64_t{1}, int64_t{8}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-xmm79-r12-shr-shl",
      "xfn_n3r63_703",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_703"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{79}, int64_t{0}, int64_t{12}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-retaddr-xmm79-shr-shl",
      "xfn_n3r63_704",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_704"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-freshptr-xmm79-andri",
      "xfn_n3r63_705",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_705"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{1}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib40-retaddr-2byte-or",
      "xfn_n3r63_706",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_706"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{40}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{40}, int64_t{2}, int64_t{5}, int64_t{1}, int64_t{9}),
      al_list(int64_t{34}, int64_t{2}, int64_t{8}),
      al_list(int64_t{25}, int64_t{0}, int64_t{2}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib42-retaddr-2dword-or",
      "xfn_n3r63_707",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_707"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{42}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{42}, int64_t{2}, int64_t{5}, int64_t{1}, int64_t{12}),
      al_list(int64_t{34}, int64_t{2}, int64_t{32}),
      al_list(int64_t{25}, int64_t{0}, int64_t{2}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-gcslot-andrr",
      "xfn_n3r63_708",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_708"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{-24}),
      al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{2}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-xmm97-retaddr-andrr",
      "xfn_n3r63_709",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_709"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{97}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{0}, int64_t{2}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-xmm114-savedrbp-shl3",
      "xfn_n3r63_710",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_710"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{114}, int64_t{0}, int64_t{5}, int64_t{0}),
      al_list(int64_t{80}, int64_t{0}, int64_t{0}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-adr-sib44-retaddr-cmov-andrr",
      "xfn_n3r63_711",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r63_711"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{24}, int64_t{1}, int64_t{1}),
      al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}, int64_t{8}),
      al_list(int64_t{4}, int64_t{2}, int64_t{0}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{76}, "e", int64_t{2}, int64_t{0}),
      al_list(int64_t{4}, int64_t{6}, int64_t{-8}),
      al_list(int64_t{26}, int64_t{2}, int64_t{6}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r63-deliver-adr-k38",
      "xfn_n3r63_712",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r63_712"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{8}),
      al_list(int64_t{7}, "rt_unwind_return")
    )
  );
}

/// Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r65_xmm() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r65-cvt92-93-retaddr",
      "xfn_n3r65_713",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_713"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{93}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-cvt92-93-r12",
      "xfn_n3r65_714",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_714"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{92}, int64_t{0}, int64_t{12}),
      al_list(int64_t{93}, int64_t{0}, int64_t{0}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-cvt92-93-savedrbp-andri",
      "xfn_n3r65_715",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_715"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{0}),
      al_list(int64_t{92}, int64_t{1}, int64_t{0}),
      al_list(int64_t{93}, int64_t{0}, int64_t{1}),
      al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-movq-magic-cvtt-retaddr",
      "xfn_n3r65_716",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_716"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{4841369599423283200LL}),
      al_list(int64_t{79}, int64_t{1}, int64_t{1}),
      al_list(int64_t{83}, int64_t{0}, int64_t{1}),
      al_list(int64_t{87}, int64_t{0}, int64_t{1}),
      al_list(int64_t{93}, int64_t{2}, int64_t{0}),
      al_list(int64_t{35}, int64_t{2}, int64_t{3}),
      al_list(int64_t{34}, int64_t{2}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-pmovmskb84-retaddr",
      "xfn_n3r65_717",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_717"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{84}, int64_t{1}, int64_t{0}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-vpmovmskb132-retaddr",
      "xfn_n3r65_718",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_718"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{132}, int64_t{1}, int64_t{0}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmmst96-scratch-reload",
      "xfn_n3r65_719",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_719"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{96}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmmst151-scratch-reload",
      "xfn_n3r65_720",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_720"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{151}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-ymm127-hdr-span-hi",
      "xfn_n3r65_721",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_721"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{127}, int64_t{0}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{112}, int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{80}, int64_t{2}, int64_t{1}),
      al_list(int64_t{35}, int64_t{2}, int64_t{3}),
      al_list(int64_t{34}, int64_t{2}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-ymm106-hdr-span-lane3",
      "xfn_n3r65_722",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_722"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{106}, int64_t{0}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{112}, int64_t{1}, int64_t{0}, int64_t{1}),
      al_list(int64_t{153}, int64_t{1}, int64_t{1}),
      al_list(int64_t{80}, int64_t{2}, int64_t{1}),
      al_list(int64_t{35}, int64_t{2}, int64_t{3}),
      al_list(int64_t{34}, int64_t{2}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmm81-adr-upper-lane",
      "xfn_n3r65_723",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_723"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{81}, int64_t{1}, int64_t{5}, int64_t{-56}),
      al_list(int64_t{153}, int64_t{1}, int64_t{1}),
      al_list(int64_t{80}, int64_t{2}, int64_t{1}),
      al_list(int64_t{35}, int64_t{2}, int64_t{3}),
      al_list(int64_t{34}, int64_t{2}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-cvt92-93-freshptr-andri",
      "xfn_n3r65_724",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_724"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{1}),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{93}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmmst115-ss-reload",
      "xfn_n3r65_725",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_725"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-ymmst128-scratch-reload",
      "xfn_n3r65_726",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_726"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{128}, int64_t{5}, int64_t{-80}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-80}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmm95-nfxslot-andri",
      "xfn_n3r65_727",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_727"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmm95-nfxslot-shrshl",
      "xfn_n3r65_728",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_728"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xmm81-nfxslot-lane-andri",
      "xfn_n3r65_729",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_729"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{81}, int64_t{0}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{153}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-join-xmm-taint-one-arm",
      "xfn_n3r65_730",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_730"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{77}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r65_xpc_tc() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r65-xpc-retaddr-retag",
      "xfn_n3r65_731",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_731"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{17}, "xpc_0", int64_t{0}),
      al_list(int64_t{16}, int64_t{1}, "xpc_0"),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xpc-r12-retag",
      "xfn_n3r65_732",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_732"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{17}, "xpc_0", int64_t{12}),
      al_list(int64_t{16}, int64_t{1}, "xpc_0"),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xpc-join-one-arm",
      "xfn_n3r65_733",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_733"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{77}),
      al_list(int64_t{17}, "xpc_0", int64_t{0}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{16}, int64_t{1}, "xpc_0"),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-xpc-freshptr-andri",
      "xfn_n3r65_734",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_734"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{14}, int64_t{0}, int64_t{12}, int64_t{1}),
      al_list(int64_t{17}, "xpc_0", int64_t{0}),
      al_list(int64_t{16}, int64_t{1}, "xpc_0"),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-gs328-fuel-retaddr",
      "xfn_n3r65_735",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_735"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-gs216-mvcnt-retaddr",
      "xfn_n3r65_736",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_736"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-gs328-fuel-r12-andri",
      "xfn_n3r65_737",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_737"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{71}, int64_t{328}, int64_t{12}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-tcb-fuel-store-reload",
      "xfn_n3r65_738",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_738"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{2}, int64_t{328}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{2}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-gs-store-tcb-reload",
      "xfn_n3r65_739",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_739"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{2}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-tcb-store-gs-reload-mvcnt",
      "xfn_n3r65_740",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_740"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-ptr-path-fxand",
      "xfn_n3r65_741",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_741"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{77}),
      al_list(int64_t{4}, int64_t{1}, int64_t{8}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{31}, int64_t{1}, int64_t{1073741816}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r65-ptr-spill-fxand",
      "xfn_n3r65_742",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r65_742"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{50}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{28}, int64_t{2}, int64_t{2}),
      al_list(int64_t{5}, "e", int64_t{77}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{31}, int64_t{1}, int64_t{1073741816}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r67_tc() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xadd72",
      "xfn_n3r67_743",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_743"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{72}, int64_t{2}, int64_t{328}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xchg73",
      "xfn_n3r67_744",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_744"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{73}, int64_t{2}, int64_t{328}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-cmpxchg74",
      "xfn_n3r67_745",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_745"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{74}, int64_t{2}, int64_t{328}, int64_t{1}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-mvcnt-xchg73",
      "xfn_n3r67_746",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_746"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{216}, int64_t{0}),
      al_list(int64_t{4}, int64_t{1}, int64_t{0}),
      al_list(int64_t{73}, int64_t{2}, int64_t{216}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-xadd72-store-gs-reload",
      "xfn_n3r67_747",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_747"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{72}, int64_t{2}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-xchg73-store-gs-reload",
      "xfn_n3r67_748",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_748"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{73}, int64_t{2}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload",
      "xfn_n3r67_749",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_749"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{74}, int64_t{2}, int64_t{328}, int64_t{1}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm95-movq",
      "xfn_n3r67_750",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_750"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{2}, int64_t{328}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-mvcnt-xmm111-movq",
      "xfn_n3r67_751",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_751"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{216}, int64_t{0}),
      al_list(int64_t{111}, int64_t{0}, int64_t{2}, int64_t{216}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm114-shl3",
      "xfn_n3r67_752",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_752"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{114}, int64_t{0}, int64_t{2}, int64_t{328}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-mvcnt-xmm126-shl3",
      "xfn_n3r67_753",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_753"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{216}, int64_t{0}),
      al_list(int64_t{126}, int64_t{0}, int64_t{2}, int64_t{216}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm81-span16",
      "xfn_n3r67_754",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_754"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{81}, int64_t{0}, int64_t{2}, int64_t{320}),
      al_list(int64_t{153}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm97-span16",
      "xfn_n3r67_755",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_755"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{97}, int64_t{0}, int64_t{2}, int64_t{320}),
      al_list(int64_t{153}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm134-span16",
      "xfn_n3r67_756",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_756"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{134}, int64_t{0}, int64_t{2}, int64_t{320}),
      al_list(int64_t{153}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm171-span16",
      "xfn_n3r67_757",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_757"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{171}, int64_t{0}, int64_t{2}, int64_t{320}),
      al_list(int64_t{153}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm95-cvtt93",
      "xfn_n3r67_758",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_758"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{2}, int64_t{328}),
      al_list(int64_t{93}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84",
      "xfn_n3r67_759",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_759"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{2}, int64_t{328}),
      al_list(int64_t{84}, int64_t{1}, int64_t{0}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-xmm-st96-tcb-fuel-reload",
      "xfn_n3r67_760",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_760"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{96}, int64_t{2}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-xmm-st115-tcb-fuel-reload",
      "xfn_n3r67_761",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_761"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{2}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload",
      "xfn_n3r67_762",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_762"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{98}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload",
      "xfn_n3r67_763",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r67_763"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{151}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
/// 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
/// (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
/// mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r67_tc216() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-w87-tcb-mvcnt-store-reload",
      "xfn_w87t_975",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_975"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{2}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-gs-mvcnt-store-tcb-reload",
      "xfn_w87t_976",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_976"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{71}, int64_t{216}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{2}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload",
      "xfn_w87t_977",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_977"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{72}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload",
      "xfn_w87t_978",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_978"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{73}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload",
      "xfn_w87t_979",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_979"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{74}, int64_t{2}, int64_t{216}, int64_t{1}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload",
      "xfn_w87t_980",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_980"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{96}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload",
      "xfn_w87t_981",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_981"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{216}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-w87-tcb-mvcnt-xmm95-movq",
      "xfn_w87t_982",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_w87t_982"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{70}, int64_t{2}, int64_t{0}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{2}, int64_t{216}, int64_t{0}),
      al_list(int64_t{95}, int64_t{0}, int64_t{2}, int64_t{216}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r69_w10_ror() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r69-adr-ror183-shl3-rbp",
      "xfn_n3r69_764",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r69_764"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{0}, int64_t{5}),
      al_list(int64_t{183}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r69-nhr-r12-before-overwrite",
      "xfn_n3r69_765",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r69_765"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{1}, int64_t{7}, int64_t{12}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r69-nhr-r13-before-overwrite",
      "xfn_n3r69_766",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r69_766"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870722}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{13}),
      al_list(int64_t{1}, int64_t{7}, int64_t{13}),
      al_list(int64_t{31}, int64_t{7}, int64_t{-8}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r69-nhr-r12-one-arm-launder",
      "xfn_n3r69_767",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r69_767"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{76}),
      al_list(int64_t{7}, int64_t{77}),
      al_list(int64_t{0}, int64_t{76}),
      al_list(int64_t{4}, int64_t{12}, int64_t{40}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{1}, int64_t{7}, int64_t{12}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r69-nhr-r12-saved-slot-reload",
      "xfn_n3r69_768",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r69_768"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{12}, int64_t{40}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r69-nhr-r12-after-restore",
      "xfn_n3r69_769",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r69_769"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{12}, int64_t{40}),
      al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{7}, int64_t{12}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r69-adr-retaddr-fxguard",
      "xfn_n3r69_770",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r69_770"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{13}, int64_t{0}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
/// running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r71_rmw_partial() {
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r71-rmw-xchg-retaddr",
      "xfn_n3r71_771",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_771"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-xadd-retaddr",
      "xfn_n3r71_772",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_772"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-cmpxchg-retaddr",
      "xfn_n3r71_773",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_773"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{74}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-xchg-r12copy",
      "xfn_n3r71_774",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_774"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{1}, int64_t{12}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-xchg-savedrbp",
      "xfn_n3r71_775",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_775"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-xadd-old-adr",
      "xfn_n3r71_776",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_776"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rmw-cmpxchg-old-adr",
      "xfn_n3r71_777",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_777"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{74}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-partial8-over-adr",
      "xfn_n3r71_778",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_778"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{39}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-partial16-over-adr",
      "xfn_n3r71_779",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_779"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{144}, int64_t{5}, int64_t{-34}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-partial32hi-over-adr",
      "xfn_n3r71_780",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_780"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-36}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-partial32hi-over-adr-r12",
      "xfn_n3r71_781",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_781"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{1}, int64_t{1}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-36}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-xmm-movss-over-adr",
      "xfn_n3r71_782",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_782"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{5}, int64_t{-36}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-xchg-hp",
      "xfn_n3r71_783",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_783"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-24}, int64_t{12}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-xadd-hp",
      "xfn_n3r71_784",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_784"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-24}, int64_t{12}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-cmpxchg-hpcopy",
      "xfn_n3r71_785",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_785"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{1}, int64_t{6}, int64_t{12}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{74}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-partial32hi-hp",
      "xfn_n3r71_786",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_786"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{12}),
      al_list(int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-20}, int64_t{0}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-xchg-unsaved-r13",
      "xfn_n3r71_787",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_787"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{1}, int64_t{6}, int64_t{13}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-24}, int64_t{6}),
      al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{35}, int64_t{7}, int64_t{3}),
      al_list(int64_t{34}, int64_t{7}, int64_t{3}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-unaligned-movmr-r12",
      "xfn_n3r71_788",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_788"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-44}, int64_t{12}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-partial32-store-r12",
      "xfn_n3r71_789",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r71_789"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-40}, int64_t{12}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-r12-lea0-ptr60-andri",
      "xfn_n3r71_790",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_790"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{16}, int64_t{12}, "xsym_0"),
      al_list(int64_t{14}, int64_t{7}, int64_t{12}, int64_t{0}),
      al_list(int64_t{31}, int64_t{7}, int64_t{-8}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-nhr-r12-lea1-forge",
      "xfn_n3r71_791",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_791"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1515870752}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
      al_list(int64_t{4}, int64_t{12}, int64_t{40}),
      al_list(int64_t{14}, int64_t{7}, int64_t{12}, int64_t{1}),
      al_list(int64_t{7}, "rt_unwind_return")
    ),
    xav_amir_neg(
      "air-mir-neg-r71-rc-k57-uninit-root",
      "xfn_n3r71_792",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r71_792"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{5}, int64_t{-64}, int64_t{0}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r71-frameless-key56-right-merge",
      "xfn_n3r71_793",
      int64_t{0},
      true,
      al_list(int64_t{0}, "xfn_n3r71_793"),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{76}),
      al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
      al_list(int64_t{7}, int64_t{77}),
      al_list(int64_t{0}, int64_t{76}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{35}, int64_t{0}, int64_t{3}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{1}, int64_t{7}, int64_t{0}),
      al_list(int64_t{7}, "rt_unwind_return")
    )
  );
}

/// Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
/// teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
// local
[[nodiscard]] AlVal xav_air_negative_tests_r73_low1_low2() {
  const auto callee = al_list(
    "xfn_n3r73_callee",
    int64_t{0},
    int64_t{80},
    true,
    al_list(
      al_list(int64_t{0}, "xfn_n3r73_callee"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    )
  );
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r73-a1-push-add-sub-reload",
      "xfn_n3r73_794",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_794"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-a2-push-pop-sub-reload",
      "xfn_n3r73_795",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_795"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-96}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-a3-spill-add-sub-reload",
      "xfn_n3r73_796",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_796"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-88}, int64_t{1}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-88}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-a4-push-add-sub-pop",
      "xfn_n3r73_797",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_797"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-a6-teardown-reframe-reload",
      "xfn_n3r73_798",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_798"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-n3-rmw-known-ptr-andm8",
      "xfn_n3r73_799",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_799"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{40}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{1}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-r1-rc-adr-across-gc-root",
      "xfn_n3r73_800",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_800"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-r1b-rc-adr-across-gc-launder",
      "xfn_n3r73_801",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_801"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{35}, int64_t{3}, int64_t{3}),
      al_list(int64_t{34}, int64_t{3}, int64_t{3}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-k1-rc-k57-uninit-pop-root",
      "xfn_n3r73_802",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_802"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{4}, int64_t{0}, int64_t{0}),
      al_list(int64_t{19}, int64_t{3}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r73-e1-join-adr-clob-launder", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_n3r73_803",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_n3r73_803"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{28}, int64_t{7}, int64_t{7}),
            al_list(int64_t{5}, "e", int64_t{76}),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
            al_list(int64_t{7}, int64_t{77}),
            al_list(int64_t{0}, int64_t{76}),
            al_list(int64_t{9}, "xfn_n3r73_callee"),
            al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
            al_list(int64_t{0}, int64_t{77}),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
            al_list(int64_t{35}, int64_t{1}, int64_t{3}),
            al_list(int64_t{34}, int64_t{1}, int64_t{3}),
            al_list(int64_t{4}, int64_t{7}, int64_t{8}),
            al_list(int64_t{4}, int64_t{6}, int64_t{16}),
            al_list(int64_t{1}, int64_t{3}, int64_t{1}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{0}, int64_t{9}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        callee
      )
    )),
    al_cons("air-mir-neg-r73-e1b-clob-reload-launder", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_n3r73_804",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_n3r73_804"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{9}, "xfn_n3r73_callee"),
            al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
            al_list(int64_t{35}, int64_t{1}, int64_t{3}),
            al_list(int64_t{34}, int64_t{1}, int64_t{3}),
            al_list(int64_t{4}, int64_t{7}, int64_t{8}),
            al_list(int64_t{4}, int64_t{6}, int64_t{16}),
            al_list(int64_t{1}, int64_t{3}, int64_t{1}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{0}, int64_t{9}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        callee
      )
    )),
    al_cons("air-mir-neg-r73-e1c-join-adr-clob-andm8", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_n3r73_805",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_n3r73_805"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{28}, int64_t{7}, int64_t{7}),
            al_list(int64_t{5}, "e", int64_t{76}),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
            al_list(int64_t{7}, int64_t{77}),
            al_list(int64_t{0}, int64_t{76}),
            al_list(int64_t{9}, "xfn_n3r73_callee"),
            al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
            al_list(int64_t{0}, int64_t{77}),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
            al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
            al_list(int64_t{4}, int64_t{7}, int64_t{8}),
            al_list(int64_t{4}, int64_t{6}, int64_t{16}),
            al_list(int64_t{1}, int64_t{3}, int64_t{1}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{0}, int64_t{9}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        callee
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r73-j4-join-vdeep-adr-fallthrough",
      "xfn_n3r73_806",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_806"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{512}),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{76}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-480}, int64_t{1}),
      al_list(int64_t{0}, int64_t{76}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-480}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-n6-partial32-over-fx-r12",
      "xfn_n3r73_807",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_807"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{136}, int64_t{5}, int64_t{-40}, int64_t{12}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-n7-unaligned-over-fx-r12",
      "xfn_n3r73_808",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r73_808"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-44}, int64_t{12}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-l1-rc-push-pop-sub-reload",
      "xfn_n3r73_809",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_809"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{18}, int64_t{1}),
      al_list(int64_t{19}, int64_t{2}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-88}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-l2-rc-spill-add-sub-reload",
      "xfn_n3r73_810",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_810"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-80}, int64_t{1}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-80}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r73-n10-rc-k57-uninit-launder",
      "xfn_n3r73_811",
      int64_t{4},
      true,
      al_list(int64_t{0}, "xfn_n3r73_811"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{3}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{18}, int64_t{14}),
      al_list(int64_t{18}, int64_t{15}),
      al_list(int64_t{12}, int64_t{4}, int64_t{48}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{115}, int64_t{5}, int64_t{-64}, int64_t{0}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-64}),
      al_list(int64_t{35}, int64_t{3}, int64_t{3}),
      al_list(int64_t{34}, int64_t{3}, int64_t{3}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{15}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{2}, int64_t{14}, int64_t{5}, int64_t{-24}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
/// 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
/// CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
// local
[[nodiscard]] AlVal xav_air_negative_tests_r75_low2() {
  const auto callee = al_list(
    "xfn_n3r75_callee",
    int64_t{0},
    int64_t{80},
    true,
    al_list(
      al_list(int64_t{0}, "xfn_n3r75_callee"),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{21})
    )
  );
  return al_list(
    xav_amir_neg(
      "air-mir-neg-r75-k17-xpc-ptr-roundtrip",
      "xfn_n3r75_812",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_812"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{17}, "xpc_r75", int64_t{0}),
      al_list(int64_t{16}, int64_t{1}, "xpc_r75"),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k70-tcb-store-ptr-reload",
      "xfn_n3r75_813",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_813"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{70}, int64_t{11}, int64_t{0}),
      al_list(int64_t{3}, int64_t{11}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k71-gs328-ptr-roundtrip",
      "xfn_n3r75_814",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_814"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{71}, int64_t{328}, int64_t{0}),
      al_list(int64_t{70}, int64_t{1}, int64_t{328}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k72-xadd-ptr-into-slot",
      "xfn_n3r75_815",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_815"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{2}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k73-xchg-ptr-into-slot",
      "xfn_n3r75_816",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_816"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{4}, int64_t{2}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{2}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-40}, int64_t{0}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k79-movq-ptr-roundtrip",
      "xfn_n3r75_817",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_817"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{79}, int64_t{0}, int64_t{0}),
      al_list(int64_t{80}, int64_t{1}, int64_t{0}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si",
      "xfn_n3r75_818",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_818"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{92}, int64_t{0}, int64_t{0}),
      al_list(int64_t{93}, int64_t{1}, int64_t{0}),
      al_list(int64_t{13}, int64_t{1}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-b56j-join-cons-andm8",
      "xfn_n3r75_819",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_819"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{28}, int64_t{7}, int64_t{7}),
      al_list(int64_t{5}, "e", int64_t{76}),
      al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{8}),
      al_list(int64_t{0}, int64_t{76}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    al_cons("air-mir-neg-r75-b56d-usercall-revive-cons-andm8", al_list(
      al_sym("xa-air-mir-dump"),
      "neg",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_n3r75_820",
          int64_t{2},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_n3r75_820"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{20}, int64_t{7}),
            al_list(int64_t{12}, int64_t{4}, int64_t{64}),
            al_list(int64_t{9}, "xfn_n3r75_callee"),
            al_list(int64_t{4}, int64_t{1}, int64_t{8}),
            al_list(int64_t{4}, int64_t{7}, int64_t{8}),
            al_list(int64_t{4}, int64_t{6}, int64_t{16}),
            al_list(int64_t{4}, int64_t{2}, int64_t{24}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{1}, int64_t{1}, int64_t{0}),
            al_list(int64_t{31}, int64_t{1}, int64_t{-8}),
            al_list(int64_t{1}, int64_t{3}, int64_t{1}),
            al_list(int64_t{9}, "rt_b_cons"),
            al_list(int64_t{0}, int64_t{9}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ),
        callee
      )
    )),
    xav_amir_neg(
      "air-mir-neg-r75-p2-rmw-nonrc-uninit",
      "xfn_n3r75_821",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_821"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{135}, int64_t{2}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{2}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{73}, int64_t{5}, int64_t{-88}, int64_t{0}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-p2b-xadd-nonrc-uninit",
      "xfn_n3r75_822",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_822"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{135}, int64_t{2}, int64_t{5}, int64_t{-48}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{2}),
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{4}, int64_t{0}, int64_t{8}),
      al_list(int64_t{72}, int64_t{5}, int64_t{-88}, int64_t{0}),
      al_list(int64_t{1}, int64_t{1}, int64_t{0}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-t3-a6-pop-after-reframe",
      "xfn_n3r75_823",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_823"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-88}, int64_t{1}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{19}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-f1-movrr-adr-empty-fpm",
      "xfn_n3r75_824",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_824"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{1}, int64_t{2}, int64_t{1}),
      al_list(int64_t{1}, int64_t{1}, int64_t{2}),
      al_list(int64_t{35}, int64_t{1}, int64_t{3}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{1}, int64_t{3}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-p3-bsr-retaddr-root",
      "xfn_n3r75_825",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_825"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{189}, int64_t{2}, int64_t{1}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-p3b-bsf-retaddr-root",
      "xfn_n3r75_826",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_826"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{78}, int64_t{2}, int64_t{1}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-r75-p3c-popcnt-retaddr-root",
      "xfn_n3r75_827",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_n3r75_827"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
      al_list(int64_t{139}, int64_t{2}, int64_t{1}),
      al_list(int64_t{13}, int64_t{2}, int64_t{7}),
      al_list(int64_t{5}, "ne", int64_t{9}),
      al_list(int64_t{1}, int64_t{3}, int64_t{2}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{0}, int64_t{9}),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )
  );
}

/// Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
/// by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
[[nodiscard]] std::vector<AlVal> xav_air_mir_pos_nilm() {
  return std::vector<AlVal>{
    al_cons("air-mir-pos-nilm-loop7-spill-sar-string-ref", al_list(
      al_sym("xa-air-mir-dump"),
      "pos",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_nilm_pos_1",
          int64_t{1},
          int64_t{96},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_nilm_pos_1"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{18}, int64_t{3}),
            al_list(int64_t{12}, int64_t{4}, int64_t{16}),
            al_list(int64_t{1}, int64_t{3}, int64_t{2}),
            al_list(int64_t{36}, int64_t{7}, int64_t{3}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-32}, int64_t{7}),
            al_list(int64_t{4}, int64_t{11}, int64_t{7}),
            al_list(int64_t{28}, int64_t{11}, int64_t{11}),
            al_list(int64_t{5}, "s", int64_t{75}),
            al_list(int64_t{0}, int64_t{76}),
            al_list(int64_t{15}, int64_t{7}, "xstr_1"),
            al_list(int64_t{11}, int64_t{7}, int64_t{2}),
            al_list(int64_t{1}, int64_t{1}, int64_t{11}),
            al_list(int64_t{34}, int64_t{1}, int64_t{2}),
            al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-24}),
            al_list(int64_t{67}, int64_t{0}),
            al_list(int64_t{34}, int64_t{0}, int64_t{3}),
            al_list(int64_t{31}, int64_t{0}, int64_t{120}),
            al_list(int64_t{1}, int64_t{6}, int64_t{0}),
            al_list(int64_t{9}, "rt_b_string_ref"),
            al_list(int64_t{1}, int64_t{7}, int64_t{3}),
            al_list(int64_t{1}, int64_t{6}, int64_t{0}),
            al_list(int64_t{9}, "rt_str_append2"),
            al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-32}),
            al_list(int64_t{12}, int64_t{1}, int64_t{1}),
            al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{1}),
            al_list(int64_t{1}, int64_t{3}, int64_t{0}),
            al_list(int64_t{1}, int64_t{11}, int64_t{1}),
            al_list(int64_t{28}, int64_t{1}, int64_t{1}),
            al_list(int64_t{5}, "ns", int64_t{76}),
            al_list(int64_t{0}, int64_t{75}),
            al_list(int64_t{1}, int64_t{0}, int64_t{3}),
            al_list(int64_t{150}, int64_t{224}, int64_t{0}),
            al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        )
      )
    )),
    al_cons("air-mir-pos-nilm-loop7-reg-lea-sar-string-ref", al_list(
      al_sym("xa-air-mir-dump"),
      "pos",
      nullptr,
      nullptr,
      al_list(
        al_list(
          "xfn_nilm_pos_2",
          int64_t{0},
          int64_t{0},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_nilm_pos_2"),
            al_list(int64_t{1}, int64_t{0}, int64_t{2}),
            al_list(int64_t{36}, int64_t{7}, int64_t{3}),
            al_list(int64_t{4}, int64_t{6}, int64_t{7}),
            al_list(int64_t{7}, int64_t{75}),
            al_list(int64_t{0}, int64_t{76}),
            al_list(int64_t{14}, int64_t{2}, int64_t{6}, int64_t{-1}),
            al_list(int64_t{1}, int64_t{1}, int64_t{6}),
            al_list(int64_t{34}, int64_t{1}, int64_t{2}),
            al_list(int64_t{1}, int64_t{11}, int64_t{7}),
            al_list(int64_t{67}, int64_t{11}),
            al_list(int64_t{1}, int64_t{1}, int64_t{11}),
            al_list(int64_t{34}, int64_t{1}, int64_t{3}),
            al_list(int64_t{31}, int64_t{1}, int64_t{120}),
            al_list(int64_t{1}, int64_t{0}, int64_t{1}),
            al_list(int64_t{1}, int64_t{6}, int64_t{2}),
            al_list(int64_t{0}, int64_t{75}),
            al_list(int64_t{28}, int64_t{6}, int64_t{6}),
            al_list(int64_t{5}, "ns", int64_t{76}),
            al_list(int64_t{15}, int64_t{7}, "xstr_1"),
            al_list(int64_t{11}, int64_t{7}, int64_t{2}),
            al_list(int64_t{1}, int64_t{6}, int64_t{0}),
            al_list(int64_t{9}, "rt_b_string_ref"),
            al_list(int64_t{21})
          )
        )
      )
    )),
  };
}

/// Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads.
[[nodiscard]] std::vector<AlVal> xav_air_neg_nilm_cases() {
  return std::vector<AlVal>{
    xav_amir_neg(
      "air-mir-neg-nilm-merge-param-and-7",
      "xfn_nilm_neg_1",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_nilm_neg_1"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{28}, int64_t{6}, int64_t{6}),
      al_list(int64_t{5}, "e", int64_t{77}),
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{0}, int64_t{77}),
      al_list(int64_t{14}, int64_t{1}, int64_t{7}, int64_t{-1}),
      al_list(int64_t{34}, int64_t{1}, int64_t{3}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-nilm-slot-merge-param-and-7",
      "xfn_nilm_neg_2",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_nilm_neg_2"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{7}),
      al_list(int64_t{28}, int64_t{6}, int64_t{6}),
      al_list(int64_t{5}, "e", int64_t{78}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-32}, int64_t{7}),
      al_list(int64_t{0}, int64_t{78}),
      al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-32}),
      al_list(int64_t{12}, int64_t{0}, int64_t{1}),
      al_list(int64_t{34}, int64_t{0}, int64_t{3}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
    xav_amir_neg(
      "air-mir-neg-nilm-const7-hdr-launder",
      "xfn_nilm_neg_3",
      int64_t{2},
      true,
      al_list(int64_t{0}, "xfn_nilm_neg_3"),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{2}, int64_t{1}, int64_t{0}, int64_t{-1}),
      al_list(int64_t{35}, int64_t{1}, int64_t{8}),
      al_list(int64_t{12}, int64_t{1}, int64_t{8}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ),
  };
}

/// Expected rejection reasons for `xav-air-neg-nilm-cases`.
[[nodiscard]] XaiStrPairList xav_air_neg_nilm_expected() {
  return al_list(
    al_cons("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
    al_cons("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons")
  );
}

