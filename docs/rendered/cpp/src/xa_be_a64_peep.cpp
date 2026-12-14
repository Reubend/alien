// [Alien pure view (cpp) | 239 fns, 0 structs | 0 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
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
template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);
    return acc;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);
    throw std::runtime_error("Expected map");
  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error("Expected map"); }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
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

[[nodiscard]] AlVal xa_be_a64_nhr_st_find(auto funcs, auto nm);
[[nodiscard]] AlVal xa_be_a64_scalar_peep_adv_selftest();
[[nodiscard]] AlVal xa_be_a64_own_step(auto in, auto oin, auto out);
[[nodiscard]] AlVal xa_be_a64_own_match(auto xv, auto j, auto n, auto iv, auto p, auto ni, auto acc);
[[nodiscard]] AlVal xa_be_a64_own_used(auto m, auto j, auto n, auto acc);
[[nodiscard]] AlVal xa_be_a64_own_runs(auto m, auto j, auto n, auto xv, auto iv, auto ov, auto pa, auto used, auto acc);
[[nodiscard]] AlVal xa_be_a64_own_new_run(auto xv, auto j0, auto j, auto e, auto iv, auto ov, auto dv, auto i, auto one, auto acc, auto long_p);
[[nodiscard]] AlVal xa_be_a64_own_all_lbls_p(auto iv, auto dv, auto i);
[[nodiscard]] AlVal xa_be_a64_own_br_owner(auto iv, auto ov, auto dv, auto po);
[[nodiscard]] AlVal xa_be_a64_own_last_br_blk(auto iv, auto ov, auto dv, auto e, auto blk);
[[nodiscard]] AlVal xa_be_a64_own_uniq_br(auto iv, auto ov, auto dv, auto i, auto n, auto best);
[[nodiscard]] AlVal xa_be_a64_ev_scratch_only_p(auto rs);
[[nodiscard]] AlVal xa_be_a64_own_op_count(auto xv, auto j, auto e, auto op, auto k);
[[nodiscard]] AlVal xa_be_a64_own_unused(auto i, auto lo, auto used, auto acc);
[[nodiscard]] AlVal xa_be_a64_own_source(auto ins, auto iv, auto dv, auto nth);
[[nodiscard]] AlVal xa_be_a64_own_same_tail(auto ins, auto iv, auto dv, auto e);
[[nodiscard]] AlVal xa_be_a64_own_same_imm(auto ins, auto iv, auto dv, auto e);
[[nodiscard]] AlVal xa_be_a64_own_nth_op(auto op, auto iv, auto dv, auto i, auto k);
[[nodiscard]] AlVal xa_be_a64_own_last_op(auto op, auto iv, auto dv, auto e);
[[nodiscard]] AlVal xa_be_a64_own_last_writes(auto r, auto iv, auto dv, auto e);
[[nodiscard]] AlVal xa_be_a64_own_run_end(auto m, auto j, auto n);
[[nodiscard]] AlVal xa_be_a64_own_next_fwd(auto m, auto j, auto n, auto pa, auto ni);
[[nodiscard]] AlVal xa_be_a64_own_uniq(auto ov, auto dv, auto i, auto o);
[[nodiscard]] AlVal xa_be_a64_ev_find(auto ins, auto ev, auto lo, auto hi);
[[nodiscard]] AlVal xa_be_a64_ev_exit_in_p(auto v, auto i, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_push_at(auto v, auto i, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_first_owned(auto evo, auto i, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_sw_loop(auto v, auto os, auto ev, auto evo, auto j, auto pp, auto c, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_same_op(auto ins, auto ev, auto evo, auto lo, auto hi);
[[nodiscard]] AlVal xa_be_a64_ev_hot_key(auto o, auto pos);
[[nodiscard]] AlVal xa_be_a64_ev_pos_of(auto pos, auto bid);
[[nodiscard]] AlVal xa_be_a64_ev_br_p(auto ins);
[[nodiscard]] AlVal xa_be_a64_ev_prev_blk_call(auto ov, auto j, auto o, auto afn, auto m, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_a64_ev_prev_blk_call_k(auto ov, auto rs, auto afn, auto m, auto fn_lbl_map, auto k);
[[nodiscard]] AlVal xa_be_a64_ev_reown_range(auto ov, auto lo, auto hi, auto nw);
[[nodiscard]] AlVal xa_be_a64_ev_reown_stubs(auto v, auto ov, auto lo, auto hi, auto nw, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_reown_stub_lbl(auto v, auto ov, auto tg, auto cnw, auto i, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_run_start(auto ov, auto j, auto o);
[[nodiscard]] AlVal xa_be_a64_ev_next_call(auto afn, auto bid, auto i, auto m, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_a64_ev_prev_call(auto afn, auto bid, auto i, auto m, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_a64_ev_reown(auto ov, auto j, auto o, auto nw);
[[nodiscard]] AlVal xa_be_a64_ev_dup_p(auto o);
[[nodiscard]] AlVal xa_be_a64_ev_sw_push(auto iv);
[[nodiscard]] AlVal xa_be_a64_ev_after_runs(auto runs, auto pp, auto dflt);
[[nodiscard]] AlVal xa_be_a64_ev_runs_after(auto runs, auto pp, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_pos_runs(auto iv, auto ov, auto j, auto n, auto cur, auto s, auto m);
[[nodiscard]] AlVal xa_be_a64_ev_run_close(auto m, auto k, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_main_run(auto iv, auto ov, auto runs);
[[nodiscard]] AlVal xa_be_a64_ev_call_run(auto iv, auto runs);
[[nodiscard]] AlVal xa_be_a64_ev_best_run(auto iv, auto ov, auto runs, auto b, auto bs);
[[nodiscard]] AlVal xa_be_a64_ev_run_score(auto iv, auto ov, auto r);
[[nodiscard]] AlVal xa_be_a64_ev_prev_owned(auto iv, auto ov, auto j);
[[nodiscard]] AlVal xa_be_a64_ev_next_owned(auto iv, auto ov, auto j, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_dup_apply(auto iv, auto ov, auto j, auto n, auto rs, auto mains, auto kd, auto acc, auto pp);
[[nodiscard]] AlVal xa_be_a64_ev_copy_like_p(auto iv, auto s, auto e, auto m);
[[nodiscard]] AlVal xa_be_a64_ev_ops_of(auto iv, auto s, auto e, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_ops_prefix_p(auto a, auto b);
[[nodiscard]] AlVal xa_be_a64_ev_br_in_p(auto iv, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_owner_at(auto ov, auto o, auto j, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_cold_set(auto ov, auto j, auto n, auto m);
[[nodiscard]] AlVal xa_be_a64_ev_br_tgt(auto ins);
[[nodiscard]] AlVal xa_be_a64_ev_hot_br_map(auto v, auto ov, auto j, auto n, auto m);
[[nodiscard]] AlVal xa_be_a64_ev_fix_cold_owners(auto v, auto ov, auto j, auto n, auto cset, auto bmap, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_prefix_twins(auto v, auto mv, auto j, auto pp, auto re, auto n, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_twins_loop(auto v, auto mv, auto j, auto pp, auto re, auto n, auto c, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_twin_at(auto v, auto mv, auto ins, auto c, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_twin_p(auto a, auto b);
[[nodiscard]] AlVal xa_be_a64_ev_twin_ops_p(auto a, auto b, auto eq_p);
[[nodiscard]] AlVal xa_be_a64_ev_drop(auto xs, auto k);
[[nodiscard]] AlVal xa_be_a64_ev_nils(auto k, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_reps(auto k, auto x, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_hot_keys(auto iv, auto ov, auto j, auto n, auto m);
[[nodiscard]] AlVal xa_be_a64_ev_prefix_dups(auto iv, auto ov, auto tv, auto j, auto e, auto ks, auto bks, auto kd, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_region_end(auto iv, auto mv, auto j, auto n);
[[nodiscard]] AlVal xa_be_a64_ev_same_run(auto dv, auto j, auto n, auto o);
[[nodiscard]] AlVal xa_be_a64_ev_push_range(auto v, auto s, auto e, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_pro_before_p(auto iv, auto ov, auto j);
[[nodiscard]] AlVal xa_be_a64_ev_run_of_idx(auto runs, auto j);
[[nodiscard]] AlVal xa_be_a64_ev_run_first(auto iv, auto s);
[[nodiscard]] AlVal xa_be_a64_ev_air_ins(auto air_fn, auto bid, auto idx);
[[nodiscard]] AlVal xa_be_a64_ev_call_match_p(auto ins, auto m, auto cold_p, auto fn_lbl_map);
[[nodiscard]] AlVal xa_be_a64_ev_empties(auto bid, auto i, auto k, auto pos, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_close(auto afn, auto cb, auto ni, auto pos, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_seq_rest(auto afn, auto b, auto n, auto seen, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_lbls_only_p(auto v, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_spill_def(auto v, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_last_store(auto v, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_last_nonaddr(auto v, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_owner_reg(auto afn, auto bind, auto o);
[[nodiscard]] AlVal xa_be_a64_ev_prev_run(auto hs, auto bid, auto s, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_next_run(auto hs, auto bid, auto s);
[[nodiscard]] AlVal xa_be_a64_ev_writes_p(auto ins, auto loc);
[[nodiscard]] AlVal xa_be_a64_ev_dst_regs(auto ins);
[[nodiscard]] AlVal xa_be_a64_ev_gprs_below_29(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_anchor_reg(auto ins, auto rloc);
[[nodiscard]] AlVal xa_be_a64_ev_dst_reg(auto ins);
[[nodiscard]] AlVal xa_be_a64_ev_defs_loop(auto hr, auto hs, auto v, auto afn, auto bound, auto acc, auto bind, auto claimed, auto pass);
[[nodiscard]] AlVal xa_be_a64_ev_dup_texts(auto ds, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_hot_call(auto bound, auto bid, auto idx);
[[nodiscard]] AlVal xa_be_a64_ev_mv_defs(auto h, auto v, auto dsts, auto hc, auto bind, auto i, auto g, auto f, auto acc, auto claimed);
[[nodiscard]] AlVal xa_be_a64_ev_param_defs_loop(auto ps, auto bind, auto acc);
[[nodiscard]] AlVal xa_be_a64_ev_fused_next_p(auto afn, auto hs, auto bind, auto o, auto rloc, auto v, auto h);
[[nodiscard]] AlVal xa_be_a64_ev_has_call_p(auto v, auto s, auto e);
[[nodiscard]] AlVal xa_be_a64_ev_fused_prev(auto afn, auto hs, auto bind, auto o, auto v);
[[nodiscard]] AlVal xa_be_a64_ev_run_at(auto hs, auto bid, auto idx);
[[nodiscard]] AlVal xa_be_a64_ev_copy_src(auto ins);
[[nodiscard]] AlVal xa_be_a64_ev_term_p(auto afn, auto bid, auto idx);
[[nodiscard]] AlVal xa_be_a64_csp_bind_ev(auto ir_list, auto bind, auto xcmdata);

/// Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
/// (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
[[nodiscard]] AlVal xa_be_a64_fmov_imm8(auto bits) {
  const auto cs = xa_be_a64_u64_chunks(bits);
  const auto w3 = al_nth(int64_t{3}, cs);
  if (!((al_nth(int64_t{0}, cs) == int64_t{0}) &&
    (al_nth(int64_t{1}, cs) == int64_t{0}) &&
    (al_nth(int64_t{2}, cs) == int64_t{0}))) {
    return int64_t{-1};
  } else {
    const auto b = (al_shr(w3, int64_t{13}) & int64_t{1});
    const auto mid = (al_shr(w3, int64_t{6}) & int64_t{255});
    const auto nb = (al_shr(w3, int64_t{14}) & int64_t{1});
    if ((mid == ((b == int64_t{1}) ? int64_t{255} : int64_t{0})) &&
      (nb == al_fx_sub(int64_t{1}, b))) {
      return (al_shl(al_shr(w3, int64_t{15}), int64_t{7}) | (al_shl(b, int64_t{6}) | (al_shl((al_shr(w3, int64_t{4}) & int64_t{3}), int64_t{4}) | (w3 & int64_t{15}))));
    } else {
      return int64_t{-1};
    }
  }
}

/// Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal).
[[nodiscard]] AlVal xa_be_a64_imm_f_bits(auto a1) {
  const auto spbits = xa_be_a64_float_special_bits(a1);
  if (!al_is_null(spbits)) {
    return spbits;
  } else if (al_truthy(xa_air_hex_imm_p(a1))) {
    return xa_be_a64_parse_hex_i64(a1);
  } else {
    return xa_be_a64_f64_to_bits(al_f64(a1));
  }
}

/// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`.
// local
[[nodiscard]] AlVal xa_be_a64_find_f64_pool_lbl(auto xs, auto bits, auto lim) {
  if (al_is_null(xs) || (lim <= int64_t{0})) {
    return nullptr;
  } else {
    const auto d0 = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_is_pair(d0) &&
      al_eq(al_head(d0), int64_t{46}) &&
      al_equal(al_head(al_tail(d0)), bits) &&
      al_is_pair(r1) &&
      al_is_pair(al_head(r1)) &&
      al_eq(al_head(al_head(r1)), int64_t{0}) &&
      al_is_str(al_head(al_tail(al_head(r1)))) &&
      al_truthy([&]() -> AlVal {
        const auto p = al_string_find(al_head(al_tail(al_head(r1))), "xba_dfk_", int64_t{0});
        return (al_is_int(p) && (p >= int64_t{0}));
      }()) &&
      al_is_pair(al_tail(r1)) &&
      al_equal(al_head(al_tail(r1)), sexp(int64_t{50}))) {
      return al_head(al_tail(al_head(r1)));
    } else {
      return xa_be_a64_find_f64_pool_lbl(r1, bits, al_fx_sub(lim, int64_t{1}));
    }
  }
}

/// Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
/// data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
[[nodiscard]] AlVal xa_be_a64_emit_f64_bits_fpr(auto bits, auto freg, auto tmp, auto st) {
  const auto imm8 = xa_be_a64_fmov_imm8(bits);
  if (al_equal(bits, int64_t{0})) {
    return xa_be_a64_emit(al_list(al_sym("v-movi0"), freg), st);
  } else if (imm8 >= int64_t{0}) {
    return xa_be_a64_emit(al_list(al_sym("fmov-di"), freg, imm8), st);
  } else if (xa_list_len(xa_be_a64_emit_imm64_onto(tmp, bits, nullptr)) >= int64_t{3}) {
    const auto hit = xa_be_a64_find_f64_pool_lbl(xa_cmod_xcmdata(al_nth(int64_t{2}, st)), bits, int64_t{512});
    if (!al_is_null(hit)) {
      [[maybe_unused]] const auto _x_th_1 = st;
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), tmp, hit), _x_th_1);
      return xa_be_a64_emit_load_off(al_sym("d"), freg, tmp, int64_t{0}, int64_t{17}, _x_th_2);
    } else {
      const auto lp = xa_be_a64_new_data_lbl("xba_dfk_", st);
      const auto lbl = al_head(lp);
      const auto st1 = al_tail(lp);
      const auto cm1 = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_nth(int64_t{2}, st1);
        [[maybe_unused]] const auto _x_th_2 = xa_cmod_emit_data(al_list(int64_t{50}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_cmod_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
        return xa_cmod_emit_data(al_list(int64_t{46}, bits), _x_th_3);
      }();
      [[maybe_unused]] const auto _x_th_1 = al_list(al_nth(int64_t{0}, st1), al_nth(int64_t{1}, st1), cm1);
      [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit(al_list(al_sym("adr-lbl"), tmp, lbl), _x_th_1);
      return xa_be_a64_emit_load_off(al_sym("d"), freg, tmp, int64_t{0}, int64_t{17}, _x_th_2);
    }
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_emit_imm64(tmp, bits, _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("fmov-dx"), freg, tmp), _x_th_2);
  }
}

/// Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
/// keeps the GPR staging through `tmp` + `fmov`.
[[nodiscard]] AlVal xa_be_a64_load_const_fpr(auto op, auto freg, auto tmp, auto data_map, auto st) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-f"))) {
    return xa_be_a64_emit_f64_bits_fpr(xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op)), freg, tmp, st);
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_a64_load_const_reg(op, tmp, nullptr, data_map, _x_th_1);
    return xa_be_a64_emit(al_list(al_sym("fmov-dx"), freg, tmp), _x_th_2);
  }
}

/// True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
/// FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
[[nodiscard]] AlVal xa_be_a64_f64_imm_to_fpr_p(auto xloc, auto op) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  return ((xa_be_a64_op_fpr_id(xloc) >= int64_t{0}) &&
    ((al_eq(tag, al_sym("imm-i")) && al_is_int(a1) && (!al_is_f64(a1))) ||
      al_eq(tag, al_sym("imm-f"))));
}

/// Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed).
[[nodiscard]] AlVal xa_be_a64_emit_f64_imm_to_fpr(auto xloc, auto op, auto st) {
  const auto a1 = xa_air_v_op_arg1(op);
  const auto bits = al_if(al_eq(xa_air_v_op_tag(op), al_sym("imm-f")), [&]() { return xa_be_a64_imm_f_bits(a1); }, [&]() { return a1; });
  return xa_be_a64_emit_f64_bits_fpr(bits, xa_be_a64_op_fpr_id(xloc), int64_t{16}, st);
}

/// Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
/// variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
[[nodiscard]] AlVal xa_be_a64_rt_nhr_p(auto callee) {
  return al_and(
    al_is_str(callee),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_rt_nogc_p(callee),
        [&]() -> AlVal {
          return ((!(al_string_eq_at(callee, int64_t{0}, "rt_arena_"))) &&
            (!al_truthy(xa_be_a64_rt_variadic_p(callee))) &&
            (!(al_equal(callee, "rt_rem_slot"))) &&
            (!(al_equal(callee, "rt_b_recv_stash_put"))) &&
            (!(al_equal(callee, "rt_ffi_memset"))) &&
            (!(al_equal(callee, "rt_fatal_str"))) &&
            (!(al_equal(callee, "rt_w1d_in_nursery"))) &&
            (!(al_equal(callee, "rt_w1d_vec_writable"))) &&
            (!(al_equal(callee, "rt_w1d_hash_seed"))) &&
            (!(al_equal(callee, "rt_w1d_strbuf_writable"))) &&
            (!(al_equal(callee, "rt_b_fx_add"))) &&
            (!(al_equal(callee, "rt_b_fx_sub"))) &&
            (!(al_equal(callee, "rt_b_fx_mul"))) &&
            (!(al_equal(callee, "rt_b_fx_div"))) &&
            (!(al_equal(callee, "rt_b_fx_mod"))));
        }
      );
    }
  );
}

/// True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
/// frame/heap/limit register access, thread-context slots and any `l.arena*` op).
[[nodiscard]] AlVal xa_be_a64_nhr_l_op_ok_p(auto op) {
  return (!(al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "l.gc.poll") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.fp.get") ||
    al_equal(op, "l.hp.get") ||
    al_equal(op, "l.hp.set") ||
    al_equal(op, "l.hl.get") ||
    al_equal(op, "l.hl.set") ||
    al_equal(op, "l.tc.load") ||
    al_equal(op, "l.tc.store") ||
    al_string_eq_at(op, int64_t{0}, "l.arena")));
}

/// Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable.
[[nodiscard]] AlVal xa_be_a64_nhr_call_deps(auto op, auto args, auto attrs, auto deps) {
  const auto callee = xa_air_v_callee_name(args);
  if (al_is_null(callee) ||
    (al_is_pair(attrs) && al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))) {
    return nullptr;
  } else if (al_truthy(xa_air_v_call_op_p(op))) {
    return al_cons(callee, al_if(al_eq(deps, true), [&]() { return nullptr; }, [&]() { return deps; }));
  } else if (al_truthy(xa_be_a64_rt_nhr_p(callee))) {
    return deps;
  } else {
    return nullptr;
  }
}

/// Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan).
[[nodiscard]] AlVal xa_be_a64_nhr_inst_deps(auto insts, auto i, auto n, auto deps) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "call.rt")) {
        return xa_be_a64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps);
      } else if (al_equal(op, "h.const") || al_equal(op, "h.refine")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "v.")) {
        return deps;
      } else if (al_string_eq_at(op, int64_t{0}, "l.") && al_truthy(xa_be_a64_nhr_l_op_ok_p(op))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_nhr_inst_deps(insts, al_fx_add(i, int64_t{1}), n, d1);
  }
}

/// Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges).
[[nodiscard]] AlVal xa_be_a64_nhr_blk_deps(auto blocks, auto i, auto n, auto deps) {
  if (al_is_null(deps) || (i >= n)) {
    return deps;
  } else {
    const auto blk = xa_air_v_blk_at(blocks, i);
    const auto tm = xa_air_blk_term(blk);
    const auto op = al_str(xa_air_term_op(tm));
    const auto args = xa_air_term_args(tm);
    const auto d1 = [&]() -> AlVal {
      if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
        return nullptr;
      } else if (al_truthy(xa_air_v_call_op_p(op)) || al_equal(op, "tailcall.rt")) {
        return xa_be_a64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps);
      } else if (al_equal(op, "ret") ||
        al_equal(op, "jump") ||
        al_equal(op, "br") ||
        al_equal(op, "switch") ||
        al_equal(op, "unreachable")) {
        return deps;
      } else if (al_equal(op, "trap") &&
        al_is_pair(args) &&
        (!(al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "user")))) {
        return deps;
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_nhr_blk_deps(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      xa_be_a64_nhr_inst_deps(
        xa_air_blk_insts(blk),
        int64_t{0},
        xa_air_v_ninsts(xa_air_blk_insts(blk)),
        d1
      )
    );
  }
}

/// Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR).
[[nodiscard]] AlVal xa_be_a64_nhr_fn_deps(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_be_a64_nhr_blk_deps(blocks, int64_t{0}, xa_air_v_nblks(blocks), true);
}

/// Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning.
[[nodiscard]] AlVal xa_be_a64_nhr_init(auto funcs, auto candidates, auto edges) {
  if (al_is_null(funcs)) {
    return al_cons(candidates, edges);
  } else {
    const auto fn = al_head(funcs);
    const auto nm = xa_air_fn_name(fn);
    const auto deps = xa_be_a64_nhr_fn_deps(fn);
    return xa_be_a64_nhr_init(
      al_tail(funcs),
      al_if(al_truthy(deps), [&]() { return al_put(candidates, nm, true); }, [&]() { return candidates; }),
      al_if(al_is_pair(deps), [&]() { return al_cons(al_cons(nm, deps), edges); }, [&]() { return edges; })
    );
  }
}

/// Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
/// name map or nil when no function qualifies.
[[nodiscard]] AlVal xa_be_a64_compute_nhr_fns(auto funcs) {
  const auto init = xa_be_a64_nhr_init(funcs, AlMap{}, nullptr);
  const auto m = xa_be_a64_sv_fixpoint(al_tail(init), al_head(init));
  if (al_len(m) == int64_t{0}) {
    return nullptr;
  } else {
    return m;
  }
}

/// True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close).
[[nodiscard]] AlVal xa_be_a64_nhr_all_self_p(auto deps, auto self_nm) {
  if (al_is_null(deps)) {
    return true;
  } else if (al_equal(al_head(deps), self_nm)) {
    return xa_be_a64_nhr_all_self_p(al_tail(deps), self_nm);
  } else {
    return nullptr;
  }
}

/// Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions.
[[nodiscard]] AlVal xa_be_a64_fn_local_nhr_p(auto air_fn) {
  const auto deps = xa_be_a64_nhr_fn_deps(air_fn);
  if (al_is_null(deps)) {
    return nullptr;
  } else if (al_eq(deps, true)) {
    return true;
  } else {
    return xa_be_a64_nhr_all_self_p(deps, xa_air_fn_name(air_fn));
  }
}

/// Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
/// `'local` the singleton self map when the function passes the local check.
[[nodiscard]] AlVal xa_be_a64_nhr_resolve(auto nhr, auto air_fn, auto cmod, auto fast_ra_p) {
  if (al_is_null(nhr) || al_truthy(fast_ra_p) || al_truthy(xa_cmod_sandbox_p(cmod))) {
    return nullptr;
  } else if (al_eq(nhr, al_sym("local"))) {
    if (al_truthy(xa_be_a64_fn_local_nhr_p(air_fn))) {
      return al_put(AlMap{}, xa_air_fn_name(air_fn), true);
    } else {
      return nullptr;
    }
  } else {
    return nhr;
  }
}

/// Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint).
[[nodiscard]] AlVal xa_be_a64_user_nhr_fns(auto funcs, auto cmod) {
  if (al_truthy(xa_cmod_sandbox_p(cmod))) {
    return nullptr;
  } else {
    return xa_be_a64_compute_nhr_fns(funcs);
  }
}

/// Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil).
[[nodiscard]] AlVal xa_be_a64_par_tasks_add_nhr(auto tasks, auto i, auto n, auto nhr) {
  if (al_is_null(nhr) || (i >= n)) {
    return tasks;
  } else {
    return xa_be_a64_par_tasks_add_nhr(
      al_put(tasks, i, xa_append_fast(al_vec_ref(tasks, i), al_list(nhr))),
      al_fx_add(i, int64_t{1}),
      n,
      nhr
    );
  }
}

/// Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
/// callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
[[nodiscard]] AlVal xa_be_a64_nhr_demote_call(auto mi, auto ins, auto op, auto c0, auto nhr_m) {
  if (al_is_null(nhr_m) ||
    (!(c0 == int64_t{99})) ||
    ((xa_air_ra_minst_flags(mi) & int64_t{1}) == int64_t{0}) ||
    (!(al_equal(op, "call") || al_equal(op, "call.u")))) {
    return mi;
  } else {
    const auto attrs = xa_air_inst_attrs(ins);
    const auto callee = xa_air_v_callee_name(xa_air_inst_args(ins));
    if ((!al_is_null(callee)) &&
      al_has(nhr_m, callee) &&
      (!(al_is_pair(attrs) && al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))))) {
      return al_put(mi, int64_t{4}, al_fx_sub(xa_air_ra_minst_flags(mi), int64_t{1}));
    } else {
      return mi;
    }
  }
}

/// True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it.
[[nodiscard]] AlVal xa_be_a64_peep_cset_neutral_p(auto ins, auto r) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    return (!(al_equal(al_nth(int64_t{1}, ins), r)));
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r"))) {
    return ((!(al_equal(al_nth(int64_t{1}, ins), r))) && (!(al_equal(al_nth(int64_t{2}, ins), r))));
  } else {
    return nullptr;
  }
}

/// Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`.
[[nodiscard]] AlVal xa_be_a64_peep_cset_sink_scan(auto xs, auto r, auto fuel, auto mids_rev) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    return (al_eq(al_head(ins), al_sym("cmp-i")) &&
      al_equal(al_nth(int64_t{1}, ins), r) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}));
  }())) {
    if (al_is_null(mids_rev)) {
      return nullptr;
    } else {
      return al_cons(mids_rev, xs);
    }
  } else if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_peep_cset_neutral_p(al_head(xs), r))) {
    return xa_be_a64_peep_cset_sink_scan(
      al_tail(xs),
      r,
      al_fx_sub(fuel, int64_t{1}),
      al_cons(al_head(xs), mids_rev)
    );
  } else {
    return nullptr;
  }
}

/// Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test.
[[nodiscard]] AlVal xa_be_a64_peep_pre_loop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("cset")) && al_is_pair(al_tail(xs))) {
      const auto m = xa_be_a64_peep_cset_sink_scan(al_tail(xs), al_nth(int64_t{1}, ins), int64_t{4}, nullptr);
      if (al_is_null(m)) {
        return xa_be_a64_peep_pre_loop(al_tail(xs), al_cons(ins, acc));
      } else {
        return xa_be_a64_peep_pre_loop(al_tail(m), al_cons(ins, xa_append_fast(al_head(m), acc)));
      }
    } else {
      return xa_be_a64_peep_pre_loop(al_tail(xs), al_cons(ins, acc));
    }
  }
}

/// True when `xs` contains an instruction with opcode `op` (zero-alloc prescan).
[[nodiscard]] AlVal xa_be_a64_peep_has_op_p(auto xs, auto op) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), op)) {
    return true;
  } else {
    return xa_be_a64_peep_has_op_p(al_tail(xs), op);
  }
}

/// Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
/// boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
[[nodiscard]] AlVal xa_be_a64_peep_pre(auto ir) {
  if (al_truthy(xa_be_a64_peep_has_op_p(ir, al_sym("cset")))) {
    return xa_be_a64_peep_pre_loop(ir, nullptr);
  } else {
    return ir;
  }
}

/// True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`).
[[nodiscard]] AlVal xa_be_a64_peep_frame_base_p(auto b) {
  return (al_equal(b, int64_t{29}) || al_equal(b, int64_t{31}));
}

/// Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match).
[[nodiscard]] AlVal xa_be_a64_peep_st_ld_rep(auto ins, auto ins1) {
  const auto op = al_head(ins);
  const auto op1 = al_head(ins1);
  if ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
    (al_eq(op1, al_sym("ldr-x")) || al_eq(op1, al_sym("ldur-x"))) &&
    al_truthy(xa_be_a64_peep_frame_base_p(al_nth(int64_t{2}, ins))) &&
    al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{2}, ins1)) &&
    al_equal(al_nth(int64_t{3}, ins), al_nth(int64_t{3}, ins1)) &&
    al_is_int(al_nth(int64_t{1}, ins)) &&
    al_is_int(al_nth(int64_t{1}, ins1)) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{1}, ins1) < int64_t{29})) {
    if (al_nth(int64_t{1}, ins) == al_nth(int64_t{1}, ins1)) {
      return al_sym("drop");
    } else {
      return al_list(al_sym("mov-rr"), al_nth(int64_t{1}, ins1), al_nth(int64_t{1}, ins));
    }
  } else {
    return nullptr;
  }
}

/// True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it.
[[nodiscard]] AlVal xa_be_a64_peep_dead_mov_p(auto ins, auto ins1) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto s = al_nth(int64_t{2}, ins);
  return al_and(
    al_is_int(d),
    [&]() -> AlVal {
      return al_and(
        al_is_int(s),
        [&]() -> AlVal {
          return al_and(
            (d < int64_t{29}),
            [&]() -> AlVal {
              return al_and((s < int64_t{31}), [&]() -> AlVal { return xa_be_a64_peep_kills_gpr_p(ins1, d); });
            }
          );
        }
      );
    }
  );
}

/// Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead.
[[nodiscard]] AlVal xa_be_a64_peep_cmp0_br(auto ins, auto ins1, auto rest, auto flag_m) {
  if (al_eq(al_head(ins), al_sym("cmp-i")) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
    al_is_int(al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    al_eq(al_head(ins1), al_sym("bcond"))) {
    const auto r = al_nth(int64_t{1}, ins);
    const auto cc = al_nth(int64_t{1}, ins1);
    const auto tgt = al_nth(int64_t{2}, ins1);
    const auto br = [&]() -> AlVal {
      if (al_equal(cc, "eq") || al_equal(cc, "e") || al_equal(cc, "ls") || al_equal(cc, "be")) {
        return al_list(al_sym("cbz"), r, tgt);
      } else if (al_equal(cc, "ne") || al_equal(cc, "hi") || al_equal(cc, "a")) {
        return al_list(al_sym("cbnz"), r, tgt);
      } else if (al_equal(cc, "lt") || al_equal(cc, "l") || al_equal(cc, "mi")) {
        return al_list(al_sym("tbnz"), r, int64_t{63}, tgt);
      } else if (al_equal(cc, "ge") || al_equal(cc, "pl")) {
        return al_list(al_sym("tbz"), r, int64_t{63}, tgt);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(br)) && al_truthy(xa_be_a64_peep_flags_dead_both_p(rest, tgt, flag_m))) {
      return br;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_peep_to_alus(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("add-i"))) {
    return al_sym("adds-i");
  } else if (al_equal(xar_case_k, al_sym("sub-i"))) {
    return al_sym("subs-i");
  } else if (al_equal(xar_case_k, al_sym("add-i12"))) {
    return al_sym("adds-i12");
  } else if (al_equal(xar_case_k, al_sym("sub-i12"))) {
    return al_sym("subs-i12");
  } else if (al_equal(xar_case_k, al_sym("add-r"))) {
    return al_sym("adds-r");
  } else if (al_equal(xar_case_k, al_sym("sub-r"))) {
    return al_sym("subs-r");
  } else {
    return nullptr;
  }
}

/// True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_zn_cc_p(auto cc) {
  return (al_equal(cc, "eq") ||
    al_equal(cc, "e") ||
    al_equal(cc, "ne") ||
    al_equal(cc, "mi") ||
    al_equal(cc, "pl"));
}

/// Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fold_alus(auto ins, auto ins1, auto rest, auto flag_m) {
  const auto sop = xa_be_a64_peep_to_alus(al_head(ins));
  if (al_is_null(sop) ||
    (!al_is_pair(rest)) ||
    (!(al_eq(al_head(ins1), al_sym("cmp-i")))) ||
    (!(al_equal(al_nth(int64_t{2}, ins1), int64_t{0})))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto ins2 = al_head(rest);
    const auto op2 = al_head(ins2);
    if ((!al_is_int(d)) ||
      (d < int64_t{0}) ||
      (d >= int64_t{31}) ||
      (!al_is_int(rn)) ||
      (rn < int64_t{0}) ||
      (rn >= int64_t{31}) ||
      ((al_eq(al_head(ins), al_sym("add-r")) || al_eq(al_head(ins), al_sym("sub-r"))) &&
        ((!(al_is_int(al_nth(int64_t{3}, ins)))) || (al_nth(int64_t{3}, ins) >= int64_t{31}))) ||
      (!(al_equal(al_nth(int64_t{1}, ins1), d)))) {
      return nullptr;
    } else if (al_eq(op2, al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, ins2), "mi") || al_equal(al_nth(int64_t{1}, ins2), "pl")) &&
      al_truthy(xa_be_a64_peep_flags_dead_both_p(al_tail(rest), al_nth(int64_t{2}, ins2), flag_m))) {
      return al_cons(al_cons(sop, al_tail(ins)), rest);
    } else if ((al_eq(op2, al_sym("cset")) ||
        al_eq(op2, al_sym("csel")) ||
        al_eq(op2, al_sym("csinc")) ||
        al_eq(op2, al_sym("csinv")) ||
        al_eq(op2, al_sym("csneg"))) &&
      al_truthy(xa_be_a64_peep_zn_cc_p(al_if(al_eq(op2, al_sym("cset")), [&]() { return al_nth(int64_t{2}, ins2); }, [&]() { return al_nth(int64_t{4}, ins2); }))) &&
      al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, int64_t{16}))) {
      return al_cons(al_cons(sop, al_tail(ins)), rest);
    } else {
      return nullptr;
    }
  }
}

/// Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63).
// local
[[nodiscard]] AlVal xa_be_a64_peep_bit_extract(auto dst, auto rn, auto bit) {
  if (bit == int64_t{0}) {
    return al_list(al_sym("and-bm"), dst, rn, int64_t{0}, int64_t{0});
  } else {
    return al_list(al_sym("ubfm"), dst, rn, bit, bit);
  }
}

/// Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
/// On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
// local
[[nodiscard]] AlVal xa_be_a64_peep_fold_and_bit(auto ins, auto ins1, auto rest, auto flag_m, auto x16_ok_p) {
  if (!(al_eq(al_head(ins), al_sym("and-bm")) &&
    al_equal(al_nth(int64_t{4}, ins), int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{31}) &&
    (al_nth(int64_t{2}, ins) < int64_t{31}) &&
    al_eq(al_head(ins1), al_sym("cmp-i")) &&
    al_equal(al_nth(int64_t{1}, ins1), al_nth(int64_t{1}, ins)) &&
    al_equal(al_nth(int64_t{2}, ins1), int64_t{0}) &&
    al_is_pair(rest))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{3}, ins)) & int64_t{63});
    const auto ins2 = al_head(rest);
    const auto op2 = al_head(ins2);
    const auto tail = al_tail(rest);
    if (al_eq(op2, al_sym("bcond")) &&
      (al_equal(al_nth(int64_t{1}, ins2), "eq") ||
        al_equal(al_nth(int64_t{1}, ins2), "e") ||
        al_equal(al_nth(int64_t{1}, ins2), "ne")) &&
      al_truthy(xa_be_a64_peep_flags_dead_both_p(tail, al_nth(int64_t{2}, ins2), flag_m)) &&
      (d == int64_t{16}) &&
      al_truthy(x16_ok_p) &&
      al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, int64_t{16}, int64_t{8}))) {
      return al_cons(al_list(
        (al_equal(al_nth(int64_t{1}, ins2), "ne") ? al_sym("tbnz") : al_sym("tbz")),
        rn,
        bit,
        al_nth(int64_t{2}, ins2)
      ), tail);
    } else if (al_eq(op2, al_sym("cset")) &&
      al_equal(al_nth(int64_t{2}, ins2), "ne") &&
      (al_nth(int64_t{1}, ins2) < int64_t{31}) &&
      (al_equal(al_nth(int64_t{1}, ins2), d) ||
        al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail, d, int64_t{8}))) &&
      al_truthy(xa_be_a64_peep_flags_dead_next_p(tail, flag_m, int64_t{16}))) {
      return al_cons(xa_be_a64_peep_bit_extract(al_nth(int64_t{1}, ins2), rn, bit), tail);
    } else {
      return nullptr;
    }
  }
}

/// Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction.
// local
[[nodiscard]] AlVal xa_be_a64_peep_post_cp_step(auto ins, auto copy_m) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("mov-rr"))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    if ((d < int64_t{31}) && (s < int64_t{31})) {
      return al_cons(al_cons(d, s), al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr); }));
    } else {
      return nullptr;
    }
  } else if (al_is_null(copy_m)) {
    return nullptr;
  } else if (al_eq(op, al_sym("stp-pre"))) {
    const auto rn = al_nth(int64_t{3}, ins);
    if (rn < int64_t{31}) {
      return xa_be_a64_peep_al_del_copy(rn, copy_m, nullptr);
    } else {
      return copy_m;
    }
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return copy_m;
  } else if (al_eq(op, al_sym("ldp-off"))) {
    const auto cm1 = xa_be_a64_peep_al_del_copy(al_nth(int64_t{1}, ins), copy_m, nullptr);
    if (al_is_null(cm1)) {
      return nullptr;
    } else {
      return xa_be_a64_peep_al_del_copy(al_nth(int64_t{2}, ins), cm1, nullptr);
    }
  } else if (al_eq(op, al_sym("adr-str-x"))) {
    return xa_be_a64_peep_al_del_copy(al_nth(int64_t{2}, ins), copy_m, nullptr);
  } else if (al_truthy(xa_be_a64_peep_single_gpr_def_p(op))) {
    const auto d = al_nth(int64_t{1}, ins);
    if (d < int64_t{31}) {
      return xa_be_a64_peep_al_del_copy(d, copy_m, nullptr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
/// into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
// local
[[nodiscard]] AlVal xa_be_a64_peep_unscale_narrow(auto ins, auto rest) {
  const auto op = al_head(ins);
  if (!(al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
        return true;
      } else {
        return nullptr;
      }
    }()) &&
    al_is_pair(rest) &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest))))) {
    return nullptr;
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto i1 = al_nth(int64_t{0}, rest);
    const auto i2 = al_nth(int64_t{1}, rest);
    const auto i3 = al_nth(int64_t{2}, rest);
    if (al_is_int(d) &&
      (d < int64_t{29}) &&
      al_equal(i1, al_list(al_sym("ubfm"), d, d, int64_t{61}, int64_t{60})) &&
      (al_eq(al_head(i2), al_sym("add-i")) || al_eq(al_head(i2), al_sym("sub-i"))) &&
      al_equal(al_nth(int64_t{1}, i2), d) &&
      al_equal(al_nth(int64_t{2}, i2), d) &&
      al_is_int(al_nth(int64_t{3}, i2)) &&
      ((al_nth(int64_t{3}, i2) & int64_t{7}) == int64_t{0}) &&
      al_equal(i3, al_list(al_sym("sbfm"), d, d, int64_t{3}, int64_t{63}))) {
      const auto k = al_shr(al_nth(int64_t{3}, i2), int64_t{3});
      const auto tail = al_tail(al_tail(al_tail(rest)));
      if (k == int64_t{0}) {
        return al_cons(ins, tail);
      } else {
        return al_cons(ins, al_cons(al_list(al_head(i2), d, d, k), tail));
      }
    } else {
      return nullptr;
    }
  }
}

/// Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
/// frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
// local
[[nodiscard]] AlVal xa_be_a64_peep_post_loop_ex(auto xs, auto ref_m, auto flag_m, auto back_m, auto x16_ok_p, auto copy_m, auto acc, auto chg) {
  if (al_is_null(xs)) {
    return al_cons(chg, al_reverse(acc));
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    const auto ins1 = al_if(al_is_pair(rest), [&]() { return al_head(rest); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("lbl")) &&
      (!al_is_null(ref_m)) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_head(al_tail(ins)))) &&
      (!(al_has(ref_m, al_head(al_tail(ins)))))) {
      return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
    } else if (al_eq(op, al_sym("mov-rr")) && al_equal(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))) {
      return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
    } else if (al_eq(op, al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}) &&
      (!al_is_null(copy_m)) &&
      al_truthy([&]() -> AlVal {
        const auto c1 = xa_be_a64_peep_al_get(al_nth(int64_t{1}, ins), copy_m);
        const auto c2 = xa_be_a64_peep_al_get(al_nth(int64_t{2}, ins), copy_m);
        return (((!al_is_null(c1)) && (c1 == al_nth(int64_t{2}, ins))) ||
          ((!al_is_null(c2)) && (c2 == al_nth(int64_t{1}, ins))));
      }())) {
      return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
    } else if (al_eq(op, al_sym("mov-rr")) &&
      al_is_pair(ins1) &&
      al_truthy(xa_be_a64_peep_dead_mov_p(ins, ins1))) {
      return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
    } else if (al_eq(op, al_sym("mov-rr")) &&
      al_is_pair(ins1) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{29})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{9})) &&
      (!(al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) &&
      al_truthy([&]() -> AlVal {
        const auto fmo = al_or(
          xa_be_a64_peep_fold_mov_op(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), ins1),
          [&]() -> AlVal {
            return xa_be_a64_peep_fold_mov_mem(
              al_nth(int64_t{1}, ins),
              al_nth(int64_t{2}, ins),
              ins1,
              al_tail(rest)
            );
          }
        );
        return (!al_is_null(fmo));
      }())) {
      const auto fmo = al_or(
        xa_be_a64_peep_fold_mov_op(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins), ins1),
        [&]() -> AlVal {
          return xa_be_a64_peep_fold_mov_mem(
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            ins1,
            al_tail(rest)
          );
        }
      );
      return xa_be_a64_peep_post_loop_ex(
        al_cons(fmo, al_tail(rest)),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if (al_is_null(ins1)) {
      return xa_be_a64_peep_post_loop_ex(
        rest,
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        xa_be_a64_peep_post_cp_step(ins, copy_m),
        al_cons(ins, acc),
        chg
      );
    } else if (al_eq(op, al_sym("movz")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      (al_eq(al_head(ins1), al_sym("str-x")) || al_eq(al_head(ins1), al_sym("stur-x"))) &&
      al_equal(al_nth(int64_t{1}, ins1), int64_t{16}) &&
      (!(al_equal(al_nth(int64_t{2}, ins1), int64_t{16}))) &&
      al_truthy(xa_be_a64_peep_gpr_dead_in_p(al_tail(rest), int64_t{16}, int64_t{8}))) {
      return xa_be_a64_peep_post_loop_ex(
        al_cons(al_list(al_head(ins1), int64_t{31}, al_nth(int64_t{2}, ins1), al_nth(int64_t{3}, ins1)), al_tail(rest)),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if ((al_eq(op, al_sym("orr-bm")) || al_eq(op, al_sym("movn"))) &&
      (!al_is_null(flag_m)) &&
      (!(al_is_null(xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, nullptr))))) {
      return xa_be_a64_peep_post_loop_ex(
        xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, nullptr),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if (al_eq(op, al_sym("b")) &&
      al_truthy(xa_be_a64_peep_leading_lbl_p(rest, al_head(al_tail(ins))))) {
      return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz"))) {
      const auto tgt = xa_be_a64_peep_br_tgt(ins);
      const auto sel = al_if(al_is_null(ref_m), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_fold_select_ex(ins, rest, tgt, ref_m, back_m, flag_m, x16_ok_p); });
      const auto tbr = al_if(((!al_is_null(sel)) || al_is_null(flag_m)), [&]() { return nullptr; }, [&]() { return xa_be_a64_peep_fold_tbnz63_range(ins, rest, ref_m, flag_m, nullptr); });
      const auto ccmp = al_if((al_is_null(sel) && al_is_null(tbr) && al_eq(op, al_sym("bcond")) && (!al_is_null(flag_m))), [&]() { return xa_be_a64_peep_fold_ccmp(ins, rest, flag_m, nullptr); }, [&]() { return nullptr; });
      const auto td = al_if((al_is_null(sel) && al_is_null(tbr) && al_is_null(ccmp) && (!al_is_null(ref_m))), [&]() { return xa_be_a64_peep_fold_tail_diamond(ins, rest, tgt, ref_m, back_m); }, [&]() { return nullptr; });
      if (!al_is_null(sel)) {
        return xa_be_a64_peep_post_loop_ex(
          xa_append_fast(al_head(sel), al_tail(sel)),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          acc,
          true
        );
      } else if (!al_is_null(tbr)) {
        return xa_be_a64_peep_post_loop_ex(tbr, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (!al_is_null(ccmp)) {
        return xa_be_a64_peep_post_loop_ex(ccmp, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (!al_is_null(td)) {
        return xa_be_a64_peep_post_loop_ex(td, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (al_truthy(xa_be_a64_peep_leading_lbl_p(rest, tgt))) {
        return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (al_eq(al_head(ins1), al_sym("b")) &&
        al_truthy(xa_be_a64_peep_leading_lbl_p(al_tail(rest), tgt)) &&
        (!(al_is_null(xa_be_a64_peep_invert_br(ins, al_head(al_tail(ins1))))))) {
        const auto inv = xa_be_a64_peep_invert_br(ins, al_head(al_tail(ins1)));
        return xa_be_a64_peep_post_loop_ex(
          al_cons(inv, al_tail(rest)),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          acc,
          true
        );
      } else {
        return xa_be_a64_peep_post_loop_ex(
          rest,
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) {
      const auto rep = xa_be_a64_peep_st_ld_rep(ins, ins1);
      if (al_is_null(rep)) {
        return xa_be_a64_peep_post_loop_ex(
          rest,
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          chg
        );
      } else if (al_eq(rep, al_sym("drop"))) {
        return xa_be_a64_peep_post_loop_ex(
          al_tail(rest),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          true
        );
      } else {
        return xa_be_a64_peep_post_loop_ex(
          al_cons(rep, al_tail(rest)),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          true
        );
      }
    } else if (al_eq(op, al_sym("cmp-i")) && (!al_is_null(flag_m))) {
      const auto fz = xa_be_a64_peep_cmp0_br(ins, ins1, al_tail(rest), flag_m);
      const auto rng = [&]() -> AlVal {
        if (al_is_null(fz)) {
          return xa_be_a64_peep_fold_range_cm(
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            rest,
            ref_m,
            flag_m,
            x16_ok_p,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      const auto c1b = [&]() -> AlVal {
        if (al_is_null(fz) && al_is_null(rng)) {
          return xa_be_a64_peep_fold_cmp_1bit(
            al_nth(int64_t{1}, ins),
            al_nth(int64_t{2}, ins),
            rest,
            flag_m,
            x16_ok_p,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(fz)) {
        return xa_be_a64_peep_post_loop_ex(
          al_cons(fz, al_tail(rest)),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          acc,
          true
        );
      } else if (!al_is_null(rng)) {
        return xa_be_a64_peep_post_loop_ex(rng, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (!al_is_null(c1b)) {
        return xa_be_a64_peep_post_loop_ex(c1b, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, true);
      } else if (al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
        (al_nth(int64_t{1}, ins) < int64_t{31}) &&
        al_eq(al_head(ins1), al_sym("cset")) &&
        (al_nth(int64_t{1}, ins1) < int64_t{31}) &&
        (al_equal(al_nth(int64_t{2}, ins1), "lt") ||
          al_equal(al_nth(int64_t{2}, ins1), "l") ||
          al_equal(al_nth(int64_t{2}, ins1), "mi")) &&
        al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, int64_t{16}))) {
        return xa_be_a64_peep_post_loop_ex(
          al_tail(rest),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          xa_be_a64_peep_post_cp_step(
            al_list(
              al_sym("ubfm"),
              al_nth(int64_t{1}, ins1),
              al_nth(int64_t{1}, ins),
              int64_t{63},
              int64_t{63}
            ),
            copy_m
          ),
          al_cons(al_list(
            al_sym("ubfm"),
            al_nth(int64_t{1}, ins1),
            al_nth(int64_t{1}, ins),
            int64_t{63},
            int64_t{63}
          ), acc),
          true
        );
      } else {
        return xa_be_a64_peep_post_loop_ex(
          rest,
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_eq(op, al_sym("csel")) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{1}, ins) < int64_t{29})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_post_loop_ex(
        [&]() -> AlVal {
          if (s == int64_t{31}) {
            return al_cons(al_list(al_sym("movz"), d, int64_t{0}, int64_t{0}), rest);
          } else if (d == s) {
            return rest;
          } else {
            return al_cons(al_list(al_sym("mov-rr"), d, s), rest);
          }
        }(),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if ((al_eq(op, al_sym("orr-r")) ||
        al_eq(op, al_sym("and-r")) ||
        al_eq(op, al_sym("eor-r")) ||
        al_eq(op, al_sym("sub-r"))) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      return xa_be_a64_peep_post_loop_ex(
        [&]() -> AlVal {
          if (al_eq(op, al_sym("eor-r")) || al_eq(op, al_sym("sub-r"))) {
            return al_cons(al_list(al_sym("movz"), d, int64_t{0}, int64_t{0}), rest);
          } else if (d == s) {
            return rest;
          } else {
            return al_cons(al_list(al_sym("mov-rr"), d, s), rest);
          }
        }(),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if (al_eq(op, al_sym("tst-bm")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (!al_is_null(flag_m))) {
      const auto bit = (al_fx_sub(int64_t{64}, al_nth(int64_t{2}, ins)) & int64_t{63});
      if (al_eq(al_head(ins1), al_sym("bcond")) &&
        (al_equal(al_nth(int64_t{1}, ins1), "eq") ||
          al_equal(al_nth(int64_t{1}, ins1), "e") ||
          al_equal(al_nth(int64_t{1}, ins1), "ne")) &&
        al_truthy(xa_be_a64_peep_flags_dead_both_p(al_tail(rest), al_nth(int64_t{2}, ins1), flag_m))) {
        return xa_be_a64_peep_post_loop_ex(
          al_cons(al_list(
            (al_equal(al_nth(int64_t{1}, ins1), "ne") ? al_sym("tbnz") : al_sym("tbz")),
            al_nth(int64_t{1}, ins),
            bit,
            al_nth(int64_t{2}, ins1)
          ), al_tail(rest)),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          acc,
          true
        );
      } else if (al_eq(al_head(ins1), al_sym("cset")) &&
        al_equal(al_nth(int64_t{2}, ins1), "ne") &&
        (al_nth(int64_t{1}, ins1) < int64_t{31}) &&
        al_truthy(xa_be_a64_peep_flags_dead_next_p(al_tail(rest), flag_m, int64_t{16}))) {
        const auto be = xa_be_a64_peep_bit_extract(al_nth(int64_t{1}, ins1), al_nth(int64_t{1}, ins), bit);
        return xa_be_a64_peep_post_loop_ex(
          al_tail(rest),
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          xa_be_a64_peep_post_cp_step(be, copy_m),
          al_cons(be, acc),
          true
        );
      } else {
        return xa_be_a64_peep_post_loop_ex(
          rest,
          ref_m,
          flag_m,
          back_m,
          x16_ok_p,
          copy_m,
          al_cons(ins, acc),
          chg
        );
      }
    } else if (al_eq(op, al_sym("and-bm")) &&
      (!al_is_null(flag_m)) &&
      (!(al_is_null(xa_be_a64_peep_fold_and_bit(ins, ins1, al_tail(rest), flag_m, x16_ok_p))))) {
      return xa_be_a64_peep_post_loop_ex(
        xa_be_a64_peep_fold_and_bit(ins, ins1, al_tail(rest), flag_m, x16_ok_p),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if ((!al_is_null(flag_m)) &&
      (!al_is_null(xa_be_a64_peep_to_alus(op))) &&
      (!(al_is_null(xa_be_a64_peep_fold_alus(ins, ins1, al_tail(rest), flag_m))))) {
      return xa_be_a64_peep_post_loop_ex(
        xa_be_a64_peep_fold_alus(ins, ins1, al_tail(rest), flag_m),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if (al_eq(op, al_sym("mul")) &&
      (!(al_is_null(xa_be_a64_peep_fold_mul_add_ex(ins, ins1, al_tail(rest)))))) {
      return xa_be_a64_peep_post_loop_ex(
        al_cons(xa_be_a64_peep_fold_mul_add_ex(ins, ins1, al_tail(rest)), al_tail(rest)),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if ((al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) &&
      (!(al_is_null(xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, al_tail(rest)))))) {
      return xa_be_a64_peep_post_loop_ex(
        al_cons(xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, al_tail(rest)), al_tail(rest)),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if (!(al_is_null(xa_be_a64_peep_unscale_narrow(ins, rest)))) {
      return xa_be_a64_peep_post_loop_ex(
        xa_be_a64_peep_unscale_narrow(ins, rest),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else if ((!(al_eq(op, al_sym("movk")))) &&
      al_truthy(xa_be_a64_peep_single_gpr_def_p(op)) &&
      (!(al_is_null(xa_be_a64_peep_try_retarget(ins, rest))))) {
      return xa_be_a64_peep_post_loop_ex(
        al_cons(xa_be_a64_peep_try_retarget(ins, rest), al_tail(rest)),
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        copy_m,
        acc,
        true
      );
    } else {
      return xa_be_a64_peep_post_loop_ex(
        rest,
        ref_m,
        flag_m,
        back_m,
        x16_ok_p,
        xa_be_a64_peep_post_cp_step(ins, copy_m),
        al_cons(ins, acc),
        chg
      );
    }
  }
}

/// Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`.
[[nodiscard]] AlVal xa_be_a64_peep_post_loop(auto xs, auto flag_m, auto acc) {
  return al_tail(xa_be_a64_peep_post_loop_ex(
    xs,
    nullptr,
    flag_m,
    AlMap{},
    nullptr,
    nullptr,
    acc,
    nullptr
  ));
}

/// True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity.
[[nodiscard]] AlVal xa_be_a64_peep_has_cmp0_br_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    const auto ins1 = al_head(al_tail(xs));
    const auto op = al_head(ins);
    const auto op1 = al_head(ins1);
    return ((al_eq(op, al_sym("cmp-i")) && (al_eq(op1, al_sym("bcond")) || al_eq(op1, al_sym("cset")))) ||
      (al_eq(op, al_sym("tst-bm")) &&
        al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
        (al_eq(op1, al_sym("bcond")) || al_eq(op1, al_sym("cset")))) ||
      (al_eq(op, al_sym("and-bm")) &&
        al_equal(al_nth(int64_t{4}, ins), int64_t{0}) &&
        al_eq(op1, al_sym("cmp-i"))) ||
      ((al_eq(op, al_sym("orr-bm")) || al_eq(op, al_sym("movn"))) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
        al_eq(op1, al_sym("cmp-r"))) ||
      ((!al_is_null(xa_be_a64_peep_to_alus(op))) &&
        al_eq(op1, al_sym("cmp-i")) &&
        al_equal(al_nth(int64_t{2}, ins1), int64_t{0})) ||
      (al_eq(op, al_sym("b")) &&
        al_eq(op1, al_sym("lbl")) &&
        al_equal(al_head(al_tail(ins)), al_head(al_tail(ins1)))) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")));
  }())) {
    return true;
  } else {
    return xa_be_a64_peep_has_cmp0_br_p(al_tail(xs));
  }
}

/// True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair.
[[nodiscard]] AlVal xa_be_a64_peep_has_mov_st_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    const auto ins1 = al_head(al_tail(xs));
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("mov-rr"))) {
      return true;
    } else if (al_eq(op, al_sym("movz")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      (al_eq(al_head(ins1), al_sym("str-x")) || al_eq(al_head(ins1), al_sym("stur-x")))) {
      return true;
    } else if (al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) {
      return (!(al_is_null(xa_be_a64_peep_st_ld_rep(ins, ins1))));
    } else if (al_eq(op, al_sym("mul"))) {
      return (al_eq(al_head(ins1), al_sym("add-r")) || al_eq(al_head(ins1), al_sym("sub-r")));
    } else if (al_eq(op, al_sym("csel")) && al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins))) {
      return true;
    } else if ((al_eq(op, al_sym("orr-r")) ||
        al_eq(op, al_sym("and-r")) ||
        al_eq(op, al_sym("eor-r")) ||
        al_eq(op, al_sym("sub-r"))) &&
      al_equal(al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins))) {
      return true;
    } else if (al_eq(op, al_sym("ubfm")) || al_eq(op, al_sym("sbfm"))) {
      return (!(al_is_null(xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, al_tail(al_tail(xs))))));
    } else {
      return al_and(
        al_eq(al_head(ins1), al_sym("mov-rr")),
        [&]() -> AlVal {
          return xa_be_a64_peep_single_gpr_def_p(op);
        }
      );
    }
  }())) {
    return true;
  } else {
    return xa_be_a64_peep_has_mov_st_p(al_tail(xs));
  }
}

/// Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_post_fix(auto ir, auto info, auto rem) {
  if (rem <= int64_t{0}) {
    return ir;
  } else {
    const auto x16_ok = al_if(al_is_null(info), [&]() { return nullptr; }, [&]() { return (!(al_truthy(xa_be_a64_peep_x16_ue_p(ir, nullptr)))); });
    const auto r = xa_be_a64_peep_post_loop_ex(
      ir,
      al_if(al_truthy(info), [&]() { return al_nth(int64_t{0}, info); }, [&]() { return nullptr; }),
      al_if(al_truthy(info), [&]() { return al_nth(int64_t{1}, info); }, [&]() { return nullptr; }),
      al_if(al_truthy(info), [&]() { return al_nth(int64_t{3}, info); }, [&]() { return AlMap{}; }),
      x16_ok,
      nullptr,
      nullptr,
      nullptr
    );
    if (!al_truthy(al_head(r))) {
      return ir;
    } else {
      const auto ir2 = al_tail(r);
      const auto info2 = al_if(((rem > int64_t{1}) && al_truthy(xa_be_a64_peep_has_cmp0_br_p(ir2))), [&]() { return xa_be_a64_peep_label_info_ex(ir2, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
      return xa_be_a64_peep_post_fix(ir2, info2, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
/// deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
/// then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
/// inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
[[nodiscard]] AlVal xa_be_a64_peep_post(auto ir) {
  const auto ir0 = xa_be_a64_peep_dedup_traps(ir);
  const auto live_p = xa_be_a64_peep_has_post_live_p(ir0);
  const auto br_p = al_or(live_p, [&]() -> AlVal { return xa_be_a64_peep_has_cmp0_br_p(ir0); });
  if ((!al_truthy(br_p)) && (!al_truthy(xa_be_a64_peep_has_mov_st_p(ir0)))) {
    return ir0;
  } else {
    const auto info0 = al_if(al_truthy(br_p), [&]() { return xa_be_a64_peep_label_info_ex(ir0, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}); }, [&]() { return nullptr; });
    const auto ir1 = al_if(al_truthy(live_p), [&]() { return xa_be_a64_peep_post_live_ex(ir0, al_nth(int64_t{0}, info0), al_nth(int64_t{1}, info0)); }, [&]() { return ir0; });
    const auto info1 = al_if(al_eq(ir1, ir0), [&]() { return info0; }, [&]() { return xa_be_a64_peep_label_info_ex(ir1, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}); });
    return xa_be_a64_peep_post_fix(ir1, info1, int64_t{4});
  }
}

/// True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision.
// local
[[nodiscard]] AlVal xa_be_a64_peep_args_has_fp_lr_p(auto args) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_equal(al_head(args), int64_t{29}) || al_equal(al_head(args), int64_t{30})) {
    return true;
  } else {
    return xa_be_a64_peep_args_has_fp_lr_p(al_tail(args));
  }
}

/// True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump.
// local
[[nodiscard]] AlVal xa_be_a64_peep_leaf_unsafe_p(auto ins) {
  const auto op = al_head(ins);
  if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("dmb-ish"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("br"))) {
      return true;
    } else {
      return nullptr;
    }
  }())) {
    return true;
  } else if (al_truthy(xa_be_a64_chk_neg_fp_p(ins))) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-i12"))) {
      return (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}));
    } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
      return al_equal(al_nth(int64_t{2}, ins), int64_t{31});
    } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
      return al_equal(al_nth(int64_t{3}, ins), int64_t{31});
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      return (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}));
    } else {
      return nullptr;
    }
  }())) {
    return true;
  } else {
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
      const auto r1 = al_nth(int64_t{1}, ins);
      const auto r2 = al_if(al_is_pair(al_tail(al_tail(ins))), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return nullptr; });
      const auto r3 = al_if(al_is_pair(al_tail(al_tail(al_tail(ins)))), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return nullptr; });
      return al_or(
        ((!(al_truthy([&]() -> AlVal {
            const auto xar_case_k_2 = op;
            if (al_equal(xar_case_k_2, al_sym("ldr-rd")) || al_equal(xar_case_k_2, al_sym("ldr-rs")) || al_equal(xar_case_k_2, al_sym("ldr-rq")) || al_equal(xar_case_k_2, al_sym("str-rd")) || al_equal(xar_case_k_2, al_sym("str-rs")) || al_equal(xar_case_k_2, al_sym("str-rq"))) {
              return true;
            } else {
              return nullptr;
            }
          }()))) &&
          (al_equal(r1, int64_t{29}) || al_equal(r1, int64_t{30}))),
        [&]() -> AlVal {
          return al_or(
            ((!(al_truthy([&]() -> AlVal {
                const auto xar_case_k_2 = op;
                if (al_equal(xar_case_k_2, al_sym("movz")) || al_equal(xar_case_k_2, al_sym("movn")) || al_equal(xar_case_k_2, al_sym("movk")) || al_equal(xar_case_k_2, al_sym("tbz")) || al_equal(xar_case_k_2, al_sym("tbnz")) || al_equal(xar_case_k_2, al_sym("cmp-i")) || al_equal(xar_case_k_2, al_sym("cmn-i")) || al_equal(xar_case_k_2, al_sym("cmp-i12")) || al_equal(xar_case_k_2, al_sym("cmn-i12"))) {
                  return true;
                } else {
                  return nullptr;
                }
              }()))) &&
              (al_equal(r2, int64_t{29}) || al_equal(r2, int64_t{30}))),
            [&]() -> AlVal {
              return al_and(
                [&]() -> AlVal {
                  const auto xar_case_k_2 = op;
                  if (al_equal(xar_case_k_2, al_sym("add-r-lsl")) || al_equal(xar_case_k_2, al_sym("add-r-lsr")) || al_equal(xar_case_k_2, al_sym("add-r-asr")) || al_equal(xar_case_k_2, al_sym("sub-r-lsl")) || al_equal(xar_case_k_2, al_sym("sub-r-lsr")) || al_equal(xar_case_k_2, al_sym("sub-r-asr")) || al_equal(xar_case_k_2, al_sym("and-r-lsl")) || al_equal(xar_case_k_2, al_sym("and-r-lsr")) || al_equal(xar_case_k_2, al_sym("and-r-asr")) || al_equal(xar_case_k_2, al_sym("orr-r-lsl")) || al_equal(xar_case_k_2, al_sym("orr-r-lsr")) || al_equal(xar_case_k_2, al_sym("orr-r-asr")) || al_equal(xar_case_k_2, al_sym("eor-r-lsl")) || al_equal(xar_case_k_2, al_sym("eor-r-lsr")) || al_equal(xar_case_k_2, al_sym("eor-r-asr")) || al_equal(xar_case_k_2, al_sym("ldr-rx")) || al_equal(xar_case_k_2, al_sym("ldr-rw")) || al_equal(xar_case_k_2, al_sym("ldrsw-rx")) || al_equal(xar_case_k_2, al_sym("ldr-rh")) || al_equal(xar_case_k_2, al_sym("ldrsh-rx")) || al_equal(xar_case_k_2, al_sym("ldr-rb")) || al_equal(xar_case_k_2, al_sym("ldrsb-rx")) || al_equal(xar_case_k_2, al_sym("str-rx")) || al_equal(xar_case_k_2, al_sym("str-rw")) || al_equal(xar_case_k_2, al_sym("str-rh")) || al_equal(xar_case_k_2, al_sym("str-rb")) || al_equal(xar_case_k_2, al_sym("ldr-rd")) || al_equal(xar_case_k_2, al_sym("ldr-rs")) || al_equal(xar_case_k_2, al_sym("ldr-rq")) || al_equal(xar_case_k_2, al_sym("str-rd")) || al_equal(xar_case_k_2, al_sym("str-rs")) || al_equal(xar_case_k_2, al_sym("str-rq"))) {
                    return true;
                  } else {
                    return nullptr;
                  }
                }(),
                [&]() -> AlVal {
                  return (al_equal(r3, int64_t{29}) || al_equal(r3, int64_t{30}));
                }
              );
            }
          );
        }
      );
    } else if (al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs"))) {
      return nullptr;
    } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
      return (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{30}));
    } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
      return (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{30}));
    } else if (al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd"))) {
      return (al_equal(al_nth(int64_t{1}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{1}, ins), int64_t{30}));
    } else {
      return xa_be_a64_peep_args_has_fp_lr_p(al_tail(ins));
    }
  }
}

/// Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
/// empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
// local
[[nodiscard]] AlVal xa_be_a64_pure_leaf_scan(auto xs, auto pro_cnt) {
  if (al_is_null(xs)) {
    return (pro_cnt == int64_t{1});
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      if (pro_cnt == int64_t{0}) {
        const auto r2 = al_tail(r1);
        if (al_is_pair(r2) &&
          al_equal(al_head(r2), sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})) &&
          al_is_pair(al_tail(r2)) &&
          al_equal(al_head(al_tail(r2)), sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
          return xa_be_a64_pure_leaf_scan(al_tail(al_tail(r2)), int64_t{1});
        } else {
          return xa_be_a64_pure_leaf_scan(r2, int64_t{1});
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      if (pro_cnt == int64_t{1}) {
        return xa_be_a64_pure_leaf_scan(al_tail(r1), pro_cnt);
      } else {
        return nullptr;
      }
    } else if (al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      if (pro_cnt == int64_t{1}) {
        return xa_be_a64_pure_leaf_scan(r1, pro_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_peep_leaf_unsafe_p(ins))) {
      return nullptr;
    } else {
      return xa_be_a64_pure_leaf_scan(r1, pro_cnt);
    }
  }
}

/// Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`).
// local
[[nodiscard]] AlVal xa_be_a64_pure_leaf_strip(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      const auto r2 = al_tail(r1);
      if (al_is_pair(r2) &&
        al_equal(al_head(r2), sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})) &&
        al_is_pair(al_tail(r2)) &&
        al_equal(al_head(al_tail(r2)), sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
        return xa_be_a64_pure_leaf_strip(al_tail(al_tail(r2)), acc);
      } else {
        return xa_be_a64_pure_leaf_strip(r2, acc);
      }
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_pure_leaf_strip(al_tail(r1), acc);
    } else if (al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_pure_leaf_strip(r1, acc);
    } else {
      return xa_be_a64_pure_leaf_strip(r1, al_cons(ins, acc));
    }
  }
}

/// Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
/// (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
[[nodiscard]] AlVal xa_be_a64_peep_fold_csel_op(auto ins, auto ins1) {
  const auto op = al_head(ins);
  if (!(al_eq(al_head(ins1), al_sym("csel")) &&
    (xa_be_a64_cc_code(al_nth(int64_t{4}, ins1)) < int64_t{14}))) {
    return nullptr;
  } else {
    const auto cop = [&]() -> AlVal {
      if (al_eq(op, al_sym("add-i")) && al_equal(al_nth(int64_t{3}, ins), int64_t{1})) {
        return al_sym("csinc");
      } else if (al_eq(op, al_sym("neg-r"))) {
        return al_sym("csneg");
      } else if (al_eq(op, al_sym("mvn-r"))) {
        return al_sym("csinv");
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(cop) ||
      (!(al_nth(int64_t{1}, ins) < int64_t{31})) ||
      (!(al_nth(int64_t{2}, ins) < int64_t{31}))) {
      return nullptr;
    } else {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto dst = al_nth(int64_t{1}, ins1);
      const auto a = al_nth(int64_t{2}, ins1);
      const auto b = al_nth(int64_t{3}, ins1);
      const auto cc = al_nth(int64_t{4}, ins1);
      if (al_equal(a, d) && (!(al_equal(b, d))) && (b < int64_t{31})) {
        return al_list(cop, dst, b, s, xa_be_a64_invert_cc(cc));
      } else if (al_equal(b, d) && (!(al_equal(a, d))) && (a < int64_t{31})) {
        return al_list(cop, dst, a, s, cc);
      } else {
        return nullptr;
      }
    }
  }
}

/// Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
/// returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
[[nodiscard]] AlVal xa_be_a64_elide_pure_leaf_frame(auto ir, auto no_tc_p, auto noguard_p, auto counted_p, auto has_fp) {
  if (al_truthy(no_tc_p) &&
    al_truthy(noguard_p) &&
    (!al_truthy(counted_p)) &&
    (!al_truthy(has_fp)) &&
    (!al_truthy(xa_be_a64_tier2_in_p(ir))) &&
    al_truthy(xa_be_a64_pure_leaf_scan(ir, int64_t{0}))) {
    return xa_be_a64_pure_leaf_strip(ir, nullptr);
  } else {
    return ir;
  }
}

/// AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller.
[[nodiscard]] AlVal xa_be_a64_nhr_st_src() {
  return "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))";
}

/// NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check.
[[nodiscard]] AlVal xa_be_a64_nhr_selftest() {
  const auto pr = xa_air_parse_str(xa_be_a64_nhr_st_src());
  const auto funcs = al_if(al_truthy(al_head(pr)), [&]() { return xa_air_mod_funcs(al_tail(pr)); }, [&]() { return nullptr; });
  const auto m = xa_be_a64_compute_nhr_fns(funcs);
  const auto by_name = xa_be_a64_nhr_st_find(funcs, "rec");
  const auto mid_fn = xa_be_a64_nhr_st_find(funcs, "mid");
  return al_and(
    (!al_is_null(m)),
    [&]() -> AlVal {
      return al_and(
        al_has(m, "leaf"),
        [&]() -> AlVal {
          return al_and(
            al_has(m, "rec"),
            [&]() -> AlVal {
              return al_and(
                al_has(m, "mid"),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_has(m, "hpr"))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_has(m, "up"))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_be_a64_fn_local_nhr_p(by_name),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_truthy(xa_be_a64_fn_local_nhr_p(mid_fn))),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_rt_nhr_p("rt_b_len"),
                                    [&]() -> AlVal {
                                      return ((!al_truthy(xa_be_a64_rt_nhr_p("rt_arena_enter"))) &&
                                        (!al_truthy(xa_be_a64_rt_nhr_p("rt_w1d_in_nursery"))) &&
                                        (!al_truthy(xa_be_a64_rt_nhr_p("rt_alloc"))));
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

/// Find the AIR function named `nm` in `funcs` (nil when absent).
[[nodiscard]] AlVal xa_be_a64_nhr_st_find(auto funcs, auto nm) {
  if (al_is_null(funcs)) {
    return nullptr;
  } else if (al_equal(al_str(xa_air_fn_name(al_head(funcs))), nm)) {
    return al_head(funcs);
  } else {
    return xa_be_a64_nhr_st_find(al_tail(funcs), nm);
  }
}

/// f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding.
[[nodiscard]] AlVal xa_be_a64_fconst_selftest() {
  return ((xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(int64_t{1}))) == int64_t{112}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(int64_t{3}))) == int64_t{8}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(-2.5))) == int64_t{132}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.125))) == int64_t{64}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(int64_t{31}))) == int64_t{63}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(int64_t{32}))) == int64_t{-1}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.0625))) == int64_t{-1}) &&
    (xa_be_a64_fmov_imm8(int64_t{0}) == int64_t{-1}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64(0.1))) == int64_t{-1}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(al_f64("inf"))) == int64_t{-1}) &&
    (xa_be_a64_fmov_imm8(xa_be_a64_u64_to_i64(al_big_int("9223372036854775808"))) == int64_t{-1}) &&
    al_equal(xa_be_a64_inst_word(
      al_list(al_sym("fmov-di"), int64_t{1}, int64_t{112}),
      int64_t{0},
      nullptr
    ), int64_t{510529537}) &&
    al_equal(xa_be_a64_inst_word(
      al_list(al_sym("fmov-di"), int64_t{31}, int64_t{132}),
      int64_t{0},
      nullptr
    ), int64_t{510693407}));
}

/// Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
/// dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
[[nodiscard]] AlVal xa_be_a64_post_peep_selftest() {
  return (al_equal(xa_be_a64_peep_post(sexp(sexp(al_sym("mov-rr"), int64_t{3}, int64_t{3}), sexp(al_sym("ret")))), sexp(sexp(al_sym("ret")))) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("mov-rr"), int64_t{4}, int64_t{5}),
        sexp(al_sym("movz"), int64_t{4}, int64_t{1}, int64_t{0}),
        sexp(al_sym("ret"))
      )
    ), sexp(sexp(al_sym("movz"), int64_t{4}, int64_t{1}, int64_t{0}), sexp(al_sym("ret")))) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("mov-rr"), int64_t{4}, int64_t{5}),
        sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{1}),
        sexp(al_sym("ret"))
      )
    ), sexp(sexp(al_sym("add-i"), int64_t{4}, int64_t{5}, int64_t{1}), sexp(al_sym("ret")))) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("mov-rr"), int64_t{4}, int64_t{5}),
        sexp(al_sym("add-i"), int64_t{6}, int64_t{4}, int64_t{1}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("mov-rr"), int64_t{4}, int64_t{5}),
      sexp(al_sym("add-i"), int64_t{6}, int64_t{4}, int64_t{1}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("ldur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("ret"))
      )
    ), sexp(sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-24}), sexp(al_sym("ret")))) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{16}),
        sexp(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{16}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("str-x"), int64_t{5}, int64_t{31}, int64_t{16}),
      sexp(al_sym("mov-rr"), int64_t{6}, int64_t{5}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{8}),
        sexp(al_sym("ldur-x"), int64_t{6}, int64_t{0}, int64_t{8}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("stur-x"), int64_t{5}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ldur-x"), int64_t{6}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-8}),
        sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-8}),
      sexp(al_sym("ldur-x"), int64_t{6}, int64_t{29}, int64_t{-16}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "eq", int64_t{7}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("cbz"), int64_t{3}, int64_t{7}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "ne", int64_t{7}),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("cbnz"), int64_t{3}, int64_t{7}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("movz"), int64_t{0}, int64_t{2}, int64_t{0}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "eq", int64_t{7}),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("cset"), int64_t{0}, "eq"),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
      sexp(al_sym("bcond"), "eq", int64_t{7}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("cset"), int64_t{0}, "eq"),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "ne", int64_t{7}),
        sexp(al_sym("cset"), int64_t{0}, "eq"),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
      sexp(al_sym("bcond"), "ne", int64_t{7}),
      sexp(al_sym("cset"), int64_t{0}, "eq"),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "lt", int64_t{7}),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("tbnz"), int64_t{3}, int64_t{63}, int64_t{7}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
        sexp(al_sym("bcond"), "gt", int64_t{7}),
        sexp(al_sym("ret")),
        sexp(al_sym("lbl"), int64_t{7}),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("cmp-i"), int64_t{3}, int64_t{0}),
      sexp(al_sym("bcond"), "gt", int64_t{7}),
      sexp(al_sym("ret")),
      sexp(al_sym("lbl"), int64_t{7}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("sub-i"), int64_t{1}, int64_t{2}, int64_t{8}),
        sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
        sexp(al_sym("cset"), int64_t{0}, "eq"),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("subs-i"), int64_t{1}, int64_t{2}, int64_t{8}),
      sexp(al_sym("cset"), int64_t{0}, "eq"),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("sub-i"), int64_t{1}, int64_t{2}, int64_t{8}),
        sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
        sexp(al_sym("cset"), int64_t{0}, "lt"),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("sub-i"), int64_t{1}, int64_t{2}, int64_t{8}),
      sexp(al_sym("ubfm"), int64_t{0}, int64_t{1}, int64_t{63}, int64_t{63}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_post(
      sexp(
        sexp(al_sym("sub-i"), int64_t{1}, int64_t{2}, int64_t{8}),
        sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
        sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{2}, "gt"),
        sexp(al_sym("ret"))
      )
    ), sexp(
      sexp(al_sym("sub-i"), int64_t{1}, int64_t{2}, int64_t{8}),
      sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{2}, "gt"),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pre(
      sexp(
        sexp(al_sym("fcmp-d"), int64_t{0}, int64_t{1}),
        sexp(al_sym("cset"), int64_t{0}, "mi"),
        sexp(al_sym("adr-ldr-x"), int64_t{1}, "rt_val_t"),
        sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
        sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{2}, "ne")
      )
    ), sexp(
      sexp(al_sym("fcmp-d"), int64_t{0}, int64_t{1}),
      sexp(al_sym("adr-ldr-x"), int64_t{1}, "rt_val_t"),
      sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
      sexp(al_sym("cset"), int64_t{0}, "mi"),
      sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{2}, "ne")
    )) &&
    al_equal(xa_be_a64_peep_pre(
      sexp(
        sexp(al_sym("cset"), int64_t{0}, "mi"),
        sexp(al_sym("lbl"), int64_t{9}),
        sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})
      )
    ), sexp(
      sexp(al_sym("cset"), int64_t{0}, "mi"),
      sexp(al_sym("lbl"), int64_t{9}),
      sexp(al_sym("movz"), int64_t{2}, int64_t{7}, int64_t{0}),
      sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})
    )) &&
    al_equal(xa_be_a64_peep_pre(
      sexp(
        sexp(al_sym("cset"), int64_t{0}, "mi"),
        sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})
      )
    ), sexp(
      sexp(al_sym("cset"), int64_t{0}, "mi"),
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})
    )) &&
    al_equal(xa_be_a64_peep_pre(
      sexp(
        sexp(al_sym("cset"), int64_t{0}, "eq"),
        sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{1}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
        sexp(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{1}, "ne")
      )
    ), sexp(
      sexp(al_sym("add-i"), int64_t{2}, int64_t{1}, int64_t{1}),
      sexp(al_sym("cset"), int64_t{0}, "eq"),
      sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{1}, "ne")
    )) &&
    al_equal(xa_be_a64_peep_pre(
      sexp(
        sexp(al_sym("cset"), int64_t{0}, "eq"),
        sexp(al_sym("neg-r"), int64_t{2}, int64_t{1}),
        sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
        sexp(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{1}, "ne")
      )
    ), sexp(
      sexp(al_sym("neg-r"), int64_t{2}, int64_t{1}),
      sexp(al_sym("cset"), int64_t{0}, "eq"),
      sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
      sexp(al_sym("csel"), int64_t{0}, int64_t{2}, int64_t{1}, "ne")
    )) &&
    al_equal(xa_be_a64_elide_pure_leaf_frame(
      sexp(
        sexp(al_sym("lbl"), "f"),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
        sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}),
        sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      ),
      true,
      true,
      nullptr,
      nullptr
    ), sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_elide_pure_leaf_frame(
      sexp(
        sexp(al_sym("lbl"), "f"),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("bl"), "g"),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      ),
      true,
      true,
      nullptr,
      nullptr
    ), sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("bl"), "g"),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_elide_pure_leaf_frame(
      sexp(
        sexp(al_sym("lbl"), "f"),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      ),
      nullptr,
      true,
      nullptr,
      nullptr
    ), sexp(
      sexp(al_sym("lbl"), "f"),
      sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
      sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
      sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{1}),
      sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pair_ldst(
      sexp(
        sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-8}),
        sexp(al_sym("ret"))
      ),
      nullptr
    ), sexp(
      sexp(al_sym("ldp-off"), int64_t{1}, int64_t{2}, int64_t{29}, int64_t{-2}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pair_ldst(
      sexp(
        sexp(al_sym("str-d"), int64_t{0}, int64_t{31}, int64_t{16}),
        sexp(al_sym("str-d"), int64_t{1}, int64_t{31}, int64_t{24}),
        sexp(al_sym("ret"))
      ),
      nullptr
    ), sexp(
      sexp(al_sym("stp-d-off"), int64_t{0}, int64_t{1}, int64_t{31}, int64_t{2}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pair_ldst(
      sexp(
        sexp(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0}),
        sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{8}),
        sexp(al_sym("ret"))
      ),
      nullptr
    ), sexp(
      sexp(al_sym("ldr-x"), int64_t{0}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pair_ldst(
      sexp(
        sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
        sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{8}),
        sexp(al_sym("ret"))
      ),
      nullptr
    ), sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{0}),
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{8}),
      sexp(al_sym("ret"))
    )) &&
    al_equal(xa_be_a64_peep_pair_ldst(
      sexp(
        sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{512}),
        sexp(al_sym("ldr-x"), int64_t{2}, int64_t{0}, int64_t{520}),
        sexp(al_sym("ret"))
      ),
      nullptr
    ), sexp(
      sexp(al_sym("ldr-x"), int64_t{1}, int64_t{0}, int64_t{512}),
      sexp(al_sym("ldr-x"), int64_t{2}, int64_t{0}, int64_t{520}),
      sexp(al_sym("ret"))
    )));
}

/// Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup.
// local
[[nodiscard]] AlVal xa_be_a64_parse_ir(auto s) {
  return al_head(xa_std_parse_lisp(s));
}

/// Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
/// cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
/// orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
[[nodiscard]] AlVal xa_be_a64_scalar_peep_selftest() {
  return al_and(
    al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")), xa_be_a64_parse_ir("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))")),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")), xa_be_a64_parse_ir("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")), xa_be_a64_parse_ir("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")), xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")), xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))")),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_be_a64_peep_pair_ldst(
                          xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
                          nullptr
                        ), xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))")),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")), xa_be_a64_parse_ir("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")), xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))")),
                                [&]() -> AlVal {
                                  return al_and(
                                    [&]() -> AlVal {
                                      const auto ir_mul = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))"));
                                      const auto ir_cse = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))"));
                                      const auto ir_rt = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))"));
                                      return al_and(
                                        (!(al_truthy(xa_be_a64_ir_has_op_p(ir_mul, al_sym("and-bm"))))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_ir_has_exact_op_p(ir_cse, al_list(al_sym("mov-rr"), int64_t{1}, int64_t{0})),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_be_a64_ir_has_op_p(ir_rt, al_sym("cbz")),
                                                [&]() -> AlVal {
                                                  return xa_be_a64_ir_has_op_p(ir_rt, al_sym("cmp-i"));
                                                }
                                              );
                                            }
                                          );
                                        }
                                      );
                                    }(),
                                    [&]() -> AlVal {
                                      return xa_be_a64_scalar_peep_adv_selftest();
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

/// Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
/// target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
// local
[[nodiscard]] AlVal xa_be_a64_scalar_peep_adv_selftest() {
  const auto ir_jtb = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))"));
  const auto ir_x16 = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))"));
  const auto ir_rmv = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))"));
  const auto ir_ab = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))"));
  const auto ir_dt = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))"));
  const auto ir_sw = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))"));
  const auto ir_rl = xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))"));
  const auto ir_mv = xa_be_a64_peep_dce_retarget(
    xa_be_a64_parse_ir("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
    AlMap{},
    nullptr
  );
  const auto ir_fp_ldp = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
    nullptr
  );
  const auto ir_fp_init1 = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
    nullptr
  );
  const auto ir_fp_init2 = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
    nullptr
  );
  const auto ir_fp_init3 = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
    nullptr
  );
  const auto ir_fp_init4 = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
    nullptr
  );
  const auto ir_nil_ref1 = xa_be_a64_peep_post_loop(
    xa_be_a64_parse_ir("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
    AlMap{},
    nullptr
  );
  const auto ir_nil_ref2 = xa_be_a64_peep_post_loop(
    xa_be_a64_parse_ir("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
    AlMap{},
    nullptr
  );
  const auto ir_c16 = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
    nullptr
  );
  const auto ir_ov = xa_be_a64_peep_pair_ldst(
    xa_be_a64_parse_ir("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
    nullptr
  );
  const auto ir_blr = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))"));
  const auto ir_blx = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))"));
  const auto ir_ctu = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))"));
  return al_and(
    xa_be_a64_ir_has_exact_op_p(
      ir_jtb,
      al_list(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{16})
    ),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ir_has_exact_op_p(
          ir_x16,
          al_list(al_sym("add-i"), int64_t{16}, int64_t{0}, int64_t{16})
        ),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_ir_has_exact_op_p(
              ir_x16,
              al_list(al_sym("ldr-rx"), int64_t{3}, int64_t{16}, int64_t{4}, int64_t{3})
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ir_has_exact_op_p(ir_rmv, al_list(al_sym("cset"), int64_t{1}, "eq")),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_a64_ir_has_exact_op_p(
                      ir_ab,
                      al_list(al_sym("and-bm"), int64_t{16}, int64_t{3}, int64_t{63}, int64_t{0})
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_a64_ir_has_exact_op_p(ir_dt, al_list(al_sym("lbl"), int64_t{11})),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_be_a64_ir_has_exact_op_p(ir_sw, al_list(al_sym("cmp-r"), int64_t{16}, int64_t{16}))))),
                            [&]() -> AlVal {
                              return al_and(
                                xa_be_a64_ir_has_exact_op_p(ir_sw, al_list(al_sym("cmp-r"), int64_t{17}, int64_t{16})),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_be_a64_ir_has_exact_op_p(ir_rl, al_list(al_sym("mov-rr"), int64_t{5}, int64_t{2})),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xa_be_a64_ir_has_exact_op_p(ir_rl, al_list(al_sym("mov-rr"), int64_t{5}, int64_t{1})),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xa_be_a64_ir_has_exact_op_p(
                                              ir_mv,
                                              al_list(al_sym("movz"), int64_t{1}, int64_t{336}, int64_t{0})
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!(al_truthy(xa_be_a64_ir_has_op_p(ir_fp_ldp, al_sym("ldp-off"))))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_be_a64_ir_has_exact_op_p(
                                                      ir_fp_init1,
                                                      al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4})
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_be_a64_ir_has_exact_op_p(
                                                          ir_fp_init2,
                                                          al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4})
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_be_a64_ir_has_exact_op_p(
                                                              ir_fp_init3,
                                                              al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4})
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xa_be_a64_ir_has_exact_op_p(
                                                                  ir_fp_init4,
                                                                  al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4})
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_be_a64_ir_has_op_p(ir_nil_ref1, al_sym("tbnz")),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xa_be_a64_ir_has_op_p(ir_nil_ref2, al_sym("cmp-i")),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            (!(al_truthy(xa_be_a64_ir_has_op_p(ir_c16, al_sym("stp-off"))))),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_a64_ir_has_exact_op_p(
                                                                                  ir_ov,
                                                                                  al_list(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4})
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_a64_ir_has_exact_op_p(ir_blr, al_list(al_sym("lbl"), int64_t{11})),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xa_be_a64_ir_has_exact_op_p(ir_blx, al_list(al_sym("lbl"), int64_t{11})),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xa_be_a64_ir_has_exact_op_p(ir_ctu, al_list(al_sym("lbl"), int64_t{11})),
                                                                                            [&]() -> AlVal {
                                                                                              return (al_is_null(xa_be_a64_peep_fold_csel_op(
                                                                                                  sexp(al_sym("add-i"), int64_t{31}, int64_t{0}, int64_t{1}),
                                                                                                  sexp(al_sym("csel"), int64_t{1}, int64_t{31}, int64_t{2}, "eq")
                                                                                                )) &&
                                                                                                al_is_null(xa_be_a64_peep_fold_csel_op(
                                                                                                  sexp(al_sym("neg-r"), int64_t{31}, int64_t{0}),
                                                                                                  sexp(al_sym("csel"), int64_t{1}, int64_t{31}, int64_t{2}, "eq")
                                                                                                )) &&
                                                                                                al_is_null(xa_be_a64_peep_fold_csel_op(
                                                                                                  sexp(al_sym("mvn-r"), int64_t{31}, int64_t{0}),
                                                                                                  sexp(al_sym("csel"), int64_t{1}, int64_t{2}, int64_t{31}, "eq")
                                                                                                )));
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

/// Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name.
[[nodiscard]] AlVal xa_be_a64_p9_peep_selftest() {
  if (!al_truthy(xa_be_a64_fconst_selftest())) {
    throw std::runtime_error(al_str("a64 P9 f64 constant selftest failed"));
  } else if (!al_truthy(xa_be_a64_post_peep_selftest())) {
    throw std::runtime_error(al_str("a64 P9 post-RA peephole selftest failed"));
  } else if (!al_truthy(xa_be_a64_scalar_peep_selftest())) {
    throw std::runtime_error(al_str("a64 scalar codegen peephole selftest failed"));
  } else if (!al_truthy(xa_be_a64_nhr_selftest())) {
    throw std::runtime_error(al_str("a64 P9 NHR selftest failed"));
  } else {
    return true;
  }
}

/// True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`).
// local
[[nodiscard]] AlVal xa_be_a64_mul_1insn_imm_p(auto c) {
  if (al_equal(c, int64_t{0}) || al_equal(c, int64_t{1}) || al_equal(c, int64_t{-1})) {
    return true;
  } else if ((c >= int64_t{2}) && (c <= int64_t{576460752303423489LL})) {
    return (((c <= int64_t{576460752303423488LL}) && ((c & al_fx_sub(c, int64_t{1})) == int64_t{0})) ||
      ((c > int64_t{2}) && ((al_fx_sub(c, int64_t{1}) & al_fx_sub(c, int64_t{2})) == int64_t{0})));
  } else if ((c <= int64_t{-3}) && (c >= int64_t{-576460752303423487LL})) {
    const auto m = al_fx_sub(int64_t{1}, c);
    return ((m & al_fx_sub(m, int64_t{1})) == int64_t{0});
  } else {
    return nullptr;
  }
}

// local
[[nodiscard]] int64_t xa_be_a64_hc_imm_weight(auto op, auto idx, auto c) {
  if ((!al_is_int(c)) || al_is_f64(c)) {
    return int64_t{0};
  } else if (al_equal(op, "l.mul") || al_equal(op, "l.umulh") || al_equal(op, "l.mulh")) {
    if (al_equal(op, "l.mul") && al_truthy(xa_be_a64_mul_1insn_imm_p(c))) {
      return int64_t{0};
    } else if ((!(al_equal(op, "l.mul"))) && (!(idx == int64_t{1}))) {
      return int64_t{0};
    } else if ((c < int64_t{0}) || (c > int64_t{65535})) {
      return int64_t{8};
    } else if (c > int64_t{1}) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  } else if ((al_equal(op, "l.udiv") || al_equal(op, "l.sdiv")) && (idx == int64_t{0})) {
    if ((c < int64_t{0}) || (c > int64_t{65535})) {
      return int64_t{6};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne")) {
    if ((c >= int64_t{0}) && (c <= int64_t{4095})) {
      return int64_t{0};
    } else if ((c >= int64_t{-4095}) &&
      (c < int64_t{0}) &&
      (!(al_equal(op, "l.sub") && (idx == int64_t{0})))) {
      return int64_t{0};
    } else if ((c < int64_t{0}) || (c > int64_t{65535})) {
      return int64_t{6};
    } else {
      return int64_t{2};
    }
  } else if (al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor")) {
    if (al_equal(c, int64_t{0}) ||
      al_equal(c, int64_t{-1}) ||
      (!al_is_null(xa_be_a64_encode_bitmask(c)))) {
      return int64_t{0};
    } else if ((c < int64_t{0}) || (c > int64_t{65535})) {
      return int64_t{6};
    } else {
      return int64_t{2};
    }
  } else {
    return int64_t{0};
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_add_cnt(auto c, int64_t w, auto cnt_m, auto ks) {
  if (w <= int64_t{0}) {
    return al_cons(cnt_m, ks);
  } else {
    const auto prev = al_if(al_has(cnt_m, c), [&]() { return al_get(cnt_m, c); }, [&]() { return int64_t{0}; });
    const auto nks = al_if((prev == int64_t{0}), [&]() { return al_cons(c, ks); }, [&]() { return ks; });
    return al_cons(al_put(cnt_m, c, al_fx_add(prev, w)), nks);
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_count_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto cnt_m, auto ks) {
  if (i >= n) {
    return al_cons(cnt_m, ks);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto i64_ok = (al_is_pair(dsts) &&
      (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") ||
        (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "b1") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64") &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl)), "i64"))));
    if ((!al_truthy(i64_ok)) ||
      (!al_is_pair(args)) ||
      (!al_is_pair(al_tail(args))) ||
      (al_equal(op, "l.add") &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))) {
      return xa_be_a64_hc_count_insts(insts, al_fx_add(i, int64_t{1}), n, valtbl, cnt_m, ks);
    } else {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto r0 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i"))) {
          return xa_be_a64_hc_add_cnt(
            xa_air_v_op_arg1(a0),
            xa_be_a64_hc_imm_weight(op, int64_t{0}, xa_air_v_op_arg1(a0)),
            cnt_m,
            ks
          );
        } else {
          return al_cons(cnt_m, ks);
        }
      }();
      const auto r1 = [&]() -> AlVal {
        if (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i"))) {
          return xa_be_a64_hc_add_cnt(
            xa_air_v_op_arg1(a1),
            xa_be_a64_hc_imm_weight(op, int64_t{1}, xa_air_v_op_arg1(a1)),
            al_head(r0),
            al_tail(r0)
          );
        } else {
          return r0;
        }
      }();
      return xa_be_a64_hc_count_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        al_head(r1),
        al_tail(r1)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_count_blks(auto bids, auto bm, auto valtbl, auto cnt_m, auto ks) {
  if (al_is_null(bids)) {
    return al_cons(cnt_m, ks);
  } else {
    const auto iv = al_get(bm, al_head(bids));
    const auto r = xa_be_a64_hc_count_insts(iv, int64_t{0}, al_len(iv), valtbl, cnt_m, ks);
    return xa_be_a64_hc_count_blks(al_tail(bids), bm, valtbl, al_head(r), al_tail(r));
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_pick_best(auto ks, auto cnt_m, auto taken, auto best_k, int64_t best_w) {
  if (al_is_null(ks)) {
    return best_k;
  } else {
    const auto k = al_head(ks);
    const auto w = al_get(cnt_m, k);
    if ((!(al_has(taken, k))) && (w > best_w)) {
      return xa_be_a64_hc_pick_best(al_tail(ks), cnt_m, taken, k, w);
    } else {
      return xa_be_a64_hc_pick_best(al_tail(ks), cnt_m, taken, best_k, best_w);
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_pick_n(auto ks, auto cnt_m, auto valtbl, int64_t rem, int64_t id, auto km, auto ins_acc) {
  if (rem <= int64_t{0}) {
    return al_list(km, al_reverse(ins_acc), id);
  } else {
    const auto bk = xa_be_a64_hc_pick_best(ks, cnt_m, km, nullptr, int64_t{3});
    if (al_is_null(bk)) {
      return al_list(km, al_reverse(ins_acc), id);
    } else {
      const auto fr = xa_air_opt_fresh_var("_a64k_", id, valtbl);
      const auto vn = al_head(fr);
      const auto mi = xa_air_mk_inst(
        al_list(al_list(vn, "i64")),
        "l.add",
        al_list(al_list(al_sym("imm-i"), bk), al_list(al_sym("imm-i"), int64_t{0})),
        nullptr,
        nullptr,
        nullptr
      );
      return xa_be_a64_hc_pick_n(
        ks,
        cnt_m,
        valtbl,
        al_fx_sub(rem, int64_t{1}),
        al_tail(fr),
        al_put(km, bk, vn),
        al_cons(mi, ins_acc)
      );
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto valtbl, auto km, auto acc, auto chg) {
  if (i >= n) {
    if (al_truthy(chg)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto i64_ok = (al_is_pair(dsts) &&
      (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "i64") ||
        (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "b1") &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{0}, args), valtbl)), "i64") &&
          al_equal(al_str(xa_air_v_op_type(al_nth(int64_t{1}, args), valtbl)), "i64"))));
    if ((!al_truthy(i64_ok)) ||
      (!al_is_pair(args)) ||
      (!al_is_pair(al_tail(args))) ||
      (al_equal(op, "l.add") &&
        al_equal(al_nth(int64_t{1}, args), sexp(al_sym("imm-i"), int64_t{0})))) {
      return xa_be_a64_hc_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        km,
        al_cons(ins, acc),
        chg
      );
    } else {
      const auto a0 = al_nth(int64_t{0}, args);
      const auto a1 = al_nth(int64_t{1}, args);
      const auto h0 = (al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
        (xa_be_a64_hc_imm_weight(op, int64_t{0}, xa_air_v_op_arg1(a0)) > int64_t{0}) &&
        al_has(km, xa_air_v_op_arg1(a0)));
      const auto h1 = (al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
        (xa_be_a64_hc_imm_weight(op, int64_t{1}, xa_air_v_op_arg1(a1)) > int64_t{0}) &&
        al_has(km, xa_air_v_op_arg1(a1)));
      if (al_truthy(h0) || al_truthy(h1)) {
        const auto na0 = al_if(al_truthy(h0), [&]() { return al_list(al_sym("var"), al_get(km, xa_air_v_op_arg1(a0))); }, [&]() { return a0; });
        const auto na1 = al_if(al_truthy(h1), [&]() { return al_list(al_sym("var"), al_get(km, xa_air_v_op_arg1(a1))); }, [&]() { return a1; });
        const auto nins = xa_air_mk_inst(
          dsts,
          xa_air_inst_op(ins),
          al_cons(na0, al_cons(na1, al_tail(al_tail(args)))),
          xa_air_inst_facts(ins),
          xa_air_inst_src(ins),
          xa_air_inst_attrs(ins)
        );
        return xa_be_a64_hc_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          km,
          al_cons(nins, acc),
          true
        );
      } else {
        return xa_be_a64_hc_rw_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          km,
          al_cons(ins, acc),
          chg
        );
      }
    }
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_rw_blks(auto bids, auto bm, auto valtbl, auto km) {
  if (al_is_null(bids)) {
    return bm;
  } else {
    const auto b = al_head(bids);
    const auto iv = al_get(bm, b);
    const auto nv = xa_be_a64_hc_rw_insts(iv, int64_t{0}, al_len(iv), valtbl, km, nullptr, nullptr);
    return xa_be_a64_hc_rw_blks(
      al_tail(bids),
      al_if(al_is_null(nv), [&]() { return bm; }, [&]() { return al_put(bm, b, nv); }),
      valtbl,
      km
    );
  }
}

/// Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`.
// local
[[nodiscard]] AlVal xa_be_a64_hc_append_pre(auto pv, auto blk, auto pins) {
  const auto n = al_len(pv);
  const auto tm = xa_air_blk_term(blk);
  const auto br_var = [&]() -> AlVal {
    if ((n > int64_t{0}) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      al_is_pair(xa_air_term_args(tm)) &&
      al_eq(xa_air_v_op_tag(al_head(xa_air_term_args(tm))), al_sym("var"))) {
      return xa_air_v_op_arg1(al_head(xa_air_term_args(tm)));
    } else {
      return nullptr;
    }
  }();
  const auto last = al_if(al_is_null(br_var), [&]() { return nullptr; }, [&]() { return al_vec_ref(pv, al_fx_sub(n, int64_t{1})); });
  const auto ldsts = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(last); });
  const auto keep_last = ((!al_is_null(br_var)) &&
    al_is_pair(ldsts) &&
    al_is_null(al_tail(ldsts)) &&
    al_equal(al_nth(int64_t{0}, al_head(ldsts)), br_var) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(ldsts))), "b1"));
  if (al_truthy(keep_last)) {
    return xa_air_opt_licm_vec_append(
      pv,
      int64_t{0},
      al_fx_sub(n, int64_t{1}),
      xa_append_fast(pins, al_list(last)),
      nullptr
    );
  } else {
    return xa_air_opt_licm_vec_append(pv, int64_t{0}, n, pins, nullptr);
  }
}

// local
[[nodiscard]] AlVal xa_be_a64_hc_loops(auto hdrs, auto hm, auto preds_m, auto rn, auto rpo, auto blocks, auto blkidx, auto valtbl, auto bm, auto entry_ins, int64_t id, auto chg) {
  if (al_is_null(hdrs)) {
    return al_list(bm, entry_ins, id, chg);
  } else {
    const auto h = al_head(hdrs);
    const auto li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl);
    const auto bids = al_nth(int64_t{1}, li);
    const auto pre = al_nth(int64_t{2}, li);
    if (al_is_null(pre) || (!(al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm))))) {
      return xa_be_a64_hc_loops(
        al_tail(hdrs),
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm,
        entry_ins,
        id,
        chg
      );
    } else {
      const auto cr = xa_be_a64_hc_count_blks(bids, bm, valtbl, AlMap{}, nullptr);
      const auto pr = xa_be_a64_hc_pick_n(al_tail(cr), al_head(cr), valtbl, int64_t{6}, id, AlMap{}, nullptr);
      const auto km = al_nth(int64_t{0}, pr);
      const auto pins = al_nth(int64_t{1}, pr);
      const auto id1 = al_nth(int64_t{2}, pr);
      if (al_is_null(pins)) {
        return xa_be_a64_hc_loops(
          al_tail(hdrs),
          hm,
          preds_m,
          rn,
          rpo,
          blocks,
          blkidx,
          valtbl,
          bm,
          entry_ins,
          id1,
          chg
        );
      } else {
        const auto bm1 = xa_be_a64_hc_rw_blks(bids, bm, valtbl, km);
        if (al_eq(pre, al_sym("entry"))) {
          return xa_be_a64_hc_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            bm1,
            xa_append_fast(entry_ins, pins),
            id1,
            true
          );
        } else {
          const auto pv = al_get(bm1, pre);
          const auto npv = xa_be_a64_hc_append_pre(pv, al_vec_ref(blocks, pre), pins);
          return xa_be_a64_hc_loops(
            al_tail(hdrs),
            hm,
            preds_m,
            rn,
            rpo,
            blocks,
            blkidx,
            valtbl,
            al_put(bm1, pre, npv),
            entry_ins,
            id1,
            true
          );
        }
      }
    }
  }
}

/// Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64.
[[nodiscard]] AlVal xa_be_a64_hoist_loop_consts(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if ((nb <= int64_t{1}) ||
    al_is_null(blkidx) ||
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "isr")) ||
    (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb)) ||
    al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(int64_t{0}, nb, nullptr), blocks))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
    if (al_len(hm) == int64_t{0}) {
      return fn;
    } else {
      const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
      const auto bm0 = xa_air_opt_licm_bm_init(blocks, int64_t{0}, nb, AlMap{});
      const auto hdrs = xa_air_opt_licm_headers(rpo, hm, nullptr);
      const auto res = xa_be_a64_hc_loops(
        hdrs,
        hm,
        preds_m,
        rn,
        rpo,
        blocks,
        blkidx,
        valtbl,
        bm0,
        nullptr,
        int64_t{0},
        nullptr
      );
      if (!(al_truthy(al_nth(int64_t{3}, res)))) {
        return fn;
      } else {
        const auto blks = xa_air_opt_licm_blks_from_bm(blocks, int64_t{0}, nb, al_nth(int64_t{0}, res), nullptr);
        const auto blks2 = al_if(al_is_null(al_nth(int64_t{1}, res)), [&]() { return blks; }, [&]() { return xa_air_opt_licm_entry_pre(blks, al_nth(int64_t{1}, res), blkidx, valtbl); });
        return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2));
      }
    }
  }
}

/// Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
/// emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
/// xa-be-a64-own-step; nil when not `ev-p`.
[[nodiscard]] AlVal xa_be_a64_own_chain(auto ev_p, auto o0, auto irs) {
  if (!al_truthy(ev_p)) {
    return nullptr;
  } else if (al_is_null(irs) || al_is_null(al_tail(irs))) {
    return o0;
  } else {
    return xa_be_a64_own_chain(
      ev_p,
      xa_be_a64_own_step(al_head(irs), o0, al_head(al_tail(irs))),
      al_tail(irs)
    );
  }
}

/// Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
/// each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
/// assigned by xa-be-a64-own-runs.
[[nodiscard]] AlVal xa_be_a64_own_step(auto in, auto oin, auto out) {
  if (al_eq(in, out)) {
    return oin;
  } else {
    const auto iv = xa_air_list_to_vec(in);
    const auto ov = xa_air_list_to_vec(oin);
    const auto xv = xa_air_list_to_vec(out);
    const auto m = xa_air_list_to_vec(xa_be_a64_own_match(xv, int64_t{0}, al_len(xv), iv, int64_t{0}, al_len(iv), nullptr));
    return xa_be_a64_own_runs(
      m,
      int64_t{0},
      al_len(m),
      xv,
      iv,
      ov,
      int64_t{-1},
      xa_be_a64_own_used(m, int64_t{0}, al_len(m), AlMap{}),
      nullptr
    );
  }
}

/// Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
/// object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
/// cursor (code a pass moved up; the cursor stays), else -1 (a new object).
[[nodiscard]] AlVal xa_be_a64_own_match(auto xv, auto j, auto n, auto iv, auto p, auto ni, auto acc) {
  if (j >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_at(xv, j);
    const auto w = al_if((al_fx_add(p, int64_t{128}) < ni), [&]() { return al_fx_add(p, int64_t{128}); }, [&]() { return ni; });
    const auto q0 = xa_be_a64_ev_find(ins, iv, p, w);
    const auto q1 = al_if((q0 >= int64_t{0}), [&]() { return q0; }, [&]() { return xa_be_a64_ev_find(ins, iv, w, ni); });
    const auto q = al_if((q1 >= int64_t{0}), [&]() { return q1; }, [&]() { return xa_be_a64_ev_find(ins, iv, int64_t{0}, p); });
    return xa_be_a64_own_match(
      xv,
      al_fx_add(j, int64_t{1}),
      n,
      iv,
      al_if((q1 >= int64_t{0}), [&]() { return al_fx_add(q1, int64_t{1}); }, [&]() { return p; }),
      ni,
      al_cons(q, acc)
    );
  }
}

/// Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code).
[[nodiscard]] AlVal xa_be_a64_own_used(auto m, auto j, auto n, auto acc) {
  if (j >= n) {
    return acc;
  } else if (al_at(m, j) >= int64_t{0}) {
    return xa_be_a64_own_used(m, al_fx_add(j, int64_t{1}), n, al_put(acc, al_at(m, j), true));
  } else {
    return xa_be_a64_own_used(m, al_fx_add(j, int64_t{1}), n, acc);
  }
}

/// Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
/// `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
/// reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
/// that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
[[nodiscard]] AlVal xa_be_a64_own_runs(auto m, auto j, auto n, auto xv, auto iv, auto ov, auto pa, auto used, auto acc) {
  if (j >= n) {
    return al_reverse(acc);
  } else if (al_at(m, j) >= int64_t{0}) {
    return xa_be_a64_own_runs(
      m,
      al_fx_add(j, int64_t{1}),
      n,
      xv,
      iv,
      ov,
      al_if((al_at(m, j) > pa), [&]() { return al_at(m, j); }, [&]() { return pa; }),
      used,
      al_cons(al_at(ov, al_at(m, j)), acc)
    );
  } else {
    const auto e = xa_be_a64_own_run_end(m, j, n);
    const auto qb = al_if((e < n), [&]() { return xa_be_a64_own_next_fwd(m, e, n, pa, al_len(ov)); }, [&]() { return al_len(ov); });
    const auto dv = xa_air_list_to_vec(xa_be_a64_own_unused(al_fx_sub(qb, int64_t{1}), pa, used, nullptr));
    const auto nd = al_len(dv);
    const auto one = al_if((nd > int64_t{0}), [&]() { return xa_be_a64_own_uniq(ov, dv, int64_t{0}, al_at(ov, al_at_c<0>(dv))); }, [&]() { return nullptr; });
    return xa_be_a64_own_runs(
      m,
      e,
      n,
      xv,
      iv,
      ov,
      pa,
      used,
      xa_be_a64_own_new_run(
        xv,
        j,
        j,
        e,
        iv,
        ov,
        dv,
        ((nd == al_fx_sub(e, j)) ? int64_t{0} : int64_t{-1}),
        al_if((al_is_null(one) || (al_fx_sub(e, j) > al_fx_add(al_fx_mul(int64_t{2}, nd), int64_t{2}))), [&]() { return nullptr; }, [&]() { return al_head(one); }),
        acc,
        (al_fx_sub(e, j) > al_fx_add(al_fx_mul(int64_t{2}, nd), int64_t{2}))
      )
    );
  }
}

/// Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
/// gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
/// `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
/// appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
/// it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
/// takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
/// instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
/// an owner).
[[nodiscard]] AlVal xa_be_a64_own_new_run(auto xv, auto j0, auto j, auto e, auto iv, auto ov, auto dv, auto i, auto one, auto acc, auto long_p) {
  if (j >= e) {
    return acc;
  } else {
    const auto ins = al_at(xv, j);
    const auto po = al_if(al_is_pair(acc), [&]() { return al_head(acc); }, [&]() { return nullptr; });
    return xa_be_a64_own_new_run(
      xv,
      j0,
      al_fx_add(j, int64_t{1}),
      e,
      iv,
      ov,
      dv,
      al_if((i >= int64_t{0}), [&]() { return al_fx_add(i, int64_t{1}); }, [&]() { return i; }),
      one,
      al_cons([&]() -> AlVal {
        if (al_eq(al_head(ins), al_sym("lbl"))) {
          return nullptr;
        } else if (al_truthy(xa_be_a64_ev_br_p(ins))) {
          if ((!al_truthy(long_p)) && (al_fx_sub(e, j0) == int64_t{1}) && (al_len(dv) > int64_t{1})) {
            return xa_be_a64_own_br_owner(iv, ov, dv, po);
          } else {
            return nullptr;
          }
        } else if ((al_fx_add(j, int64_t{1}) < e) &&
          al_truthy(al_member(al_head(al_at(xv, al_fx_add(j, int64_t{1}))), sexp(al_sym("cmp-i"), al_sym("cmp-r"), al_sym("cmn-i"), al_sym("tst-bm")))) &&
          al_is_pair(xa_be_a64_ev_dst_regs(ins)) &&
          al_truthy(xa_be_a64_ev_scratch_only_p(xa_be_a64_ev_dst_regs(ins)))) {
          return nullptr;
        } else if (al_truthy(al_member(al_head(ins), sexp(al_sym("csel"), al_sym("csinc"), al_sym("csinv"), al_sym("csneg")))) &&
          al_truthy(xa_be_a64_own_all_lbls_p(iv, dv, int64_t{0})) &&
          al_is_vec(po) &&
          (!al_truthy(al_at_c<2>(po))) &&
          (al_at_c<0>(po) >= int64_t{0})) {
          return po;
        } else if ((i >= int64_t{0}) && al_eq(al_head(al_at(iv, al_at(dv, i))), al_head(ins))) {
          return al_at(ov, al_at(dv, i));
        } else if (!al_is_null(one)) {
          return one;
        } else if (al_len(dv) == int64_t{0}) {
          return nullptr;
        } else if (al_truthy(long_p) &&
          (xa_be_a64_own_nth_op(al_head(ins), iv, dv, int64_t{0}, int64_t{0}) < int64_t{0})) {
          return nullptr;
        } else {
          return al_at(ov, xa_be_a64_own_source(
            ins,
            iv,
            dv,
            xa_be_a64_own_op_count(xv, j0, j, al_head(ins), int64_t{0})
          ));
        }
      }(), acc),
      long_p
    );
  }
}

/// True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`).
[[nodiscard]] AlVal xa_be_a64_own_all_lbls_p(auto iv, auto dv, auto i) {
  if (i >= al_len(dv)) {
    return true;
  } else if (!(al_eq(al_head(al_at(iv, al_at(dv, i))), al_sym("lbl")))) {
    return nullptr;
  } else {
    return xa_be_a64_own_all_lbls_p(iv, dv, al_fx_add(i, int64_t{1}));
  }
}

/// Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
/// sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
[[nodiscard]] AlVal xa_be_a64_own_br_owner(auto iv, auto ov, auto dv, auto po) {
  const auto pblk = al_if((al_is_vec(po) && (!al_truthy(al_at_c<2>(po))) && (al_at_c<0>(po) >= int64_t{0})), [&]() { return al_at_c<0>(po); }, [&]() { return int64_t{-1}; });
  const auto same = al_if((pblk >= int64_t{0}), [&]() { return xa_be_a64_own_last_br_blk(iv, ov, dv, al_len(dv), pblk); }, [&]() { return nullptr; });
  if (!al_is_null(same)) {
    return same;
  } else {
    return xa_be_a64_own_uniq_br(iv, ov, dv, int64_t{0}, al_len(dv), nullptr);
  }
}

/// Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil.
[[nodiscard]] AlVal xa_be_a64_own_last_br_blk(auto iv, auto ov, auto dv, auto e, auto blk) {
  if (e <= int64_t{0}) {
    return nullptr;
  } else {
    const auto k = al_at(dv, al_fx_sub(e, int64_t{1}));
    const auto o = al_at(ov, k);
    if (al_truthy(xa_be_a64_ev_br_p(al_at(iv, k))) &&
      al_is_vec(o) &&
      (!al_truthy(al_at_c<2>(o))) &&
      (al_at_c<0>(o) == blk)) {
      return o;
    } else {
      return xa_be_a64_own_last_br_blk(iv, ov, dv, al_fx_sub(e, int64_t{1}), blk);
    }
  }
}

/// Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil.
[[nodiscard]] AlVal xa_be_a64_own_uniq_br(auto iv, auto ov, auto dv, auto i, auto n, auto best) {
  if (i >= n) {
    return best;
  } else {
    const auto k = al_at(dv, i);
    const auto o = al_at(ov, k);
    if (al_truthy(xa_be_a64_ev_br_p(al_at(iv, k))) &&
      al_is_vec(o) &&
      (!al_truthy(al_at_c<2>(o))) &&
      (al_at_c<0>(o) >= int64_t{0})) {
      if (al_is_null(best) || (al_at_c<0>(o) == al_at_c<0>(best))) {
        return xa_be_a64_own_uniq_br(iv, ov, dv, al_fx_add(i, int64_t{1}), n, o);
      } else {
        return nullptr;
      }
    } else {
      return xa_be_a64_own_uniq_br(iv, ov, dv, al_fx_add(i, int64_t{1}), n, best);
    }
  }
}

/// True when every register name of `rs` is the scratch `x16` or `x17`.
[[nodiscard]] AlVal xa_be_a64_ev_scratch_only_p(auto rs) {
  if (al_is_null(rs)) {
    return true;
  } else if (al_truthy(al_member(al_head(rs), sexp("x16", "x17")))) {
    return xa_be_a64_ev_scratch_only_p(al_tail(rs));
  } else {
    return nullptr;
  }
}

/// Number of the instructions of xv[j, e) with opcode `op`, plus `k`.
[[nodiscard]] AlVal xa_be_a64_own_op_count(auto xv, auto j, auto e, auto op, auto k) {
  if (j >= e) {
    return k;
  } else if (al_eq(al_head(al_at(xv, j)), op)) {
    return xa_be_a64_own_op_count(xv, al_fx_add(j, int64_t{1}), e, op, al_fx_add(k, int64_t{1}));
  } else {
    return xa_be_a64_own_op_count(xv, al_fx_add(j, int64_t{1}), e, op, k);
  }
}

/// Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`.
[[nodiscard]] AlVal xa_be_a64_own_unused(auto i, auto lo, auto used, auto acc) {
  if (i <= lo) {
    return acc;
  } else if (al_has(used, i)) {
    return xa_be_a64_own_unused(al_fx_sub(i, int64_t{1}), lo, used, acc);
  } else {
    return xa_be_a64_own_unused(al_fx_sub(i, int64_t{1}), lo, used, al_cons(i, acc));
  }
}

/// Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
/// move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
/// computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
/// same register (a forwarded reload); else the `nth`
/// instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
/// computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
/// instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
/// register (a pair load of two loads, a fused move), else the first.
[[nodiscard]] AlVal xa_be_a64_own_source(auto ins, auto iv, auto dv, auto nth) {
  const auto ds = xa_be_a64_ev_dst_regs(ins);
  const auto kw = al_if(al_is_null(ds), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_own_last_writes(al_head(ds), iv, dv, al_len(dv)); });
  const auto km0 = al_if(al_is_pair(al_tail(al_tail(ins))), [&]() { return xa_be_a64_own_same_tail(ins, iv, dv, al_len(dv)); }, [&]() { return int64_t{-1}; });
  const auto km = [&]() -> AlVal {
    if (km0 >= int64_t{0}) {
      return km0;
    } else if (al_is_pair(al_tail(al_tail(al_tail(ins)))) &&
      al_truthy(al_member(al_head(ins), sexp(
        al_sym("add-i"),
        al_sym("sub-i"),
        al_sym("adds-i"),
        al_sym("subs-i"),
        al_sym("add-i12"),
        al_sym("sub-i12"),
        al_sym("ldur-x"),
        al_sym("ldr-x"),
        al_sym("ldur-w"),
        al_sym("ldr-w"),
        al_sym("ldur-d"),
        al_sym("ldr-d"),
        al_sym("ubfm"),
        al_sym("sbfm"),
        al_sym("and-bm"),
        al_sym("orr-bm"),
        al_sym("eor-bm"),
        al_sym("tst-bm")
      )))) {
      return xa_be_a64_own_same_imm(ins, iv, dv, al_len(dv));
    } else {
      return int64_t{-1};
    }
  }();
  const auto k0 = xa_be_a64_own_nth_op(al_head(ins), iv, dv, int64_t{0}, nth);
  const auto k = al_if((k0 >= int64_t{0}), [&]() { return k0; }, [&]() { return xa_be_a64_own_last_op(al_head(ins), iv, dv, al_len(dv)); });
  if (al_truthy(al_member(al_head(ins), sexp(al_sym("mov-rr"), al_sym("fmov-dd")))) &&
    (kw >= int64_t{0})) {
    return kw;
  } else if ((kw >= int64_t{0}) && al_equal(al_at(iv, kw), ins)) {
    return kw;
  } else if (km0 >= int64_t{0}) {
    return km0;
  } else if ((kw >= int64_t{0}) && al_eq(al_head(al_at(iv, kw)), al_head(ins))) {
    return kw;
  } else if (km >= int64_t{0}) {
    return km;
  } else if (k >= int64_t{0}) {
    return k;
  } else if (kw >= int64_t{0}) {
    return kw;
  } else {
    return al_at_c<0>(dv);
  }
}

/// Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_same_tail(auto ins, auto iv, auto dv, auto e) {
  if (e <= int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto prev = al_at(iv, al_at(dv, al_fx_sub(e, int64_t{1})));
    if (al_eq(al_head(prev), al_head(ins)) &&
      al_equal(al_tail(al_tail(prev)), al_tail(al_tail(ins)))) {
      return al_at(dv, al_fx_sub(e, int64_t{1}));
    } else {
      return xa_be_a64_own_same_tail(ins, iv, dv, al_fx_sub(e, int64_t{1}));
    }
  }
}

/// Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_same_imm(auto ins, auto iv, auto dv, auto e) {
  if (e <= int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto prev = al_at(iv, al_at(dv, al_fx_sub(e, int64_t{1})));
    if (al_eq(al_head(prev), al_head(ins)) &&
      al_is_pair(al_tail(al_tail(al_tail(prev)))) &&
      al_equal(al_tail(al_tail(al_tail(prev))), al_tail(al_tail(al_tail(ins))))) {
      return al_at(dv, al_fx_sub(e, int64_t{1}));
    } else {
      return xa_be_a64_own_same_imm(ins, iv, dv, al_fx_sub(e, int64_t{1}));
    }
  }
}

/// Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_nth_op(auto op, auto iv, auto dv, auto i, auto k) {
  if (i >= al_len(dv)) {
    return int64_t{-1};
  } else if (!(al_eq(al_head(al_at(iv, al_at(dv, i))), op))) {
    return xa_be_a64_own_nth_op(op, iv, dv, al_fx_add(i, int64_t{1}), k);
  } else if (k == int64_t{0}) {
    return al_at(dv, i);
  } else {
    return xa_be_a64_own_nth_op(op, iv, dv, al_fx_add(i, int64_t{1}), al_fx_sub(k, int64_t{1}));
  }
}

/// Input index of the last of dv[0, e) with opcode `op`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_last_op(auto op, auto iv, auto dv, auto e) {
  if (e <= int64_t{0}) {
    return int64_t{-1};
  } else if (al_eq(al_head(al_at(iv, al_at(dv, al_fx_sub(e, int64_t{1})))), op)) {
    return al_at(dv, al_fx_sub(e, int64_t{1}));
  } else {
    return xa_be_a64_own_last_op(op, iv, dv, al_fx_sub(e, int64_t{1}));
  }
}

/// Input index of the last of dv[0, e) writing register `r`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_last_writes(auto r, auto iv, auto dv, auto e) {
  if (e <= int64_t{0}) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_writes_p(al_at(iv, al_at(dv, al_fx_sub(e, int64_t{1}))), r))) {
    return al_at(dv, al_fx_sub(e, int64_t{1}));
  } else {
    return xa_be_a64_own_last_writes(r, iv, dv, al_fx_sub(e, int64_t{1}));
  }
}

/// End of the run of -1 entries of m starting at j (below n).
[[nodiscard]] AlVal xa_be_a64_own_run_end(auto m, auto j, auto n) {
  if ((j >= n) || (al_at(m, j) >= int64_t{0})) {
    return j;
  } else {
    return xa_be_a64_own_run_end(m, al_fx_add(j, int64_t{1}), n);
  }
}

/// Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`.
[[nodiscard]] AlVal xa_be_a64_own_next_fwd(auto m, auto j, auto n, auto pa, auto ni) {
  if (j >= n) {
    return ni;
  } else if (al_at(m, j) > pa) {
    return al_at(m, j);
  } else {
    return xa_be_a64_own_next_fwd(m, al_fx_add(j, int64_t{1}), n, pa, ni);
  }
}

/// `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil.
[[nodiscard]] AlVal xa_be_a64_own_uniq(auto ov, auto dv, auto i, auto o) {
  if (i >= al_len(dv)) {
    return al_list(o);
  } else if (al_equal(al_at(ov, al_at(dv, i)), o)) {
    return xa_be_a64_own_uniq(ov, dv, al_fx_add(i, int64_t{1}), o);
  } else {
    return nullptr;
  }
}

/// `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
/// `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
[[nodiscard]] AlVal xa_be_a64_ev_split(auto ir, auto blk, auto idx, auto cold_p, auto seen, auto clean, auto owners) {
  if (al_is_null(ir)) {
    return al_cons(al_reverse(clean), al_reverse(owners));
  } else {
    const auto ins = al_head(ir);
    if (!(al_eq(al_head(ins), al_sym("air-mark")))) {
      return xa_be_a64_ev_split(
        al_tail(ir),
        blk,
        idx,
        cold_p,
        seen,
        al_cons(ins, clean),
        al_cons(al_if(al_truthy(seen), [&]() { return std::vector<AlVal>{blk, idx, cold_p}; }, [&]() { return al_sym("pro"); }), owners)
      );
    } else if (al_eq(al_nth(int64_t{1}, ins), al_sym("cold"))) {
      return xa_be_a64_ev_split(al_tail(ir), int64_t{-1}, int64_t{-1}, true, true, clean, owners);
    } else if (al_nth(int64_t{1}, ins) < int64_t{0}) {
      return xa_be_a64_ev_split(
        al_tail(ir),
        al_fx_sub(int64_t{-1}, al_nth(int64_t{1}, ins)),
        int64_t{0},
        cold_p,
        true,
        clean,
        owners
      );
    } else {
      return xa_be_a64_ev_split(
        al_tail(ir),
        blk,
        al_nth(int64_t{1}, ins),
        cold_p,
        true,
        clean,
        owners
      );
    }
  }
}

/// The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`.
[[nodiscard]] AlVal xa_be_a64_ev_strip_em(auto ev_p, auto em) {
  if (al_truthy(ev_p)) {
    return al_cons(al_head(xa_be_a64_ev_split(
      al_head(em),
      int64_t{-1},
      int64_t{-1},
      nullptr,
      nullptr,
      nullptr,
      nullptr
    )), al_tail(em));
  } else {
    return em;
  }
}

/// Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
/// xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
[[nodiscard]] AlVal xa_be_a64_ev_payload(auto ev_p, auto ir_list, auto cmod, auto meta, auto bind) {
  if (al_truthy(ev_p)) {
    return al_list(
      ir_list,
      cmod,
      meta,
      xa_be_a64_csp_bind_ev(ir_list, bind, xa_cmod_xcmdata(cmod)),
      al_at_c<0>(bind)
    );
  } else {
    return al_list(ir_list, cmod, meta);
  }
}

/// Index in ev[lo, hi) of the object `eq` to `ins`, or -1.
[[nodiscard]] AlVal xa_be_a64_ev_find(auto ins, auto ev, auto lo, auto hi) {
  if (lo >= hi) {
    return int64_t{-1};
  } else if (al_eq(al_at(ev, lo), ins)) {
    return lo;
  } else {
    return xa_be_a64_ev_find(ins, ev, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment.
[[nodiscard]] AlVal xa_be_a64_ev_reg_op_p(auto op) {
  return al_member(op, sexp(
    al_sym("mov-rr"),
    al_sym("cmp-r"),
    al_sym("cmn-r"),
    al_sym("tst-r"),
    al_sym("smulh"),
    al_sym("umulh"),
    al_sym("sdiv"),
    al_sym("udiv"),
    al_sym("madd"),
    al_sym("msub"),
    al_sym("lslv"),
    al_sym("lsrv"),
    al_sym("asrv"),
    al_sym("rorv"),
    al_sym("fmov-dd"),
    al_sym("fmov-xd"),
    al_sym("fmov-dx"),
    al_sym("fadd-d"),
    al_sym("fsub-d"),
    al_sym("fmul-d"),
    al_sym("fdiv-d"),
    al_sym("fcmp-d")
  ));
}

/// Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
/// ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
/// of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
/// (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
/// labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
[[nodiscard]] AlVal xa_be_a64_ev_sw_prefix(auto v, auto os, auto ev, auto evo) {
  const auto pp = xa_be_a64_ev_push_at(v, int64_t{0}, al_len(v));
  const auto b0 = xa_be_a64_ev_first_owned(evo, int64_t{0}, al_len(evo));
  if ((pp <= int64_t{4}) ||
    (b0 < int64_t{0}) ||
    al_truthy(xa_be_a64_ev_exit_in_p(v, int64_t{4}, pp))) {
    return os;
  } else {
    return xa_be_a64_ev_sw_loop(v, os, ev, evo, int64_t{0}, pp, b0, nullptr);
  }
}

/// True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
/// bridge after a frameless body).
[[nodiscard]] AlVal xa_be_a64_ev_exit_in_p(auto v, auto i, auto e) {
  if (i >= e) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(al_at(v, i)), sexp(al_sym("ret"), al_sym("brk"), al_sym("bl"), al_sym("blr"))))) {
    return true;
  } else {
    return xa_be_a64_ev_exit_in_p(v, al_fx_add(i, int64_t{1}), e);
  }
}

/// Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_push_at(auto v, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_equal(al_at(v, i), sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
    return i;
  } else {
    return xa_be_a64_ev_push_at(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// Index of the first AIR-owned entry of evo[i, n), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_first_owned(auto evo, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_is_vec(al_at(evo, i))) {
    return i;
  } else {
    return xa_be_a64_ev_first_owned(evo, al_fx_add(i, int64_t{1}), n);
  }
}

/// Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`).
[[nodiscard]] AlVal xa_be_a64_ev_sw_loop(auto v, auto os, auto ev, auto evo, auto j, auto pp, auto c, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if ((j < int64_t{4}) ||
    (j >= pp) ||
    al_is_vec(al_head(os)) ||
    al_truthy(xa_be_a64_ev_br_p(al_at(v, j))) ||
    al_eq(al_head(al_at(v, j)), al_sym("lbl"))) {
    return xa_be_a64_ev_sw_loop(
      v,
      al_tail(os),
      ev,
      evo,
      al_fx_add(j, int64_t{1}),
      pp,
      c,
      al_cons(al_head(os), acc)
    );
  } else {
    const auto hi = al_if((al_fx_add(c, int64_t{12}) < al_len(ev)), [&]() { return al_fx_add(c, int64_t{12}); }, [&]() { return al_len(ev); });
    const auto k = al_if(al_truthy(xa_be_a64_ev_reg_op_p(al_head(al_at(v, j)))), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_ev_same_op(al_at(v, j), ev, evo, c, hi); });
    if (k < int64_t{0}) {
      return xa_be_a64_ev_sw_loop(
        v,
        al_tail(os),
        ev,
        evo,
        al_fx_add(j, int64_t{1}),
        pp,
        c,
        al_cons(al_head(os), acc)
      );
    } else {
      return xa_be_a64_ev_sw_loop(
        v,
        al_tail(os),
        ev,
        evo,
        al_fx_add(j, int64_t{1}),
        pp,
        al_fx_add(k, int64_t{1}),
        al_cons(al_at(evo, k), acc)
      );
    }
  }
}

/// Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
/// for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_same_op(auto ins, auto ev, auto evo, auto lo, auto hi) {
  if (lo >= hi) {
    return int64_t{-1};
  } else if (al_is_vec(al_at(evo, lo)) &&
    al_eq(al_head(al_at(ev, lo)), al_head(ins)) &&
    (xa_list_len(al_at(ev, lo)) == xa_list_len(ins)) &&
    ((xa_list_len(ins) < int64_t{3}) ||
      al_equal(al_tail(al_tail(al_at(ev, lo))), al_tail(al_tail(ins))) ||
      ((xa_list_len(ins) == int64_t{4}) &&
        al_truthy(al_member(al_head(ins), sexp(
          al_sym("add-r"),
          al_sym("sub-r"),
          al_sym("adds-r"),
          al_sym("subs-r"),
          al_sym("mul"),
          al_sym("and-r"),
          al_sym("orr-r"),
          al_sym("eor-r")
        )))) ||
      ((xa_list_len(ins) >= int64_t{4}) &&
        al_truthy(al_member(al_head(ins), sexp(
          al_sym("add-i"),
          al_sym("sub-i"),
          al_sym("adds-i"),
          al_sym("subs-i"),
          al_sym("ldur-x"),
          al_sym("ldr-x"),
          al_sym("ldur-w"),
          al_sym("ldr-w"),
          al_sym("ldur-d"),
          al_sym("ldr-d"),
          al_sym("ubfm"),
          al_sym("sbfm"),
          al_sym("and-bm"),
          al_sym("orr-bm"),
          al_sym("eor-bm"),
          al_sym("tst-bm")
        ))) &&
        al_equal(al_tail(al_tail(al_tail(al_at(ev, lo)))), al_tail(al_tail(al_tail(ins))))))) {
    return lo;
  } else {
    return xa_be_a64_ev_same_op(ins, ev, evo, al_fx_add(lo, int64_t{1}), hi);
  }
}

/// Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
/// position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
[[nodiscard]] AlVal xa_be_a64_ev_key(auto o, auto pos) {
  if (!al_is_vec(o)) {
    return int64_t{0};
  } else if (al_truthy(xa_be_a64_ev_dup_p(o)) && (al_at_c<3>(o) == int64_t{0})) {
    return int64_t{3};
  } else if (al_truthy(xa_be_a64_ev_dup_p(o))) {
    return al_fx_add(al_fx_mul(al_at_c<3>(o), int64_t{2199023255552LL}), xa_be_a64_ev_hot_key(o, pos));
  } else if (al_at_c<0>(o) < int64_t{0}) {
    return int64_t{1099511627776LL};
  } else {
    return al_fx_add((al_truthy(al_at_c<2>(o)) ? int64_t{1099511627776LL} : int64_t{0}), al_fx_add(al_fx_mul(al_fx_add(xa_be_a64_ev_pos_of(pos, al_at_c<0>(o)), int64_t{1}), int64_t{65536}), al_fx_add(al_at_c<1>(o), int64_t{1})));
  }
}

/// Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner).
[[nodiscard]] AlVal xa_be_a64_ev_hot_key(auto o, auto pos) {
  return al_fx_add(al_fx_mul(al_fx_add(xa_be_a64_ev_pos_of(pos, al_at_c<0>(o)), int64_t{1}), int64_t{65536}), al_fx_add(al_at_c<1>(o), int64_t{1}));
}

/// Emitted position of block `bid` in the position map `pos` (0 when absent).
[[nodiscard]] AlVal xa_be_a64_ev_pos_of(auto pos, auto bid) {
  const auto p = al_get(pos, bid);
  if (al_is_null(p)) {
    return int64_t{0};
  } else {
    return p;
  }
}

/// Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
/// the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
/// instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
/// which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
[[nodiscard]] AlVal xa_be_a64_ev_fill(auto rv, auto ri, auto nx, auto nl, auto acc) {
  if (al_is_null(rv)) {
    return acc;
  } else {
    const auto m = al_head(rv);
    const auto op = al_head(al_head(ri));
    const auto term_p = al_member(op, sexp(al_sym("ret"), al_sym("brk"), al_sym("b"), al_sym("b-far"), al_sym("br")));
    const auto o = [&]() -> AlVal {
      if (!al_is_null(m)) {
        return m;
      } else if (al_truthy(nl) || al_truthy(term_p) || al_truthy(xa_be_a64_ev_br_p(al_head(ri)))) {
        return nullptr;
      } else {
        return nx;
      }
    }();
    const auto nl1 = [&]() -> AlVal {
      if (al_is_null(m)) {
        return al_or(
          nl,
          [&]() -> AlVal {
            return al_or(al_eq(op, al_sym("lbl")), [&]() -> AlVal { return term_p; });
          }
        );
      } else {
        return al_eq(op, al_sym("lbl"));
      }
    }();
    return xa_be_a64_ev_fill(
      al_tail(rv),
      al_tail(ri),
      al_if(al_is_null(m), [&]() { return nx; }, [&]() { return m; }),
      nl1,
      al_cons(o, acc)
    );
  }
}

/// True for a branch or return instruction (it ends the code of its owner).
[[nodiscard]] AlVal xa_be_a64_ev_br_p(auto ins) {
  return al_member(al_head(ins), sexp(
    al_sym("b"),
    al_sym("b-far"),
    al_sym("bcond"),
    al_sym("bcond-far"),
    al_sym("cbz"),
    al_sym("cbz-far"),
    al_sym("cbnz"),
    al_sym("cbnz-far"),
    al_sym("tbz"),
    al_sym("tbz-far"),
    al_sym("tbnz"),
    al_sym("tbnz-far"),
    al_sym("ret"),
    al_sym("br")
  ));
}

/// Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
/// owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_cold_lbl(auto ir, auto os, auto pv, auto acc) {
  if (al_is_null(ir) || al_is_null(os)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(os);
    const auto cont = al_and(
      al_is_vec(o),
      [&]() -> AlVal {
        return al_and(
          al_at_c<2>(o),
          [&]() -> AlVal {
            return ((!(al_equal(o, pv))) && (!(al_eq(al_head(al_head(ir)), al_sym("lbl")))) && al_is_vec(pv));
          }
        );
      }
    );
    const auto o1 = al_if(al_truthy(cont), [&]() { return pv; }, [&]() { return o; });
    return xa_be_a64_ev_cold_lbl(al_tail(ir), al_tail(os), o1, al_cons(o1, acc));
  }
}

/// True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub).
// local
[[nodiscard]] AlVal xa_be_a64_ev_stub_ret_p(auto ir, auto os) {
  if (al_is_null(ir) || al_is_null(os) || (!al_is_null(al_head(os)))) {
    return nullptr;
  } else if (al_eq(al_head(al_head(ir)), al_sym("lbl"))) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(al_head(ir)), sexp(al_sym("bl"), al_sym("blr"))))) {
    return nullptr;
  } else if (al_eq(al_head(al_head(ir)), al_sym("ret"))) {
    return true;
  } else if (al_truthy(al_member(al_head(al_head(ir)), sexp(al_sym("brk"), al_sym("b"), al_sym("b-far"), al_sym("br"))))) {
    return nullptr;
  } else {
    return xa_be_a64_ev_stub_ret_p(al_tail(ir), al_tail(os));
  }
}

/// Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
/// cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
/// label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
/// shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_stubs(auto ir, auto os, auto cold_p, auto stub, auto acc, auto bo) {
  if (al_is_null(ir) || al_is_null(os)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(os);
    const auto lbl_p = al_eq(al_head(al_head(ir)), al_sym("lbl"));
    const auto c1 = al_or(
      cold_p,
      [&]() -> AlVal {
        return al_and(al_is_vec(o), [&]() -> AlVal { return al_at_c<2>(o); });
      }
    );
    const auto bw = al_if(al_truthy(lbl_p), [&]() { return al_get(bo, al_nth(int64_t{1}, al_head(ir))); }, [&]() { return nullptr; });
    const auto s1 = [&]() -> AlVal {
      if (!al_is_null(o)) {
        return nullptr;
      } else if (al_truthy(c1) && al_truthy(lbl_p)) {
        if (al_is_vec(bw) &&
          (!al_truthy(al_at_c<2>(bw))) &&
          (al_at_c<0>(bw) >= int64_t{0}) &&
          (!(al_truthy(xa_be_a64_ev_stub_ret_p(al_tail(ir), al_tail(os)))))) {
          return std::vector<AlVal>{al_at_c<0>(bw), al_at_c<1>(bw), true};
        } else {
          return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, true};
        }
      } else {
        return stub;
      }
    }();
    return xa_be_a64_ev_stubs(
      al_tail(ir),
      al_tail(os),
      c1,
      s1,
      al_cons(al_if((al_is_vec(s1) && al_is_null(o)), [&]() { return s1; }, [&]() { return o; }), acc),
      bo
    );
  }
}

/// Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`.
[[nodiscard]] AlVal xa_be_a64_ev_br_owners(auto ir, auto os, auto m) {
  if (al_is_null(ir) || al_is_null(os)) {
    return m;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto tg = [&]() -> AlVal {
      if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
        return al_nth(int64_t{1}, ins);
      } else if (al_eq(op, al_sym("bcond")) ||
        al_eq(op, al_sym("bcond-far")) ||
        al_eq(op, al_sym("cbz")) ||
        al_eq(op, al_sym("cbnz")) ||
        al_eq(op, al_sym("cbz-far")) ||
        al_eq(op, al_sym("cbnz-far"))) {
        return al_nth(int64_t{2}, ins);
      } else if (al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbnz")) ||
        al_eq(op, al_sym("tbz-far")) ||
        al_eq(op, al_sym("tbnz-far"))) {
        return al_nth(int64_t{3}, ins);
      } else {
        return nullptr;
      }
    }();
    return xa_be_a64_ev_br_owners(
      al_tail(ir),
      al_tail(os),
      al_if(((!al_is_null(tg)) && al_is_vec(al_head(os)) && al_is_null(al_get(m, tg))), [&]() { return al_put(m, tg, al_head(os)); }, [&]() { return m; })
    );
  }
}

/// Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
/// of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
/// matching AIR call at or after the immediately preceding run's owner, from index `j`.
[[nodiscard]] AlVal xa_be_a64_ev_call_own(auto v, auto ov, auto afn, auto fn_lbl_map, auto j, auto n) {
  if (j >= n) {
    return ov;
  } else {
    const auto m = al_at(v, j);
    const auto o = al_at(ov, j);
    const auto ok = al_or(
      (!(al_eq(al_head(m), al_sym("bl")) || al_eq(al_head(m), al_sym("blr")))),
      [&]() -> AlVal {
        return al_or(
          (!al_is_vec(o)),
          [&]() -> AlVal {
            return al_or(
              al_at_c<2>(o),
              [&]() -> AlVal {
                return al_or(
                  (al_at_c<0>(o) < int64_t{0}),
                  [&]() -> AlVal {
                    return xa_be_a64_ev_call_match_p(
                      xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o)),
                      m,
                      nullptr,
                      fn_lbl_map
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
    const auto i2 = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return int64_t{-1};
      } else {
        return xa_be_a64_ev_prev_call(
          afn,
          al_at_c<0>(o),
          al_fx_sub(al_at_c<1>(o), int64_t{1}),
          m,
          fn_lbl_map
        );
      }
    }();
    const auto rs = al_if((i2 >= int64_t{0}), [&]() { return xa_be_a64_ev_run_start(ov, j, o); }, [&]() { return int64_t{-1}; });
    const auto i2_ok = al_and(
      (i2 >= int64_t{0}),
      [&]() -> AlVal {
        return al_or(
          (rs <= int64_t{0}),
          [&]() -> AlVal {
            return [&]() -> AlVal {
              const auto po = al_at(ov, al_fx_sub(rs, int64_t{1}));
              return (!(al_is_vec(po) &&
                (!al_truthy(al_at_c<2>(po))) &&
                (al_at_c<0>(po) == al_at_c<0>(o)) &&
                (al_at_c<1>(po) > i2)));
            }();
          }
        );
      }
    );
    const auto pb = al_if((al_truthy(ok) || al_truthy(i2_ok)), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_prev_blk_call(ov, j, o, afn, m, fn_lbl_map); });
    const auto ov1 = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return ov;
      } else if (al_truthy(i2_ok)) {
        return xa_be_a64_ev_reown(ov, j, o, std::vector<AlVal>{al_at_c<0>(o), i2, nullptr});
      } else if (al_is_pair(pb)) {
        return xa_be_a64_ev_reown_stubs(
          v,
          xa_be_a64_ev_reown_range(ov, al_head(pb), j, al_tail(pb)),
          al_head(pb),
          j,
          al_tail(pb),
          n
        );
      } else {
        return ov;
      }
    }();
    return xa_be_a64_ev_call_own(v, ov1, afn, fn_lbl_map, al_fx_add(j, int64_t{1}), n);
  }
}

/// If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
/// `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
/// `[rs2 .. j]` keeps the block contiguous; else nil.
[[nodiscard]] AlVal xa_be_a64_ev_prev_blk_call(auto ov, auto j, auto o, auto afn, auto m, auto fn_lbl_map) {
  if (al_eq(al_head(m), al_sym("bl")) &&
    al_is_str(al_nth(int64_t{1}, m)) &&
    ((!(al_string_eq_at(al_nth(int64_t{1}, m), int64_t{0}, "rt_"))) ||
      al_string_eq_at(al_nth(int64_t{1}, m), int64_t{0}, "rt_b_"))) {
    return xa_be_a64_ev_prev_blk_call_k(
      ov,
      xa_be_a64_ev_run_start(ov, j, o),
      afn,
      m,
      fn_lbl_map,
      int64_t{3}
    );
  } else {
    return nullptr;
  }
}

/// Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call.
[[nodiscard]] AlVal xa_be_a64_ev_prev_blk_call_k(auto ov, auto rs, auto afn, auto m, auto fn_lbl_map, auto k) {
  if ((rs <= int64_t{0}) || (k <= int64_t{0})) {
    return nullptr;
  } else {
    const auto po = al_at(ov, al_fx_sub(rs, int64_t{1}));
    if (al_is_vec(po) &&
      (!al_truthy(al_at_c<2>(po))) &&
      (!al_truthy(xa_be_a64_ev_dup_p(po))) &&
      (al_at_c<0>(po) >= int64_t{0})) {
      const auto i3 = xa_be_a64_ev_next_call(afn, al_at_c<0>(po), al_at_c<1>(po), m, fn_lbl_map);
      if (i3 >= int64_t{0}) {
        return al_cons(rs, std::vector<AlVal>{al_at_c<0>(po), i3, nullptr});
      } else {
        return xa_be_a64_ev_prev_blk_call_k(
          ov,
          xa_be_a64_ev_run_start(ov, al_fx_sub(rs, int64_t{1}), po),
          afn,
          m,
          fn_lbl_map,
          al_fx_sub(k, int64_t{1})
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// `ov` with owner `nw` on every index in `[lo, hi]`.
[[nodiscard]] AlVal xa_be_a64_ev_reown_range(auto ov, auto lo, auto hi, auto nw) {
  if (lo > hi) {
    return ov;
  } else {
    return xa_be_a64_ev_reown_range(al_put(ov, lo, nw), al_fx_add(lo, int64_t{1}), hi, nw);
  }
}

/// After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
/// v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
[[nodiscard]] AlVal xa_be_a64_ev_reown_stubs(auto v, auto ov, auto lo, auto hi, auto nw, auto n) {
  if (lo > hi) {
    return ov;
  } else {
    const auto tg = xa_be_a64_ev_br_tgt(al_at(v, lo));
    return xa_be_a64_ev_reown_stubs(
      v,
      [&]() -> AlVal {
        if (al_is_null(tg)) {
          return ov;
        } else {
          return xa_be_a64_ev_reown_stub_lbl(
            v,
            ov,
            tg,
            std::vector<AlVal>{al_at_c<0>(nw), al_at_c<1>(nw), true},
            int64_t{0},
            n
          );
        }
      }(),
      al_fx_add(lo, int64_t{1}),
      hi,
      nw,
      n
    );
  }
}

/// If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`.
[[nodiscard]] AlVal xa_be_a64_ev_reown_stub_lbl(auto v, auto ov, auto tg, auto cnw, auto i, auto n) {
  if (i >= n) {
    return ov;
  } else if (al_eq(al_head(al_at(v, i)), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_at(v, i)), tg)) {
    const auto o = al_at(ov, i);
    if (al_is_vec(o) && al_truthy(al_at_c<2>(o))) {
      return xa_be_a64_ev_reown_range(
        ov,
        i,
        al_fx_sub(xa_be_a64_ev_same_run(ov, i, n, o), int64_t{1}),
        cnw
      );
    } else {
      return ov;
    }
  } else {
    return xa_be_a64_ev_reown_stub_lbl(v, ov, tg, cnw, al_fx_add(i, int64_t{1}), n);
  }
}

/// First index of the contiguous run of owner `o` ending at or after `j`.
[[nodiscard]] AlVal xa_be_a64_ev_run_start(auto ov, auto j, auto o) {
  if ((j <= int64_t{0}) || (!(al_equal(al_at(ov, al_fx_sub(j, int64_t{1})), o)))) {
    return j;
  } else {
    return xa_be_a64_ev_run_start(ov, al_fx_sub(j, int64_t{1}), o);
  }
}

/// Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1.
[[nodiscard]] AlVal xa_be_a64_ev_next_call(auto afn, auto bid, auto i, auto m, auto fn_lbl_map) {
  const auto ni = xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid)));
  if (i >= ni) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, nullptr, fn_lbl_map))) {
    return i;
  } else {
    return xa_be_a64_ev_next_call(afn, bid, al_fx_add(i, int64_t{1}), m, fn_lbl_map);
  }
}

/// Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1.
[[nodiscard]] AlVal xa_be_a64_ev_prev_call(auto afn, auto bid, auto i, auto m, auto fn_lbl_map) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, nullptr, fn_lbl_map))) {
    return i;
  } else {
    return xa_be_a64_ev_prev_call(afn, bid, al_fx_sub(i, int64_t{1}), m, fn_lbl_map);
  }
}

/// `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`).
[[nodiscard]] AlVal xa_be_a64_ev_reown(auto ov, auto j, auto o, auto nw) {
  if ((j < int64_t{0}) || (!(al_equal(al_at(ov, j), o)))) {
    return ov;
  } else {
    return xa_be_a64_ev_reown(al_put(ov, j, nw), al_fx_sub(j, int64_t{1}), o, nw);
  }
}

/// Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label).
[[nodiscard]] AlVal xa_be_a64_ev_blk_lbls(auto lm, auto ord, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    return xa_be_a64_ev_blk_lbls(
      lm,
      al_tail(ord),
      al_put(m, xa_be_a64_block_label(lm, al_head(ord)), al_head(ord))
    );
  }
}

/// Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
/// (a pass may rebuild a label object, but its name keeps the block), on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_force_lbls(auto ir, auto os, auto bl_m, auto acc) {
  if (al_is_null(ir) || al_is_null(os)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    const auto bid = al_if(al_eq(al_head(ins), al_sym("lbl")), [&]() { return al_get(bl_m, al_nth(int64_t{1}, ins)); }, [&]() { return nullptr; });
    return xa_be_a64_ev_force_lbls(
      al_tail(ir),
      al_tail(os),
      bl_m,
      al_cons(al_if(al_is_null(bid), [&]() { return al_head(os); }, [&]() { return std::vector<AlVal>{bid, int64_t{0}, nullptr}; }), acc)
    );
  }
}

/// Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
/// as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
[[nodiscard]] AlVal xa_be_a64_ev_late_pro(auto os, auto seen, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(os);
    return xa_be_a64_ev_late_pro(
      al_tail(os),
      al_or(seen, [&]() -> AlVal { return al_is_vec(o); }),
      al_cons(al_if((al_truthy(seen) && al_eq(o, al_sym("pro"))), [&]() { return nullptr; }, [&]() { return o; }), acc)
    );
  }
}

/// Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_fill_fwd(auto os, auto pv, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else {
    const auto o = al_if(al_is_null(al_head(os)), [&]() { return pv; }, [&]() { return al_head(os); });
    return xa_be_a64_ev_fill_fwd(al_tail(os), o, al_cons(o, acc));
  }
}

/// Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
/// ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
/// instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
/// (`closed`: closed block ids and cold owner keys), on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_mono(auto os, auto pos, auto cur, auto hc, auto closed, auto acc) {
  if (al_is_null(os)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_a64_ev_dup_p(al_head(os)))) {
    return xa_be_a64_ev_mono(
      al_tail(os),
      pos,
      al_if(al_is_vec(cur), [&]() { return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}}; }, [&]() { return cur; }),
      hc,
      al_if((al_is_vec(cur) && al_truthy(al_at_c<2>(cur))), [&]() { return al_put(closed, xa_be_a64_ev_key(cur, pos), true); }, [&]() { return closed; }),
      al_cons(al_head(os), acc)
    );
  } else {
    const auto o = al_head(os);
    const auto ok = [&]() -> AlVal {
      if (!al_is_vec(o)) {
        return (!al_is_vec(cur));
      } else if (al_truthy(al_at_c<2>(o))) {
        return ((al_at_c<0>(o) < int64_t{0}) ||
          al_equal(o, cur) ||
          (!(al_has(closed, xa_be_a64_ev_key(o, pos)))));
      } else if (al_is_vec(cur) && al_truthy(al_at_c<2>(cur))) {
        return nullptr;
      } else if (!al_is_vec(hc)) {
        return (!(al_has(closed, al_at_c<0>(o))));
      } else if (al_at_c<0>(o) == al_at_c<0>(hc)) {
        if (al_equal(cur, hc)) {
          return (al_at_c<1>(o) >= al_at_c<1>(hc));
        } else {
          return (al_at_c<1>(o) > al_at_c<1>(hc));
        }
      } else {
        return (!(al_has(closed, al_at_c<0>(o))));
      }
    }();
    const auto o1 = al_if(al_truthy(ok), [&]() { return o; }, [&]() { return cur; });
    const auto c1 = al_if((al_truthy(ok) && al_is_vec(cur) && al_truthy(al_at_c<2>(cur)) && (!(al_equal(o, cur)))), [&]() { return al_put(closed, xa_be_a64_ev_key(cur, pos), true); }, [&]() { return closed; });
    const auto c2 = [&]() -> AlVal {
      if (al_truthy(ok) &&
        al_is_vec(o) &&
        (!al_truthy(al_at_c<2>(o))) &&
        al_is_vec(hc) &&
        (!(al_at_c<0>(o) == al_at_c<0>(hc)))) {
        return al_put(c1, al_at_c<0>(hc), true);
      } else {
        return c1;
      }
    }();
    return xa_be_a64_ev_mono(
      al_tail(os),
      pos,
      o1,
      al_if((al_truthy(ok) && al_is_vec(o) && (!al_truthy(al_at_c<2>(o)))), [&]() { return o; }, [&]() { return hc; }),
      c2,
      al_cons(o1, acc)
    );
  }
}

/// True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups).
[[nodiscard]] AlVal xa_be_a64_ev_dup_p(auto o) {
  return (al_is_vec(o) && (al_len(o) == int64_t{4}));
}

/// Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
/// position (maximal stretches of its instructions with no other position's code between, labels aside) are found
/// (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
/// neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
/// idx nil K)`, K counting from 1 in machine order).
[[nodiscard]] AlVal xa_be_a64_ev_mark_dups(auto ir, auto os) {
  const auto ov = xa_air_list_to_vec(os);
  const auto iv = xa_air_list_to_vec(ir);
  const auto pp = xa_be_a64_ev_sw_push(iv);
  const auto rs = xa_be_a64_ev_pos_runs(iv, ov, int64_t{0}, al_len(ov), nullptr, int64_t{-1}, AlMap{});
  const auto mains = al_map_fold([=](auto m, auto k, auto runs) -> AlVal {
    return al_put(m, k, xa_be_a64_ev_main_run(iv, ov, xa_be_a64_ev_after_runs(runs, pp, runs)));
  }, AlMap{}, rs);
  return xa_be_a64_ev_dup_apply(iv, ov, int64_t{0}, al_len(ov), rs, mains, AlMap{}, nullptr, pp);
}

/// Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
/// that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
[[nodiscard]] AlVal xa_be_a64_ev_sw_push(auto iv) {
  const auto p = xa_be_a64_ev_push_at(iv, int64_t{0}, al_len(iv));
  if (al_truthy(xa_be_a64_ev_sw_join_p(iv, p, al_len(iv)))) {
    return p;
  } else {
    return int64_t{-1};
  }
}

/// True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
/// out-of-line call frame, no shrink-wrapped body).
[[nodiscard]] AlVal xa_be_a64_ev_stub_after_p(auto iv, auto j, auto n) {
  if (j >= n) {
    return true;
  } else if (al_truthy(al_member(al_head(al_at(iv, j)), sexp(al_sym("bl"), al_sym("blr"), al_sym("brk"), al_sym("ret"))))) {
    return true;
  } else if (al_eq(al_head(al_at(iv, j)), al_sym("lbl")) || al_truthy(xa_be_a64_ev_br_p(al_at(iv, j)))) {
    return nullptr;
  } else {
    return xa_be_a64_ev_stub_after_p(iv, al_fx_add(j, int64_t{1}), n);
  }
}

/// The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`.
[[nodiscard]] AlVal xa_be_a64_ev_after_runs(auto runs, auto pp, auto dflt) {
  const auto a = xa_be_a64_ev_runs_after(runs, pp, nullptr);
  if ((pp < int64_t{0}) || al_is_null(a)) {
    return dflt;
  } else {
    return a;
  }
}

/// The runs of `runs` starting after `pp`, on `acc` (in order).
[[nodiscard]] AlVal xa_be_a64_ev_runs_after(auto runs, auto pp, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_head(al_head(runs)) > pp) {
    return xa_be_a64_ev_runs_after(al_tail(runs), pp, al_cons(al_head(runs), acc));
  } else {
    return xa_be_a64_ev_runs_after(al_tail(runs), pp, acc);
  }
}

/// Hot AIR position key `(bid . idx)` of owner `o`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_pos_key(auto o) {
  if (al_is_vec(o) &&
    (al_len(o) == int64_t{3}) &&
    (!al_truthy(al_at_c<2>(o))) &&
    (al_at_c<0>(o) >= int64_t{0})) {
    return al_cons(al_at_c<0>(o), al_at_c<1>(o));
  } else {
    return nullptr;
  }
}

/// Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
/// run's key, `s` its start).
[[nodiscard]] AlVal xa_be_a64_ev_pos_runs(auto iv, auto ov, auto j, auto n, auto cur, auto s, auto m) {
  if (j >= n) {
    return xa_be_a64_ev_run_close(m, cur, s, n);
  } else {
    const auto k = al_if(al_eq(al_head(al_at(iv, j)), al_sym("lbl")), [&]() { return al_sym("skip"); }, [&]() { return xa_be_a64_ev_pos_key(al_at(ov, j)); });
    if (al_eq(k, al_sym("skip"))) {
      return xa_be_a64_ev_pos_runs(iv, ov, al_fx_add(j, int64_t{1}), n, cur, s, m);
    } else if (al_equal(k, cur)) {
      return xa_be_a64_ev_pos_runs(iv, ov, al_fx_add(j, int64_t{1}), n, cur, s, m);
    } else {
      return xa_be_a64_ev_pos_runs(
        iv,
        ov,
        al_fx_add(j, int64_t{1}),
        n,
        k,
        j,
        xa_be_a64_ev_run_close(m, cur, s, j)
      );
    }
  }
}

/// `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil).
[[nodiscard]] AlVal xa_be_a64_ev_run_close(auto m, auto k, auto s, auto e) {
  if (al_is_null(k) || (s < int64_t{0})) {
    return m;
  } else {
    return al_put(m, k, al_append(al_if(al_has(m, k), [&]() { return al_get(m, k); }, [&]() { return nullptr; }), al_list(al_cons(s, e))));
  }
}

/// Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
/// xa-be-a64-ev-run-score.
[[nodiscard]] AlVal xa_be_a64_ev_main_run(auto iv, auto ov, auto runs) {
  const auto c = xa_be_a64_ev_call_run(iv, runs);
  if (al_is_pair(c)) {
    return c;
  } else {
    return xa_be_a64_ev_best_run(iv, ov, runs, nullptr, int64_t{-1});
  }
}

/// First run of `runs` holding a call, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_call_run(auto iv, auto runs) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_ev_has_call_p(iv, al_head(al_head(runs)), al_tail(al_head(runs))))) {
    return al_head(runs);
  } else {
    return xa_be_a64_ev_call_run(iv, al_tail(runs));
  }
}

/// First run of the highest score in `runs` (best `b` of score `bs` so far).
[[nodiscard]] AlVal xa_be_a64_ev_best_run(auto iv, auto ov, auto runs, auto b, auto bs) {
  if (al_is_null(runs)) {
    return b;
  } else {
    const auto sc = xa_be_a64_ev_run_score(iv, ov, al_head(runs));
    if (sc > bs) {
      return xa_be_a64_ev_best_run(iv, ov, al_tail(runs), al_head(runs), sc);
    } else {
      return xa_be_a64_ev_best_run(iv, ov, al_tail(runs), b, bs);
    }
  }
}

/// Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
/// aside) of the same block at a position not after it, one for the one after it of the same block at a position not
/// before it.
[[nodiscard]] AlVal xa_be_a64_ev_run_score(auto iv, auto ov, auto r) {
  const auto o = al_at(ov, al_head(r));
  const auto p = xa_be_a64_ev_prev_owned(iv, ov, al_fx_sub(al_head(r), int64_t{1}));
  const auto x = xa_be_a64_ev_next_owned(iv, ov, al_tail(r), al_len(ov));
  return al_fx_add(((al_is_vec(p) && (al_at_c<0>(p) == al_at_c<0>(o)) && (al_at_c<1>(p) <= al_at_c<1>(o))) ? int64_t{1} : int64_t{0}), ((al_is_vec(x) && (al_at_c<0>(x) == al_at_c<0>(o)) && (al_at_c<1>(x) >= al_at_c<1>(o))) ? int64_t{1} : int64_t{0}));
}

/// Owner of the last hot-owned non-label instruction of ov[0, j], or nil.
[[nodiscard]] AlVal xa_be_a64_ev_prev_owned(auto iv, auto ov, auto j) {
  if (j < int64_t{0}) {
    return nullptr;
  } else if ((!(al_eq(al_head(al_at(iv, j)), al_sym("lbl")))) &&
    al_is_pair(xa_be_a64_ev_pos_key(al_at(ov, j)))) {
    return al_at(ov, j);
  } else {
    return xa_be_a64_ev_prev_owned(iv, ov, al_fx_sub(j, int64_t{1}));
  }
}

/// Owner of the first hot-owned non-label instruction of ov[j, n), or nil.
[[nodiscard]] AlVal xa_be_a64_ev_next_owned(auto iv, auto ov, auto j, auto n) {
  if (j >= n) {
    return nullptr;
  } else if ((!(al_eq(al_head(al_at(iv, j)), al_sym("lbl")))) &&
    al_is_pair(xa_be_a64_ev_pos_key(al_at(ov, j)))) {
    return al_at(ov, j);
  } else {
    return xa_be_a64_ev_next_owned(iv, ov, al_fx_add(j, int64_t{1}), n);
  }
}

/// Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
/// marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
/// shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
[[nodiscard]] AlVal xa_be_a64_ev_dup_apply(auto iv, auto ov, auto j, auto n, auto rs, auto mains, auto kd, auto acc, auto pp) {
  if (j >= n) {
    return al_reverse(acc);
  } else {
    const auto o = al_at(ov, j);
    const auto k = xa_be_a64_ev_pos_key(o);
    const auto r = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_run_of_idx(al_get(rs, k), j); });
    const auto pre = ((pp >= int64_t{0}) && al_is_pair(r) && (al_head(r) < pp));
    const auto cand = al_and(
      al_is_pair(r),
      [&]() -> AlVal {
        return al_and(
          (!(al_equal(r, al_get(mains, k)))),
          [&]() -> AlVal {
            return al_and(
              (!(al_eq(al_head(al_at(iv, j)), al_sym("lbl")))),
              [&]() -> AlVal {
                return al_and(
                  al_or(
                    pre,
                    [&]() -> AlVal {
                      return (!(al_truthy(xa_be_a64_ev_pro_before_p(iv, ov, al_fx_sub(al_head(r), int64_t{1})))));
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_be_a64_ev_has_call_p(iv, al_head(r), al_tail(r))))),
                      [&]() -> AlVal {
                        return xa_be_a64_ev_copy_like_p(iv, al_head(r), al_tail(r), al_get(mains, k));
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
    const auto pz = al_if(al_truthy(cand), [&]() { return xa_be_a64_ev_prev_owned(iv, ov, al_fx_sub(al_head(r), int64_t{1})); }, [&]() { return nullptr; });
    const auto nz = al_if(al_truthy(cand), [&]() { return xa_be_a64_ev_next_owned(iv, ov, al_tail(r), n); }, [&]() { return nullptr; });
    const auto lo = [&]() -> AlVal {
      if (al_truthy(cand) &&
        (al_head(r) > int64_t{0}) &&
        al_eq(al_head(al_at(iv, al_fx_sub(al_head(r), int64_t{1}))), al_sym("lbl"))) {
        return al_at(ov, al_fx_sub(al_head(r), int64_t{1}));
      } else {
        return nullptr;
      }
    }();
    const auto lb = al_and(
      cand,
      [&]() -> AlVal {
        return (al_is_vec(lo) &&
          al_is_vec(nz) &&
          (al_at_c<0>(lo) == al_at_c<0>(nz)) &&
          (!al_truthy(xa_be_a64_ev_dup_p(nz))));
      }
    );
    const auto stray = al_and(
      (!al_truthy(pre)),
      [&]() -> AlVal {
        return al_or(
          lb,
          [&]() -> AlVal {
            return al_and(cand, [&]() -> AlVal { return (al_is_vec(pz) && al_equal(pz, nz)); });
          }
        );
      }
    );
    const auto dup = al_and(cand, [&]() -> AlVal { return (!al_truthy(stray)); });
    const auto first_p = al_and(dup, [&]() -> AlVal { return (j == xa_be_a64_ev_run_first(iv, al_head(r))); });
    const auto kk = [&]() -> AlVal {
      if (al_truthy(dup)) {
        if (al_truthy(first_p)) {
          return al_fx_add(al_if(al_has(kd, k), [&]() { return al_get(kd, k); }, [&]() { return int64_t{0}; }), int64_t{1});
        } else {
          return al_get(kd, k);
        }
      } else {
        return int64_t{0};
      }
    }();
    return xa_be_a64_ev_dup_apply(
      iv,
      ov,
      al_fx_add(j, int64_t{1}),
      n,
      rs,
      mains,
      al_if(al_truthy(first_p), [&]() { return al_put(kd, k, kk); }, [&]() { return kd; }),
      al_cons([&]() -> AlVal {
        if (al_truthy(dup)) {
          return std::vector<AlVal>{al_at_c<0>(o), al_at_c<1>(o), nullptr, kk};
        } else if (al_truthy(stray)) {
          if (al_truthy(lb)) {
            return lo;
          } else {
            return pz;
          }
        } else {
          return o;
        }
      }(), acc),
      pp
    );
  }
}

/// True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
/// `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
/// duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
[[nodiscard]] AlVal xa_be_a64_ev_copy_like_p(auto iv, auto s, auto e, auto m) {
  const auto d = xa_be_a64_ev_ops_of(iv, s, e, nullptr);
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_ev_ops_prefix_p(
          al_reverse(d),
          al_reverse(xa_be_a64_ev_ops_of(iv, al_head(m), al_tail(m), nullptr))
        ),
        [&]() -> AlVal {
          return (al_is_pair(d) || (!(al_truthy(xa_be_a64_ev_br_in_p(iv, s, e)))));
        }
      );
    }
  );
}

/// Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_ops_of(auto iv, auto s, auto e, auto acc) {
  if (s >= e) {
    return acc;
  } else if (al_truthy(al_member(al_head(al_at(iv, s)), sexp(al_sym("lbl"), al_sym("mov-rr"), al_sym("fmov-dd")))) ||
    al_truthy(xa_be_a64_ev_br_p(al_at(iv, s)))) {
    return xa_be_a64_ev_ops_of(iv, al_fx_add(s, int64_t{1}), e, acc);
  } else {
    return xa_be_a64_ev_ops_of(
      iv,
      al_fx_add(s, int64_t{1}),
      e,
      al_cons(al_head(al_at(iv, s)), acc)
    );
  }
}

/// True when list `a` is a prefix of list `b`.
[[nodiscard]] AlVal xa_be_a64_ev_ops_prefix_p(auto a, auto b) {
  if (al_is_null(a)) {
    return true;
  } else if (al_is_null(b)) {
    return nullptr;
  } else if (al_eq(al_head(a), al_head(b))) {
    return xa_be_a64_ev_ops_prefix_p(al_tail(a), al_tail(b));
  } else {
    return nullptr;
  }
}

/// True when v[s, e) holds a branch.
[[nodiscard]] AlVal xa_be_a64_ev_br_in_p(auto iv, auto s, auto e) {
  if (s >= e) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_ev_br_p(al_at(iv, s)))) {
    return true;
  } else {
    return xa_be_a64_ev_br_in_p(iv, al_fx_add(s, int64_t{1}), e);
  }
}

/// First index of iv[s, e) with opcode `op`, or -1.
[[nodiscard]] AlVal xa_be_a64_own_op_in(auto iv, auto op, auto s, auto e) {
  if (s >= e) {
    return int64_t{-1};
  } else if (al_eq(al_head(al_at(iv, s)), op)) {
    return s;
  } else {
    return xa_be_a64_own_op_in(iv, op, al_fx_add(s, int64_t{1}), e);
  }
}

/// Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
/// it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
/// duplicate the open copy continues).
[[nodiscard]] AlVal xa_be_a64_ev_dup_ext(auto ir, auto ds, auto ms, auto pd, auto acc) {
  if (al_is_null(ir) || al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    const auto ext = al_and(
      al_is_null(d),
      [&]() -> AlVal {
        return al_and(
          al_is_null(al_head(ms)),
          [&]() -> AlVal {
            return al_and(al_is_vec(pd), [&]() -> AlVal { return xa_be_a64_ev_br_p(al_head(ir)); });
          }
        );
      }
    );
    const auto o = al_if(al_truthy(ext), [&]() { return pd; }, [&]() { return d; });
    return xa_be_a64_ev_dup_ext(
      al_tail(ir),
      al_tail(ds),
      al_tail(ms),
      [&]() -> AlVal {
        if (al_truthy(xa_be_a64_ev_dup_p(d))) {
          return d;
        } else if (al_truthy(ext)) {
          return pd;
        } else {
          return nullptr;
        }
      }(),
      al_cons(o, acc)
    );
  }
}

/// The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
/// duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
/// before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
/// one), from index `j`.
[[nodiscard]] AlVal xa_be_a64_ev_dup_overlay(auto iv, auto bv, auto dv, auto j, auto n, auto acc, auto pp) {
  if (j >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (!(al_truthy(xa_be_a64_ev_dup_p(al_at(dv, j))))) {
    return xa_be_a64_ev_dup_overlay(
      iv,
      bv,
      dv,
      al_fx_add(j, int64_t{1}),
      n,
      al_cons(al_at(bv, j), acc),
      pp
    );
  } else {
    const auto e = xa_be_a64_ev_same_run(dv, j, n, al_at(dv, j));
    const auto b0 = al_if((j > int64_t{0}), [&]() { return al_at(bv, al_fx_sub(j, int64_t{1})); }, [&]() { return nullptr; });
    const auto b1 = al_if((e < n), [&]() { return al_at(bv, e); }, [&]() { return nullptr; });
    const auto d = al_at(dv, j);
    const auto mf = xa_be_a64_ev_owner_at(
      bv,
      std::vector<AlVal>{al_at_c<0>(d), al_at_c<1>(d), nullptr},
      int64_t{0},
      n
    );
    const auto ok = al_and(
      (!(al_equal(b0, b1))),
      [&]() -> AlVal {
        return al_and(
          (mf >= int64_t{0}),
          [&]() -> AlVal {
            return xa_be_a64_ev_copy_like_p(
              iv,
              j,
              e,
              al_cons(mf, xa_be_a64_ev_same_run(bv, mf, n, al_at(bv, mf)))
            );
          }
        );
      }
    );
    return xa_be_a64_ev_dup_overlay(
      iv,
      bv,
      dv,
      e,
      n,
      xa_be_a64_ev_push_range(
        al_if(al_truthy(ok), [&]() { return dv; }, [&]() { return bv; }),
        j,
        e,
        acc
      ),
      pp
    );
  }
}

/// Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
/// range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
/// duplicate), as a vector.
[[nodiscard]] AlVal xa_be_a64_ev_dup_check(auto iv, auto ov, auto j, auto n, auto acc) {
  if (j >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else if (!(al_truthy(xa_be_a64_ev_dup_p(al_at(ov, j))))) {
    return xa_be_a64_ev_dup_check(iv, ov, al_fx_add(j, int64_t{1}), n, al_cons(al_at(ov, j), acc));
  } else if (al_at_c<3>(al_at(ov, j)) == int64_t{0}) {
    return xa_be_a64_ev_dup_check(iv, ov, al_fx_add(j, int64_t{1}), n, al_cons(al_at(ov, j), acc));
  } else {
    const auto d = al_at(ov, j);
    const auto e = xa_be_a64_ev_same_run(ov, j, n, d);
    const auto mf = xa_be_a64_ev_owner_at(
      ov,
      std::vector<AlVal>{al_at_c<0>(d), al_at_c<1>(d), nullptr},
      int64_t{0},
      n
    );
    const auto ok = al_and(
      (mf >= int64_t{0}),
      [&]() -> AlVal {
        return xa_be_a64_ev_copy_like_p(
          iv,
          j,
          e,
          al_cons(mf, xa_be_a64_ev_same_run(ov, mf, n, al_at(ov, mf)))
        );
      }
    );
    const auto pv = [&]() -> AlVal {
      if (al_is_null(acc)) {
        return al_sym("pro");
      } else if (al_truthy(xa_be_a64_ev_dup_p(al_head(acc)))) {
        return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}};
      } else {
        return al_head(acc);
      }
    }();
    return xa_be_a64_ev_dup_check(
      iv,
      ov,
      e,
      n,
      al_if(al_truthy(ok), [&]() { return xa_be_a64_ev_push_range(ov, j, e, acc); }, [&]() { return xa_be_a64_ev_reps(al_fx_sub(e, j), pv, acc); })
    );
  }
}

/// First index of ov[j, n) owned by `o` (`equal`), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_owner_at(auto ov, auto o, auto j, auto n) {
  if (j >= n) {
    return int64_t{-1};
  } else if (al_equal(al_at(ov, j), o)) {
    return j;
  } else {
    return xa_be_a64_ev_owner_at(ov, o, al_fx_add(j, int64_t{1}), n);
  }
}

/// Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
/// positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
/// (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
/// at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
/// prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
[[nodiscard]] AlVal xa_be_a64_ev_final_owners(auto v, auto ir, auto os, auto pos) {
  const auto n = al_len(v);
  const auto mv = xa_air_list_to_vec(os);
  const auto pp = xa_be_a64_ev_sw_push(v);
  const auto re = al_if((pp < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_ev_region_end(v, mv, pp, n); });
  const auto os1 = al_if((pp < int64_t{0}), [&]() { return os; }, [&]() { return xa_be_a64_ev_prefix_twins(v, mv, int64_t{0}, pp, re, n, nullptr); });
  const auto f1l = xa_be_a64_ev_fill_fwd(
    xa_be_a64_ev_fill(al_reverse(os1), al_reverse(ir), nullptr, nullptr, nullptr),
    al_sym("pro"),
    nullptr
  );
  const auto f1 = xa_air_list_to_vec(f1l);
  const auto dv = xa_air_list_to_vec(xa_be_a64_ev_dup_ext(ir, xa_be_a64_ev_mark_dups(ir, os), os, nullptr, nullptr));
  const auto bv = xa_air_list_to_vec(
    xa_append_fast(
      xa_be_a64_ev_nils(re, nullptr),
      xa_be_a64_ev_cold_lbl(
        xa_be_a64_ev_drop(ir, re),
        xa_be_a64_ev_mono(
          xa_be_a64_ev_drop(f1l, re),
          pos,
          al_sym("pro"),
          nullptr,
          AlMap{},
          nullptr
        ),
        al_sym("pro"),
        nullptr
      )
    )
  );
  const auto body = xa_be_a64_ev_dup_overlay(v, bv, dv, re, n, nullptr, int64_t{-1});
  const auto ov0 = xa_be_a64_ev_dup_check(
    v,
    [&]() -> AlVal {
      if (pp < int64_t{0}) {
        return body;
      } else {
        return xa_air_list_to_vec(
          xa_append_fast(
            xa_be_a64_ev_mono(
              xa_be_a64_ev_prefix_dups(
                v,
                f1,
                xa_air_list_to_vec(os1),
                int64_t{0},
                pp,
                xa_be_a64_ev_hot_keys(v, f1, re, n, AlMap{}),
                xa_be_a64_ev_hot_blks(body, int64_t{0}, al_len(body), AlMap{}),
                AlMap{},
                nullptr
              ),
              pos,
              al_sym("pro"),
              nullptr,
              AlMap{},
              nullptr
            ),
            xa_append_fast(
              xa_be_a64_ev_reps(
                al_fx_sub(re, pp),
                std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}},
                nullptr
              ),
              al_reverse(xa_be_a64_ev_push_range(body, int64_t{0}, al_len(body), nullptr))
            )
          )
        );
      }
    }(),
    int64_t{0},
    n,
    nullptr
  );
  return xa_be_a64_ev_fix_cold_owners(
    v,
    ov0,
    int64_t{0},
    n,
    xa_be_a64_ev_cold_set(ov0, int64_t{0}, n, AlMap{}),
    xa_be_a64_ev_hot_br_map(v, ov0, int64_t{0}, n, AlMap{}),
    nullptr
  );
}

/// Set of `(bid . idx)` keys that currently own a cold range in `ov`.
[[nodiscard]] AlVal xa_be_a64_ev_cold_set(auto ov, auto j, auto n, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto o = al_at(ov, j);
    return xa_be_a64_ev_cold_set(
      ov,
      al_fx_add(j, int64_t{1}),
      n,
      al_if((al_is_vec(o) && al_truthy(al_at_c<2>(o)) && (al_at_c<0>(o) >= int64_t{0})), [&]() { return al_put(m, al_cons(al_at_c<0>(o), al_at_c<1>(o)), true); }, [&]() { return m; })
    );
  }
}

/// Branch target label of instruction `ins`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_br_tgt(auto ins) {
  const auto op = al_head(ins);
  if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
    return al_nth(int64_t{1}, ins);
  } else if (al_eq(op, al_sym("bcond")) ||
    al_eq(op, al_sym("bcond-far")) ||
    al_eq(op, al_sym("cbz")) ||
    al_eq(op, al_sym("cbnz")) ||
    al_eq(op, al_sym("cbz-far")) ||
    al_eq(op, al_sym("cbnz-far"))) {
    return al_nth(int64_t{2}, ins);
  } else if (al_eq(op, al_sym("tbz")) ||
    al_eq(op, al_sym("tbnz")) ||
    al_eq(op, al_sym("tbz-far")) ||
    al_eq(op, al_sym("tbnz-far"))) {
    return al_nth(int64_t{3}, ins);
  } else {
    return nullptr;
  }
}

/// Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass.
[[nodiscard]] AlVal xa_be_a64_ev_hot_br_map(auto v, auto ov, auto j, auto n, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto tg = xa_be_a64_ev_br_tgt(al_at(v, j));
    return xa_be_a64_ev_hot_br_map(
      v,
      ov,
      al_fx_add(j, int64_t{1}),
      n,
      al_if(al_is_null(tg), [&]() { return m; }, [&]() { return al_put(m, tg, al_cons(al_at(ov, j), al_get(m, tg))); })
    );
  }
}

/// True when owner list `os` contains hot AIR owner `(bid, idx)`.
[[nodiscard]] AlVal xa_be_a64_ev_owners_has_p(auto os, auto bid, auto idx) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_head(os);
    return (al_is_vec(o) &&
      (!al_truthy(al_at_c<2>(o))) &&
      (!al_truthy(xa_be_a64_ev_dup_p(o))) &&
      (al_at_c<0>(o) == bid) &&
      (al_at_c<1>(o) == idx));
  }())) {
    return true;
  } else {
    return xa_be_a64_ev_owners_has_p(al_tail(os), bid, idx);
  }
}

/// True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner).
// local
[[nodiscard]] AlVal xa_be_a64_ev_owners_only_p(auto os, auto bid, auto idx) {
  if (al_is_null(os)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_head(os);
    return (al_is_vec(o) &&
      (!al_truthy(xa_be_a64_ev_dup_p(o))) &&
      (al_at_c<0>(o) == bid) &&
      (al_at_c<1>(o) == idx));
  }())) {
    return xa_be_a64_ev_owners_only_p(al_tail(os), bid, idx);
  } else {
    return nullptr;
  }
}

/// First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_ev_first_hot_owner(auto os) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_head(os);
    return (al_is_vec(o) &&
      (!al_truthy(al_at_c<2>(o))) &&
      (!al_truthy(xa_be_a64_ev_dup_p(o))) &&
      (al_at_c<0>(o) >= int64_t{0}));
  }())) {
    return al_head(os);
  } else {
    return xa_be_a64_ev_first_hot_owner(al_tail(os));
  }
}

/// True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`.
// local
[[nodiscard]] AlVal xa_be_a64_ev_stub_safe_p(auto v, auto j, auto e) {
  if (j >= e) {
    return true;
  } else if (al_eq(al_head(al_at(v, j)), al_sym("blr"))) {
    return nullptr;
  } else if (al_eq(al_head(al_at(v, j)), al_sym("bl"))) {
    return al_and(
      xa_be_a64_csp_ev_noreturn_p(al_nth(int64_t{1}, al_at(v, j))),
      [&]() -> AlVal {
        return al_and(
          (al_fx_add(j, int64_t{1}) < e),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_head(al_at(v, al_fx_add(j, int64_t{1}))), al_sym("brk")),
              [&]() -> AlVal {
                return xa_be_a64_ev_stub_safe_p(v, al_fx_add(j, int64_t{1}), e);
              }
            );
          }
        );
      }
    );
  } else {
    return xa_be_a64_ev_stub_safe_p(v, al_fx_add(j, int64_t{1}), e);
  }
}

/// True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls).
// local
[[nodiscard]] AlVal xa_be_a64_ev_straight_p(auto v, auto j, auto e) {
  if (j >= e) {
    return true;
  } else if (al_eq(al_head(al_at(v, j)), al_sym("lbl")) ||
    al_eq(al_head(al_at(v, j)), al_sym("blr")) ||
    al_truthy(xa_be_a64_ev_br_p(al_at(v, j)))) {
    return nullptr;
  } else {
    return xa_be_a64_ev_straight_p(v, al_fx_add(j, int64_t{1}), e);
  }
}

/// End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`.
// local
[[nodiscard]] AlVal xa_be_a64_ev_cold_run_end(auto v, auto ov, auto k, auto lim, auto o) {
  if ((k >= lim) || (!(al_equal(al_at(ov, k), o)))) {
    return k;
  } else if (al_eq(al_head(al_at(v, k)), al_sym("lbl")) &&
    al_truthy(al_member(al_head(al_at(v, al_fx_sub(k, int64_t{1}))), sexp(al_sym("ret"), al_sym("brk"), al_sym("b"), al_sym("b-far"))))) {
    return k;
  } else {
    return xa_be_a64_ev_cold_run_end(v, ov, al_fx_add(k, int64_t{1}), lim, o);
  }
}

/// Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
/// its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
/// to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
[[nodiscard]] AlVal xa_be_a64_ev_fix_cold_owners(auto v, auto ov, auto j, auto n, auto cset, auto bmap, auto acc) {
  if (j >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto o = al_at(ov, j);
    if (!(al_is_vec(o) && al_truthy(al_at_c<2>(o)) && (al_at_c<0>(o) >= int64_t{0}))) {
      return xa_be_a64_ev_fix_cold_owners(
        v,
        ov,
        al_fx_add(j, int64_t{1}),
        n,
        cset,
        bmap,
        al_cons(o, acc)
      );
    } else {
      const auto e = xa_be_a64_ev_cold_run_end(v, ov, al_fx_add(j, int64_t{1}), n, o);
      const auto l0 = al_at(v, j);
      const auto lbl = al_if(al_eq(al_head(l0), al_sym("lbl")), [&]() { return al_nth(int64_t{1}, l0); }, [&]() { return nullptr; });
      const auto hos = al_if(al_is_null(lbl), [&]() { return nullptr; }, [&]() { return al_get(bmap, lbl); });
      const auto stub_ok = xa_be_a64_ev_stub_safe_p(v, j, e);
      const auto trap_p = al_and(
        stub_ok,
        [&]() -> AlVal {
          return ((e > j) && al_eq(al_head(al_at(v, al_fx_sub(e, int64_t{1}))), al_sym("brk")));
        }
      );
      const auto small_trap_p = al_and(
        trap_p,
        [&]() -> AlVal {
          return al_and(
            (al_fx_sub(e, j) <= int64_t{7}),
            [&]() -> AlVal {
              return xa_be_a64_ev_straight_p(v, al_fx_add(j, int64_t{1}), al_fx_sub(e, int64_t{1}));
            }
          );
        }
      );
      const auto ret_stub_p = al_and(
        stub_ok,
        [&]() -> AlVal {
          return ((e > j) && al_eq(al_head(al_at(v, al_fx_sub(e, int64_t{1}))), al_sym("ret")));
        }
      );
      const auto ok = al_and(
        (!al_truthy(ret_stub_p)),
        [&]() -> AlVal {
          return al_or(
            al_is_null(lbl),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_ev_owners_has_p(hos, al_at_c<0>(o), al_at_c<1>(o)),
                [&]() -> AlVal {
                  return al_or(
                    small_trap_p,
                    [&]() -> AlVal {
                      return xa_be_a64_ev_owners_only_p(hos, al_at_c<0>(o), al_at_c<1>(o));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto ho = al_if((al_truthy(ok) || al_is_null(hos) || al_truthy(ret_stub_p)), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_first_hot_owner(hos); });
      const auto ho_ok = al_and(
        al_is_vec(ho),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(cset, al_cons(al_at_c<0>(ho), al_at_c<1>(ho))))),
            [&]() -> AlVal {
              return al_or(
                small_trap_p,
                [&]() -> AlVal {
                  return xa_be_a64_ev_owners_only_p(hos, al_at_c<0>(ho), al_at_c<1>(ho));
                }
              );
            }
          );
        }
      );
      const auto no = [&]() -> AlVal {
        if (al_truthy(ok)) {
          return o;
        } else if (al_truthy(ho_ok)) {
          return std::vector<AlVal>{al_at_c<0>(ho), al_at_c<1>(ho), true};
        } else if (al_truthy(trap_p) || al_truthy(ret_stub_p)) {
          return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, true};
        } else {
          return o;
        }
      }();
      const auto cset1 = al_if(((!al_truthy(ok)) && al_is_vec(no) && (al_at_c<0>(no) >= int64_t{0})), [&]() { return al_put(cset, al_cons(al_at_c<0>(no), al_at_c<1>(no)), true); }, [&]() { return cset; });
      return xa_be_a64_ev_fix_cold_owners(
        v,
        ov,
        e,
        n,
        cset1,
        bmap,
        xa_be_a64_ev_reps(al_fx_sub(e, j), no, acc)
      );
    }
  }
}

/// Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
/// labels, register moves and branches owned like its structural twin in the body v[re, n)
/// (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
/// code a pass hoisted before the frame push.
[[nodiscard]] AlVal xa_be_a64_ev_prefix_twins(auto v, auto mv, auto j, auto pp, auto re, auto n, auto acc) {
  return xa_be_a64_ev_twins_loop(v, mv, j, pp, re, n, re, acc);
}

/// Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`).
[[nodiscard]] AlVal xa_be_a64_ev_twins_loop(auto v, auto mv, auto j, auto pp, auto re, auto n, auto c, auto acc) {
  if (j >= al_len(mv)) {
    return al_reverse(acc);
  } else if ((j >= pp) ||
    (!(al_is_null(al_at(mv, j)))) ||
    al_truthy(al_member(al_head(al_at(v, j)), sexp(al_sym("lbl"), al_sym("mov-rr"), al_sym("fmov-dd")))) ||
    al_truthy(xa_be_a64_ev_br_p(al_at(v, j)))) {
    return xa_be_a64_ev_twins_loop(
      v,
      mv,
      al_fx_add(j, int64_t{1}),
      pp,
      re,
      n,
      c,
      al_cons(al_at(mv, j), acc)
    );
  } else {
    const auto q0 = xa_be_a64_ev_twin_at(v, mv, al_at(v, j), c, n);
    const auto q = al_if((q0 >= int64_t{0}), [&]() { return q0; }, [&]() { return xa_be_a64_ev_twin_at(v, mv, al_at(v, j), re, c); });
    if (q < int64_t{0}) {
      return xa_be_a64_ev_twins_loop(
        v,
        mv,
        al_fx_add(j, int64_t{1}),
        pp,
        re,
        n,
        c,
        al_cons(nullptr, acc)
      );
    } else {
      return xa_be_a64_ev_twins_loop(
        v,
        mv,
        al_fx_add(j, int64_t{1}),
        pp,
        re,
        n,
        al_fx_add(q, int64_t{1}),
        al_cons(al_at(mv, q), acc)
      );
    }
  }
}

/// Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_twin_at(auto v, auto mv, auto ins, auto c, auto e) {
  if (c >= e) {
    return int64_t{-1};
  } else if (al_is_pair(xa_be_a64_ev_pos_key(al_at(mv, c))) &&
    al_truthy(xa_be_a64_ev_twin_p(al_at(v, c), ins))) {
    return c;
  } else {
    return xa_be_a64_ev_twin_at(v, mv, ins, al_fx_add(c, int64_t{1}), e);
  }
}

/// True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
/// numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
/// copy's labels).
[[nodiscard]] AlVal xa_be_a64_ev_twin_p(auto a, auto b) {
  return al_and(
    al_eq(al_head(a), al_head(b)),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(a) == xa_list_len(b)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_truthy(xa_be_a64_ev_br_p(a))) {
              return xa_be_a64_ev_twin_ops_p(
                al_reverse(al_tail(al_reverse(al_tail(a)))),
                al_reverse(al_tail(al_reverse(al_tail(b)))),
                true
              );
            } else {
              return xa_be_a64_ev_twin_ops_p(al_tail(a), al_tail(b), true);
            }
          }();
        }
      );
    }
  );
}

/// Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far).
[[nodiscard]] AlVal xa_be_a64_ev_twin_ops_p(auto a, auto b, auto eq_p) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_and(
      al_is_null(a),
      [&]() -> AlVal {
        return al_and(al_is_null(b), [&]() -> AlVal { return eq_p; });
      }
    );
  } else if (al_equal(al_head(a), al_head(b))) {
    return xa_be_a64_ev_twin_ops_p(al_tail(a), al_tail(b), true);
  } else if (al_is_int(al_head(a)) &&
    al_is_int(al_head(b)) &&
    (al_head(a) >= int64_t{0}) &&
    (al_head(a) < int64_t{31}) &&
    (al_head(b) >= int64_t{0}) &&
    (al_head(b) < int64_t{31})) {
    return xa_be_a64_ev_twin_ops_p(al_tail(a), al_tail(b), eq_p);
  } else {
    return nullptr;
  }
}

/// `xs` without its first `k` elements.
[[nodiscard]] AlVal xa_be_a64_ev_drop(auto xs, auto k) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_be_a64_ev_drop(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// `k` nils on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_nils(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_ev_nils(al_fx_sub(k, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// `k` copies of `x` on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_reps(auto k, auto x, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_ev_reps(al_fx_sub(k, int64_t{1}), x, al_cons(x, acc));
  }
}

/// Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
/// the glue a pass attaches to a position is no copy of its code).
[[nodiscard]] AlVal xa_be_a64_ev_hot_keys(auto iv, auto ov, auto j, auto n, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto k = [&]() -> AlVal {
      if (al_truthy(al_member(al_head(al_at(iv, j)), sexp(al_sym("lbl"), al_sym("mov-rr"), al_sym("fmov-dd")))) ||
        al_truthy(xa_be_a64_ev_br_p(al_at(iv, j)))) {
        return nullptr;
      } else {
        return xa_be_a64_ev_pos_key(al_at(ov, j));
      }
    }();
    return xa_be_a64_ev_hot_keys(
      iv,
      ov,
      al_fx_add(j, int64_t{1}),
      n,
      al_if(al_is_null(k), [&]() { return m; }, [&]() { return al_put(m, k, true); })
    );
  }
}

/// Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
/// of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
/// continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
/// runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
[[nodiscard]] AlVal xa_be_a64_ev_prefix_dups(auto iv, auto ov, auto tv, auto j, auto e, auto ks, auto bks, auto kd, auto acc) {
  if (j >= e) {
    return al_reverse(acc);
  } else {
    const auto o = al_at(ov, j);
    const auto k = xa_be_a64_ev_pos_key(o);
    const auto pv = al_if(al_is_pair(acc), [&]() { return al_head(acc); }, [&]() { return nullptr; });
    const auto glue_p = al_or(
      al_eq(al_head(al_at(iv, j)), al_sym("lbl")),
      [&]() -> AlVal {
        return al_or(
          xa_be_a64_ev_br_p(al_at(iv, j)),
          [&]() -> AlVal {
            return al_member(al_head(al_at(iv, j)), sexp(al_sym("mov-rr"), al_sym("fmov-dd")));
          }
        );
      }
    );
    const auto pv_ok = al_and(
      glue_p,
      [&]() -> AlVal {
        return (al_is_vec(pv) && (!(al_truthy(xa_be_a64_ev_dup_p(pv)) && (al_at_c<3>(pv) == int64_t{0}))));
      }
    );
    const auto o1 = [&]() -> AlVal {
      if (al_is_pair(k) && al_has(ks, k)) {
        if (al_equal(al_at(tv, j), o)) {
          return std::vector<AlVal>{al_at_c<0>(o), al_at_c<1>(o), nullptr, int64_t{1}};
        } else if (al_truthy(pv_ok)) {
          return pv;
        } else {
          return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}};
        }
      } else if (al_is_pair(k) && al_has(bks, al_head(k))) {
        if (al_truthy(pv_ok)) {
          return pv;
        } else {
          return std::vector<AlVal>{int64_t{-1}, int64_t{-1}, nullptr, int64_t{0}};
        }
      } else if (al_is_vec(pv) &&
        ((!al_is_vec(o)) || (al_is_pair(k) && al_has(kd, k) && (!(al_equal(o, pv)))))) {
        return pv;
      } else {
        return o;
      }
    }();
    return xa_be_a64_ev_prefix_dups(
      iv,
      ov,
      tv,
      al_fx_add(j, int64_t{1}),
      e,
      ks,
      bks,
      al_if((al_is_pair(k) && al_equal(o1, o)), [&]() { return al_put(kd, k, true); }, [&]() { return kd; }),
      al_cons(o1, acc)
    );
  }
}

/// End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
/// and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
/// `mv` ends it).
[[nodiscard]] AlVal xa_be_a64_ev_region_end(auto iv, auto mv, auto j, auto n) {
  const auto ins = al_if((j < n), [&]() { return al_at(iv, j); }, [&]() { return nullptr; });
  if (al_is_null(ins) ||
    ((!(al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})))) &&
      (!(al_eq(al_head(ins), al_sym("mov-rr")))) &&
      (al_truthy(al_member(al_head(ins), sexp(al_sym("lbl"), al_sym("bl"), al_sym("blr")))) ||
        al_is_pair(xa_be_a64_ev_pos_key(al_at(mv, j))) ||
        (al_truthy(xa_be_a64_ev_br_p(ins)) && (!(al_eq(al_head(ins), al_sym("b")))))))) {
    return j;
  } else if (al_eq(al_head(ins), al_sym("b"))) {
    return al_fx_add(j, int64_t{1});
  } else {
    return xa_be_a64_ev_region_end(iv, mv, al_fx_add(j, int64_t{1}), n);
  }
}

/// End of the run of owners equal to `o` in dv[j, n).
[[nodiscard]] AlVal xa_be_a64_ev_same_run(auto dv, auto j, auto n, auto o) {
  if ((j >= n) || (!(al_equal(al_at(dv, j), o)))) {
    return j;
  } else {
    return xa_be_a64_ev_same_run(dv, al_fx_add(j, int64_t{1}), n, o);
  }
}

/// Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end.
[[nodiscard]] AlVal xa_be_a64_ev_nonlbl_owner(auto iv, auto bv, auto j, auto d) {
  if ((j < int64_t{0}) || (j >= al_len(bv))) {
    return nullptr;
  } else if (al_eq(al_head(al_at(iv, j)), al_sym("lbl"))) {
    return xa_be_a64_ev_nonlbl_owner(iv, bv, al_fx_add(j, d), d);
  } else {
    return al_at(bv, j);
  }
}

/// `acc` with v[s, e) pushed in order.
[[nodiscard]] AlVal xa_be_a64_ev_push_range(auto v, auto s, auto e, auto acc) {
  if (s >= e) {
    return acc;
  } else {
    return xa_be_a64_ev_push_range(v, al_fx_add(s, int64_t{1}), e, al_cons(al_at(v, s), acc));
  }
}

/// True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
/// nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
[[nodiscard]] AlVal xa_be_a64_ev_pro_before_p(auto iv, auto ov, auto j) {
  if (j < int64_t{0}) {
    return true;
  } else if (al_eq(al_head(al_at(iv, j)), al_sym("lbl")) &&
    (!(al_is_vec(al_at(ov, j)))) &&
    (!(al_eq(al_at(ov, j), al_sym("pro"))))) {
    return xa_be_a64_ev_pro_before_p(iv, ov, al_fx_sub(j, int64_t{1}));
  } else {
    const auto o = al_at(ov, j);
    return ((!al_is_vec(o)) || (al_at_c<0>(o) < int64_t{0}));
  }
}

/// The run `(s . e)` of `runs` holding index `j`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_run_of_idx(auto runs, auto j) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if ((j >= al_head(al_head(runs))) && (j < al_tail(al_head(runs)))) {
    return al_head(runs);
  } else {
    return xa_be_a64_ev_run_of_idx(al_tail(runs), j);
  }
}

/// First non-label index from `s` (the first instruction a run's copy number is counted at).
[[nodiscard]] AlVal xa_be_a64_ev_run_first(auto iv, auto s) {
  if ((s >= al_len(iv)) || (!(al_eq(al_head(al_at(iv, s)), al_sym("lbl"))))) {
    return s;
  } else {
    return xa_be_a64_ev_run_first(iv, al_fx_add(s, int64_t{1}));
  }
}

/// Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`.
[[nodiscard]] AlVal xa_be_a64_ev_runs(auto ov, auto kv, auto j, auto n, auto s, auto acc) {
  if (j >= n) {
    return al_reverse(al_if((s < n), [&]() { return al_cons(al_list(al_at(ov, s), s, n), acc); }, [&]() { return acc; }));
  } else if (al_at(kv, j) == al_at(kv, s)) {
    return xa_be_a64_ev_runs(ov, kv, al_fx_add(j, int64_t{1}), n, s, acc);
  } else {
    return xa_be_a64_ev_runs(
      ov,
      kv,
      al_fx_add(j, int64_t{1}),
      n,
      j,
      al_cons(al_list(al_at(ov, s), s, j), acc)
    );
  }
}

/// Map `bid -> emitted position` of the block order `ord` from position `i`.
[[nodiscard]] AlVal xa_be_a64_ev_pos_map(auto ord, auto i, auto m) {
  if (al_is_null(ord)) {
    return m;
  } else {
    return xa_be_a64_ev_pos_map(al_tail(ord), al_fx_add(i, int64_t{1}), al_put(m, al_head(ord), i));
  }
}

/// AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil.
[[nodiscard]] AlVal xa_be_a64_ev_air_ins(auto air_fn, auto bid, auto idx) {
  const auto blks = xa_air_fn_blocks(air_fn);
  if ((bid < int64_t{0}) || (bid >= xa_air_v_nblks(blks))) {
    return nullptr;
  } else {
    const auto blk = xa_air_v_blk_at(blks, bid);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    if (idx < int64_t{0}) {
      return nullptr;
    } else if (idx < ni) {
      return xa_air_v_inst_at(insts, idx);
    } else if (idx == ni) {
      return xa_air_blk_term(blk);
    } else {
      return nullptr;
    }
  }
}

/// True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
/// label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
/// any `bl` / `blr` for `call.ext*`.
[[nodiscard]] AlVal xa_be_a64_ev_call_match_p(auto ins, auto m, auto cold_p, auto fn_lbl_map) {
  const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_be_a64_op_str(xa_air_inst_op(ins)); });
  if (al_equal(op, "call") || al_equal(op, "call.u")) {
    return (al_eq(al_head(m), al_sym("bl")) &&
      (!al_truthy(cold_p)) &&
      al_equal(al_nth(int64_t{1}, m), xa_be_a64_fn_lbl(xa_air_v_callee_name(xa_air_inst_args(ins)), fn_lbl_map)));
  } else if (al_equal(op, "call.rt")) {
    return (al_eq(al_head(m), al_sym("bl")) &&
      (!al_truthy(cold_p)) &&
      al_equal(al_nth(int64_t{1}, m), xa_air_v_callee_name(xa_air_inst_args(ins))));
  } else if (al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) {
    if (al_eq(al_head(m), al_sym("blr"))) {
      return (!al_truthy(cold_p));
    } else {
      return al_equal(al_nth(int64_t{1}, m), "rt_call_clo");
    }
  } else if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")) {
    return (!al_truthy(cold_p));
  } else {
    return nullptr;
  }
}

/// MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0.
[[nodiscard]] AlVal xa_be_a64_ev_mflags(auto mfn, auto bid, auto idx) {
  const auto blks = xa_air_ra_mfn_blks(mfn);
  if ((bid < int64_t{0}) || (bid >= al_len(blks))) {
    return int64_t{0};
  } else {
    const auto mis = al_at_c<4>(al_vec_ref(blks, bid));
    if ((idx < int64_t{0}) || (idx >= al_len(mis))) {
      return int64_t{0};
    } else {
      return xa_air_ra_minst_flags(al_vec_ref(mis, idx));
    }
  }
}

/// Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path).
[[nodiscard]] AlVal xa_be_a64_ev_path(auto o, auto two_p) {
  if (al_truthy(xa_be_a64_ev_dup_p(o)) && (al_at_c<3>(o) == int64_t{0})) {
    return "(pro)";
  } else if (al_truthy(xa_be_a64_ev_dup_p(o))) {
    return al_cat("(dup ", al_cat(al_str(al_at_c<3>(o)), ")"));
  } else if (al_truthy(al_at_c<2>(o))) {
    if (al_truthy(two_p)) {
      return "slow";
    } else {
      return "(rt-cold 0)";
    }
  } else if (al_truthy(two_p)) {
    return "fast";
  } else {
    return "main";
  }
}

/// Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector.
[[nodiscard]] AlVal xa_be_a64_ev_keys(auto ov, auto pos, auto j, auto n, auto acc) {
  if (j >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_a64_ev_keys(
      ov,
      pos,
      al_fx_add(j, int64_t{1}),
      n,
      al_cons(xa_be_a64_ev_key(al_at(ov, j), pos), acc)
    );
  }
}

/// True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`.
[[nodiscard]] AlVal xa_be_a64_ev_has_cold_p(auto runs, auto bid, auto idx) {
  if (al_is_null(runs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_head(al_head(runs));
    return al_and(
      al_is_vec(o),
      [&]() -> AlVal {
        return al_and(
          al_at_c<2>(o),
          [&]() -> AlVal {
            return ((al_at_c<0>(o) == bid) && (al_at_c<1>(o) == idx));
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_a64_ev_has_cold_p(al_tail(runs), bid, idx);
  }
}

/// True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`).
[[nodiscard]] AlVal xa_be_a64_ev_two_p(auto afn, auto runs, auto bid, auto idx) {
  const auto ins = xa_be_a64_ev_air_ins(afn, bid, idx);
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_be_a64_op_str(xa_air_inst_op(ins)), "call.clo"),
        [&]() -> AlVal {
          return xa_be_a64_ev_has_cold_p(runs, bid, idx);
        }
      );
    }
  );
}

/// `(blk idx path start end)` text of one range of owner `o`.
[[nodiscard]] AlVal xa_be_a64_ev_rng_text(auto bid, auto idx, auto path, auto s, auto e) {
  return xa_cat5(
    xa_cat4(" (", al_str(bid), " ", al_str(idx)),
    " ",
    path,
    " ",
    xa_cat4(al_str(s), " ", al_str(e), ")")
  );
}

/// The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
/// its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
/// position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
[[nodiscard]] AlVal xa_be_a64_ev_seq(auto runs, auto afn, auto n, auto cb, auto ni, auto seen, auto acc) {
  if (al_is_null(runs)) {
    return xa_be_a64_ev_seq_rest(afn, int64_t{0}, n, seen, xa_be_a64_ev_close(afn, cb, ni, n, acc));
  } else {
    const auto r = al_head(runs);
    const auto o = al_nth(int64_t{0}, r);
    if (!al_is_vec(o)) {
      return xa_be_a64_ev_seq(al_tail(runs), afn, n, cb, ni, seen, acc);
    } else if (al_truthy(al_at_c<2>(o)) || al_truthy(xa_be_a64_ev_dup_p(o))) {
      return xa_be_a64_ev_seq(al_tail(runs), afn, n, cb, ni, seen, al_cons(r, acc));
    } else if (al_equal(al_at_c<0>(o), cb)) {
      return xa_be_a64_ev_seq(
        al_tail(runs),
        afn,
        n,
        cb,
        al_fx_add(al_at_c<1>(o), int64_t{1}),
        seen,
        al_cons(r, xa_be_a64_ev_empties(cb, ni, al_at_c<1>(o), al_nth(int64_t{1}, r), acc))
      );
    } else {
      const auto a1 = xa_be_a64_ev_close(afn, cb, ni, al_nth(int64_t{1}, r), acc);
      return xa_be_a64_ev_seq(
        al_tail(runs),
        afn,
        n,
        al_at_c<0>(o),
        al_fx_add(al_at_c<1>(o), int64_t{1}),
        al_put(seen, al_at_c<0>(o), true),
        al_cons(r, xa_be_a64_ev_empties(
          al_at_c<0>(o),
          int64_t{0},
          al_at_c<1>(o),
          al_nth(int64_t{1}, r),
          a1
        ))
      );
    }
  }
}

/// Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_empties(auto bid, auto i, auto k, auto pos, auto acc) {
  if (i >= k) {
    return acc;
  } else {
    return xa_be_a64_ev_empties(
      bid,
      al_fx_add(i, int64_t{1}),
      k,
      pos,
      al_cons(al_list(std::vector<AlVal>{bid, i, nullptr}, pos, pos), acc)
    );
  }
}

/// `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`.
[[nodiscard]] AlVal xa_be_a64_ev_close(auto afn, auto cb, auto ni, auto pos, auto acc) {
  if (al_is_null(cb) || (cb < int64_t{0})) {
    return acc;
  } else {
    return xa_be_a64_ev_empties(
      cb,
      ni,
      al_fx_add(xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), cb))), int64_t{1}),
      pos,
      acc
    );
  }
}

/// `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order.
[[nodiscard]] AlVal xa_be_a64_ev_seq_rest(auto afn, auto b, auto n, auto seen, auto acc) {
  if (b >= xa_air_v_nblks(xa_air_fn_blocks(afn))) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_ev_seq_rest(
      afn,
      al_fx_add(b, int64_t{1}),
      n,
      seen,
      al_if(al_has(seen, b), [&]() { return acc; }, [&]() { return xa_be_a64_ev_close(afn, b, int64_t{0}, n, acc); })
    );
  }
}

/// imap range texts of the sequence entries `es`, on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_seq_text(auto es, auto afn, auto runs, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else {
    const auto o = al_nth(int64_t{0}, al_head(es));
    return xa_be_a64_ev_seq_text(
      al_tail(es),
      afn,
      runs,
      al_cons(xa_be_a64_ev_rng_text(
        al_at_c<0>(o),
        al_at_c<1>(o),
        xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at_c<0>(o), al_at_c<1>(o))),
        al_nth(int64_t{1}, al_head(es)),
        al_nth(int64_t{2}, al_head(es))
      ), acc)
    );
  }
}

/// Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot).
[[nodiscard]] AlVal xa_be_a64_ev_sel_runs(auto runs, auto cold_p, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else {
    const auto o = al_head(al_head(runs));
    return xa_be_a64_ev_sel_runs(
      al_tail(runs),
      cold_p,
      [&]() -> AlVal {
        if (al_is_vec(o) &&
          (!al_truthy(xa_be_a64_ev_dup_p(o))) &&
          al_eq((!al_is_null(al_at_c<2>(o))), cold_p) &&
          (al_truthy(cold_p) || (al_at_c<0>(o) >= int64_t{0}))) {
          return al_cons(al_head(runs), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
/// a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
/// and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
[[nodiscard]] AlVal xa_be_a64_ev_calls(auto v, auto j, auto n, auto own, auto kv, auto afn, auto mfn, auto runs, auto fn_lbl_map, auto used, auto acc, auto bound) {
  if (j >= n) {
    return al_cons(al_reverse(acc), al_reverse(bound));
  } else {
    const auto m = al_at(v, j);
    const auto o = al_at(own, j);
    if (!(al_eq(al_head(m), al_sym("bl")) || al_eq(al_head(m), al_sym("blr")))) {
      return xa_be_a64_ev_calls(
        v,
        al_fx_add(j, int64_t{1}),
        n,
        own,
        kv,
        afn,
        mfn,
        runs,
        fn_lbl_map,
        used,
        acc,
        bound
      );
    } else {
      const auto hit = al_and(
        al_is_vec(o),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(o) >= int64_t{0}),
            [&]() -> AlVal {
              return al_and(
                (!(al_has(used, al_at(kv, j)))),
                [&]() -> AlVal {
                  return xa_be_a64_ev_call_match_p(
                    xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o)),
                    m,
                    al_at_c<2>(o),
                    fn_lbl_map
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(hit)) {
        const auto fl = xa_be_a64_ev_mflags(mfn, al_at_c<0>(o), al_at_c<1>(o));
        const auto path = xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at_c<0>(o), al_at_c<1>(o)));
        return xa_be_a64_ev_calls(
          v,
          al_fx_add(j, int64_t{1}),
          n,
          own,
          kv,
          afn,
          mfn,
          runs,
          fn_lbl_map,
          al_put(used, al_at(kv, j), true),
          al_cons(xa_cat5(
            xa_cat3(" (", al_str(j), " (air "),
            al_str(al_at_c<0>(o)),
            " ",
            al_str(al_at_c<1>(o)),
            xa_cat5(" ", path, ") ", al_str((fl & int64_t{1})), ")")
          ), acc),
          al_cons(al_list(j, al_at_c<0>(o), al_at_c<1>(o), path, fl), bound)
        );
      } else {
        const auto og = xa_be_a64_csp_ev_origin(v, j, n);
        return xa_be_a64_ev_calls(
          v,
          al_fx_add(j, int64_t{1}),
          n,
          own,
          kv,
          afn,
          mfn,
          runs,
          fn_lbl_map,
          used,
          al_cons(al_cat(" (", al_cat(al_str(j), al_cat(" ", al_cat(og, (al_string_eq_at(og, int64_t{0}, "(rt trap") ? " 0)" : " 1)"))))), acc),
          bound
        );
      }
    }
  }
}

/// `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
/// paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
/// safepoint (MIR flag 256, `bound`) whose call saves nothing.
[[nodiscard]] AlVal xa_be_a64_ev_sites(auto v, auto sp, auto n, auto nn, auto bound, auto acc) {
  if (al_is_null(bound)) {
    return acc;
  } else {
    const auto b = al_head(bound);
    const auto j = al_nth(int64_t{0}, b);
    return xa_be_a64_ev_sites(
      v,
      sp,
      n,
      nn,
      al_tail(bound),
      [&]() -> AlVal {
        if ((!((al_nth(int64_t{4}, b) & int64_t{256}) == int64_t{0})) &&
          al_is_null(xa_be_a64_csp_ev_plan(
            xa_be_a64_csp_ev_saves(
              v,
              sp,
              xa_be_a64_csp_ev_run_start(v, al_fx_sub(j, int64_t{1})),
              j,
              nullptr
            ),
            v,
            sp,
            j,
            xa_be_a64_csp_ev_run_start(v, al_fx_sub(j, int64_t{1})),
            n,
            nn,
            nullptr
          ))) {
          return al_cons(al_cat(" (site ", al_cat(al_str(j), " (plan))")), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
/// (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
[[nodiscard]] AlVal xa_be_a64_ev_ordinary(auto bound, auto m) {
  if (al_is_null(bound)) {
    return m;
  } else {
    return xa_be_a64_ev_ordinary(
      al_tail(bound),
      al_if(((al_nth(int64_t{4}, al_head(bound)) & int64_t{256}) == int64_t{0}), [&]() { return al_put(m, al_nth(int64_t{0}, al_head(bound)), true); }, [&]() { return m; })
    );
  }
}

/// Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_first_def(auto v, auto s, auto e, auto loc) {
  if (s >= e) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_writes_p(al_at(v, s), loc))) {
    return s;
  } else {
    return xa_be_a64_ev_first_def(v, al_fx_add(s, int64_t{1}), e, loc);
  }
}

/// Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
/// or sp, or any FP register), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_last_def(auto v, auto s, auto e, auto loc) {
  if (e <= s) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_writes_p(al_at(v, al_fx_sub(e, int64_t{1})), loc))) {
    return al_fx_sub(e, int64_t{1});
  } else {
    return xa_be_a64_ev_last_def(v, s, al_fx_sub(e, int64_t{1}), loc);
  }
}

/// xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
/// instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
[[nodiscard]] AlVal xa_be_a64_ev_last_def_bl(auto v, auto s, auto e, auto loc) {
  if (e <= s) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_a64_ev_writes_p(al_at(v, al_fx_sub(e, int64_t{1})), loc))) {
    return al_fx_sub(e, int64_t{1});
  } else if (al_truthy(al_member(al_head(al_at(v, al_fx_sub(e, int64_t{1}))), sexp(al_sym("bl"), al_sym("blr")))) &&
    (al_equal(loc, "x0") || al_equal(loc, ""))) {
    return al_fx_sub(e, int64_t{1});
  } else {
    return xa_be_a64_ev_last_def_bl(v, s, al_fx_sub(e, int64_t{1}), loc);
  }
}

/// Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "".
[[nodiscard]] AlVal xa_be_a64_ev_ra_reg(auto bind, auto nm) {
  const auto vid = xa_air_ra_vmap_get(al_at_c<7>(bind), nm);
  const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return xa_be_a64_ra_loc(al_at_c<8>(bind), vid); });
  if (al_is_str(loc) &&
    (al_len(loc) >= int64_t{2}) &&
    (al_string_eq_at(loc, int64_t{0}, "x") || al_string_eq_at(loc, int64_t{0}, "d")) &&
    (xa_be_a64_gpr_id(loc) < int64_t{29})) {
    return loc;
  } else {
    return "";
  }
}

/// True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
/// user, such as a compare feeding a branch, has none and gets no def anchor).
[[nodiscard]] AlVal xa_be_a64_ev_loc_p(auto bind, auto nm) {
  const auto vid = xa_air_ra_vmap_get(al_at_c<7>(bind), nm);
  return ((!al_is_null(vid)) && (!(al_is_null(xa_be_a64_ra_loc(al_at_c<8>(bind), vid)))));
}

/// Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
/// forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
[[nodiscard]] AlVal xa_be_a64_ev_anchor(auto v, auto h, auto hs, auto loc, auto afn, auto bind) {
  const auto s = al_nth(int64_t{1}, h);
  const auto e = al_nth(int64_t{2}, h);
  const auto code_p = ((s < e) && (!(al_truthy(xa_be_a64_ev_lbls_only_p(v, s, e)))));
  const auto j0 = al_if(al_equal(loc, ""), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_ev_last_def_bl(v, s, e, loc); });
  const auto j0a = [&]() -> AlVal {
    if ((j0 >= int64_t{0}) && (al_fx_add(j0, int64_t{1}) < e)) {
      const auto jn2 = xa_be_a64_ev_last_nonaddr(v, al_fx_add(j0, int64_t{1}), e);
      if ((jn2 >= int64_t{0}) &&
        al_truthy(al_member(al_head(al_at(v, jn2)), sexp(
          al_sym("add-r"),
          al_sym("sub-r"),
          al_sym("add-i"),
          al_sym("sub-i"),
          al_sym("mul"),
          al_sym("madd"),
          al_sym("msub"),
          al_sym("and-r"),
          al_sym("orr-r"),
          al_sym("eor-r")
        )))) {
        return jn2;
      } else {
        return j0;
      }
    } else {
      return j0;
    }
  }();
  const auto nx = al_if(al_truthy(code_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_next_run(hs, al_at_c<0>(al_nth(int64_t{0}, h)), e); });
  const auto pv0 = al_if(al_truthy(code_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_prev_run(hs, al_at_c<0>(al_nth(int64_t{0}, h)), s, nullptr); });
  const auto pv = [&]() -> AlVal {
    if ((!al_is_null(pv0)) &&
      (al_at_c<1>(al_nth(int64_t{0}, pv0)) == al_fx_sub(al_at_c<1>(al_nth(int64_t{0}, h)), int64_t{1}))) {
      return pv0;
    } else {
      return nullptr;
    }
  }();
  const auto nrl = al_if(al_is_null(nx), [&]() { return ""; }, [&]() { return xa_be_a64_ev_owner_reg(afn, bind, al_nth(int64_t{0}, nx)); });
  const auto jn = [&]() -> AlVal {
    if (al_is_null(nx) ||
      al_equal(loc, "") ||
      al_equal(nrl, loc) ||
      al_truthy(xa_be_a64_ev_has_call_p(v, al_nth(int64_t{1}, nx), al_nth(int64_t{2}, nx))) ||
      (al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, al_nth(int64_t{0}, nx), nrl, v, nx)) &&
        al_equal(xa_be_a64_ev_owner_reg(
          afn,
          bind,
          std::vector<AlVal>{
            al_at_c<0>(al_nth(int64_t{0}, nx)),
            al_fx_add(al_at_c<1>(al_nth(int64_t{0}, nx)), int64_t{1}),
            al_at_c<2>(al_nth(int64_t{0}, nx)),
          }
        ), loc))) {
      return int64_t{-1};
    } else {
      return xa_be_a64_ev_first_def(v, al_nth(int64_t{1}, nx), al_nth(int64_t{2}, nx), loc);
    }
  }();
  const auto jp = [&]() -> AlVal {
    if (al_is_null(pv) ||
      al_equal(loc, "") ||
      al_truthy(xa_be_a64_ev_has_call_p(v, al_nth(int64_t{1}, pv), al_nth(int64_t{2}, pv)))) {
      return int64_t{-1};
    } else {
      return xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, pv), al_nth(int64_t{2}, pv), loc);
    }
  }();
  if (j0a >= int64_t{0}) {
    return j0a;
  } else if (al_truthy(code_p)) {
    const auto pp = xa_be_a64_ev_push_at(v, s, e);
    if (pp > s) {
      return xa_be_a64_ev_spill_def(v, s, pp);
    } else {
      return xa_be_a64_ev_spill_def(v, s, e);
    }
  } else if ((jp >= int64_t{0}) &&
    al_truthy(xa_be_a64_ev_fused_next_p(
      afn,
      hs,
      bind,
      al_nth(int64_t{0}, pv),
      xa_be_a64_ev_owner_reg(afn, bind, al_nth(int64_t{0}, pv)),
      v,
      pv
    ))) {
    return jp;
  } else if (jn >= int64_t{0}) {
    return jn;
  } else {
    return jp;
  }
}

/// True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere).
[[nodiscard]] AlVal xa_be_a64_ev_lbls_only_p(auto v, auto s, auto e) {
  if (s >= e) {
    return true;
  } else if (!(al_eq(al_head(al_at(v, s)), al_sym("lbl")))) {
    return nullptr;
  } else {
    return xa_be_a64_ev_lbls_only_p(v, al_fx_add(s, int64_t{1}), e);
  }
}

/// Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
/// register the range's last frame store stores (the value's bits on their way to its slot), else the last register
/// write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_spill_def(auto v, auto s, auto e) {
  const auto k = xa_be_a64_ev_last_store(v, s, e);
  const auto r = [&]() -> AlVal {
    if (k < int64_t{0}) {
      return "";
    } else if (al_truthy(al_member(al_head(al_at(v, k)), sexp(al_sym("stur-d"), al_sym("str-d"))))) {
      return al_cat("d", al_str(al_nth(int64_t{1}, al_at(v, k))));
    } else {
      return xa_be_a64_ev_anchor_reg(al_list(al_sym("ldur-x"), al_nth(int64_t{1}, al_at(v, k))), "");
    }
  }();
  const auto j = al_if(al_equal(r, ""), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_ev_last_def_bl(v, s, k, r); });
  if (j >= int64_t{0}) {
    return j;
  } else {
    return xa_be_a64_ev_last_dup_loop(v, s, e, int64_t{-1});
  }
}

/// Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_last_store(auto v, auto s, auto e) {
  if (e <= s) {
    return int64_t{-1};
  } else if (al_truthy(al_member(al_head(al_at(v, al_fx_sub(e, int64_t{1}))), sexp(al_sym("stur-x"), al_sym("str-x"), al_sym("stur-d"), al_sym("str-d")))) &&
    (!(al_truthy(al_member(al_head(al_at(v, al_fx_sub(e, int64_t{1}))), sexp(al_sym("stur-x"), al_sym("str-x")))) &&
      al_equal(al_nth(int64_t{1}, al_at(v, al_fx_sub(e, int64_t{1}))), int64_t{16}) &&
      al_truthy([&]() -> AlVal {
        const auto d16 = xa_be_a64_ev_last_def_bl(v, s, al_fx_sub(e, int64_t{1}), "x16");
        return ((d16 >= int64_t{0}) &&
          al_equal(al_at(v, d16), sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0})));
      }())))) {
    return al_fx_sub(e, int64_t{1});
  } else {
    return xa_be_a64_ev_last_store(v, s, al_fx_sub(e, int64_t{1}));
  }
}

/// Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
/// register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_last_nonaddr(auto v, auto s, auto e) {
  const auto j = xa_be_a64_ev_last_def(v, s, e, "");
  if (j < int64_t{0}) {
    return int64_t{-1};
  } else if (al_truthy(al_member(al_head(al_at(v, j)), sexp(al_sym("add-i"), al_sym("sub-i"), al_sym("add-i12"), al_sym("sub-i12")))) &&
    al_equal(al_nth(int64_t{2}, al_at(v, j)), int64_t{29})) {
    return xa_be_a64_ev_last_nonaddr(v, s, j);
  } else if (al_eq(al_head(al_at(v, j)), al_sym("ldr-x")) &&
    al_equal(al_nth(int64_t{1}, al_at(v, j)), al_nth(int64_t{2}, al_at(v, j))) &&
    al_equal(al_nth(int64_t{3}, al_at(v, j)), int64_t{0}) &&
    (j > s) &&
    al_truthy(al_member(al_head(al_at(v, al_fx_sub(j, int64_t{1}))), sexp(al_sym("sub-i"), al_sym("sub-i12")))) &&
    al_equal(al_nth(int64_t{1}, al_at(v, al_fx_sub(j, int64_t{1}))), al_nth(int64_t{1}, al_at(v, j))) &&
    al_equal(al_nth(int64_t{2}, al_at(v, al_fx_sub(j, int64_t{1}))), int64_t{29})) {
    return xa_be_a64_ev_last_nonaddr(v, s, al_fx_sub(j, int64_t{1}));
  } else if (al_equal(al_at(v, j), sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0})) &&
    (xa_be_a64_ev_last_def(v, s, j, "") >= int64_t{0})) {
    return xa_be_a64_ev_last_nonaddr(v, s, j);
  } else {
    return j;
  }
}

/// RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot).
[[nodiscard]] AlVal xa_be_a64_ev_owner_reg(auto afn, auto bind, auto o) {
  const auto ins = xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o));
  const auto ds = al_if((al_is_null(ins) || al_truthy(xa_be_a64_ev_term_p(afn, al_at_c<0>(o), al_at_c<1>(o)))), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ins); });
  if (al_is_pair(ds)) {
    return xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(al_head(ds)));
  } else {
    return "";
  }
}

/// The non-empty run of `hs` holding index `j`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_run_of(auto hs, auto j) {
  if (al_is_null(hs)) {
    return nullptr;
  } else if ((j >= al_nth(int64_t{1}, al_head(hs))) && (j < al_nth(int64_t{2}, al_head(hs)))) {
    return al_head(hs);
  } else {
    return xa_be_a64_ev_run_of(al_tail(hs), j);
  }
}

/// Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
/// pair load anchors two values, one per register).
[[nodiscard]] AlVal xa_be_a64_ev_claim_key(auto v, auto j, auto rloc) {
  return al_cat(al_str(j), al_cat(":", xa_be_a64_ev_anchor_reg(al_at(v, j), rloc)));
}

/// Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1.
[[nodiscard]] AlVal xa_be_a64_ev_last_free(auto v, auto s, auto e, auto claimed) {
  const auto j = xa_be_a64_ev_last_def(v, s, e, "");
  if (j < int64_t{0}) {
    return int64_t{-1};
  } else if (al_has(claimed, xa_be_a64_ev_claim_key(v, j, ""))) {
    return xa_be_a64_ev_last_free(v, s, j, claimed);
  } else {
    return j;
  }
}

/// Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil.
[[nodiscard]] AlVal xa_be_a64_ev_prev_run(auto hs, auto bid, auto s, auto acc) {
  if (al_is_null(hs)) {
    return acc;
  } else if ((al_at_c<0>(al_nth(int64_t{0}, al_head(hs))) == bid) &&
    (al_nth(int64_t{2}, al_head(hs)) == s) &&
    (al_nth(int64_t{1}, al_head(hs)) < al_nth(int64_t{2}, al_head(hs)))) {
    return xa_be_a64_ev_prev_run(al_tail(hs), bid, s, al_head(hs));
  } else {
    return xa_be_a64_ev_prev_run(al_tail(hs), bid, s, acc);
  }
}

/// First non-empty hot run of block `bid` starting at `s` in `hs`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_next_run(auto hs, auto bid, auto s) {
  if (al_is_null(hs)) {
    return nullptr;
  } else if ((al_at_c<0>(al_nth(int64_t{0}, al_head(hs))) == bid) &&
    (al_nth(int64_t{1}, al_head(hs)) == s) &&
    (al_nth(int64_t{1}, al_head(hs)) < al_nth(int64_t{2}, al_head(hs)))) {
    return al_head(hs);
  } else {
    return xa_be_a64_ev_next_run(al_tail(hs), bid, s);
  }
}

/// True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs).
[[nodiscard]] AlVal xa_be_a64_ev_writes_p(auto ins, auto loc) {
  const auto ds = xa_be_a64_ev_dst_regs(ins);
  return (al_is_pair(ds) && (al_equal(loc, "") || (!(al_is_null(al_member(loc, ds))))));
}

/// Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
/// destination (xa-be-a64-ev-dst-reg), else nil.
[[nodiscard]] AlVal xa_be_a64_ev_dst_regs(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-pre")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    return xa_be_a64_ev_gprs_below_29(
      al_list(al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
      nullptr
    );
  } else if (al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return al_list(
      al_cat("d", al_str(al_nth(int64_t{1}, ins))),
      al_cat("d", al_str(al_nth(int64_t{2}, ins)))
    );
  } else {
    const auto d = xa_be_a64_ev_dst_reg(ins);
    if (al_equal(d, "")) {
      return nullptr;
    } else {
      return al_list(d);
    }
  }
}

/// Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed.
[[nodiscard]] AlVal xa_be_a64_ev_gprs_below_29(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else if (al_is_int(al_head(rs)) && (al_head(rs) < int64_t{29})) {
    return xa_be_a64_ev_gprs_below_29(al_tail(rs), al_cons(al_cat("x", al_str(al_head(rs))), acc));
  } else {
    return xa_be_a64_ev_gprs_below_29(al_tail(rs), acc);
  }
}

/// Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
/// first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
[[nodiscard]] AlVal xa_be_a64_ev_anchor_reg(auto ins, auto rloc) {
  const auto ds = al_if(al_truthy(al_member(al_head(ins), sexp(al_sym("bl"), al_sym("blr")))), [&]() { return al_list("x0"); }, [&]() { return xa_be_a64_ev_dst_regs(ins); });
  if (al_is_null(ds)) {
    return "";
  } else if ((!(al_equal(rloc, ""))) && al_truthy(al_member(rloc, ds))) {
    return rloc;
  } else {
    return al_head(ds);
  }
}

/// Destination register name ("xN" / "dN") of a single-destination instruction, or "".
[[nodiscard]] AlVal xa_be_a64_ev_dst_reg(auto ins) {
  const auto op = al_head(ins);
  if (al_truthy(xa_be_a64_peep_single_gpr_def_p(op)) &&
    al_is_int(al_nth(int64_t{1}, ins)) &&
    (al_nth(int64_t{1}, ins) < int64_t{29})) {
    return al_cat("x", al_str(al_nth(int64_t{1}, ins)));
  } else if (al_truthy(al_member(op, sexp(
    al_sym("fadd-d"),
    al_sym("fsub-d"),
    al_sym("fmul-d"),
    al_sym("fdiv-d"),
    al_sym("fsqrt-d"),
    al_sym("frintm-d"),
    al_sym("frintp-d"),
    al_sym("frintz-d"),
    al_sym("fmadd-d"),
    al_sym("fmsub-d"),
    al_sym("fmov-dd"),
    al_sym("fmov-dx"),
    al_sym("scvtf-dx"),
    al_sym("fcsel-d"),
    al_sym("ldr-d"),
    al_sym("ldur-d"),
    al_sym("fmov-di"),
    al_sym("fadd-s"),
    al_sym("fsub-s"),
    al_sym("fmul-s"),
    al_sym("fdiv-s"),
    al_sym("fsqrt-s"),
    al_sym("fmadd-s"),
    al_sym("fmsub-s"),
    al_sym("fmov-ss"),
    al_sym("fmov-sx"),
    al_sym("fcvt-ds"),
    al_sym("fcvt-sd"),
    al_sym("ldr-s"),
    al_sym("ldur-s"),
    al_sym("ldr-q"),
    al_sym("ldur-q"),
    al_sym("ldr-rd"),
    al_sym("ldr-rs"),
    al_sym("ldr-rq"),
    al_sym("cnt-8b"),
    al_sym("addv-8b"),
    al_sym("v-mov"),
    al_sym("v-fcvtl"),
    al_sym("v-fcvtl2"),
    al_sym("v-sxtl"),
    al_sym("v-addp-d"),
    al_sym("v-faddp-d"),
    al_sym("v-dup-s"),
    al_sym("v-dup-d"),
    al_sym("v-movi0")
  )))) {
    return al_cat("d", al_str(al_nth(int64_t{1}, ins)));
  } else if (al_truthy(al_member(op, sexp(
    al_sym("v-add"),
    al_sym("v-sub"),
    al_sym("v-mul"),
    al_sym("v-mla"),
    al_sym("v-smin"),
    al_sym("v-smax"),
    al_sym("v-cmeq"),
    al_sym("v-cmgt"),
    al_sym("v-fadd"),
    al_sym("v-fsub"),
    al_sym("v-fmul"),
    al_sym("v-fmla"),
    al_sym("v-fcmeq"),
    al_sym("v-fcmgt"),
    al_sym("v-orr"),
    al_sym("v-and"),
    al_sym("v-bsl"),
    al_sym("v-addv"),
    al_sym("v-sminv"),
    al_sym("v-smaxv"),
    al_sym("v-dup-gpr"),
    al_sym("v-ushr"),
    al_sym("v-usra"),
    al_sym("v-dup-elt"),
    al_sym("v-fdiv"),
    al_sym("v-fsqrt")
  )))) {
    return al_cat("d", al_str(al_nth(int64_t{2}, ins)));
  } else {
    return "";
  }
}

/// True for an AIR call opcode whose result 0 is written by the call instruction itself.
[[nodiscard]] AlVal xa_be_a64_ev_call_op_p(auto op) {
  return (al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "call.ext.raw"));
}

/// `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_call_anchors(auto bound, auto bid, auto idx, auto acc) {
  if (al_is_null(bound)) {
    return acc;
  } else if ((al_nth(int64_t{1}, al_head(bound)) == bid) && (al_nth(int64_t{2}, al_head(bound)) == idx)) {
    return xa_be_a64_ev_call_anchors(
      al_tail(bound),
      bid,
      idx,
      al_cons(al_cat(" (", al_cat(al_nth(int64_t{3}, al_head(bound)), al_cat(" ", al_cat(al_str(al_nth(int64_t{0}, al_head(bound))), " 0)")))), acc)
    );
  } else {
    return xa_be_a64_ev_call_anchors(al_tail(bound), bid, idx, acc);
  }
}

/// `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
/// for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
/// write of its hot range.
[[nodiscard]] AlVal xa_be_a64_ev_defs(auto hs, auto v, auto afn, auto bound, auto acc, auto bind) {
  const auto r0 = xa_be_a64_ev_defs_loop(hs, hs, v, afn, bound, acc, bind, AlMap{}, int64_t{0});
  return al_head(xa_be_a64_ev_defs_loop(
    hs,
    hs,
    v,
    afn,
    bound,
    al_head(r0),
    bind,
    al_tail(r0),
    int64_t{1}
  ));
}

/// Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
/// own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
/// neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
[[nodiscard]] AlVal xa_be_a64_ev_defs_loop(auto hr, auto hs, auto v, auto afn, auto bound, auto acc, auto bind, auto claimed, auto pass) {
  if (al_is_null(hr)) {
    return al_cons(acc, claimed);
  } else if (!(al_eq((al_nth(int64_t{1}, al_head(hr)) < al_nth(int64_t{2}, al_head(hr))), (pass == int64_t{0})))) {
    return xa_be_a64_ev_defs_loop(al_tail(hr), hs, v, afn, bound, acc, bind, claimed, pass);
  } else {
    const auto o = al_nth(int64_t{0}, al_head(hr));
    const auto ins = xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o));
    const auto dsts = al_if((al_is_null(ins) || al_truthy(xa_be_a64_ev_term_p(afn, al_at_c<0>(o), al_at_c<1>(o)))), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(ins); });
    const auto op = al_if(al_is_null(ins), [&]() { return ""; }, [&]() { return xa_be_a64_op_str(xa_air_inst_op(ins)); });
    const auto d0 = al_if(al_is_pair(dsts), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
    const auto fp_p = al_and(
      (!al_is_null(d0)),
      [&]() -> AlVal {
        return al_member(al_str(xa_air_v_dst_type(d0)), sexp("f64", "f32"));
      }
    );
    const auto rloc = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d0)); });
    const auto fpv = [&]() -> AlVal {
      if ((pass == int64_t{1}) &&
        (!al_is_null(d0)) &&
        (!al_truthy(xa_be_a64_ev_call_op_p(op))) &&
        al_is_null(xa_be_a64_ev_copy_src(ins))) {
        return xa_be_a64_ev_fused_prev(afn, hs, bind, o, v);
      } else {
        return int64_t{-1};
      }
    }();
    const auto j0 = [&]() -> AlVal {
      if (al_is_null(d0) || al_truthy(xa_be_a64_ev_call_op_p(op))) {
        return int64_t{-1};
      } else if ((!(al_truthy(xa_be_a64_ev_loc_p(bind, xa_air_v_dst_name(d0))))) &&
        ((pass == int64_t{1}) || al_equal(al_str(xa_air_v_dst_type(d0)), "b1"))) {
        return fpv;
      } else if (al_equal(al_str(xa_air_v_dst_type(d0)), "b1") &&
        (al_nth(int64_t{1}, al_head(hr)) >= al_nth(int64_t{2}, al_head(hr)))) {
        return int64_t{-1};
      } else if ((pass == int64_t{0}) &&
        al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, o, rloc, v, al_head(hr)))) {
        return int64_t{-1};
      } else {
        const auto ja = xa_be_a64_ev_anchor(v, al_head(hr), hs, rloc, afn, bind);
        if (ja >= int64_t{0}) {
          return ja;
        } else {
          return fpv;
        }
      }
    }();
    const auto alias_p = ((!al_is_null(d0)) &&
      (!al_is_null(xa_be_a64_ev_copy_src(ins))) &&
      (xa_be_a64_ev_last_def(
        v,
        al_nth(int64_t{1}, al_head(hr)),
        al_nth(int64_t{2}, al_head(hr)),
        ""
      ) < int64_t{0}));
    const auto c0 = ((j0 >= int64_t{0}) && al_has(claimed, xa_be_a64_ev_claim_key(v, j0, rloc)));
    const auto jr = al_if(al_truthy(c0), [&]() { return xa_be_a64_ev_run_of(hs, j0); }, [&]() { return nullptr; });
    const auto j = [&]() -> AlVal {
      if (al_truthy(alias_p)) {
        return int64_t{-1};
      } else if (!al_truthy(c0)) {
        return j0;
      } else if (al_is_null(jr)) {
        return int64_t{-1};
      } else {
        return xa_be_a64_ev_last_free(v, al_nth(int64_t{1}, jr), al_nth(int64_t{2}, jr), claimed);
      }
    }();
    const auto src = al_if(al_truthy(alias_p), [&]() { return xa_be_a64_ev_copy_src(ins); }, [&]() { return nullptr; });
    const auto dsa = [&]() -> AlVal {
      if (al_is_null(d0) ||
        al_truthy(xa_be_a64_ev_call_op_p(op)) ||
        (!al_is_null(xa_be_a64_ev_copy_src(ins))) ||
        (pass == int64_t{1})) {
        return nullptr;
      } else {
        const auto x = al_get(al_at_c<11>(bind), al_cons(al_at_c<0>(o), al_at_c<1>(o)));
        if (al_is_null(x)) {
          return nullptr;
        } else {
          return x;
        }
      }
    }();
    const auto anch0 = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return nullptr;
      } else if (al_truthy(xa_be_a64_ev_call_op_p(op))) {
        return xa_be_a64_ev_call_anchors(bound, al_at_c<0>(o), al_at_c<1>(o), nullptr);
      } else if (j >= int64_t{0}) {
        return al_list(al_cat(" (main ", al_cat(al_str(j), " 0)")));
      } else if (!al_is_null(src)) {
        return al_list(" (main -1 0)");
      } else {
        return nullptr;
      }
    }();
    const auto anch = xa_append_fast(xa_be_a64_ev_dup_texts(dsa, nullptr), anch0);
    const auto loc = [&]() -> AlVal {
      if (al_truthy(xa_be_a64_ev_call_op_p(op))) {
        if (al_truthy(fp_p)) {
          return "d0";
        } else {
          return "x0";
        }
      } else if (j >= int64_t{0}) {
        return xa_be_a64_ev_anchor_reg(al_at(v, j), rloc);
      } else if (!al_is_null(src)) {
        return al_cat("=", al_str(src));
      } else if (al_is_pair(dsa)) {
        return al_tail(al_head(dsa));
      } else {
        return "";
      }
    }();
    const auto a1 = al_if(al_is_null(anch), [&]() { return acc; }, [&]() { return al_cons(al_cat(" (", al_cat(xa_ir_sexp_esc(al_str(xa_air_v_dst_name(d0))), al_cat(" (", al_cat(xa_join_rev(anch), al_cat(") ", al_cat(xa_ir_sexp_esc(loc), ")")))))), acc); });
    const auto c1 = al_if((j >= int64_t{0}), [&]() { return al_put(claimed, xa_be_a64_ev_claim_key(v, j, rloc), true); }, [&]() { return claimed; });
    const auto mv = [&]() -> AlVal {
      if (al_truthy(xa_be_a64_ev_call_op_p(op)) && al_is_pair(dsts)) {
        return xa_be_a64_ev_mv_defs(
          al_head(hr),
          v,
          al_tail(dsts),
          xa_be_a64_ev_hot_call(bound, al_at_c<0>(o), al_at_c<1>(o)),
          bind,
          int64_t{1},
          (al_truthy(fp_p) ? int64_t{0} : int64_t{1}),
          (al_truthy(fp_p) ? int64_t{1} : int64_t{0}),
          a1,
          c1
        );
      } else {
        return al_cons(a1, c1);
      }
    }();
    return xa_be_a64_ev_defs_loop(
      al_tail(hr),
      hs,
      v,
      afn,
      bound,
      al_head(mv),
      bind,
      al_tail(mv),
      pass
    );
  }
}

/// Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`.
[[nodiscard]] AlVal xa_be_a64_ev_dup_texts(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_be_a64_ev_dup_texts(
      al_tail(ds),
      al_cons(xa_cat4(
        " (dup ",
        al_str(al_head(al_head(ds))),
        " 0 ",
        al_cat(xa_ir_sexp_esc(al_tail(al_head(ds))), ")")
      ), acc)
    );
  }
}

/// Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
/// K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
/// the register it writes; runs of no instruction with a result get none.
[[nodiscard]] AlVal xa_be_a64_ev_dup_anchors(auto v, auto own, auto afn, auto j, auto n, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto o = al_at(own, j);
    if (al_truthy(xa_be_a64_ev_dup_p(o)) && (al_at_c<3>(o) > int64_t{0})) {
      const auto e = xa_be_a64_ev_same_run(own, j, n, o);
      const auto ins = xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o));
      const auto ds = [&]() -> AlVal {
        if (al_is_null(ins) ||
          al_truthy(xa_be_a64_ev_term_p(afn, al_at_c<0>(o), al_at_c<1>(o))) ||
          (!al_is_null(xa_be_a64_ev_copy_src(ins)))) {
          return nullptr;
        } else {
          return xa_air_inst_dsts(ins);
        }
      }();
      const auto ja = al_if(al_is_pair(ds), [&]() { return xa_be_a64_ev_last_dup_loop(v, j, e, int64_t{-1}); }, [&]() { return int64_t{-1}; });
      const auto r = al_if((ja >= int64_t{0}), [&]() { return xa_be_a64_ev_anchor_reg(al_at(v, ja), ""); }, [&]() { return ""; });
      const auto k = al_cons(al_at_c<0>(o), al_at_c<1>(o));
      return xa_be_a64_ev_dup_anchors(
        v,
        own,
        afn,
        e,
        n,
        al_if(((ja < int64_t{0}) || al_equal(r, "") || al_truthy(al_member(r, sexp("x16", "x17")))), [&]() { return m; }, [&]() { return al_put(m, k, al_cons(al_cons(ja, r), al_if(al_has(m, k), [&]() { return al_get(m, k); }, [&]() { return nullptr; }))); })
      );
    } else {
      return xa_be_a64_ev_dup_anchors(v, own, afn, al_fx_add(j, int64_t{1}), n, m);
    }
  }
}

/// `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
/// `(-1 . "main")`.
[[nodiscard]] AlVal xa_be_a64_ev_hot_call(auto bound, auto bid, auto idx) {
  if (al_is_null(bound)) {
    return al_cons(int64_t{-1}, "main");
  } else if (al_truthy([&]() -> AlVal {
    const auto b = al_head(bound);
    return ((al_nth(int64_t{1}, b) == bid) &&
      (al_nth(int64_t{2}, b) == idx) &&
      (!(al_equal(al_nth(int64_t{3}, b), "slow"))));
  }())) {
    return al_cons(al_nth(int64_t{0}, al_head(bound)), al_nth(int64_t{3}, al_head(bound)));
  } else {
    return xa_be_a64_ev_hot_call(al_tail(bound), bid, idx);
  }
}

/// Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1.
[[nodiscard]] AlVal xa_be_a64_ev_recv_csel(auto v, auto s, auto e, auto k) {
  if (s >= e) {
    return int64_t{-1};
  } else if (al_eq(al_head(al_at(v, s)), al_sym("csel")) &&
    al_equal(al_nth(int64_t{2}, al_at(v, s)), k)) {
    return s;
  } else {
    return xa_be_a64_ev_recv_csel(v, al_fx_add(s, int64_t{1}), e, k);
  }
}

/// True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`).
// local
[[nodiscard]] AlVal xa_be_a64_ev_other_mv_csel_p(auto ins, auto k) {
  return (al_is_pair(ins) &&
    al_eq(al_head(ins), al_sym("csel")) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{16}) &&
    al_equal(al_nth(int64_t{4}, ins), "gt") &&
    (!(al_equal(al_nth(int64_t{2}, ins), k))));
}

/// Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
/// receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
[[nodiscard]] AlVal xa_be_a64_ev_mv_defs(auto h, auto v, auto dsts, auto hc, auto bind, auto i, auto g, auto f, auto acc, auto claimed) {
  if (al_is_null(dsts) || (al_head(hc) < int64_t{0})) {
    return al_cons(acc, claimed);
  } else {
    const auto cj = al_head(hc);
    const auto d = al_head(dsts);
    const auto fp_p = al_member(al_str(xa_air_v_dst_type(d)), sexp("f64", "f32"));
    const auto k = al_if(al_truthy(fp_p), [&]() { return f; }, [&]() { return g; });
    const auto abi = al_cat((al_truthy(fp_p) ? "d" : "x"), al_str(k));
    const auto rloc = xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d));
    const auto rl = [&]() -> AlVal {
      if (al_equal(rloc, "")) {
        if (k < int64_t{8}) {
          return abi;
        } else {
          return "";
        }
      } else {
        return rloc;
      }
    }();
    const auto jc = al_if((al_truthy(fp_p) || (k >= int64_t{8})), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_ev_recv_csel(v, al_fx_add(cj, int64_t{1}), al_nth(int64_t{2}, h), k); });
    const auto j1a = [&]() -> AlVal {
      if (jc >= int64_t{0}) {
        return jc;
      } else if (al_equal(rl, "")) {
        return int64_t{-1};
      } else {
        return xa_be_a64_ev_last_def(v, al_fx_add(cj, int64_t{1}), al_nth(int64_t{2}, h), rl);
      }
    }();
    const auto j1 = [&]() -> AlVal {
      if ((jc < int64_t{0}) &&
        (j1a >= int64_t{0}) &&
        al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(v, j1a), k))) {
        return int64_t{-1};
      } else {
        return j1a;
      }
    }();
    const auto ja = al_if(((j1 >= int64_t{0}) || (k >= int64_t{8})), [&]() { return j1; }, [&]() { return xa_be_a64_ev_first_def(v, al_fx_add(cj, int64_t{1}), al_nth(int64_t{2}, h), abi); });
    const auto j = [&]() -> AlVal {
      if ((jc < int64_t{0}) &&
        (ja >= int64_t{0}) &&
        al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(v, ja), k))) {
        return int64_t{-1};
      } else {
        return ja;
      }
    }();
    const auto rl_2 = [&]() -> AlVal {
      if (jc >= int64_t{0}) {
        return al_cat("x", al_str(al_nth(int64_t{1}, al_at(v, jc))));
      } else if (j == j1) {
        return rl;
      } else {
        return abi;
      }
    }();
    const auto txt = [&]() -> AlVal {
      if (j >= int64_t{0}) {
        return xa_cat4(al_str(j), al_cat(" ", al_str(i)), ")) ", xa_ir_sexp_esc(rl_2));
      } else if (k < int64_t{8}) {
        return xa_cat4(al_str(cj), al_cat(" ", al_str(i)), ")) ", xa_ir_sexp_esc(abi));
      } else {
        return nullptr;
      }
    }();
    const auto c1 = al_if((j >= int64_t{0}), [&]() { return al_put(claimed, xa_be_a64_ev_claim_key(v, j, rl_2), true); }, [&]() { return claimed; });
    return xa_be_a64_ev_mv_defs(
      h,
      v,
      al_tail(dsts),
      hc,
      bind,
      al_fx_add(i, int64_t{1}),
      al_if(al_truthy(fp_p), [&]() { return g; }, [&]() { return al_fx_add(g, int64_t{1}); }),
      al_if(al_truthy(fp_p), [&]() { return al_fx_add(f, int64_t{1}); }, [&]() { return f; }),
      [&]() -> AlVal {
        if (al_is_null(txt)) {
          return acc;
        } else {
          return al_cons(xa_cat4(
            " (",
            xa_ir_sexp_esc(al_str(xa_air_v_dst_name(d))),
            al_cat(" ( (", al_cat(al_tail(hc), " ")),
            al_cat(txt, ")")
          ), acc);
        }
      }(),
      c1
    );
  }
}

/// `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
/// records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
[[nodiscard]] AlVal xa_be_a64_ev_param_defs(auto afn, auto b, auto bind, auto acc) {
  const auto blks = xa_air_fn_blocks(afn);
  if (b >= xa_air_v_nblks(blks)) {
    return acc;
  } else {
    return xa_be_a64_ev_param_defs(
      afn,
      al_fx_add(b, int64_t{1}),
      bind,
      xa_be_a64_ev_param_defs_loop(xa_air_blk_params(xa_air_v_blk_at(blks, b)), bind, acc)
    );
  }
}

/// xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location).
[[nodiscard]] AlVal xa_be_a64_ev_param_defs_loop(auto ps, auto bind, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto nm = xa_air_v_param_name(al_head(ps));
    const auto r0 = xa_be_a64_ev_ra_reg(bind, nm);
    const auto r = [&]() -> AlVal {
      if (!(al_equal(r0, ""))) {
        return r0;
      } else {
        const auto vid = xa_air_ra_vmap_get(al_at_c<7>(bind), nm);
        const auto loc = al_if(al_is_null(vid), [&]() { return nullptr; }, [&]() { return xa_be_a64_ra_loc(al_at_c<8>(bind), vid); });
        if (al_is_pair(loc) &&
          al_eq(al_head(loc), al_sym("gc-slot")) &&
          al_is_int(al_nth(int64_t{1}, loc)) &&
          (al_nth(int64_t{1}, loc) >= int64_t{0})) {
          return al_cat("g", al_str(al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, al_nth(int64_t{1}, loc)))));
        } else if (al_is_pair(loc) &&
          al_eq(al_head(loc), al_sym("raw-slot")) &&
          al_is_int(al_nth(int64_t{1}, loc)) &&
          (al_nth(int64_t{1}, loc) >= int64_t{0})) {
          const auto off = al_get(xa_be_a64_fr_raw_map(al_at_c<12>(bind)), al_nth(int64_t{1}, loc));
          if (al_is_int(off) &&
            (off <= int64_t{-16}) &&
            ((al_fx_sub(int64_t{0}, off) & int64_t{7}) == int64_t{0})) {
            return al_cat("g", al_str(off));
          } else {
            return "";
          }
        } else {
          return "";
        }
      }
    }();
    return xa_be_a64_ev_param_defs_loop(
      al_tail(ps),
      bind,
      [&]() -> AlVal {
        if (al_equal(r, "")) {
          return acc;
        } else {
          return al_cons(xa_cat4(
            " (",
            xa_ir_sexp_esc(al_str(nm)),
            " ( (main -2 0)) ",
            al_cat(xa_ir_sexp_esc(r), ")")
          ), acc);
        }
      }()
    );
  }
}

/// True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
/// copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
/// register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
/// instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
/// value is the user's).
[[nodiscard]] AlVal xa_be_a64_ev_fused_next_p(auto afn, auto hs, auto bind, auto o, auto rloc, auto v, auto h) {
  const auto nx = xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_fx_add(al_at_c<1>(o), int64_t{1}));
  const auto r = xa_be_a64_ev_run_at(hs, al_at_c<0>(o), al_fx_add(al_at_c<1>(o), int64_t{1}));
  const auto ds = [&]() -> AlVal {
    if (al_is_null(nx) ||
      al_truthy(xa_be_a64_ev_term_p(afn, al_at_c<0>(o), al_fx_add(al_at_c<1>(o), int64_t{1})))) {
      return nullptr;
    } else {
      return xa_air_inst_dsts(nx);
    }
  }();
  const auto rn = al_if(al_is_pair(ds), [&]() { return xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(al_head(ds))); }, [&]() { return ""; });
  return al_and(
    al_is_pair(r),
    [&]() -> AlVal {
      return al_and(
        (al_nth(int64_t{1}, r) >= al_nth(int64_t{2}, r)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(ds),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xa_be_a64_ev_copy_src(nx)),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_equal(al_str(xa_air_v_dst_type(al_head(ds))), "b1"))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(nx))))),
                        [&]() -> AlVal {
                          return al_or(
                            ((!(al_equal(rn, ""))) && al_equal(rn, rloc)),
                            [&]() -> AlVal {
                              return al_or(
                                ((!(al_equal(rn, ""))) &&
                                  (xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h), rn) > al_if(al_equal(rloc, ""), [&]() { return int64_t{-1}; }, [&]() { return xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h), rloc); }))),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto jw = xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h), "");
                                    return ((!(al_equal(rloc, ""))) &&
                                      (xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h), rloc) < int64_t{0}) &&
                                      (jw >= int64_t{0}) &&
                                      (jw == al_fx_sub(al_nth(int64_t{2}, h), int64_t{1})) &&
                                      (!(al_truthy(al_member(xa_be_a64_ev_anchor_reg(al_at(v, jw), ""), sexp("x16", "x17"))))) &&
                                      (!(al_truthy(xa_be_a64_ev_has_call_p(v, al_nth(int64_t{1}, h), al_nth(int64_t{2}, h))))) &&
                                      (!(al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(xa_be_a64_ev_air_ins(afn, al_at_c<0>(o), al_at_c<1>(o)))))))));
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

/// True when v[s, e) holds a call.
[[nodiscard]] AlVal xa_be_a64_ev_has_call_p(auto v, auto s, auto e) {
  if (s >= e) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(al_at(v, s)), sexp(al_sym("bl"), al_sym("blr"))))) {
    return true;
  } else {
    return xa_be_a64_ev_has_call_p(v, al_fx_add(s, int64_t{1}), e);
  }
}

/// Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
/// instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
/// or the register its edge argument goes to); else -1.
[[nodiscard]] AlVal xa_be_a64_ev_fused_prev(auto afn, auto hs, auto bind, auto o, auto v) {
  const auto po = al_if((al_at_c<1>(o) > int64_t{0}), [&]() { return std::vector<AlVal>{al_at_c<0>(o), al_fx_sub(al_at_c<1>(o), int64_t{1}), al_at_c<2>(o)}; }, [&]() { return nullptr; });
  const auto ph = al_if(al_is_null(po), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_run_at(hs, al_at_c<0>(po), al_at_c<1>(po)); });
  const auto pi = al_if(al_is_null(po), [&]() { return nullptr; }, [&]() { return xa_be_a64_ev_air_ins(afn, al_at_c<0>(po), al_at_c<1>(po)); });
  const auto pd = al_if(al_is_null(pi), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(pi); });
  const auto prl = al_if(al_is_pair(pd), [&]() { return xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(al_head(pd))); }, [&]() { return ""; });
  if (al_is_pair(ph) &&
    (al_nth(int64_t{1}, ph) < al_nth(int64_t{2}, ph)) &&
    (!(al_equal(prl, ""))) &&
    al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, po, prl, v, ph))) {
    return xa_be_a64_ev_last_def(v, al_nth(int64_t{1}, ph), al_nth(int64_t{2}, ph), "");
  } else {
    return int64_t{-1};
  }
}

/// The hot run of AIR position `(bid, idx)` in `hs`, or nil.
[[nodiscard]] AlVal xa_be_a64_ev_run_at(auto hs, auto bid, auto idx) {
  if (al_is_null(hs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto o = al_nth(int64_t{0}, al_head(hs));
    return (al_is_vec(o) && (al_at_c<0>(o) == bid) && (al_at_c<1>(o) == idx));
  }())) {
    return al_head(hs);
  } else {
    return xa_be_a64_ev_run_at(al_tail(hs), bid, idx);
  }
}

/// Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
/// a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
[[nodiscard]] AlVal xa_be_a64_ev_copy_src(auto ins) {
  const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  if (al_is_pair(args) &&
    al_is_null(al_tail(args)) &&
    al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
    (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.bits.val") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.mov") ||
      al_equal(op, "h.refine") ||
      (al_equal(op, "l.fix.word") &&
        al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))))) {
    return xa_air_v_op_arg1(a0);
  } else {
    return nullptr;
  }
}

/// True when `(bid, idx)` names the terminator of its block.
[[nodiscard]] AlVal xa_be_a64_ev_term_p(auto afn, auto bid, auto idx) {
  return (idx == xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid))));
}

/// The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
/// element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
/// a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
/// `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
/// `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
/// xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
[[nodiscard]] AlVal xa_be_a64_csp_bind_ev(auto ir_list, auto bind, auto xcmdata) {
  const auto afn = al_at_c<0>(bind);
  const auto v = xa_air_list_to_vec(ir_list);
  const auto n = al_len(v);
  const auto sp = xa_be_a64_ev_split(
    al_at_c<5>(bind),
    int64_t{-1},
    int64_t{-1},
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto ev = xa_air_list_to_vec(al_head(sp));
  const auto pos = xa_be_a64_ev_pos_map(al_at_c<3>(bind), int64_t{0}, AlMap{});
  const auto evo = xa_air_list_to_vec(al_tail(sp));
  const auto own0 = xa_be_a64_ev_sw_prefix(v, al_at_c<10>(bind), ev, evo);
  const auto bl_m = xa_be_a64_ev_blk_lbls(al_at_c<9>(bind), al_at_c<3>(bind), AlMap{});
  const auto own0a = xa_be_a64_ev_force_lbls(
    ir_list,
    xa_be_a64_ev_late_pro(own0, nullptr, nullptr),
    bl_m,
    nullptr
  );
  const auto own0b = xa_be_a64_ev_stubs(
    ir_list,
    own0a,
    nullptr,
    nullptr,
    nullptr,
    xa_be_a64_ev_br_owners(ir_list, own0a, AlMap{})
  );
  const auto own2 = xa_be_a64_ev_final_owners(v, ir_list, own0b, pos);
  const auto own = xa_be_a64_ev_dup_check(
    v,
    xa_be_a64_ev_call_own(v, own2, afn, al_at_c<4>(bind), int64_t{0}, n),
    int64_t{0},
    n,
    nullptr
  );
  const auto kv = xa_be_a64_ev_keys(own, pos, int64_t{0}, n, nullptr);
  const auto runs = xa_be_a64_ev_runs(own, kv, int64_t{0}, n, int64_t{0}, nullptr);
  const auto fp = xa_be_a64_csp_ev_frame(v);
  const auto cr = xa_be_a64_ev_calls(
    v,
    int64_t{0},
    n,
    own,
    kv,
    afn,
    al_at_c<1>(bind),
    runs,
    al_at_c<4>(bind),
    AlMap{},
    nullptr,
    nullptr
  );
  const auto seq = xa_be_a64_ev_seq(runs, afn, n, nullptr, int64_t{0}, AlMap{}, nullptr);
  const auto imap = xa_be_a64_ev_seq_text(seq, afn, runs, nullptr);
  const auto sp_2 = xa_be_a64_csp_ev_spans(v, int64_t{0}, n, nullptr, nullptr, nullptr);
  const auto sites = xa_be_a64_ev_sites(
    v,
    sp_2,
    n,
    al_head(fp),
    al_tail(cr),
    xa_be_a64_csp_ev_sites(
      v,
      sp_2,
      int64_t{0},
      n,
      al_head(fp),
      nullptr,
      xa_be_a64_ev_ordinary(al_tail(cr), AlMap{})
    )
  );
  const auto csp = xa_cat5(
    xa_cat4("(csp-v1 ", al_str(al_head(fp)), " ", al_str(al_tail(fp))),
    xa_cat4(
      " (imap (fn ",
      xa_ir_sexp_esc(al_str(xa_air_fn_name(afn))),
      ")",
      xa_join_rev(imap)
    ),
    xa_cat3(
      ") (def",
      xa_join_rev(
        xa_be_a64_ev_param_defs(
          afn,
          int64_t{0},
          bind,
          xa_be_a64_ev_defs(
            xa_be_a64_ev_sel_runs(seq, nullptr, nullptr),
            v,
            afn,
            al_tail(cr),
            nullptr,
            al_put(bind, int64_t{11}, xa_be_a64_ev_dup_anchors(v, own, afn, int64_t{0}, n, AlMap{}))
          )
        )
      ),
      ") (use) (calls"
    ),
    xa_join_chunks(al_head(cr)),
    xa_cat3(")", xa_join_rev(sites), ")")
  );
  const auto t2 = xa_be_a64_tier2_dump_ev(afn, ir_list);
  const auto ro = al_if(((!(al_equal(t2, ""))) && (xa_be_a64_tier2_out_bytes(afn) > int64_t{0})), [&]() { return xa_be_a64_t2_fmt_rodata(ir_list, xcmdata); }, [&]() { return ""; });
  return al_cat(" (ev 1 ", al_cat(csp, al_if(al_equal(t2, ""), [&]() { return ")"; }, [&]() { return al_cat(" ", al_cat(t2, al_cat(ro, ")"))); })));
}

