// [Alien pure view (cpp) | 157 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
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

[[nodiscard]] AlVal xa_be_a64_sw_find_lbl_tail(auto xs, auto tgt);
[[nodiscard]] AlVal xa_be_a64_tco_rt_ok_p(auto lbl);
[[nodiscard]] AlVal xa_be_a64_ccsw_insns_mask(auto xs, auto call_use_m, auto mask);
[[nodiscard]] AlVal xa_be_a64_ccsw_extract_bl_lives(auto rev_blks, auto lbl_m, auto lin_m, auto cs_mask, auto cold_lbl_m, auto call_use_m, auto acc);
[[nodiscard]] AlVal xa_be_a64_ccsw_bl(auto cb, auto k);
[[nodiscard]] AlVal xa_be_a64_peep_final_reloads_loop(auto xs, auto safe_slot_min, auto acc);
[[nodiscard]] AlVal xa_be_a64_fmls_single_dst(auto ins, auto ety, auto uses);
[[nodiscard]] AlVal xa_be_a64_fmls_extract(auto ins, auto k, auto ety, auto uses);
[[nodiscard]] AlVal xa_be_a64_fmls_replace(auto is, auto i, auto r);
[[nodiscard]] AlVal xa_be_a64_compile_air_fn_sv_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nhr, auto ipra, auto ev_p);

/// Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels).
// local
[[nodiscard]] AlVal xa_be_a64_sw_reg_dead_body_p(auto xs, auto r, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r))) {
      return true;
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
      return xa_be_a64_sw_reg_dead_body_p(al_tail(xs), r, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read.
// local
[[nodiscard]] AlVal xa_be_a64_sw_reg_dead_at_p(auto xs, auto r) {
  const auto body = xa_be_a64_peep_first_nonlbl_tail(xs);
  if (al_is_null(body)) {
    return nullptr;
  } else {
    return xa_be_a64_sw_reg_dead_body_p(body, r, int64_t{8});
  }
}

/// Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`.
// local
[[nodiscard]] AlVal xa_be_a64_sw_restores_read_p(auto rs, auto r) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(rs)), al_sym("mov-rr")) && (al_nth(int64_t{2}, al_head(rs)) == r)) {
    return true;
  } else {
    return xa_be_a64_sw_restores_read_p(al_tail(rs), r);
  }
}

/// Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`.
// local
[[nodiscard]] AlVal xa_be_a64_sw_prune_restores(auto rs, auto target_xs, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else if (al_is_null(target_xs)) {
    return xa_append_fast(al_reverse(acc), rs);
  } else {
    const auto ins = al_head(rs);
    const auto r1 = al_tail(rs);
    if (al_eq(al_head(ins), al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{7}) &&
      (!(al_truthy(xa_be_a64_sw_restores_read_p(r1, al_nth(int64_t{1}, ins))))) &&
      al_truthy(xa_be_a64_sw_reg_dead_at_p(target_xs, al_nth(int64_t{1}, ins)))) {
      return xa_be_a64_sw_prune_restores(r1, target_xs, acc);
    } else {
      return xa_be_a64_sw_prune_restores(r1, target_xs, al_cons(ins, acc));
    }
  }
}

/// Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
/// If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
[[nodiscard]] AlVal xa_be_a64_sw_rewrite_pfx(auto xs, auto pro, auto rem_lbl, auto fall_lbl, auto fall_restores, auto full_rest, auto stub_lbl_m, auto href_m, auto cmod, auto pfx_acc, auto stubs_acc) {
  if (al_is_null(xs)) {
    return al_list(al_reverse(pfx_acc), al_reverse(stubs_acc), href_m, cmod);
  } else {
    const auto it = al_head(xs);
    if (al_eq(al_head(it), al_sym("sw-br"))) {
      const auto br_ins = al_nth(int64_t{1}, it);
      const auto tgt = al_nth(int64_t{2}, it);
      const auto stub = al_nth(int64_t{3}, it);
      const auto stag = al_if(al_is_pair(stub), [&]() { return al_head(stub); }, [&]() { return nullptr; });
      const auto hc = al_get(href_m, tgt);
      const auto href1 = al_if(al_eq(stag, al_sym("framed")), [&]() { return href_m; }, [&]() { return al_put(href_m, tgt, al_if(al_is_null(hc), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(hc, int64_t{1}); })); });
      if (al_eq(stag, al_sym("framed"))) {
        if ((!al_is_null(rem_lbl)) &&
          (!al_is_null(fall_lbl)) &&
          al_equal(al_nth(int64_t{1}, stub), rem_lbl) &&
          al_equal(al_nth(int64_t{2}, stub), fall_restores)) {
          return xa_be_a64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem_lbl,
            fall_lbl,
            fall_restores,
            full_rest,
            stub_lbl_m,
            href1,
            cmod,
            al_cons(xa_be_a64_sw_retarget_br(br_ins, fall_lbl), pfx_acc),
            stubs_acc
          );
        } else {
          const auto lp = xa_cmod_label(".Lswp_", cmod);
          const auto plbl = al_head(lp);
          const auto cmod1 = al_tail(lp);
          const auto rm1 = xa_be_a64_sw_prune_restores(
            al_nth(int64_t{2}, stub),
            xa_be_a64_sw_find_lbl_tail(full_rest, al_nth(int64_t{1}, stub)),
            nullptr
          );
          const auto st1 = al_cons(al_list(al_sym("b"), al_nth(int64_t{1}, stub)), xa_rev_prepend(
            rm1,
            xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), plbl), stubs_acc))
          ));
          return xa_be_a64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem_lbl,
            fall_lbl,
            fall_restores,
            full_rest,
            stub_lbl_m,
            href1,
            cmod1,
            al_cons(xa_be_a64_sw_retarget_br(br_ins, plbl), pfx_acc),
            st1
          );
        }
      } else if (al_eq(stag, al_sym("split"))) {
        const auto lp = xa_cmod_label(".Lsw_", cmod);
        const auto slbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        const auto lp2 = xa_cmod_label(".Lswp_", cmod1);
        const auto plbl = al_head(lp2);
        const auto cmod2 = al_tail(lp2);
        const auto rm1 = xa_be_a64_sw_prune_restores(
          al_nth(int64_t{5}, stub),
          xa_be_a64_sw_find_lbl_tail(full_rest, al_nth(int64_t{3}, stub)),
          nullptr
        );
        const auto st1 = xa_rev_prepend(
          al_nth(int64_t{4}, stub),
          al_cons(xa_be_a64_sw_retarget_br(al_nth(int64_t{2}, stub), plbl), xa_rev_prepend(
            al_nth(int64_t{1}, stub),
            al_cons(al_list(al_sym("lbl"), slbl), stubs_acc)
          ))
        );
        const auto st2 = al_cons(al_list(al_sym("b"), al_nth(int64_t{3}, stub)), xa_rev_prepend(rm1, xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), plbl), st1))));
        return xa_be_a64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem_lbl,
          fall_lbl,
          fall_restores,
          full_rest,
          stub_lbl_m,
          href1,
          cmod2,
          al_cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc),
          st2
        );
      } else if (al_eq(stag, al_sym("exit2"))) {
        const auto lp = xa_cmod_label(".Lsw_", cmod);
        const auto slbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        const auto em = xa_be_a64_sw_emit_steps(
          al_nth(int64_t{1}, stub),
          pro,
          cmod1,
          AlMap{},
          al_list(al_list(al_sym("lbl"), slbl)),
          stubs_acc
        );
        const auto st1 = xa_rev_prepend(al_nth(int64_t{2}, stub), al_nth(int64_t{0}, em));
        const auto sa1 = xa_append_fast(st1, al_nth(int64_t{1}, em));
        return xa_be_a64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem_lbl,
          fall_lbl,
          fall_restores,
          full_rest,
          stub_lbl_m,
          href1,
          al_nth(int64_t{2}, em),
          al_cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc),
          sa1
        );
      } else if (al_eq(stag, al_sym("inv-split"))) {
        const auto lp = xa_cmod_label(".Lsw_", cmod);
        const auto slbl = al_head(lp);
        const auto cmod1 = al_tail(lp);
        const auto lp2 = xa_cmod_label(".Lswp_", cmod1);
        const auto plbl = al_head(lp2);
        const auto cmod2 = al_tail(lp2);
        const auto rm1 = xa_be_a64_sw_prune_restores(
          al_nth(int64_t{3}, stub),
          xa_be_a64_sw_find_lbl_tail(full_rest, al_nth(int64_t{1}, stub)),
          nullptr
        );
        const auto em = xa_be_a64_sw_emit_steps(
          al_nth(int64_t{2}, stub),
          pro,
          cmod2,
          AlMap{},
          al_list(al_list(al_sym("lbl"), slbl)),
          stubs_acc
        );
        const auto st1 = al_cons(al_list(al_sym("b"), plbl), al_nth(int64_t{0}, em));
        const auto sa1 = xa_append_fast(st1, al_nth(int64_t{1}, em));
        const auto sa2 = al_cons(al_list(al_sym("b"), al_nth(int64_t{1}, stub)), xa_rev_prepend(rm1, xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), plbl), sa1))));
        return xa_be_a64_sw_rewrite_pfx(
          al_tail(xs),
          pro,
          rem_lbl,
          fall_lbl,
          fall_restores,
          full_rest,
          stub_lbl_m,
          href1,
          al_nth(int64_t{2}, em),
          al_cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc),
          sa2
        );
      } else {
        const auto key = al_cons(tgt, stub);
        if (al_has(stub_lbl_m, key)) {
          return xa_be_a64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem_lbl,
            fall_lbl,
            fall_restores,
            full_rest,
            stub_lbl_m,
            href1,
            cmod,
            al_cons(xa_be_a64_sw_retarget_br(br_ins, al_get(stub_lbl_m, key)), pfx_acc),
            stubs_acc
          );
        } else {
          const auto lp = xa_cmod_label(".Lsw_", cmod);
          const auto slbl = al_head(lp);
          const auto cmod1 = al_tail(lp);
          const auto st1 = xa_rev_prepend(stub, al_cons(al_list(al_sym("lbl"), slbl), stubs_acc));
          return xa_be_a64_sw_rewrite_pfx(
            al_tail(xs),
            pro,
            rem_lbl,
            fall_lbl,
            fall_restores,
            full_rest,
            al_put(stub_lbl_m, key, slbl),
            href1,
            cmod1,
            al_cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc),
            st1
          );
        }
      }
    } else {
      return xa_be_a64_sw_rewrite_pfx(
        al_tail(xs),
        pro,
        rem_lbl,
        fall_lbl,
        fall_restores,
        full_rest,
        stub_lbl_m,
        href_m,
        cmod,
        al_cons(it, pfx_acc),
        stubs_acc
      );
    }
  }
}

/// Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl).
[[nodiscard]] AlVal xa_be_a64_sw_dead_lbls(auto ks, auto href_m, auto ref_m, auto fall_m, auto clean_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto l = al_head(ks);
    const auto hc = al_get(href_m, l);
    const auto rc = al_get(ref_m, l);
    const auto eb = al_get(clean_m, l);
    return xa_be_a64_sw_dead_lbls(
      al_tail(ks),
      href_m,
      ref_m,
      fall_m,
      clean_m,
      [&]() -> AlVal {
        if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) &&
          (!(al_has(fall_m, l))) &&
          (!al_is_null(eb)) &&
          (al_eq(al_nth(int64_t{0}, eb), al_sym("ret")) ||
            al_eq(al_nth(int64_t{0}, eb), al_sym("tail")) ||
            al_eq(al_nth(int64_t{0}, eb), al_sym("trap"))) &&
          (!(al_truthy(al_nth(int64_t{4}, eb)))) &&
          (!al_is_null(hc)) &&
          (!al_is_null(rc)) &&
          (hc == rc)) {
          return al_put(acc, l, true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`.
[[nodiscard]] AlVal xa_be_a64_sw_drop_dead_exits(auto xs, auto dead_m, auto skipping, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(skipping) && al_eq(op, al_sym("lbl"))) {
      if (al_has(dead_m, al_nth(int64_t{1}, ins))) {
        return xa_be_a64_sw_drop_dead_exits(al_tail(xs), dead_m, true, acc);
      } else {
        return xa_be_a64_sw_drop_dead_exits(al_tail(xs), dead_m, nullptr, al_cons(ins, acc));
      }
    } else if (al_truthy(skipping)) {
      const auto is_end = (al_eq(op, al_sym("ret")) ||
        al_eq(op, al_sym("b")) ||
        al_eq(op, al_sym("b-far")) ||
        al_eq(op, al_sym("brk")) ||
        al_eq(op, al_sym("br")));
      return xa_be_a64_sw_drop_dead_exits(al_tail(xs), dead_m, (!al_truthy(is_end)), acc);
    } else if (al_eq(op, al_sym("lbl")) && al_has(dead_m, al_nth(int64_t{1}, ins))) {
      return xa_be_a64_sw_drop_dead_exits(al_tail(xs), dead_m, true, acc);
    } else {
      return xa_be_a64_sw_drop_dead_exits(al_tail(xs), dead_m, nullptr, al_cons(ins, acc));
    }
  }
}

/// Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
/// returning `(list loop-insns int-lbl-m br-tgts)` or nil.
[[nodiscard]] AlVal xa_be_a64_sw_scan_pure_loop(auto xs, auto hdr, auto k, auto int_m, auto tgts, auto acc) {
  if (al_is_null(xs) || (k > int64_t{32})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("b")) && al_equal(al_nth(int64_t{1}, ins), hdr)) {
      return al_list(al_reverse(al_cons(ins, acc)), int_m, tgts);
    } else if (al_eq(op, al_sym("lbl")) && al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_a64_sw_scan_pure_loop(
        al_tail(xs),
        hdr,
        al_fx_add(k, int64_t{1}),
        al_put(int_m, al_nth(int64_t{1}, ins), true),
        tgts,
        al_cons(ins, acc)
      );
    } else if (!al_is_null(xa_be_a64_sw_br_info(ins))) {
      const auto bi = xa_be_a64_sw_br_info(ins);
      const auto rr = al_nth(int64_t{1}, bi);
      const auto tgt = al_nth(int64_t{2}, bi);
      if ((!al_truthy(xa_be_a64_peep_local_lbl_p(tgt))) ||
        ((rr >= int64_t{0}) && (!((al_shl(int64_t{1}, rr) & int64_t{536805376}) == int64_t{0})))) {
        return nullptr;
      } else {
        return xa_be_a64_sw_scan_pure_loop(
          al_tail(xs),
          hdr,
          al_fx_add(k, int64_t{1}),
          int_m,
          al_cons(tgt, tgts),
          al_cons(ins, acc)
        );
      }
    } else {
      const auto pi = xa_be_a64_sw_pure_info(ins);
      if ((!al_is_null(pi)) &&
        ((al_head(pi) & int64_t{536805376}) == int64_t{0}) &&
        ((al_tail(pi) & int64_t{536805376}) == int64_t{0})) {
        return xa_be_a64_sw_scan_pure_loop(
          al_tail(xs),
          hdr,
          al_fx_add(k, int64_t{1}),
          int_m,
          tgts,
          al_cons(ins, acc)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil.
[[nodiscard]] AlVal xa_be_a64_sw_find_lbl_tail(auto xs, auto tgt) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), tgt)) {
    return al_tail(xs);
  } else {
    return xa_be_a64_sw_find_lbl_tail(al_tail(xs), tgt);
  }
}

/// Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
/// or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
[[nodiscard]] AlVal xa_be_a64_sw_classify_loop_tgts(auto tgts, auto int_m, auto ex2_m, auto full_rest, auto x16_ok, auto x17_ok, auto exit_m, auto fr_m, auto fr_cnt) {
  if (al_is_null(tgts)) {
    if ((al_len(exit_m) >= int64_t{1}) && (fr_cnt <= int64_t{2})) {
      return al_list(true, exit_m, fr_m);
    } else {
      return nullptr;
    }
  } else {
    const auto tgt = al_head(tgts);
    if (al_has(int_m, tgt) || al_has(exit_m, tgt) || al_has(fr_m, tgt)) {
      return xa_be_a64_sw_classify_loop_tgts(
        al_tail(tgts),
        int_m,
        ex2_m,
        full_rest,
        x16_ok,
        x17_ok,
        exit_m,
        fr_m,
        fr_cnt
      );
    } else if (al_has(ex2_m, tgt)) {
      const auto st = xa_be_a64_sw_build_stub_r6(
        al_get(ex2_m, tgt),
        AlMap{},
        nullptr,
        int64_t{536608768},
        nullptr,
        nullptr
      );
      if (al_is_null(st)) {
        return nullptr;
      } else {
        return xa_be_a64_sw_classify_loop_tgts(
          al_tail(tgts),
          int_m,
          ex2_m,
          full_rest,
          x16_ok,
          x17_ok,
          al_put(exit_m, tgt, st),
          fr_m,
          fr_cnt
        );
      }
    } else {
      const auto ltail = [&]() -> AlVal {
        if ((al_truthy(x16_ok) ||
            al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, int64_t{16}))) &&
          (al_truthy(x17_ok) ||
            al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, int64_t{17})))) {
          return xa_be_a64_sw_find_lbl_tail(full_rest, tgt);
        } else {
          return nullptr;
        }
      }();
      const auto inv = [&]() -> AlVal {
        if (al_is_null(ltail)) {
          return nullptr;
        } else {
          return xa_be_a64_sw_parse_inv_split(
            tgt,
            ltail,
            int64_t{0},
            nullptr,
            nullptr,
            int64_t{0},
            ex2_m
          );
        }
      }();
      const auto inv_st = al_if(al_is_null(inv), [&]() { return nullptr; }, [&]() { return xa_be_a64_sw_build_stub_r6(inv, AlMap{}, nullptr, int64_t{536608768}, nullptr, nullptr); });
      if (!al_is_null(inv_st)) {
        return xa_be_a64_sw_classify_loop_tgts(
          al_tail(tgts),
          int_m,
          ex2_m,
          full_rest,
          x16_ok,
          x17_ok,
          al_put(exit_m, tgt, inv_st),
          fr_m,
          fr_cnt
        );
      } else if ((fr_cnt < int64_t{2}) && (!al_is_null(ltail))) {
        return xa_be_a64_sw_classify_loop_tgts(
          al_tail(tgts),
          int_m,
          ex2_m,
          full_rest,
          x16_ok,
          x17_ok,
          exit_m,
          al_put(fr_m, tgt, true),
          al_fx_add(fr_cnt, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop.
[[nodiscard]] AlVal xa_be_a64_sw_alloc_lbl_map(auto ks, auto pfx, auto cmod, auto m) {
  if (al_is_null(ks)) {
    return al_cons(m, cmod);
  } else {
    const auto lp = xa_cmod_label(pfx, cmod);
    const auto nl = al_head(lp);
    return xa_be_a64_sw_alloc_lbl_map(al_tail(ks), pfx, al_tail(lp), al_put(m, al_head(ks), nl));
  }
}

/// Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`.
[[nodiscard]] AlVal xa_be_a64_sw_clone_loop_insns(auto xs, auto lmap, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_sw_clone_loop_insns(
        al_tail(xs),
        lmap,
        al_cons(al_list(al_sym("lbl"), al_get(lmap, al_nth(int64_t{1}, ins))), acc)
      );
    } else if (al_eq(op, al_sym("b"))) {
      return xa_be_a64_sw_clone_loop_insns(
        al_tail(xs),
        lmap,
        al_cons(al_list(al_sym("b"), al_get(lmap, al_nth(int64_t{1}, ins))), acc)
      );
    } else if (!al_is_null(xa_be_a64_sw_br_info(ins))) {
      const auto tgt = al_nth(int64_t{2}, xa_be_a64_sw_br_info(ins));
      return xa_be_a64_sw_clone_loop_insns(
        al_tail(xs),
        lmap,
        al_cons(xa_be_a64_sw_retarget_br(ins, al_get(lmap, tgt)), acc)
      );
    } else {
      return xa_be_a64_sw_clone_loop_insns(al_tail(xs), lmap, al_cons(ins, acc));
    }
  }
}

/// Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`.
[[nodiscard]] AlVal xa_be_a64_sw_emit_loop_exits(auto ks, auto exit_m, auto lmap, auto pro, auto cmod, auto acc) {
  if (al_is_null(ks)) {
    return al_cons(al_reverse(acc), cmod);
  } else {
    const auto k = al_head(ks);
    const auto slbl = al_get(lmap, k);
    const auto stub = al_get(exit_m, k);
    const auto stag = al_if(al_is_pair(stub), [&]() { return al_head(stub); }, [&]() { return nullptr; });
    if (al_eq(stag, al_sym("exit2"))) {
      const auto em = xa_be_a64_sw_emit_steps(
        al_nth(int64_t{1}, stub),
        pro,
        cmod,
        AlMap{},
        al_list(al_list(al_sym("lbl"), slbl)),
        acc
      );
      const auto st1 = xa_rev_prepend(al_nth(int64_t{2}, stub), al_nth(int64_t{0}, em));
      const auto sa1 = xa_append_fast(st1, al_nth(int64_t{1}, em));
      return xa_be_a64_sw_emit_loop_exits(
        al_tail(ks),
        exit_m,
        lmap,
        pro,
        al_nth(int64_t{2}, em),
        sa1
      );
    } else if (al_eq(stag, al_sym("inv-split"))) {
      const auto steps = al_nth(int64_t{2}, stub);
      const auto s0 = al_head(steps);
      const auto inv0 = [&]() -> AlVal {
        if (al_is_pair(s0) &&
          al_is_pair(al_tail(steps)) &&
          al_is_pair(al_nth(int64_t{2}, s0)) &&
          (!(al_eq(al_head(al_nth(int64_t{2}, s0)), al_sym("exit2")))) &&
          (xa_list_len(al_nth(int64_t{2}, s0)) <= int64_t{4})) {
          return xa_be_a64_peep_invert_br(al_nth(int64_t{1}, s0), int64_t{0});
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(inv0)) {
        const auto lp1 = xa_cmod_label(".Lsw_", cmod);
        const auto rlbl = al_head(lp1);
        const auto lp2 = xa_cmod_label(".Lswp_", al_tail(lp1));
        const auto plbl = al_head(lp2);
        const auto em = xa_be_a64_sw_emit_steps(
          al_tail(steps),
          pro,
          al_tail(lp2),
          AlMap{},
          al_list(al_list(al_sym("lbl"), rlbl)),
          acc
        );
        const auto fast = xa_rev_prepend(
          al_nth(int64_t{2}, s0),
          al_cons(xa_be_a64_sw_retarget_br(inv0, rlbl), xa_rev_prepend(al_nth(int64_t{0}, s0), al_list(al_list(al_sym("lbl"), slbl))))
        );
        const auto rest_b = al_cons(al_list(al_sym("b"), plbl), al_nth(int64_t{0}, em));
        const auto sa1 = xa_append_fast(rest_b, xa_append_fast(fast, al_nth(int64_t{1}, em)));
        const auto sa2 = al_cons(al_list(al_sym("b"), al_nth(int64_t{1}, stub)), xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), plbl), sa1)));
        return xa_be_a64_sw_emit_loop_exits(
          al_tail(ks),
          exit_m,
          lmap,
          pro,
          al_nth(int64_t{2}, em),
          sa2
        );
      } else {
        const auto lp2 = xa_cmod_label(".Lswp_", cmod);
        const auto plbl = al_head(lp2);
        const auto em = xa_be_a64_sw_emit_steps(
          steps,
          pro,
          al_tail(lp2),
          AlMap{},
          al_list(al_list(al_sym("lbl"), slbl)),
          acc
        );
        const auto st1 = al_cons(al_list(al_sym("b"), plbl), al_nth(int64_t{0}, em));
        const auto sa1 = xa_append_fast(st1, al_nth(int64_t{1}, em));
        const auto sa2 = al_cons(al_list(al_sym("b"), al_nth(int64_t{1}, stub)), xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), plbl), sa1)));
        return xa_be_a64_sw_emit_loop_exits(
          al_tail(ks),
          exit_m,
          lmap,
          pro,
          al_nth(int64_t{2}, em),
          sa2
        );
      }
    } else {
      return xa_be_a64_sw_emit_loop_exits(
        al_tail(ks),
        exit_m,
        lmap,
        pro,
        cmod,
        xa_rev_prepend(stub, al_cons(al_list(al_sym("lbl"), slbl), acc))
      );
    }
  }
}

/// Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop.
[[nodiscard]] AlVal xa_be_a64_sw_emit_loop_frs(auto ks, auto pro, auto lmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_be_a64_sw_emit_loop_frs(
      al_tail(ks),
      pro,
      lmap,
      al_cons(al_list(al_sym("b"), k), xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), al_get(lmap, k)), acc)))
    );
  }
}

/// Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
/// entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
[[nodiscard]] AlVal xa_be_a64_sw_try_pure_loop(auto pre_pro, auto pro, auto rest, auto ex2_m, auto x16_ok, auto x17_ok, auto cmod) {
  if (al_is_null(rest) ||
    (!(al_eq(al_head(al_head(rest)), al_sym("lbl")))) ||
    (!(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, al_head(rest)))))) ||
    (xa_list_len(pro) > int64_t{16})) {
    return nullptr;
  } else {
    const auto hdr = al_nth(int64_t{1}, al_head(rest));
    const auto sc = xa_be_a64_sw_scan_pure_loop(
      al_tail(rest),
      hdr,
      int64_t{0},
      al_put(AlMap{}, hdr, true),
      nullptr,
      al_list(al_head(rest))
    );
    if (al_is_null(sc)) {
      return nullptr;
    } else {
      const auto cl = xa_be_a64_sw_classify_loop_tgts(
        al_nth(int64_t{2}, sc),
        al_nth(int64_t{1}, sc),
        ex2_m,
        rest,
        x16_ok,
        x17_ok,
        AlMap{},
        AlMap{},
        int64_t{0}
      );
      if (al_is_null(cl)) {
        return nullptr;
      } else {
        const auto exit_m = al_nth(int64_t{1}, cl);
        const auto fr_m = al_nth(int64_t{2}, cl);
        const auto r1 = xa_be_a64_sw_alloc_lbl_map(al_map_keys(al_nth(int64_t{1}, sc)), ".Lswl_", cmod, AlMap{});
        const auto r2 = xa_be_a64_sw_alloc_lbl_map(al_map_keys(exit_m), ".Lsw_", al_tail(r1), al_head(r1));
        const auto r3 = xa_be_a64_sw_alloc_lbl_map(al_map_keys(fr_m), ".Lswp_", al_tail(r2), al_head(r2));
        const auto lmap = al_head(r3);
        const auto cloop = xa_be_a64_sw_clone_loop_insns(al_nth(int64_t{0}, sc), lmap, nullptr);
        const auto ex_pr = xa_be_a64_sw_emit_loop_exits(
          al_map_keys(exit_m),
          exit_m,
          lmap,
          pro,
          al_tail(r3),
          nullptr
        );
        const auto fr_insns = xa_be_a64_sw_emit_loop_frs(al_map_keys(fr_m), pro, lmap, nullptr);
        const auto ir1 = xa_append_fast(
          pre_pro,
          xa_append_fast(cloop, xa_append_fast(al_head(ex_pr), xa_append_fast(rest, fr_insns)))
        );
        return al_cons(ir1, al_tail(ex_pr));
      }
    }
  }
}

/// Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
/// candidate for sibling tail-call optimization.
[[nodiscard]] AlVal xa_be_a64_tco_fn_ok_p(auto xs, auto sv_m, auto has_cand) {
  if (al_is_null(xs)) {
    return has_cand;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("bl"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (al_is_str(tgt) && al_truthy(xa_be_a64_str_pfx_p(tgt, "rt_acr_"))) {
        return nullptr;
      } else {
        const auto cand = al_and(
          al_is_str(tgt),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt))),
              [&]() -> AlVal {
                return al_or(
                  xa_be_a64_tco_rt_ok_p(tgt),
                  [&]() -> AlVal {
                    return ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt));
                  }
                );
              }
            );
          }
        );
        return xa_be_a64_tco_fn_ok_p(
          al_tail(xs),
          sv_m,
          al_or(has_cand, [&]() -> AlVal { return cand; })
        );
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
        return nullptr;
      } else {
        return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{31})) {
        return nullptr;
      } else {
        return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        (!(al_equal(al_nth(int64_t{1}, ins), int64_t{31})))) {
        return nullptr;
      } else {
        return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
      }
    } else if (al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
        return nullptr;
      } else {
        return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
      }
    } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off"))) {
      if (al_equal(al_nth(int64_t{3}, ins), int64_t{31})) {
        return nullptr;
      } else {
        return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
      }
    } else {
      return xa_be_a64_tco_fn_ok_p(al_tail(xs), sv_m, has_cand);
    }
  }
}

/// Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
/// (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
[[nodiscard]] AlVal xa_be_a64_tco_match_epi(auto xs, auto nrest, auto seen_clr, auto epi_m, auto acc) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((!al_truthy(seen_clr)) &&
      (nrest == int64_t{0}) &&
      al_equal(ins, sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
      return xa_be_a64_tco_match_epi(al_tail(xs), nrest, true, epi_m, acc);
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25})) {
      return xa_be_a64_tco_match_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        seen_clr,
        epi_m,
        al_cons(ins, acc)
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{25})) {
      return xa_be_a64_tco_match_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        seen_clr,
        epi_m,
        al_cons(ins, acc)
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldur-d")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15})) {
      return xa_be_a64_tco_match_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        seen_clr,
        epi_m,
        al_cons(ins, acc)
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldp-d-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{15})) {
      return xa_be_a64_tco_match_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        seen_clr,
        epi_m,
        al_cons(ins, acc)
      );
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_eq(al_head(al_nth(int64_t{2}, xs)), al_sym("ret"))) {
      return al_cons(al_reverse(al_cons(sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}), al_cons(sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}), acc))), al_tail(al_tail(al_tail(xs))));
    } else if ((nrest == int64_t{0}) &&
      al_eq(op, al_sym("b")) &&
      (!al_is_null(epi_m)) &&
      al_has(epi_m, al_nth(int64_t{1}, ins))) {
      return al_cons(al_get(epi_m, al_nth(int64_t{1}, ins)), al_tail(xs));
    } else {
      return nullptr;
    }
  }
}

/// Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO.
[[nodiscard]] AlVal xa_be_a64_tco_collect_epis(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto ep = xa_be_a64_tco_match_epi(al_tail(xs), int64_t{0}, nullptr, nullptr, nullptr);
      return xa_be_a64_tco_collect_epis(
        al_tail(xs),
        al_if(al_is_null(ep), [&]() { return m; }, [&]() { return al_put(m, al_nth(int64_t{1}, ins), al_head(ep)); })
      );
    } else {
      return xa_be_a64_tco_collect_epis(al_tail(xs), m);
    }
  }
}

/// Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`.
[[nodiscard]] AlVal xa_be_a64_tco_rewrite(auto xs, auto sv_m, auto epi_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("bl")) &&
      al_truthy([&]() -> AlVal {
        const auto tgt = al_nth(int64_t{1}, ins);
        return al_and(
          al_is_str(tgt),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt))),
              [&]() -> AlVal {
                return al_or(
                  xa_be_a64_tco_rt_ok_p(tgt),
                  [&]() -> AlVal {
                    return ((!al_is_null(sv_m)) && (!(al_eq(sv_m, true))) && al_has(sv_m, tgt));
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto ep = xa_be_a64_tco_match_epi(al_tail(xs), int64_t{0}, nullptr, epi_m, nullptr);
      if (al_is_null(ep)) {
        return xa_be_a64_tco_rewrite(al_tail(xs), sv_m, epi_m, al_cons(ins, acc));
      } else {
        return xa_be_a64_tco_rewrite(
          al_tail(ep),
          sv_m,
          epi_m,
          al_cons(al_list(al_sym("b"), al_nth(int64_t{1}, ins)), xa_rev_prepend(al_head(ep), acc))
        );
      }
    } else {
      return xa_be_a64_tco_rewrite(al_tail(xs), sv_m, epi_m, al_cons(ins, acc));
    }
  }
}

/// Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
/// failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
/// `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
/// whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
[[nodiscard]] AlVal xa_be_a64_tco_rt_ok_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_equal(lbl, "rt_alloc") || al_equal(lbl, "rt_alloc_slow") || al_equal(lbl, "rt_b_cons")));
}

/// Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
/// turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
[[nodiscard]] AlVal xa_be_a64_peep_sibling_tco(auto ir, auto fr, auto has_fp_get_p, auto sv_m) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (!al_is_null(xa_be_a64_fr_prof_fid(fr))) ||
    (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) ||
    al_truthy(has_fp_get_p)) {
    return ir;
  } else if (!(al_truthy(xa_be_a64_tco_fn_ok_p(ir, sv_m, nullptr)))) {
    return ir;
  } else {
    const auto epi_m = xa_be_a64_tco_collect_epis(ir, AlMap{});
    return xa_be_a64_tco_rewrite(ir, sv_m, epi_m, nullptr);
  }
}

/// Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping.
[[nodiscard]] AlVal xa_be_a64_ccsw_cold_callee_p(auto lbl) {
  return (al_is_str(lbl) &&
    (al_len(lbl) >= int64_t{6}) &&
    (al_at_c<0>(lbl) == int64_t{114}) &&
    (al_at_c<1>(lbl) == int64_t{116}) &&
    (al_at_c<2>(lbl) == int64_t{95}) &&
    (al_equal(lbl, "rt_b_char_code_at") ||
      al_equal(lbl, "rt_b_vec_ref") ||
      al_equal(lbl, "rt_b_string_ref") ||
      al_equal(lbl, "rt_alloc") ||
      al_equal(lbl, "rt_alloc_slow") ||
      al_equal(lbl, "rt_alloc_big") ||
      al_equal(lbl, "rt_add2") ||
      al_equal(lbl, "rt_sub2") ||
      al_equal(lbl, "rt_mul2") ||
      al_equal(lbl, "rt_div2") ||
      al_equal(lbl, "rt_add2_fold") ||
      al_equal(lbl, "rt_sub2_fold") ||
      al_equal(lbl, "rt_mul2_fold") ||
      al_equal(lbl, "rt_mod2") ||
      al_equal(lbl, "rt_neg") ||
      al_equal(lbl, "rt_cmp") ||
      al_equal(lbl, "rt_b_lt") ||
      al_equal(lbl, "rt_b_gt") ||
      al_equal(lbl, "rt_b_le") ||
      al_equal(lbl, "rt_b_ge") ||
      al_equal(lbl, "rt_b_num_eq") ||
      al_equal(lbl, "rt_b_at") ||
      al_equal(lbl, "rt_rem_slot") ||
      al_equal(lbl, "rt_b_bytes_skip_ws") ||
      al_equal(lbl, "rt_b_bytes_scan_atom") ||
      al_equal(lbl, "rt_b_bytes_find_byte") ||
      al_equal(lbl, "rt_b_error")));
}

/// True if `ins` reads NZCV flags.
[[nodiscard]] AlVal xa_be_a64_ccsw_reads_flags_p(auto ins) {
  const auto xar_case_k = al_head(ins);
  if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("fcsel-d"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it.
[[nodiscard]] AlVal xa_be_a64_ccsw_setup_ok_p(auto xs, auto d16, auto d17, auto df) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((!al_truthy(df)) && al_truthy(xa_be_a64_ccsw_reads_flags_p(ins))) {
      return nullptr;
    } else if ((!al_truthy(d16)) && (!(al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{16}))))) {
      return nullptr;
    } else if ((!al_truthy(d17)) && (!(al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, int64_t{17}))))) {
      return nullptr;
    } else {
      return xa_be_a64_ccsw_setup_ok_p(
        al_tail(xs),
        al_or(d16, [&]() -> AlVal { return xa_be_a64_peep_kills_gpr_p(ins, int64_t{16}); }),
        al_or(d17, [&]() -> AlVal { return xa_be_a64_peep_kills_gpr_p(ins, int64_t{17}); }),
        al_or(df, [&]() -> AlVal { return xa_be_a64_peep_flag_sink_p(op); })
      );
    }
  }
}

/// Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
/// - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
/// - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
/// (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
[[nodiscard]] AlVal xa_be_a64_ccsw_parse_cold_blk(auto lbl, auto xs, auto seen_bl, auto setup_rev, auto callee, auto post_rev, auto uses_fp, auto k) {
  if (al_is_null(xs) || (k > int64_t{26})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("lbl"))) {
      return nullptr;
    } else if ((!al_truthy(seen_bl)) && al_eq(op, al_sym("bl"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if ((!al_truthy(uses_fp)) &&
        al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)) &&
        al_is_pair(r1) &&
        al_eq(al_head(al_head(r1)), al_sym("brk"))) {
        if (al_truthy(xa_be_a64_ccsw_setup_ok_p(al_reverse(setup_rev), nullptr, nullptr, nullptr))) {
          return al_list(al_sym("trap"), lbl, al_reverse(setup_rev), tgt, al_tail(r1), ins);
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_be_a64_ccsw_cold_callee_p(tgt))) {
        const auto setup = al_reverse(setup_rev);
        if (al_truthy(xa_be_a64_ccsw_setup_ok_p(setup, nullptr, nullptr, nullptr))) {
          return xa_be_a64_ccsw_parse_cold_blk(
            lbl,
            r1,
            true,
            setup,
            ins,
            nullptr,
            uses_fp,
            al_fx_add(k, int64_t{1})
          );
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_truthy(seen_bl) &&
      al_eq(op, al_sym("b")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return al_list(
        al_sym("cold"),
        lbl,
        setup_rev,
        al_nth(int64_t{1}, callee),
        al_reverse(post_rev),
        ins,
        uses_fp,
        r1,
        callee
      );
    } else if (al_truthy(seen_bl) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_is_pair(al_tail(r1)) &&
      (al_eq(al_head(al_nth(int64_t{1}, r1)), al_sym("ret")) ||
        (al_eq(al_head(al_nth(int64_t{1}, r1)), al_sym("b")) &&
          (!(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, al_nth(int64_t{1}, r1))))))))) {
      return al_list(
        al_sym("cold"),
        lbl,
        setup_rev,
        al_nth(int64_t{1}, callee),
        al_reverse(post_rev),
        al_nth(int64_t{1}, r1),
        uses_fp,
        al_tail(al_tail(r1)),
        callee
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
        return true;
      } else {
        return nullptr;
      }
    }())) {
      return nullptr;
    } else if (!al_truthy(xa_be_a64_rcs_known_op_p(op))) {
      return nullptr;
    } else if (al_eq(op, al_sym("adr-lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      return nullptr;
    } else if (al_truthy(seen_bl) &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25})) {
      return xa_be_a64_ccsw_parse_cold_blk(
        lbl,
        r1,
        true,
        setup_rev,
        callee,
        post_rev,
        uses_fp,
        al_fx_add(k, int64_t{1})
      );
    } else if (al_truthy(seen_bl) &&
      al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{25})) {
      return xa_be_a64_ccsw_parse_cold_blk(
        lbl,
        r1,
        true,
        setup_rev,
        callee,
        post_rev,
        uses_fp,
        al_fx_add(k, int64_t{1})
      );
    } else if (al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
      if (((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("ldur-x"))) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
          (al_nth(int64_t{1}, ins) < int64_t{29})) ||
        ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("ldp-off"))) &&
          al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
          (al_nth(int64_t{4}, ins) < int64_t{-1}) &&
          (al_nth(int64_t{1}, ins) < int64_t{29}) &&
          (al_nth(int64_t{2}, ins) < int64_t{29}))) {
        return xa_be_a64_ccsw_parse_cold_blk(
          lbl,
          r1,
          seen_bl,
          al_if(al_truthy(seen_bl), [&]() { return setup_rev; }, [&]() { return al_cons(ins, setup_rev); }),
          callee,
          al_if(al_truthy(seen_bl), [&]() { return al_cons(ins, post_rev); }, [&]() { return post_rev; }),
          true,
          al_fx_add(k, int64_t{1})
        );
      } else {
        return nullptr;
      }
    } else {
      if ((!al_truthy(seen_bl)) &&
        (!((al_shr(xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr), int64_t{29}) & int64_t{66584576}) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_ccsw_parse_cold_blk(
          lbl,
          r1,
          seen_bl,
          al_if(al_truthy(seen_bl), [&]() { return setup_rev; }, [&]() { return al_cons(ins, setup_rev); }),
          callee,
          al_if(al_truthy(seen_bl), [&]() { return al_cons(ins, post_rev); }, [&]() { return post_rev; }),
          uses_fp,
          al_fx_add(k, int64_t{1})
        );
      }
    }
  }
}

/// Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
/// returning `(cons term-ins tail)` or nil.
[[nodiscard]] AlVal xa_be_a64_ccsw_match_hot_epi(auto xs, auto nrest) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25})) {
      return xa_be_a64_ccsw_match_hot_epi(al_tail(xs), al_fx_add(nrest, int64_t{1}));
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{25})) {
      return xa_be_a64_ccsw_match_hot_epi(al_tail(xs), al_fx_add(nrest, int64_t{1}));
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_truthy([&]() -> AlVal {
        const auto tm = al_nth(int64_t{2}, xs);
        return (al_eq(al_head(tm), al_sym("ret")) ||
          (al_eq(al_head(tm), al_sym("b")) &&
            (!(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, tm)))))));
      }())) {
      return al_cons(al_nth(int64_t{2}, xs), al_tail(al_tail(al_tail(xs))));
    } else {
      return nullptr;
    }
  }
}

/// Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
/// returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
[[nodiscard]] AlVal xa_be_a64_ccsw_partition(auto xs, auto prev_term, auto n_cold, auto any_fp, auto acc) {
  if (al_is_null(xs)) {
    return al_list(
      ((n_cold >= int64_t{1}) && (n_cold <= int64_t{12})),
      al_reverse(acc),
      n_cold,
      any_fp
    );
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (!al_truthy(xa_be_a64_rcs_known_op_p(op))) {
      return al_list(nullptr, nullptr, int64_t{0}, nullptr);
    } else if (al_eq(op, al_sym("blr")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("svc")) ||
      al_eq(op, al_sym("stp-pre")) ||
      al_eq(op, al_sym("ldp-post"))) {
      return al_list(nullptr, nullptr, int64_t{0}, nullptr);
    } else if (al_eq(op, al_sym("adr-lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      return al_list(nullptr, nullptr, int64_t{0}, nullptr);
    } else if (al_truthy(prev_term) &&
      al_eq(op, al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto cb = xa_be_a64_ccsw_parse_cold_blk(
        al_nth(int64_t{1}, ins),
        r1,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        int64_t{0}
      );
      if (!al_is_null(cb)) {
        const auto is_trap = al_eq(al_nth(int64_t{0}, cb), al_sym("trap"));
        return xa_be_a64_ccsw_partition(
          al_if(al_truthy(is_trap), [&]() { return al_nth(int64_t{4}, cb); }, [&]() { return al_nth(int64_t{7}, cb); }),
          true,
          al_if(al_truthy(is_trap), [&]() { return n_cold; }, [&]() { return al_fx_add(n_cold, int64_t{1}); }),
          al_or(
            any_fp,
            [&]() -> AlVal {
              return al_and((!al_truthy(is_trap)), [&]() -> AlVal { return al_nth(int64_t{6}, cb); });
            }
          ),
          al_cons(cb, acc)
        );
      } else {
        return xa_be_a64_ccsw_partition(r1, nullptr, n_cold, any_fp, al_cons(ins, acc));
      }
    } else if (al_eq(op, al_sym("bl"))) {
      return al_list(nullptr, nullptr, int64_t{0}, nullptr);
    } else if (al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
      const auto ep = xa_be_a64_ccsw_match_hot_epi(xs, int64_t{0});
      if (al_is_null(ep)) {
        return al_list(nullptr, nullptr, int64_t{0}, nullptr);
      } else {
        return xa_be_a64_ccsw_partition(al_tail(ep), true, n_cold, any_fp, al_cons(al_head(ep), acc));
      }
    } else {
      const auto pt = (al_eq(op, al_sym("b")) ||
        al_eq(op, al_sym("b-far")) ||
        al_eq(op, al_sym("ret")) ||
        al_eq(op, al_sym("brk")));
      return xa_be_a64_ccsw_partition(r1, pt, n_cold, any_fp, al_cons(ins, acc));
    }
  }
}

/// Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`).
[[nodiscard]] AlVal xa_be_a64_ccsw_rt_arg_mask(auto lbl) {
  if (al_equal(lbl, "rt_neg")) {
    return int64_t{1};
  } else if (al_equal(lbl, "rt_b_char_code_at") ||
    al_equal(lbl, "rt_b_vec_ref") ||
    al_equal(lbl, "rt_b_string_ref") ||
    al_equal(lbl, "rt_add2") ||
    al_equal(lbl, "rt_sub2") ||
    al_equal(lbl, "rt_mul2") ||
    al_equal(lbl, "rt_div2") ||
    al_equal(lbl, "rt_mod2") ||
    al_equal(lbl, "rt_add2_fold") ||
    al_equal(lbl, "rt_sub2_fold") ||
    al_equal(lbl, "rt_mul2_fold") ||
    al_equal(lbl, "rt_cmp") ||
    al_equal(lbl, "rt_b_lt") ||
    al_equal(lbl, "rt_b_gt") ||
    al_equal(lbl, "rt_b_le") ||
    al_equal(lbl, "rt_b_ge") ||
    al_equal(lbl, "rt_b_num_eq") ||
    al_equal(lbl, "rt_b_at")) {
    return int64_t{3};
  } else if (al_equal(lbl, "rt_b_bytes_skip_ws") || al_equal(lbl, "rt_b_bytes_scan_atom")) {
    return int64_t{7};
  } else if (al_equal(lbl, "rt_b_bytes_find_byte")) {
    return int64_t{15};
  } else {
    return int64_t{255};
  }
}

/// Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s).
[[nodiscard]] AlVal xa_be_a64_ccsw_items_mask(auto items, auto call_use_m, auto mask) {
  if (al_is_null(items)) {
    return mask;
  } else {
    const auto it = al_head(items);
    const auto tag = al_head(it);
    if (al_eq(tag, al_sym("trap"))) {
      const auto m1 = xa_be_a64_ccsw_insns_mask(al_nth(int64_t{2}, it), call_use_m, mask);
      return xa_be_a64_ccsw_items_mask(al_tail(items), call_use_m, (m1 | int64_t{1}));
    } else if (al_eq(tag, al_sym("cold"))) {
      const auto m1 = xa_be_a64_ccsw_insns_mask(al_nth(int64_t{2}, it), call_use_m, mask);
      const auto cm = [&]() -> AlVal {
        if ((!al_is_null(call_use_m)) && al_has(call_use_m, al_nth(int64_t{3}, it))) {
          const auto v = al_get(call_use_m, al_nth(int64_t{3}, it));
          if (al_is_pair(v)) {
            return al_head(v);
          } else {
            return v;
          }
        } else {
          return xa_be_a64_ccsw_rt_arg_mask(al_nth(int64_t{3}, it));
        }
      }();
      const auto m2 = xa_be_a64_ccsw_insns_mask(al_nth(int64_t{4}, it), call_use_m, (m1 | (cm | int64_t{1})));
      return xa_be_a64_ccsw_items_mask(al_tail(items), call_use_m, m2);
    } else {
      const auto ud = xa_be_a64_peep_live_ud(it, int64_t{0}, int64_t{0}, call_use_m);
      const auto m1 = (mask | ((ud & int64_t{536870911}) | al_shr(ud, int64_t{29})));
      return xa_be_a64_ccsw_items_mask(al_tail(items), call_use_m, m1);
    }
  }
}

/// Accumulate 29-bit touched GPR mask over a flat instruction list.
[[nodiscard]] AlVal xa_be_a64_ccsw_insns_mask(auto xs, auto call_use_m, auto mask) {
  if (al_is_null(xs)) {
    return mask;
  } else {
    const auto ud = xa_be_a64_peep_live_ud(al_head(xs), int64_t{0}, int64_t{0}, call_use_m);
    const auto m1 = (mask | ((ud & int64_t{536870911}) | al_shr(ud, int64_t{29})));
    return xa_be_a64_ccsw_insns_mask(al_tail(xs), call_use_m, m1);
  }
}

/// Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
/// `items`, returning `(cons entry-copy-alist remaining-items)`.
[[nodiscard]] AlVal xa_be_a64_ccsw_entry_copies(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_cons(al_reverse(acc), nullptr);
  } else {
    const auto it = al_head(items);
    if (al_eq(al_head(it), al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, it) >= int64_t{19}) &&
      (al_nth(int64_t{1}, it) <= int64_t{25}) &&
      (al_nth(int64_t{2}, it) >= int64_t{0}) &&
      (al_nth(int64_t{2}, it) <= int64_t{7}) &&
      al_is_null(xa_be_a64_peep_al_get(al_nth(int64_t{1}, it), acc))) {
      return xa_be_a64_ccsw_entry_copies(
        al_tail(items),
        al_cons(al_cons(al_nth(int64_t{1}, it), al_nth(int64_t{2}, it)), acc)
      );
    } else {
      return al_cons(al_reverse(acc), items);
    }
  }
}

/// Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`.
[[nodiscard]] AlVal xa_be_a64_ccsw_cs_list(auto m, auto r, auto acc) {
  if (r > int64_t{25}) {
    return al_reverse(acc);
  } else if (!((m & al_shl(int64_t{1}, r)) == int64_t{0})) {
    return xa_be_a64_ccsw_cs_list(m, al_fx_add(r, int64_t{1}), al_cons(r, acc));
  } else {
    return xa_be_a64_ccsw_cs_list(m, al_fx_add(r, int64_t{1}), acc);
  }
}

/// Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`.
// local
[[nodiscard]] AlVal xa_be_a64_ccsw_ec_src_mask(auto ec_al, auto m) {
  if (al_is_null(ec_al)) {
    return m;
  } else {
    const auto r = al_tail(al_head(ec_al));
    return xa_be_a64_ccsw_ec_src_mask(
      al_tail(ec_al),
      al_if((r >= int64_t{1}), [&]() { return (m | al_shl(int64_t{1}, r)); }, [&]() { return m; })
    );
  }
}

/// Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`.
// local
[[nodiscard]] AlVal xa_be_a64_ccsw_assign_prefs(auto cs_list, auto ec_al, auto rest_mask, auto used_m, auto remap_m) {
  if (al_is_null(cs_list)) {
    return al_cons(used_m, remap_m);
  } else {
    const auto cs = al_head(cs_list);
    const auto ec = xa_be_a64_peep_al_get(cs, ec_al);
    const auto ok = ((!al_is_null(ec)) &&
      (ec >= int64_t{1}) &&
      (((rest_mask | used_m) & al_shl(int64_t{1}, ec)) == int64_t{0}));
    return xa_be_a64_ccsw_assign_prefs(
      al_tail(cs_list),
      ec_al,
      rest_mask,
      al_if(al_truthy(ok), [&]() { return (used_m | al_shl(int64_t{1}, ec)); }, [&]() { return used_m; }),
      al_if(al_truthy(ok), [&]() { return al_put(remap_m, cs, ec); }, [&]() { return remap_m; })
    );
  }
}

/// Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources).
// local
[[nodiscard]] AlVal xa_be_a64_ccsw_assign_rest(auto cs_list, auto forbid_m, auto used_m, auto remap_m) {
  if (al_is_null(cs_list)) {
    return remap_m;
  } else if (al_has(remap_m, al_head(cs_list))) {
    return xa_be_a64_ccsw_assign_rest(al_tail(cs_list), forbid_m, used_m, remap_m);
  } else {
    const auto tr = xa_be_a64_rcs_pick_free(
      (forbid_m | used_m),
      sexp(
        int64_t{9},
        int64_t{10},
        int64_t{11},
        int64_t{12},
        int64_t{13},
        int64_t{14},
        int64_t{15},
        int64_t{8},
        int64_t{7},
        int64_t{6},
        int64_t{5},
        int64_t{4},
        int64_t{3},
        int64_t{2},
        int64_t{1}
      )
    );
    if (tr < int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_a64_ccsw_assign_rest(
        al_tail(cs_list),
        forbid_m,
        (used_m | al_shl(int64_t{1}, tr)),
        al_put(remap_m, al_head(cs_list), tr)
      );
    }
  }
}

/// Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
/// coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
[[nodiscard]] AlVal xa_be_a64_ccsw_assign(auto cs_list, auto ec_al, auto rest_mask, auto used_m, auto remap_m) {
  const auto p1 = xa_be_a64_ccsw_assign_prefs(cs_list, ec_al, rest_mask, used_m, remap_m);
  return xa_be_a64_ccsw_assign_rest(
    cs_list,
    (rest_mask | xa_be_a64_ccsw_ec_src_mask(ec_al, int64_t{0})),
    al_head(p1),
    al_tail(p1)
  );
}

/// Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
/// if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
[[nodiscard]] AlVal xa_be_a64_ccsw_solve_cold_lives(auto rest, auto cs_mask, auto cs_off_m, auto cold_lbl_m, auto call_use_m, auto raw_mv_p) {
  const auto ir_m = xa_be_a64_rcs_mask_sr(rest, cs_off_m, nullptr);
  const auto sp = xa_be_a64_rcs_split_blks_ex(
    ir_m,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    cs_mask,
    call_use_m,
    raw_mv_p,
    AlMap{},
    nullptr
  );
  const auto rev_blks = al_head(sp);
  const auto lbl_m = al_tail(sp);
  if (al_is_null(rev_blks)) {
    return nullptr;
  } else {
    const auto lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, AlMap{}, cs_mask, call_use_m, int64_t{12});
    if (al_is_null(lin_m)) {
      return nullptr;
    } else {
      const auto e0 = al_get(lin_m, int64_t{0});
      if (!((al_if(al_is_null(e0), [&]() { return int64_t{0}; }, [&]() { return e0; }) & cs_mask) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_a64_ccsw_extract_bl_lives(
          rev_blks,
          lbl_m,
          lin_m,
          cs_mask,
          cold_lbl_m,
          call_use_m,
          AlMap{}
        );
      }
    }
  }
}

/// Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`.
[[nodiscard]] AlVal xa_be_a64_ccsw_find_bl_live(auto rev_insns, auto live, auto call_use_m) {
  if (al_is_null(rev_insns)) {
    return nullptr;
  } else {
    const auto ins = al_head(rev_insns);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("bl"))) {
      return live;
    } else if (al_eq(op, al_sym("ldp-post")) ||
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}))) {
      return xa_be_a64_ccsw_find_bl_live(al_tail(rev_insns), live, call_use_m);
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, call_use_m);
      const auto nlive = ((live & (int64_t{536870911} ^ al_shr(ud, int64_t{29}))) | (ud & int64_t{536870911}));
      return xa_be_a64_ccsw_find_bl_live(al_tail(rev_insns), nlive, call_use_m);
    }
  }
}

/// Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`.
[[nodiscard]] AlVal xa_be_a64_ccsw_extract_bl_lives(auto rev_blks, auto lbl_m, auto lin_m, auto cs_mask, auto cold_lbl_m, auto call_use_m, auto acc) {
  if (al_is_null(rev_blks)) {
    return acc;
  } else {
    const auto blk = al_head(rev_blks);
    const auto rins = al_nth(int64_t{1}, blk);
    const auto fwd0 = al_reverse(rins);
    const auto lbl = al_if((al_is_pair(fwd0) && al_eq(al_head(al_head(fwd0)), al_sym("lbl"))), [&]() { return al_nth(int64_t{1}, al_head(fwd0)); }, [&]() { return nullptr; });
    if ((!al_is_null(lbl)) && al_has(cold_lbl_m, lbl)) {
      const auto bid = al_nth(int64_t{0}, blk);
      const auto lout = xa_be_a64_rcs_blk_live_out(
        al_nth(int64_t{4}, blk),
        al_nth(int64_t{5}, blk),
        al_nth(int64_t{6}, blk),
        al_fx_add(bid, int64_t{1}),
        lbl_m,
        lin_m,
        cs_mask,
        call_use_m
      );
      const auto bl_live = xa_be_a64_ccsw_find_bl_live(rins, lout, call_use_m);
      if (al_is_null(bl_live) || (!((bl_live & int64_t{262142}) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_ccsw_extract_bl_lives(
          al_tail(rev_blks),
          lbl_m,
          lin_m,
          cs_mask,
          cold_lbl_m,
          call_use_m,
          al_put(acc, lbl, bl_live)
        );
      }
    } else {
      return xa_be_a64_ccsw_extract_bl_lives(
        al_tail(rev_blks),
        lbl_m,
        lin_m,
        cs_mask,
        cold_lbl_m,
        call_use_m,
        acc
      );
    }
  }
}

/// Collect local labels of all `'cold` specs into a lookup set.
[[nodiscard]] AlVal xa_be_a64_ccsw_cold_lbl_set(auto items, auto m) {
  if (al_is_null(items)) {
    return m;
  } else {
    const auto it = al_head(items);
    return xa_be_a64_ccsw_cold_lbl_set(
      al_tail(items),
      al_if(al_eq(al_head(it), al_sym("cold")), [&]() { return al_put(m, al_nth(int64_t{1}, it), true); }, [&]() { return m; })
    );
  }
}

/// Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8).
[[nodiscard]] AlVal xa_be_a64_ccsw_slot_pairs(auto cs_list, auto live_m, auto remap_m, auto off, auto acc) {
  if (al_is_null(cs_list)) {
    return al_cons(al_reverse(acc), off);
  } else {
    const auto r = al_head(cs_list);
    if (!((live_m & al_shl(int64_t{1}, r)) == int64_t{0})) {
      return xa_be_a64_ccsw_slot_pairs(
        al_tail(cs_list),
        live_m,
        remap_m,
        al_fx_sub(off, int64_t{8}),
        al_cons(al_cons(al_get(remap_m, r), off), acc)
      );
    } else {
      return xa_be_a64_ccsw_slot_pairs(al_tail(cs_list), live_m, remap_m, off, acc);
    }
  }
}

/// Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
[[nodiscard]] AlVal xa_be_a64_ccsw_emit_saves(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_ccsw_emit_saves(
      al_tail(pairs),
      al_cons(al_list(al_sym("stur-x"), al_head(p), int64_t{29}, al_tail(p)), acc)
    );
  }
}

/// Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
[[nodiscard]] AlVal xa_be_a64_ccsw_emit_loads(auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xa_be_a64_ccsw_emit_loads(
      al_tail(pairs),
      al_cons(al_list(al_sym("ldur-x"), al_head(p), int64_t{29}, al_tail(p)), acc)
    );
  }
}

/// Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`.
[[nodiscard]] AlVal xa_be_a64_ccsw_emit_nils(auto k, auto off, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_a64_ccsw_emit_nils(
      al_fx_sub(k, int64_t{1}),
      al_fx_sub(off, int64_t{8}),
      al_cons(al_list(al_sym("stur-x"), int64_t{16}, int64_t{29}, off), acc)
    );
  }
}

/// Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves).
[[nodiscard]] AlVal xa_be_a64_ccsw_subst_list(auto xs, auto remap_m, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto rw = xa_be_a64_rcs_subst_ins(al_head(xs), remap_m);
    return xa_be_a64_ccsw_subst_list(
      al_tail(xs),
      remap_m,
      al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
    );
  }
}

/// Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`.
[[nodiscard]] AlVal xa_be_a64_ccsw_emit_bridge_a(auto cb, auto fr, auto cs_gc, auto cs_raw, auto remap_m, auto live_after, auto acc) {
  const auto lbl = al_nth(int64_t{1}, cb);
  const auto setup = al_nth(int64_t{2}, cb);
  const auto callee = al_nth(int64_t{3}, cb);
  const auto post = al_nth(int64_t{4}, cb);
  const auto term = al_nth(int64_t{5}, cb);
  const auto counted_p = xa_be_a64_fr_counted_p(fr);
  const auto n_tot = al_if(al_truthy(counted_p), [&]() { return xa_be_a64_fr_n_tot(fr); }, [&]() { return int64_t{0}; });
  const auto gc_pr = al_if(al_truthy(counted_p), [&]() { return xa_be_a64_ccsw_slot_pairs(cs_gc, live_after, remap_m, int64_t{-16}, nullptr); }, [&]() { return al_cons(nullptr, int64_t{-16}); });
  const auto gc_saves = al_head(gc_pr);
  const auto n_gc_used = xa_list_len(gc_saves);
  const auto n_nil = al_if(al_truthy(counted_p), [&]() { return al_fx_sub(n_tot, n_gc_used); }, [&]() { return int64_t{0}; });
  const auto raw_off0 = al_fx_sub(int64_t{-16}, al_fx_mul(int64_t{8}, n_tot));
  const auto raw_pr = xa_be_a64_ccsw_slot_pairs(cs_raw, live_after, remap_m, raw_off0, nullptr);
  const auto raw_saves = al_head(raw_pr);
  const auto tot_slots = al_fx_add(n_tot, xa_list_len(raw_saves));
  const auto frame_sz = xa_be_a64_align_up(al_fx_add(int64_t{8}, al_fx_mul(int64_t{8}, tot_slots)), int64_t{16});
  const auto a0 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, frame_sz), al_cons(sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}), al_cons(sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}), al_cons(al_list(al_sym("lbl"), lbl), acc))));
  const auto a1 = al_if((n_tot > int64_t{0}), [&]() { return al_cons(sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}), al_cons(al_list(al_sym("movz"), int64_t{16}, n_tot, int64_t{0}), a0)); }, [&]() { return al_cons(sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}), a0); });
  const auto a2 = xa_be_a64_ccsw_emit_saves(gc_saves, a1);
  [[maybe_unused]] const auto _x_th_1 = [&]() -> AlVal {
    if (n_nil > int64_t{0}) {
      return xa_be_a64_ccsw_emit_nils(
        n_nil,
        al_tail(gc_pr),
        al_cons(sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}), a2)
      );
    } else {
      return a2;
    }
  }();
  [[maybe_unused]] const auto _x_th_2 = xa_be_a64_ccsw_emit_saves(raw_saves, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_a64_ccsw_subst_list(setup, remap_m, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(xa_be_a64_ccsw_bl(cb, int64_t{8}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_be_a64_ccsw_emit_loads(gc_saves, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_be_a64_ccsw_emit_loads(raw_saves, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_ccsw_subst_list(post, remap_m, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}), _x_th_8);
  return al_cons(term, _x_th_9);
}

/// The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
/// `bl callee` (the dump evidence binds calls by object identity).
[[nodiscard]] AlVal xa_be_a64_ccsw_bl(auto cb, auto k) {
  const auto o = al_if((xa_list_len(cb) > k), [&]() { return al_nth(k, cb); }, [&]() { return nullptr; });
  if (al_is_pair(o)) {
    return o;
  } else {
    return al_list(al_sym("bl"), al_nth(int64_t{3}, cb));
  }
}

/// Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`.
[[nodiscard]] AlVal xa_be_a64_ccsw_emit_items(auto items, auto fr, auto pro, auto any_fp, auto cs_gc, auto cs_raw, auto remap_m, auto cold_live_m, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto tag = al_head(it);
    if (al_eq(tag, al_sym("trap"))) {
      const auto a0 = xa_be_a64_ccsw_subst_list(
        al_nth(int64_t{2}, it),
        remap_m,
        al_cons(al_list(al_sym("lbl"), al_nth(int64_t{1}, it)), acc)
      );
      const auto a1 = al_cons(sexp(al_sym("brk"), int64_t{0}), al_cons(xa_be_a64_ccsw_bl(it, int64_t{5}), al_cons(sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}), al_cons(sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}), a0))));
      return xa_be_a64_ccsw_emit_items(
        al_tail(items),
        fr,
        pro,
        any_fp,
        cs_gc,
        cs_raw,
        remap_m,
        cold_live_m,
        a1
      );
    } else if (al_eq(tag, al_sym("cold"))) {
      if (al_truthy(any_fp)) {
        const auto a0 = xa_rev_prepend(pro, al_cons(al_list(al_sym("lbl"), al_nth(int64_t{1}, it)), acc));
        const auto a1 = xa_rev_prepend(al_nth(int64_t{2}, it), a0);
        const auto a2 = al_cons(xa_be_a64_ccsw_bl(it, int64_t{8}), a1);
        const auto a3 = xa_rev_prepend(al_nth(int64_t{4}, it), a2);
        const auto a4 = al_cons(al_nth(int64_t{5}, it), al_cons(sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}), al_cons(sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}), a3)));
        return xa_be_a64_ccsw_emit_items(
          al_tail(items),
          fr,
          pro,
          any_fp,
          cs_gc,
          cs_raw,
          remap_m,
          cold_live_m,
          a4
        );
      } else {
        const auto a1 = xa_be_a64_ccsw_emit_bridge_a(
          it,
          fr,
          cs_gc,
          cs_raw,
          remap_m,
          al_get(cold_live_m, al_nth(int64_t{1}, it)),
          acc
        );
        return xa_be_a64_ccsw_emit_items(
          al_tail(items),
          fr,
          pro,
          any_fp,
          cs_gc,
          cs_raw,
          remap_m,
          cold_live_m,
          a1
        );
      }
    } else {
      const auto rw = al_if((al_len(remap_m) == int64_t{0}), [&]() { return it; }, [&]() { return xa_be_a64_rcs_subst_ins(it, remap_m); });
      return xa_be_a64_ccsw_emit_items(
        al_tail(items),
        fr,
        pro,
        any_fp,
        cs_gc,
        cs_raw,
        remap_m,
        cold_live_m,
        al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
      );
    }
  }
}

/// Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
/// (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
/// stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
/// GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
[[nodiscard]] AlVal xa_be_a64_cold_call_sw_ex(auto ir, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_use_m, auto raw_mv_p, auto cmod) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (!al_is_null(xa_be_a64_fr_prof_fid(fr))) ||
    al_truthy(xa_be_a64_fr_has_simd(fr)) ||
    (!al_is_null(xa_be_a64_fr_saved_fpsave(fr))) ||
    (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) ||
    al_truthy(has_fp_get_p) ||
    al_truthy(xa_cmod_sandbox_p(cmod)) ||
    (xa_be_a64_fr_tot_below(fr) > int64_t{4095}) ||
    (xa_be_a64_fr_n_tot(fr) > int64_t{24})) {
    return ir;
  } else {
    const auto sp = xa_be_a64_sw_split_pro(
      ir,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0}
    );
    if (al_is_null(sp) || (!(al_nth(int64_t{3}, sp) == int64_t{0}))) {
      return ir;
    } else {
      const auto pre_pro = al_nth(int64_t{0}, sp);
      const auto pro = al_nth(int64_t{1}, sp);
      const auto rest = al_nth(int64_t{2}, sp);
      const auto part = xa_be_a64_ccsw_partition(rest, nullptr, int64_t{0}, nullptr, nullptr);
      const auto ue1617 = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{0}, part))) {
          return al_or(
            xa_be_a64_peep_reg_ue_p(rest, int64_t{16}, true),
            [&]() -> AlVal {
              return xa_be_a64_peep_reg_ue_p(rest, int64_t{17}, true);
            }
          );
        } else {
          return true;
        }
      }();
      if (al_truthy(ue1617) || (!(al_truthy(al_nth(int64_t{0}, part))))) {
        return ir;
      } else {
        const auto items = al_nth(int64_t{1}, part);
        const auto any_fp = al_nth(int64_t{3}, part);
        const auto all_mask = xa_be_a64_ccsw_items_mask(items, call_use_m, int64_t{0});
        const auto cs_used = xa_be_a64_ccsw_cs_list(all_mask, int64_t{19}, nullptr);
        if (al_truthy(any_fp) && (!al_is_null(cs_used))) {
          return ir;
        } else if (al_is_null(cs_used)) {
          return xa_append_fast(
            pre_pro,
            xa_be_a64_ccsw_emit_items(
              items,
              fr,
              pro,
              any_fp,
              nullptr,
              nullptr,
              AlMap{},
              AlMap{},
              nullptr
            )
          );
        } else {
          const auto counted_p = xa_be_a64_fr_counted_p(fr);
          const auto cs_gc = al_if(al_truthy(counted_p), [&]() { return xa_be_a64_ccsw_cs_list((all_mask & int64_t{7864320}), int64_t{19}, nullptr); }, [&]() { return nullptr; });
          const auto cs_raw = al_if(al_truthy(counted_p), [&]() { return xa_be_a64_ccsw_cs_list((all_mask & int64_t{58720256}), int64_t{23}, nullptr); }, [&]() { return cs_used; });
          const auto ec_pr = xa_be_a64_ccsw_entry_copies(items, nullptr);
          const auto rest_mask = xa_be_a64_ccsw_items_mask(
            al_tail(ec_pr),
            call_use_m,
            (al_is_pair(clo_self_vids) ? int64_t{512} : int64_t{0})
          );
          const auto remap_m = al_if((al_truthy(counted_p) && (xa_list_len(cs_gc) > xa_be_a64_fr_n_tot(fr))), [&]() { return nullptr; }, [&]() { return xa_be_a64_ccsw_assign(cs_used, al_head(ec_pr), rest_mask, int64_t{0}, AlMap{}); });
          if (al_is_null(remap_m)) {
            return ir;
          } else {
            const auto raw_offs = xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr));
            const auto sb = xa_be_a64_rcs_build_saved(raw_offs, nullptr, AlMap{}, int64_t{0});
            const auto cs_off_m = al_nth(int64_t{1}, sb);
            const auto cs_mask = (all_mask & int64_t{66584576});
            const auto cold_lbl_m = xa_be_a64_ccsw_cold_lbl_set(items, AlMap{});
            const auto cold_live_m = xa_be_a64_ccsw_solve_cold_lives(
              rest,
              cs_mask,
              cs_off_m,
              cold_lbl_m,
              call_use_m,
              raw_mv_p
            );
            if (al_is_null(cold_live_m)) {
              return ir;
            } else {
              return xa_append_fast(
                pre_pro,
                xa_be_a64_ccsw_emit_items(
                  items,
                  fr,
                  pro,
                  nullptr,
                  cs_gc,
                  cs_raw,
                  remap_m,
                  cold_live_m,
                  nullptr
                )
              );
            }
          }
        }
      }
    }
  }
}

/// Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`).
[[nodiscard]] AlVal xa_be_a64_cold_call_sw(auto ir, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_use_m, auto cmod) {
  return xa_be_a64_cold_call_sw_ex(
    ir,
    fr,
    clo_self_vids,
    has_fp_get_p,
    call_use_m,
    nullptr,
    cmod
  );
}

/// Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
/// framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
/// `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
[[nodiscard]] AlVal xa_be_a64_shrink_wrap(auto ir, auto fr, [[maybe_unused]] auto noguard_p, auto has_fp_get_p, auto cmod) {
  if (al_is_null(ir) ||
    al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (!al_is_null(xa_be_a64_fr_prof_fid(fr))) ||
    (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) ||
    al_truthy(has_fp_get_p) ||
    al_truthy(xa_cmod_sandbox_p(cmod))) {
    return al_cons(ir, cmod);
  } else {
    const auto sp = xa_be_a64_sw_split_pro(
      ir,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0}
    );
    if (al_is_null(sp)) {
      return al_cons(ir, cmod);
    } else {
      const auto pre_pro = al_nth(int64_t{0}, sp);
      const auto pro = al_nth(int64_t{1}, sp);
      const auto rest = al_nth(int64_t{2}, sp);
      const auto spill_m = al_nth(int64_t{3}, sp);
      const auto forbid_wm = (int64_t{536608768} | spill_m);
      const auto pro_len = xa_list_len(pro);
      const auto allow_split = (pro_len <= int64_t{16});
      const auto may_ploop = al_and(
        (spill_m == int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            allow_split,
            [&]() -> AlVal {
              return al_and(
                al_is_pair(rest),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_head(al_head(rest)), al_sym("lbl")),
                    [&]() -> AlVal {
                      return xa_be_a64_peep_local_lbl_p(al_head(al_tail(al_head(rest))));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto ploop_sc = [&]() -> AlVal {
        if (al_truthy(may_ploop)) {
          const auto hdr = al_head(al_tail(al_head(rest)));
          return xa_be_a64_sw_scan_pure_loop(
            al_tail(rest),
            hdr,
            int64_t{0},
            al_put(AlMap{}, hdr, true),
            nullptr,
            al_list(al_head(rest))
          );
        } else {
          return nullptr;
        }
      }();
      const auto cand_m = [&]() -> AlVal {
        if (!al_is_null(ploop_sc)) {
          return nullptr;
        } else {
          return xa_be_a64_sw_prefix_cands(
            rest,
            AlMap{},
            AlMap{},
            forbid_wm,
            nullptr,
            nullptr,
            nullptr,
            nullptr
          );
        }
      }();
      if (al_is_null(ploop_sc) && al_is_null(cand_m)) {
        return al_cons(ir, cmod);
      } else {
        const auto epi_lbl_m = xa_be_a64_sw_collect_epi_lbls(rest, AlMap{});
        const auto all_exit_m = xa_be_a64_sw_collect_all_exits(rest, epi_lbl_m, AlMap{});
        const auto ex2_m = al_if(al_truthy(allow_split), [&]() { return xa_be_a64_sw_collect_exit2s(rest, all_exit_m, epi_lbl_m, all_exit_m); }, [&]() { return all_exit_m; });
        const auto ue1617 = xa_be_a64_peep_regs1617_ue_loop(rest, nullptr, nullptr, int64_t{0});
        const auto x16_ok = ((ue1617 & int64_t{1}) == int64_t{0});
        const auto x17_ok = ((ue1617 & int64_t{2}) == int64_t{0});
        const auto ploop = al_if((!al_is_null(ploop_sc)), [&]() { return xa_be_a64_sw_try_pure_loop(pre_pro, pro, rest, ex2_m, x16_ok, x17_ok, cmod); }, [&]() { return nullptr; });
        if (!al_is_null(ploop)) {
          return ploop;
        } else {
          const auto cand_m1 = [&]() -> AlVal {
            if (al_is_null(cand_m)) {
              return xa_be_a64_sw_prefix_cands(
                rest,
                AlMap{},
                AlMap{},
                forbid_wm,
                nullptr,
                nullptr,
                nullptr,
                nullptr
              );
            } else {
              return cand_m;
            }
          }();
          if (al_is_null(cand_m1)) {
            return al_cons(ir, cmod);
          } else {
            const auto es = xa_be_a64_sw_scan_exits(
              rest,
              rest,
              cand_m1,
              epi_lbl_m,
              ex2_m,
              allow_split,
              x16_ok,
              x17_ok,
              nullptr,
              AlMap{},
              AlMap{},
              AlMap{}
            );
            const auto clean_m = al_nth(int64_t{0}, es);
            const auto ref_m = al_nth(int64_t{1}, es);
            const auto fall_m = al_nth(int64_t{2}, es);
            if (al_len(clean_m) == int64_t{0}) {
              return al_cons(ir, cmod);
            } else {
              const auto st = std::vector<AlVal>{rest, clean_m, allow_split, x16_ok, x17_ok, pro_len};
              const auto cut = xa_be_a64_sw_scan_prefix_r6(
                rest,
                st,
                AlMap{},
                AlMap{},
                nullptr,
                forbid_wm,
                int64_t{0},
                int64_t{0},
                nullptr,
                int64_t{0},
                nullptr,
                nullptr,
                nullptr,
                nullptr,
                nullptr
              );
              if (al_is_null(cut)) {
                return al_cons(ir, cmod);
              } else {
                const auto restores = al_nth(int64_t{1}, cut);
                const auto rem0 = al_nth(int64_t{2}, cut);
                const auto join_lbl = al_nth(int64_t{3}, cut);
                const auto join_orig = al_nth(int64_t{4}, cut);
                const auto rem_lbl = al_if((al_is_pair(rem0) && al_eq(al_head(al_head(rem0)), al_sym("lbl"))), [&]() { return al_nth(int64_t{1}, al_head(rem0)); }, [&]() { return nullptr; });
                const auto flp = al_if((!al_is_null(rem_lbl)), [&]() { return xa_cmod_label(".Lswf_", cmod); }, [&]() { return al_cons(nullptr, cmod); });
                const auto fall_lbl = al_head(flp);
                const auto cmod0 = al_tail(flp);
                const auto rw = xa_be_a64_sw_rewrite_pfx(
                  al_reverse(al_nth(int64_t{0}, cut)),
                  pro,
                  rem_lbl,
                  fall_lbl,
                  restores,
                  rest,
                  AlMap{},
                  AlMap{},
                  cmod0,
                  nullptr,
                  nullptr
                );
                const auto pfx_rw = al_nth(int64_t{0}, rw);
                const auto stubs = al_nth(int64_t{1}, rw);
                const auto href_m = al_nth(int64_t{2}, rw);
                const auto cmod1 = al_nth(int64_t{3}, rw);
                const auto pro_with_fl = al_if(al_is_null(fall_lbl), [&]() { return pro; }, [&]() { return al_cons(al_list(al_sym("lbl"), fall_lbl), pro); });
                const auto restores1 = xa_be_a64_sw_prune_restores(restores, rem0, nullptr);
                if (!al_is_null(join_lbl)) {
                  const auto lp = xa_cmod_label(".Lswb_", cmod1);
                  const auto blbl = al_head(lp);
                  const auto cmod2 = al_tail(lp);
                  const auto tail0 = al_if(al_is_null(stubs), [&]() { return rem0; }, [&]() { return xa_append_fast(rem0, stubs); });
                  const auto after_pro = xa_append_fast(
                    restores1,
                    al_cons(al_list(al_sym("b"), blbl), xa_append_fast(join_orig, al_cons(al_list(al_sym("lbl"), blbl), tail0)))
                  );
                  const auto ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, after_pro)));
                  return al_cons(ir1, cmod2);
                } else {
                  const auto dead_m = xa_be_a64_sw_dead_lbls(al_map_keys(href_m), href_m, ref_m, fall_m, clean_m, AlMap{});
                  const auto rem1 = al_if((al_len(dead_m) > int64_t{0}), [&]() { return xa_be_a64_sw_drop_dead_exits(rem0, dead_m, nullptr, nullptr); }, [&]() { return rem0; });
                  const auto tail = al_if(al_is_null(stubs), [&]() { return rem1; }, [&]() { return xa_append_fast(rem1, stubs); });
                  const auto body1 = al_if(al_is_null(restores1), [&]() { return tail; }, [&]() { return xa_append_fast(restores1, tail); });
                  const auto ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, body1)));
                  return al_cons(ir1, cmod1);
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block.
[[nodiscard]] AlVal xa_be_a64_jtbl_reg_bref(auto bref0, auto air_fn, auto ctx0, auto jmap, auto cmod) {
  const auto bjoin_m = al_at_c<9>(ctx0);
  const auto bref = al_if(al_is_null(bjoin_m), [&]() { return bref0; }, [&]() { return xa_be_a64_resolve_bref(bref0, bjoin_m, int64_t{6}); });
  const auto dst_bid = al_get(al_at_c<7>(ctx0), xa_air_v_op_arg1(bref));
  if (al_is_null(dst_bid) ||
    al_has(jmap, dst_bid) ||
    al_truthy(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref))) ||
    al_is_pair(xa_be_a64_bref_edge_movs(bref, air_fn, ctx0))) {
    return al_cons(jmap, cmod);
  } else {
    const auto lp = xa_cmod_next_id(cmod);
    const auto cm1 = al_tail(lp);
    const auto lbl = xa_obj_sym("xjtb_", al_head(lp), cm1);
    return al_cons(al_put(jmap, dst_bid, lbl), cm1);
  }
}

/// Register direct jump-table block labels for all arms of one dense switch.
[[nodiscard]] AlVal xa_be_a64_jtbl_reg_arms(auto arms, auto air_fn, auto ctx0, auto jmap, auto cmod) {
  if (al_is_null(arms)) {
    return al_cons(jmap, cmod);
  } else {
    const auto r = xa_be_a64_jtbl_reg_bref(xa_air_v_op_arg2(al_head(arms)), air_fn, ctx0, jmap, cmod);
    return xa_be_a64_jtbl_reg_arms(al_tail(arms), air_fn, ctx0, al_head(r), al_tail(r));
  }
}

/// Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks.
[[nodiscard]] AlVal xa_be_a64_collect_jtbl_blks(auto blks, auto i, auto n, auto air_fn, auto ctx0, auto jmap, auto cmod) {
  if (i >= n) {
    return al_cons(jmap, cmod);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) && al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "switch")) {
      const auto jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), xa_air_fn_valtbl(air_fn));
      if (al_is_null(jinfo)) {
        return xa_be_a64_collect_jtbl_blks(blks, al_fx_add(i, int64_t{1}), n, air_fn, ctx0, jmap, cmod);
      } else {
        const auto r1 = xa_be_a64_jtbl_reg_bref(al_nth(int64_t{5}, jinfo), air_fn, ctx0, jmap, cmod);
        const auto r2 = xa_be_a64_jtbl_reg_arms(
          al_nth(int64_t{4}, jinfo),
          air_fn,
          ctx0,
          al_head(r1),
          al_tail(r1)
        );
        return xa_be_a64_collect_jtbl_blks(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          air_fn,
          ctx0,
          al_head(r2),
          al_tail(r2)
        );
      }
    } else {
      return xa_be_a64_collect_jtbl_blks(blks, al_fx_add(i, int64_t{1}), n, air_fn, ctx0, jmap, cmod);
    }
  }
}

/// Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
/// without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
[[nodiscard]] AlVal xa_be_a64_find_shared_epi(auto ord, auto blks, auto rets, auto valtbl, auto hot_bid, auto first_cold, auto cold_m) {
  if (al_is_null(ord)) {
    const auto host = al_if((!al_is_null(hot_bid)), [&]() { return hot_bid; }, [&]() { return first_cold; });
    const auto nc = al_len(cold_m);
    if ((!al_is_null(host)) &&
      (((!al_is_null(hot_bid)) && (nc >= int64_t{1})) || (nc >= int64_t{2}))) {
      return al_cons(host, cold_m);
    } else {
      return nullptr;
    }
  } else {
    const auto bid = al_head(ord);
    const auto blk = xa_air_v_blk_at(blks, bid);
    const auto tm = xa_air_blk_term(blk);
    if ((!al_is_null(tm)) && al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "ret")) {
      const auto part = xa_be_a64_partition_ret_args(xa_air_term_args(tm), rets, valtbl, nullptr, nullptr);
      if (al_is_null(al_tail(part)) && (xa_list_len(al_head(part)) <= int64_t{1})) {
        const auto cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold");
        if (al_truthy(cold_p)) {
          return xa_be_a64_find_shared_epi(
            al_tail(ord),
            blks,
            rets,
            valtbl,
            hot_bid,
            al_if(al_is_null(first_cold), [&]() { return bid; }, [&]() { return first_cold; }),
            al_put(cold_m, bid, true)
          );
        } else {
          return xa_be_a64_find_shared_epi(
            al_tail(ord),
            blks,
            rets,
            valtbl,
            al_if(al_is_null(hot_bid), [&]() { return bid; }, [&]() { return hot_bid; }),
            first_cold,
            cold_m
          );
        }
      } else {
        return xa_be_a64_find_shared_epi(al_tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m);
      }
    } else {
      return xa_be_a64_find_shared_epi(al_tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m);
    }
  }
}

/// Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs.
[[nodiscard]] AlVal xa_be_a64_emit_fn_body_ex(auto air_l_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto fn_lbl_map, auto data_map, auto blk_lbl_map, auto bmap, auto use_cnt_m, auto bjoin_m, auto emit_ord, auto has_sw_p, auto cmod1, auto ev_p) {
  const auto fname = xa_air_fn_name(air_l_fn);
  const auto fn_lbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
  const auto fattrs = xa_air_fn_attrs(air_l_fn);
  const auto noguard_p = xa_air_v_has_attr_p(fattrs, "noguard");
  const auto entry_aliases = xa_be_a64_fn_entry_aliases(fattrs, nullptr);
  const auto splan_m = xa_be_a64_save_plan_map(xa_air_ra_res_save_plan(ra_res), AlMap{});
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
    splan_m,
  };
  const auto blks = xa_air_fn_blocks(air_l_fn);
  const auto jres = [&]() -> AlVal {
    if (al_truthy(has_sw_p)) {
      return xa_be_a64_collect_jtbl_blks(
        blks,
        int64_t{0},
        xa_air_v_nblks(blks),
        air_l_fn,
        ctx0,
        AlMap{},
        cmod1
      );
    } else {
      return al_cons(nullptr, cmod1);
    }
  }();
  const auto cmod2 = al_tail(jres);
  const auto epi_hit = [&]() -> AlVal {
    if ((!al_truthy(xa_be_a64_fr_frameless_p(fr))) && al_is_null(xa_be_a64_fr_prof_fid(fr))) {
      return xa_be_a64_find_shared_epi(
        emit_ord,
        blks,
        xa_air_fn_rets(air_l_fn),
        xa_air_fn_valtbl(air_l_fn),
        nullptr,
        nullptr,
        AlMap{}
      );
    } else {
      return nullptr;
    }
  }();
  const auto epi_r = al_if(al_is_null(epi_hit), [&]() { return al_cons(nullptr, cmod2); }, [&]() { return xa_cmod_label(".Lepi_", cmod2); });
  const auto epi_info = al_if(al_is_null(epi_hit), [&]() { return nullptr; }, [&]() { return al_list(al_head(epi_hit), al_head(epi_r), al_tail(epi_hit)); });
  const auto no_tc_p = xa_be_a64_fn_no_tc_p(air_l_fn);
  const auto ctx = std::vector<AlVal>{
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
    splan_m,
    al_head(jres),
    epi_info,
    cmod1,
    no_tc_p,
    ev_p,
  };
  const auto st0 = al_list(nullptr, nullptr, xa_dws_x64_reset(al_tail(epi_r)));
  const auto st1 = xa_be_a64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0);
  const auto st2 = xa_be_a64_emit_entry_params_dm(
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
  const auto st3 = xa_be_a64_lower_blks_loop(emit_ord, air_l_fn, ctx, st2);
  const auto cold = al_reverse(al_nth(int64_t{1}, st3));
  const auto ir_list = xa_rev_prepend(
    al_nth(int64_t{0}, st3),
    al_if(al_truthy(ev_p), [&]() { return al_cons(al_list(al_sym("air-mark"), al_sym("cold")), cold); }, [&]() { return cold; })
  );
  return al_cons(ir_list, xa_dws_a64_save_map(al_nth(int64_t{2}, st3), xa_dws_x64_map(st3)));
}

/// Emit one function's lowered AArch64 IR using default switch and bool-join settings.
[[nodiscard]] AlVal xa_be_a64_emit_fn_body(auto air_l_fn, auto ra_res, auto loc_map, auto vmap, auto fr, auto target, auto clo_self_vids, auto fn_lbl_map, auto data_map, auto blk_lbl_map, auto bmap, auto use_cnt_m, auto emit_ord, auto cmod1) {
  return xa_be_a64_emit_fn_body_ex(
    air_l_fn,
    ra_res,
    loc_map,
    vmap,
    fr,
    target,
    clo_self_vids,
    fn_lbl_map,
    data_map,
    blk_lbl_map,
    bmap,
    use_cnt_m,
    nullptr,
    emit_ord,
    true,
    cmod1,
    nullptr
  );
}

/// Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
[[nodiscard]] AlVal xa_be_a64_sv_scan_blks(auto blks, auto i, auto n, auto fn_lbl_map, auto deps) {
  if (i >= n) {
    return al_cons(true, deps);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_be_a64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
    } else {
      const auto top = xa_be_a64_op_str(xa_air_term_op(tm));
      const auto targs = xa_air_term_args(tm);
      if (al_equal(top, "ret")) {
        if (xa_list_len(targs) > int64_t{1}) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
        }
      } else if (al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) {
        const auto flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
        return xa_be_a64_sv_scan_blks(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          fn_lbl_map,
          al_cons(flbl, deps)
        );
      } else if (al_equal(top, "tailcall.rt")) {
        const auto rnm = xa_air_v_callee_name(targs);
        if (al_truthy(xa_be_a64_peep_rt_sv_p(rnm))) {
          return xa_be_a64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(top, "tailcall.clo") || al_equal(top, "h.catch-ret")) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_be_a64_sv_scan_blks(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, deps);
      }
    }
  }
}

/// True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions).
// local
[[nodiscard]] AlVal xa_be_a64_sv_has_exit_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return xa_be_a64_op_str(xa_air_term_op(tm)); });
    if (al_equal(top, "ret") ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt")) {
      return true;
    } else {
      return xa_be_a64_sv_has_exit_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
/// `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
[[nodiscard]] AlVal xa_be_a64_sv_init_loop(auto funcs, auto fn_lbl_map, auto sv_m, auto deps) {
  if (al_is_null(funcs)) {
    return al_cons(sv_m, deps);
  } else {
    const auto fn = al_head(funcs);
    const auto blks = xa_air_fn_blocks(fn);
    const auto nb = xa_air_v_nblks(blks);
    const auto attrs = xa_air_fn_attrs(fn);
    const auto flbl = xa_be_a64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map);
    const auto sr = [&]() -> AlVal {
      if (al_truthy(xa_air_fn_no_sv_clear_p(fn)) ||
        (xa_list_len(xa_air_fn_rets(fn)) > int64_t{1}) ||
        al_truthy(xa_air_v_has_attr_p(attrs, "var-results")) ||
        al_truthy(xa_air_v_has_attr_p(attrs, "noreturn")) ||
        (!(al_truthy(xa_be_a64_sv_has_exit_p(blks, int64_t{0}, nb))))) {
        return al_cons(nullptr, nullptr);
      } else {
        return xa_be_a64_sv_scan_blks(blks, int64_t{0}, nb, fn_lbl_map, nullptr);
      }
    }();
    if (al_truthy(al_head(sr))) {
      return xa_be_a64_sv_init_loop(
        al_tail(funcs),
        fn_lbl_map,
        al_put(sv_m, flbl, true),
        al_if(al_is_null(al_tail(sr)), [&]() { return deps; }, [&]() { return al_cons(al_cons(flbl, al_tail(sr)), deps); })
      );
    } else {
      return xa_be_a64_sv_init_loop(al_tail(funcs), fn_lbl_map, sv_m, deps);
    }
  }
}

/// Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
[[nodiscard]] AlVal xa_be_a64_sv_deps_ok_p(auto ds, auto sv_m) {
  if (al_is_null(ds)) {
    return true;
  } else if (!(al_has(sv_m, al_head(ds)))) {
    return nullptr;
  } else {
    return xa_be_a64_sv_deps_ok_p(al_tail(ds), sv_m);
  }
}

/// One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
[[nodiscard]] AlVal xa_be_a64_sv_prune_pass(auto deps, auto sv_m, auto keep, auto chg) {
  if (al_is_null(deps)) {
    return al_list(sv_m, keep, chg);
  } else {
    const auto ent = al_head(deps);
    const auto flbl = al_head(ent);
    if (!(al_has(sv_m, flbl))) {
      return xa_be_a64_sv_prune_pass(al_tail(deps), sv_m, keep, chg);
    } else if (al_truthy(xa_be_a64_sv_deps_ok_p(al_tail(ent), sv_m))) {
      return xa_be_a64_sv_prune_pass(al_tail(deps), sv_m, al_cons(ent, keep), chg);
    } else {
      return xa_be_a64_sv_prune_pass(al_tail(deps), al_del(sv_m, flbl), keep, true);
    }
  }
}

/// Iterate single-value tailcall pruning to a fixed point.
[[nodiscard]] AlVal xa_be_a64_sv_fixpoint(auto deps, auto sv_m) {
  const auto pr = xa_be_a64_sv_prune_pass(deps, sv_m, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{2}, pr))) {
    return xa_be_a64_sv_fixpoint(al_nth(int64_t{1}, pr), al_nth(int64_t{0}, pr));
  } else {
    return al_nth(int64_t{0}, pr);
  }
}

/// Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`.
[[nodiscard]] AlVal xa_be_a64_compute_sv_lbls(auto funcs, auto fn_lbl_map) {
  const auto ir = xa_be_a64_sv_init_loop(funcs, fn_lbl_map, AlMap{}, nullptr);
  if (al_is_null(al_tail(ir))) {
    return al_head(ir);
  } else {
    return xa_be_a64_sv_fixpoint(al_tail(ir), al_head(ir));
  }
}

/// Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload.
// local
[[nodiscard]] AlVal xa_be_a64_peep_has_final_reload_p(auto xs, auto safe_slot_min, auto prev) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("b")) &&
      al_is_pair(al_tail(xs)) &&
      al_eq(al_head(al_head(al_tail(xs))), al_sym("lbl")) &&
      al_equal(al_head(al_tail(ins)), al_head(al_tail(al_head(al_tail(xs)))))) {
      return true;
    } else if ((safe_slot_min < int64_t{-8}) &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_head(al_tail(ins)) < int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
      (al_nth(int64_t{3}, ins) >= safe_slot_min) &&
      (!al_is_null(prev)) &&
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_head(prev);
        if (al_equal(xar_case_k, al_sym("stur-x"))) {
          return al_equal(al_tail(prev), al_tail(ins));
        } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
          return al_and(
            al_equal(al_nth(int64_t{3}, prev), int64_t{29}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto off = al_fx_mul(al_nth(int64_t{4}, prev), int64_t{8});
                const auto rt = al_head(al_tail(ins));
                return ((al_equal(al_nth(int64_t{3}, ins), off) && al_equal(al_head(al_tail(prev)), rt)) ||
                  (al_equal(al_nth(int64_t{3}, ins), al_fx_add(off, int64_t{8})) &&
                    al_equal(al_nth(int64_t{2}, prev), rt)));
              }();
            }
          );
        } else {
          return nullptr;
        }
      }())) {
      return true;
    } else {
      return xa_be_a64_peep_has_final_reload_p(al_tail(xs), safe_slot_min, ins);
    }
  }
}

/// Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists.
// local
[[nodiscard]] AlVal xa_be_a64_scm_scan(auto xs, auto prev_term, auto ref_m, auto nf_m, auto has_cand) {
  if (al_is_null(xs)) {
    return al_list(ref_m, nf_m, has_cand);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      const auto nf1 = al_if((al_truthy(prev_term) && al_truthy(xa_be_a64_peep_local_lbl_p(l))), [&]() { return al_put(nf_m, l, true); }, [&]() { return nf_m; });
      return xa_be_a64_scm_scan(al_tail(xs), nullptr, ref_m, nf1, has_cand);
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_scm_scan(
        al_tail(xs),
        true,
        xa_be_a64_peep_bump_ref(ref_m, al_head(al_tail(ins))),
        nf_m,
        has_cand
      );
    } else if (al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk"))) {
      return xa_be_a64_scm_scan(al_tail(xs), true, ref_m, nf_m, has_cand);
    } else if (al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
      return xa_be_a64_scm_scan(
        al_tail(xs),
        nullptr,
        xa_be_a64_peep_bump_ref(ref_m, al_head(al_tail(ins))),
        nf_m,
        has_cand
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      return xa_be_a64_scm_scan(
        al_tail(xs),
        nullptr,
        xa_be_a64_peep_bump_ref(ref_m, al_nth(int64_t{2}, ins)),
        nf_m,
        has_cand
      );
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
      return xa_be_a64_scm_scan(
        al_tail(xs),
        nullptr,
        xa_be_a64_peep_bump_ref(ref_m, al_nth(int64_t{3}, ins)),
        nf_m,
        has_cand
      );
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      const auto d = al_head(al_tail(ins));
      const auto s = al_nth(int64_t{2}, ins);
      const auto ok = al_or(
        has_cand,
        [&]() -> AlVal {
          return ((d >= int64_t{0}) &&
            (d <= int64_t{28}) &&
            (s >= int64_t{0}) &&
            (s <= int64_t{28}) &&
            (!(d == s)) &&
            (!(d == int64_t{16})) &&
            (!(d == int64_t{17})) &&
            (!(s == int64_t{16})) &&
            (!(s == int64_t{17})));
        }
      );
      return xa_be_a64_scm_scan(al_tail(xs), nullptr, ref_m, nf_m, ok);
    } else {
      return xa_be_a64_scm_scan(al_tail(xs), nullptr, ref_m, nf_m, has_cand);
    }
  }
}

/// Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops.
// local
[[nodiscard]] AlVal xa_be_a64_scm_dead_ft_p(auto xs, auto dbit, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
      return nullptr;
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
      const auto use = (ud & int64_t{536870911});
      const auto def = al_shr(ud, int64_t{29});
      if (!((use & dbit) == int64_t{0})) {
        return nullptr;
      } else if (!((def & dbit) == int64_t{0})) {
        return true;
      } else {
        return xa_be_a64_scm_dead_ft_p(al_tail(xs), dbit, al_fx_sub(fuel, int64_t{1}));
      }
    }
  }
}

/// Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
/// where `d` is killed on the fallthrough path; returns the target label or nil.
// local
[[nodiscard]] AlVal xa_be_a64_scm_match(auto xs, auto d, auto dbit, auto sbit, auto ref_m, auto nf_m, auto ins_m, auto fuel) {
  if (al_is_null(xs) || (fuel < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
      return nullptr;
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto is_tb = (al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbz-far")) ||
        al_eq(op, al_sym("tbnz")) ||
        al_eq(op, al_sym("tbnz-far")));
      const auto is_bc = (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("bcond-far")));
      const auto tgt = al_if(al_truthy(is_tb), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
      if ((al_truthy(is_bc) || (!(al_head(al_tail(ins)) == d))) &&
        al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) &&
        al_equal(al_get(ref_m, tgt), int64_t{1}) &&
        al_has(nf_m, tgt) &&
        (!(al_has(ins_m, tgt))) &&
        al_truthy(xa_be_a64_scm_dead_ft_p(al_tail(xs), dbit, int64_t{5}))) {
        return tgt;
      } else {
        return nullptr;
      }
    } else {
      if (fuel == int64_t{0}) {
        return nullptr;
      } else {
        const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
        const auto use = (ud & int64_t{536870911});
        const auto def = al_shr(ud, int64_t{29});
        if ((((use | def) & dbit) == int64_t{0}) && ((def & sbit) == int64_t{0})) {
          return xa_be_a64_scm_match(
            al_tail(xs),
            d,
            dbit,
            sbit,
            ref_m,
            nf_m,
            ins_m,
            al_fx_sub(fuel, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets.
// local
[[nodiscard]] AlVal xa_be_a64_scm_collect(auto xs, auto idx, auto ref_m, auto nf_m, auto drop_m, auto ins_m) {
  if (al_is_null(xs)) {
    return al_cons(drop_m, ins_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("mov-rr"))) {
      const auto d = al_head(al_tail(ins));
      const auto s = al_nth(int64_t{2}, ins);
      if ((d >= int64_t{0}) &&
        (d <= int64_t{28}) &&
        (s >= int64_t{0}) &&
        (s <= int64_t{28}) &&
        (!(d == s)) &&
        (!(d == int64_t{16})) &&
        (!(d == int64_t{17})) &&
        (!(s == int64_t{16})) &&
        (!(s == int64_t{17}))) {
        const auto tgt = xa_be_a64_scm_match(
          al_tail(xs),
          d,
          xa_be_a64_peep_gbit(d),
          xa_be_a64_peep_gbit(s),
          ref_m,
          nf_m,
          ins_m,
          int64_t{4}
        );
        if (al_is_null(tgt)) {
          return xa_be_a64_scm_collect(
            al_tail(xs),
            al_fx_add(idx, int64_t{1}),
            ref_m,
            nf_m,
            drop_m,
            ins_m
          );
        } else {
          return xa_be_a64_scm_collect(
            al_tail(xs),
            al_fx_add(idx, int64_t{1}),
            ref_m,
            nf_m,
            al_put(drop_m, idx, true),
            al_put(ins_m, tgt, ins)
          );
        }
      } else {
        return xa_be_a64_scm_collect(
          al_tail(xs),
          al_fx_add(idx, int64_t{1}),
          ref_m,
          nf_m,
          drop_m,
          ins_m
        );
      }
    } else {
      return xa_be_a64_scm_collect(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        ref_m,
        nf_m,
        drop_m,
        ins_m
      );
    }
  }
}

/// Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels.
// local
[[nodiscard]] AlVal xa_be_a64_scm_apply(auto xs, auto idx, auto drop_m, auto ins_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if (al_has(drop_m, idx)) {
      return xa_be_a64_scm_apply(al_tail(xs), al_fx_add(idx, int64_t{1}), drop_m, ins_m, acc);
    } else if (al_eq(al_head(ins), al_sym("lbl")) && al_has(ins_m, al_head(al_tail(ins)))) {
      return xa_be_a64_scm_apply(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        drop_m,
        ins_m,
        al_cons(al_get(ins_m, al_head(al_tail(ins))), al_cons(ins, acc))
      );
    } else {
      return xa_be_a64_scm_apply(
        al_tail(xs),
        al_fx_add(idx, int64_t{1}),
        drop_m,
        ins_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
/// whose fallthrough kills `d`.
// local
[[nodiscard]] AlVal xa_be_a64_scm_quick_hit_p(auto xs, auto d, auto dbit, auto sbit, auto fuel) {
  if (al_is_null(xs) || (fuel < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("svc")) || al_equal(xar_case_k, al_sym("brk"))) {
      return nullptr;
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto is_tb = (al_eq(op, al_sym("tbz")) ||
        al_eq(op, al_sym("tbz-far")) ||
        al_eq(op, al_sym("tbnz")) ||
        al_eq(op, al_sym("tbnz-far")));
      const auto is_bc = (al_eq(op, al_sym("bcond")) || al_eq(op, al_sym("bcond-far")));
      const auto tgt = al_if(al_truthy(is_tb), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
      return al_and(
        al_or(is_bc, [&]() -> AlVal { return (!(al_head(al_tail(ins)) == d)); }),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_peep_local_lbl_p(tgt),
            [&]() -> AlVal {
              return xa_be_a64_scm_dead_ft_p(al_tail(xs), dbit, int64_t{5});
            }
          );
        }
      );
    } else {
      if (fuel == int64_t{0}) {
        return nullptr;
      } else {
        const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{0}, int64_t{0}, nullptr);
        const auto use = (ud & int64_t{536870911});
        const auto def = al_shr(ud, int64_t{29});
        if ((((use | def) & dbit) == int64_t{0}) && ((def & sbit) == int64_t{0})) {
          return xa_be_a64_scm_quick_hit_p(al_tail(xs), d, dbit, sbit, al_fx_sub(fuel, int64_t{1}));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps.
// local
[[nodiscard]] AlVal xa_be_a64_scm_quick_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("mov-rr")) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_head(al_tail(ins));
        const auto s = al_nth(int64_t{2}, ins);
        return al_and(
          (d >= int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (d <= int64_t{28}),
              [&]() -> AlVal {
                return al_and(
                  (s >= int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      (s <= int64_t{28}),
                      [&]() -> AlVal {
                        return al_and(
                          (!(d == s)),
                          [&]() -> AlVal {
                            return al_and(
                              (!(d == int64_t{16})),
                              [&]() -> AlVal {
                                return al_and(
                                  (!(d == int64_t{17})),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(s == int64_t{16})),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(s == int64_t{17})),
                                          [&]() -> AlVal {
                                            return xa_be_a64_scm_quick_hit_p(
                                              al_tail(xs),
                                              d,
                                              xa_be_a64_peep_gbit(d),
                                              xa_be_a64_peep_gbit(s),
                                              int64_t{4}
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
      return true;
    } else {
      return xa_be_a64_scm_quick_p(al_tail(xs));
    }
  }
}

/// Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
/// non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
[[nodiscard]] AlVal xa_be_a64_peep_sink_cold_mov(auto ir) {
  if (al_is_null(ir) || (!al_truthy(xa_be_a64_scm_quick_p(ir)))) {
    return ir;
  } else {
    const auto sc = xa_be_a64_scm_scan(ir, nullptr, AlMap{}, AlMap{}, nullptr);
    const auto ref_m = al_nth(int64_t{0}, sc);
    const auto nf_m = al_nth(int64_t{1}, sc);
    const auto has_cand = al_nth(int64_t{2}, sc);
    if ((!al_truthy(has_cand)) || (al_len(nf_m) == int64_t{0})) {
      return ir;
    } else {
      const auto cm = xa_be_a64_scm_collect(ir, int64_t{0}, ref_m, nf_m, AlMap{}, AlMap{});
      if (al_len(al_head(cm)) == int64_t{0}) {
        return ir;
      } else {
        return xa_be_a64_scm_apply(ir, int64_t{0}, al_head(cm), al_tail(cm), nullptr);
      }
    }
  }
}

/// Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer.
// local
[[nodiscard]] AlVal xa_be_a64_peep_drop_dead_jmps(auto xs, auto ref_m, auto dead, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      const auto l = al_head(al_tail(ins));
      if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) && (!(al_has(ref_m, l)))) {
        return xa_be_a64_peep_drop_dead_jmps(al_tail(xs), ref_m, dead, acc);
      } else {
        return xa_be_a64_peep_drop_dead_jmps(al_tail(xs), ref_m, nullptr, al_cons(ins, acc));
      }
    } else if (al_truthy(dead) && al_eq(op, al_sym("b"))) {
      return xa_be_a64_peep_drop_dead_jmps(al_tail(xs), ref_m, true, acc);
    } else if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk"))) {
      return xa_be_a64_peep_drop_dead_jmps(al_tail(xs), ref_m, true, al_cons(ins, acc));
    } else {
      return xa_be_a64_peep_drop_dead_jmps(al_tail(xs), ref_m, nullptr, al_cons(ins, acc));
    }
  }
}

/// Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_build_jmp_only(auto xs, auto jmp_m, auto has_ft) {
  if (al_is_null(xs)) {
    return al_cons(jmp_m, has_ft);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl")) && al_truthy(xa_be_a64_peep_local_lbl_p(al_head(al_tail(ins))))) {
      const auto l = al_head(al_tail(ins));
      const auto tl = xa_be_a64_peep_first_nonlbl_tail(r1);
      const auto nxt = al_if(al_is_null(tl), [&]() { return nullptr; }, [&]() { return al_head(tl); });
      if ((!al_is_null(nxt)) &&
        al_eq(al_head(nxt), al_sym("b")) &&
        al_truthy(xa_be_a64_peep_local_lbl_p(al_head(al_tail(nxt)))) &&
        (!(al_equal(al_head(al_tail(nxt)), l)))) {
        return xa_be_a64_peep_build_jmp_only(r1, al_put(jmp_m, l, al_head(al_tail(nxt))), has_ft);
      } else {
        return xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft);
      }
    } else if ((!al_truthy(has_ft)) &&
      al_eq(op, al_sym("b")) &&
      al_truthy(xa_be_a64_peep_leading_lbl_p(r1, al_head(al_tail(ins))))) {
      return xa_be_a64_peep_build_jmp_only(r1, jmp_m, true);
    } else {
      return xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft);
    }
  }
}

/// Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`.
// local
[[nodiscard]] AlVal xa_be_a64_peep_thread_jmps_late(auto ir_list, auto bp_lbls) {
  const auto r = xa_be_a64_peep_build_jmp_only(ir_list, AlMap{}, nullptr);
  const auto jm = xa_be_a64_peep_drop_keys(al_head(r), bp_lbls);
  const auto has_jm = (al_len(jm) > int64_t{0});
  if (!(al_truthy(has_jm) || al_truthy(al_tail(r)))) {
    return ir_list;
  } else {
    const auto rw = xa_be_a64_peep_rewrite_jmps_ex(
      ir_list,
      al_if(al_truthy(has_jm), [&]() { return jm; }, [&]() { return nullptr; }),
      nullptr,
      nullptr
    );
    const auto refs = al_if(al_truthy(has_jm), [&]() { return xa_be_a64_peep_count_refs(rw, AlMap{}); }, [&]() { return nullptr; });
    if (al_is_null(refs)) {
      return rw;
    } else {
      return xa_be_a64_peep_drop_dead_jmps(rw, refs, nullptr, nullptr);
    }
  }
}

/// Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
/// Keep the store (including GC roots), and never cross a label, call, or other instruction.
[[nodiscard]] AlVal xa_be_a64_peep_final_reloads(auto xs, auto safe_slot_min, auto acc) {
  if (al_is_null(acc) &&
    (!(al_truthy(xa_be_a64_peep_has_final_reload_p(xs, safe_slot_min, nullptr))))) {
    return xs;
  } else {
    return xa_be_a64_peep_final_reloads_loop(xs, safe_slot_min, acc);
  }
}

/// Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists.
// local
[[nodiscard]] AlVal xa_be_a64_peep_final_reloads_loop(auto xs, auto safe_slot_min, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto previous = al_if(al_is_null(acc), [&]() { return nullptr; }, [&]() { return al_head(acc); });
    if (al_eq(al_head(ins), al_sym("b")) &&
      al_is_pair(al_tail(xs)) &&
      al_eq(al_head(al_head(al_tail(xs))), al_sym("lbl")) &&
      al_equal(al_head(al_tail(ins)), al_head(al_tail(al_head(al_tail(xs)))))) {
      return xa_be_a64_peep_final_reloads_loop(al_tail(xs), safe_slot_min, acc);
    } else if ((safe_slot_min < int64_t{-8}) &&
      al_eq(al_head(ins), al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_head(al_tail(ins)) < int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
      (al_nth(int64_t{3}, ins) >= safe_slot_min) &&
      (!al_is_null(previous)) &&
      al_truthy([&]() -> AlVal {
        const auto xar_case_k = al_head(previous);
        if (al_equal(xar_case_k, al_sym("stur-x"))) {
          return al_equal(al_tail(previous), al_tail(ins));
        } else if (al_equal(xar_case_k, al_sym("stp-off"))) {
          return al_and(
            al_equal(al_nth(int64_t{3}, previous), int64_t{29}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto off = al_fx_mul(al_nth(int64_t{4}, previous), int64_t{8});
                const auto rt = al_head(al_tail(ins));
                return ((al_equal(al_nth(int64_t{3}, ins), off) && al_equal(al_head(al_tail(previous)), rt)) ||
                  (al_equal(al_nth(int64_t{3}, ins), al_fx_add(off, int64_t{8})) &&
                    al_equal(al_nth(int64_t{2}, previous), rt)));
              }();
            }
          );
        } else {
          return nullptr;
        }
      }())) {
      return xa_be_a64_peep_final_reloads_loop(al_tail(xs), safe_slot_min, acc);
    } else {
      return xa_be_a64_peep_final_reloads_loop(al_tail(xs), safe_slot_min, al_cons(ins, acc));
    }
  }
}

/// Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`).
// local
[[nodiscard]] AlVal xa_be_a64_blk_has_vol_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
    return (al_eq(op, al_sym("l.load.vol")) ||
      al_equal(op, "l.load.vol") ||
      al_eq(op, al_sym("l.store.vol")) ||
      al_equal(op, "l.store.vol"));
  }())) {
    return true;
  } else {
    return xa_be_a64_blk_has_vol_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only.
// local
[[nodiscard]] AlVal xa_be_a64_fn_has_vol_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
    if (al_truthy(xa_be_a64_blk_has_vol_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return true;
    } else {
      return xa_be_a64_fn_has_vol_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_rbit(auto r) {
  if (al_is_int(r) && (!al_is_f64(r)) && (r >= int64_t{0}) && (r < int64_t{16})) {
    return al_shl(int64_t{1}, r);
  } else {
    return int64_t{0};
  }
}

/// String labels defined in one AArch64 function IR list (its entry label and aliases).
// local
[[nodiscard]] AlVal xa_be_a64_ipra_own_lbls(auto ir, auto m) {
  if (al_is_null(ir)) {
    return m;
  } else if (al_eq(al_head(al_head(ir)), al_sym("lbl")) && al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return xa_be_a64_ipra_own_lbls(al_tail(ir), al_put(m, al_nth(int64_t{1}, al_head(ir)), true));
  } else {
    return xa_be_a64_ipra_own_lbls(al_tail(ir), m);
  }
}

/// Map every string label defined in `ir` to `mask`.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_put_lbls(auto ir, auto mask, auto m) {
  if (al_is_null(ir)) {
    return m;
  } else if (al_eq(al_head(al_head(ir)), al_sym("lbl")) && al_is_str(al_nth(int64_t{1}, al_head(ir)))) {
    return xa_be_a64_ipra_put_lbls(
      al_tail(ir),
      mask,
      al_put(m, al_nth(int64_t{1}, al_head(ir)), mask)
    );
  } else {
    return xa_be_a64_ipra_put_lbls(al_tail(ir), mask, m);
  }
}

/// Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_ins_mask(auto ins, auto own, auto lbl_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("align8")) || al_equal(xar_case_k, al_sym("align16")) || al_equal(xar_case_k, al_sym("align32")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("stp-off"))) {
    return int64_t{0};
  } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
    if (al_nth(int64_t{3}, ins) == int64_t{31}) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("bl"))) {
    return xa_be_x64_ipra_tgt_mask(al_head(al_tail(ins)), own, lbl_m);
  } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
    return xa_be_x64_ipra_tgt_mask(al_nth(int64_t{2}, ins), own, lbl_m);
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
    return xa_be_x64_ipra_tgt_mask(al_nth(int64_t{3}, ins), own, lbl_m);
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    return (xa_be_a64_ipra_rbit(al_nth(int64_t{1}, ins)) | xa_be_a64_ipra_rbit(al_nth(int64_t{2}, ins)));
  } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
    if (al_nth(int64_t{3}, ins) == int64_t{31}) {
      return (xa_be_a64_ipra_rbit(al_nth(int64_t{1}, ins)) | xa_be_a64_ipra_rbit(al_nth(int64_t{2}, ins)));
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("mrs-cntvct")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b"))) {
    return xa_be_a64_ipra_rbit(al_nth(int64_t{1}, ins));
  } else if (al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return xa_be_a64_ipra_rbit(al_nth(int64_t{2}, ins));
  } else {
    return int64_t{-1};
  }
}

/// Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_ir_mask(auto ir, auto own, auto lbl_m, auto acc) {
  if (al_is_null(ir)) {
    return (acc & int64_t{65535});
  } else {
    const auto m = xa_be_a64_ipra_ins_mask(al_head(ir), own, lbl_m);
    if (m < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xa_be_a64_ipra_ir_mask(al_tail(ir), own, lbl_m, (acc | m));
    }
  }
}

/// True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check).
// local
[[nodiscard]] AlVal xa_be_a64_ipra_insts_nogc_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto attrs = xa_air_inst_attrs(ins);
    if (al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")) ||
      al_equal(op, "l.gc.check") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "h.case") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.clo") ||
      ((al_len(op) >= int64_t{7}) && al_string_eq_at(op, int64_t{0}, "h.alloc"))) {
      return nullptr;
    } else {
      return xa_be_a64_ipra_insts_nogc_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf).
// local
[[nodiscard]] AlVal xa_be_a64_ipra_blks_nogc_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if ((!(al_equal(top, "tailcall"))) &&
      (!(al_equal(top, "tailcall.u"))) &&
      (!(al_equal(top, "tailcall.rt"))) &&
      (!(al_equal(top, "tailcall.clo"))) &&
      (!(al_equal(top, "h.catch-ret"))) &&
      al_truthy(xa_be_a64_ipra_insts_nogc_p(insts, int64_t{0}, xa_air_v_ninsts(insts)))) {
      return xa_be_a64_ipra_blks_nogc_p(blks, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_leaf_set(auto funcs, auto m) {
  if (al_is_null(funcs)) {
    return m;
  } else if (al_truthy([&]() -> AlVal {
    const auto fn = al_head(funcs);
    return al_and(
      xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "no-tc"),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_ipra_int_params_p(xa_air_fn_params(fn)),
          [&]() -> AlVal {
            return al_and(
              xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(fn)),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto blks = xa_air_fn_blocks(fn);
                  return xa_be_a64_ipra_blks_nogc_p(blks, int64_t{0}, xa_air_v_nblks(blks));
                }();
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_a64_ipra_leaf_set(al_tail(funcs), al_put(m, xa_air_fn_name(al_head(funcs)), true));
  } else {
    return xa_be_a64_ipra_leaf_set(al_tail(funcs), m);
  }
}

/// Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_init(auto funcs) {
  const auto leaf_m = xa_be_a64_ipra_leaf_set(funcs, AlMap{});
  if (al_len(leaf_m) == int64_t{0}) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      leaf_m,
      AlMap{},
      AlMap{},
      xa_be_x64_ipra_callees(funcs, leaf_m, AlMap{}),
    };
  }
}

/// Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_record(auto ipra, auto fn, auto ir) {
  if (al_is_null(ipra) || (!(al_has(al_at_c<0>(ipra), xa_air_fn_name(fn))))) {
    return ipra;
  } else {
    const auto mask = xa_be_a64_ipra_ir_mask(
      ir,
      xa_be_a64_ipra_own_lbls(ir, AlMap{}),
      al_at_c<2>(ipra),
      int64_t{0}
    );
    if (mask < int64_t{0}) {
      return ipra;
    } else {
      return std::vector<AlVal>{
        al_at_c<0>(ipra),
        al_put(al_at_c<1>(ipra), xa_air_fn_name(fn), mask),
        xa_be_a64_ipra_put_lbls(ir, mask, al_at_c<2>(ipra)),
        al_at_c<3>(ipra),
      };
    }
  }
}

/// Prepend `(align32)` before any raw leaf called by another function in the module.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_align(auto ir, auto fn, auto ipra) {
  if ((!al_is_null(ipra)) && al_has(al_at_c<3>(ipra), xa_air_fn_name(fn))) {
    return al_cons(al_list(al_sym("align32")), ir);
  } else {
    return ir;
  }
}

/// Map AArch64 caller-saved GPR number `0..15` to its RA register name.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_gpr_name(auto r) {
  const auto xar_case_k = r;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "x0";
      }
      case int64_t{1}:
      {
        return "x1";
      }
      case int64_t{2}:
      {
        return "x2";
      }
      case int64_t{3}:
      {
        return "x3";
      }
      case int64_t{4}:
      {
        return "x4";
      }
      case int64_t{5}:
      {
        return "x5";
      }
      case int64_t{6}:
      {
        return "x6";
      }
      case int64_t{7}:
      {
        return "x7";
      }
      case int64_t{8}:
      {
        return "x8";
      }
      case int64_t{9}:
      {
        return "x9";
      }
      case int64_t{10}:
      {
        return "x10";
      }
      case int64_t{11}:
      {
        return "x11";
      }
      case int64_t{12}:
      {
        return "x12";
      }
      case int64_t{13}:
      {
        return "x13";
      }
      case int64_t{14}:
      {
        return "x14";
      }
      case int64_t{15}:
      {
        return "x15";
      }
      default: break;
    }
  }
  return nullptr;
}

/// Build the RA clobber name list for bits set in `mask` across `0..15`.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_mask_names(auto r, auto mask, auto acc) {
  if (r >= int64_t{16}) {
    return al_reverse(acc);
  } else if ((mask & al_shl(int64_t{1}, r)) == int64_t{0}) {
    return xa_be_a64_ipra_mask_names(al_fx_add(r, int64_t{1}), mask, acc);
  } else {
    return xa_be_a64_ipra_mask_names(
      al_fx_add(r, int64_t{1}),
      mask,
      al_cons(xa_be_a64_ipra_gpr_name(r), acc)
    );
  }
}

/// Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_site_mask(auto ins, auto mi, auto ipra_m, auto valtbl) {
  const auto args = xa_air_inst_args(ins);
  const auto callee = al_if(al_is_pair(args), [&]() { return xa_air_v_callee_name(args); }, [&]() { return nullptr; });
  const auto nargs = al_if(al_is_pair(args), [&]() { return xa_list_len(al_tail(args)); }, [&]() { return int64_t{0}; });
  if (al_is_str(callee) &&
    al_has(ipra_m, callee) &&
    (al_at_c<4>(mi) == int64_t{2}) &&
    (nargs <= int64_t{8}) &&
    al_truthy(xa_be_x64_ipra_int_args_p(al_tail(args), valtbl)) &&
    al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins))) &&
    al_truthy(xa_be_x64_leaf_call_p(
      al_str(xa_air_inst_op(ins)),
      callee,
      xa_air_inst_attrs(ins),
      ipra_m
    ))) {
    return (al_get(ipra_m, callee) | (int64_t{1} | al_fx_sub(al_shl(int64_t{1}, nargs), int64_t{1})));
  } else {
    return int64_t{-1};
  }
}

/// Narrow clobbers on eligible leaf call minsts inside one block.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_apply_insts(auto insts, auto j, auto n, auto minsts, auto ipra_m, auto valtbl) {
  if (j >= n) {
    return minsts;
  } else {
    const auto mi = al_vec_ref(minsts, j);
    const auto mask = xa_be_a64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl);
    return xa_be_a64_ipra_apply_insts(
      insts,
      al_fx_add(j, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (mask >= int64_t{0}) {
          return al_vec_set(minsts, j, xa_air_ra_mk_minst(
            al_at_c<0>(mi),
            al_at_c<1>(mi),
            al_at_c<2>(mi),
            al_cons("flags", xa_be_a64_ipra_mask_names(int64_t{0}, mask, nullptr)),
            int64_t{0}
          ));
        } else {
          return minsts;
        }
      }(),
      ipra_m,
      valtbl
    );
  }
}

/// Narrow clobbers across all MIR blocks for AArch64 IPRA.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_apply_blks(auto blocks, auto i, auto n, auto mblks, auto ipra_m, auto valtbl) {
  if (i >= n) {
    return mblks;
  } else {
    const auto insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i));
    const auto mb = al_vec_ref(mblks, i);
    const auto ms = xa_air_ra_mblk_minsts(mb);
    const auto ms1 = xa_be_a64_ipra_apply_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      ms,
      ipra_m,
      valtbl
    );
    return xa_be_a64_ipra_apply_blks(
      blocks,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_eq(ms1, ms), [&]() { return mblks; }, [&]() { return al_vec_set(mblks, i, al_vec_set(mb, int64_t{4}, ms1)); }),
      ipra_m,
      valtbl
    );
  }
}

/// Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers).
// local
[[nodiscard]] AlVal xa_be_a64_ipra_apply(auto mir, auto air_fn, auto ipra_m) {
  const auto blocks = xa_air_fn_blocks(air_fn);
  if (al_is_null(ipra_m) ||
    (al_len(ipra_m) == int64_t{0}) ||
    al_truthy(xa_air_ra_blocks_have_handler_p(blocks, int64_t{0}, xa_air_v_nblks(blocks)))) {
    return mir;
  } else {
    const auto mfn = al_nth(int64_t{0}, mir);
    return al_cons(al_vec_set(mfn, int64_t{3}, xa_be_a64_ipra_apply_blks(
      blocks,
      int64_t{0},
      xa_air_v_nblks(blocks),
      xa_air_ra_mfn_blks(mfn),
      ipra_m,
      xa_air_fn_valtbl(air_fn)
    )), al_tail(mir));
  }
}

/// Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_patch_cuse_loop(auto ks, auto cuse, auto ipra_lbl_m, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto u = al_get(cuse, k);
    return xa_be_a64_ipra_patch_cuse_loop(
      al_tail(ks),
      cuse,
      ipra_lbl_m,
      al_if(((!al_is_pair(u)) && al_has(ipra_lbl_m, k)), [&]() { return al_put(acc, k, al_cons(u, ((al_get(ipra_lbl_m, k) | int64_t{1}) | int64_t{196608}))); }, [&]() { return acc; })
    );
  }
}

/// Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes.
// local
[[nodiscard]] AlVal xa_be_a64_ipra_patch_cuse(auto cuse, auto ipra_lbl_m) {
  if (al_is_null(cuse) || al_is_null(ipra_lbl_m) || (al_len(ipra_lbl_m) == int64_t{0})) {
    return cuse;
  } else {
    return xa_be_a64_ipra_patch_cuse_loop(al_map_keys(cuse), cuse, ipra_lbl_m, cuse);
  }
}

/// True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness.
// local
[[nodiscard]] AlVal xa_be_a64_pp_dead_at_lbl_p(auto r, auto lbl, auto lbl_m, auto lin_m) {
  return al_and(
    al_has(lbl_m, lbl),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto bid = al_get(lbl_m, lbl);
        const auto lm = [&]() -> AlVal {
          if (!al_is_map(lin_m)) {
            if ((bid >= int64_t{0}) && (bid < al_len(lin_m))) {
              return al_vec_ref(lin_m, bid);
            } else {
              return int64_t{536870911};
            }
          } else if (al_has(lin_m, bid)) {
            return al_get(lin_m, bid);
          } else {
            return int64_t{536870911};
          }
        }();
        return ((lm >= int64_t{0}) && ((lm & al_shl(int64_t{1}, r)) == int64_t{0}));
      }();
    }
  );
}

/// True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
/// At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
[[nodiscard]] AlVal xa_be_a64_pp_dead_after_p(auto r, auto xs, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto orig_sr, auto raw_mv_p, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0}) || (r < int64_t{0}) || (r > int64_t{25})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rb = al_shl(int64_t{1}, r);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ret"))) {
      if (al_truthy(single_ret_p)) {
        return (!(r == int64_t{0}));
      } else {
        return (r > int64_t{7});
      }
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return true;
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      return nullptr;
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_pp_dead_at_lbl_p(r, al_head(al_tail(ins)), lbl_m, lin_m);
    } else if (al_equal(xar_case_k, al_sym("lbl"))) {
      return xa_be_a64_pp_dead_after_p(
        r,
        al_tail(xs),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        orig_sr,
        raw_mv_p,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far"))) {
      return al_and(
        xa_be_a64_pp_dead_at_lbl_p(r, al_nth(int64_t{2}, ins), lbl_m, lin_m),
        [&]() -> AlVal {
          return xa_be_a64_pp_dead_after_p(
            r,
            al_tail(xs),
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            orig_sr,
            raw_mv_p,
            al_fx_sub(fuel, int64_t{1})
          );
        }
      );
    } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far"))) {
      return al_and(
        (!(al_head(al_tail(ins)) == r)),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_pp_dead_at_lbl_p(r, al_nth(int64_t{2}, ins), lbl_m, lin_m),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r,
                al_tail(xs),
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                orig_sr,
                raw_mv_p,
                al_fx_sub(fuel, int64_t{1})
              );
            }
          );
        }
      );
    } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      return al_and(
        (!(al_head(al_tail(ins)) == r)),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_pp_dead_at_lbl_p(r, al_nth(int64_t{3}, ins), lbl_m, lin_m),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r,
                al_tail(xs),
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                orig_sr,
                raw_mv_p,
                al_fx_sub(fuel, int64_t{1})
              );
            }
          );
        }
      );
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{477630463}, int64_t{477626369}, call_use_m);
      const auto u = (ud & int64_t{536870911});
      const auto d = al_shr(ud, int64_t{29});
      const auto sr1 = [&]() -> AlVal {
        if ((!al_truthy(raw_mv_p)) &&
          al_equal(ins, sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
          return true;
        } else if (al_eq(op, al_sym("bl")) ||
          al_eq(op, al_sym("blr")) ||
          ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{28})) ||
          (al_eq(op, al_sym("stp-off")) && al_equal(al_nth(int64_t{3}, ins), int64_t{28}))) {
          return orig_sr;
        } else {
          return single_ret_p;
        }
      }();
      if (!((u & rb) == int64_t{0})) {
        return nullptr;
      } else if (!((d & rb) == int64_t{0})) {
        return true;
      } else {
        return xa_be_a64_pp_dead_after_p(
          r,
          al_tail(xs),
          lbl_m,
          lin_m,
          call_use_m,
          sr1,
          orig_sr,
          raw_mv_p,
          al_fx_sub(fuel, int64_t{1})
        );
      }
    }
  }
}

/// Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise.
// local
[[nodiscard]] AlVal xa_be_a64_pp_store_bits(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("str-rh"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("str-rw"))) {
    return int64_t{32};
  } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("str-rx"))) {
    return int64_t{64};
  } else {
    return int64_t{0};
  }
}

/// Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg).
// local
[[nodiscard]] AlVal xa_be_a64_pp_retgt_store(auto st, auto old_r, auto new_r) {
  const auto op = al_head(st);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("str-b"))) {
    if ((al_nth(int64_t{1}, st) == old_r) && (!(al_nth(int64_t{2}, st) == old_r))) {
      return al_list(op, new_r, al_nth(int64_t{2}, st), al_nth(int64_t{3}, st));
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    if ((al_nth(int64_t{1}, st) == old_r) &&
      (!(al_nth(int64_t{2}, st) == old_r)) &&
      (!(al_nth(int64_t{3}, st) == old_r))) {
      return al_list(
        op,
        new_r,
        al_nth(int64_t{2}, st),
        al_nth(int64_t{3}, st),
        al_nth(int64_t{4}, st)
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_pp_movw0_val(auto ins) {
  const auto op = al_head(ins);
  if ((al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movn"))) &&
    (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{1}, ins) < int64_t{29}) &&
    (al_nth(int64_t{3}, ins) == int64_t{0})) {
    if (al_eq(op, al_sym("movz"))) {
      return al_nth(int64_t{2}, ins);
    } else {
      return al_fx_sub(int64_t{-1}, al_nth(int64_t{2}, ins));
    }
  } else {
    return nullptr;
  }
}

/// True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_cmp_uses_p(auto ins, auto r) {
  return ((al_nth(int64_t{1}, ins) == r) ||
    (al_eq(al_head(ins), al_sym("cmp-r")) && (al_nth(int64_t{2}, ins) == r)));
}

/// Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
/// (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fold_mov2_csel(auto i0, auto i1, auto i2, auto i3, auto tail, auto lbl_m, auto lin_m, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  const auto v0 = xa_be_a64_pp_movw0_val(i0);
  const auto v1 = xa_be_a64_pp_movw0_val(i1);
  const auto op2 = al_head(i2);
  if (al_is_null(v0) ||
    al_is_null(v1) ||
    (al_nth(int64_t{1}, i0) == al_nth(int64_t{1}, i1)) ||
    (!(al_eq(op2, al_sym("cmp-r")) || al_eq(op2, al_sym("cmp-i")))) ||
    (!(al_eq(al_head(i3), al_sym("csel")))) ||
    (al_nth(int64_t{1}, i3) < int64_t{0}) ||
    (al_nth(int64_t{1}, i3) >= int64_t{29})) {
    return nullptr;
  } else {
    const auto r0 = al_nth(int64_t{1}, i0);
    const auto r1 = al_nth(int64_t{1}, i1);
    const auto d = al_nth(int64_t{1}, i3);
    const auto a = al_nth(int64_t{2}, i3);
    const auto b = al_nth(int64_t{3}, i3);
    const auto cc = al_nth(int64_t{4}, i3);
    const auto inv = al_if((xa_be_a64_cc_code(cc) < int64_t{14}), [&]() { return xa_be_a64_invert_cc(cc); }, [&]() { return nullptr; });
    if (al_is_null(inv)) {
      return nullptr;
    } else if ((a == r0) && (b == r1)) {
      const auto r1_ok = al_and(
        (!(al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r1)))),
        [&]() -> AlVal {
          return al_or(
            (d == r1),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r1,
                tail,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                int64_t{32}
              );
            }
          );
        }
      );
      const auto r0_ok = al_and(
        (!(al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r0)))),
        [&]() -> AlVal {
          return al_or(
            (d == r0),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r0,
                tail,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                int64_t{32}
              );
            }
          );
        }
      );
      if (al_truthy(r1_ok) && (v1 == al_fx_sub(int64_t{0}, v0))) {
        return al_list(i0, i2, al_list(al_sym("csneg"), d, r0, r0, cc));
      } else if (al_truthy(r1_ok) && (v1 == al_fx_sub(int64_t{-1}, v0))) {
        return al_list(i0, i2, al_list(al_sym("csinv"), d, r0, r0, cc));
      } else if (al_truthy(r1_ok) && (v1 == al_fx_add(v0, int64_t{1}))) {
        return al_list(i0, i2, al_list(al_sym("csinc"), d, r0, r0, cc));
      } else if (al_truthy(r0_ok) && (v0 == al_fx_sub(int64_t{0}, v1))) {
        return al_list(i1, i2, al_list(al_sym("csneg"), d, r1, r1, inv));
      } else if (al_truthy(r0_ok) && (v0 == al_fx_sub(int64_t{-1}, v1))) {
        return al_list(i1, i2, al_list(al_sym("csinv"), d, r1, r1, inv));
      } else if (al_truthy(r0_ok) && (v0 == al_fx_add(v1, int64_t{1}))) {
        return al_list(i1, i2, al_list(al_sym("csinc"), d, r1, r1, inv));
      } else {
        return nullptr;
      }
    } else if ((a == r1) && (b == r0)) {
      const auto r0_ok = al_and(
        (!(al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r0)))),
        [&]() -> AlVal {
          return al_or(
            (d == r0),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r0,
                tail,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                int64_t{32}
              );
            }
          );
        }
      );
      const auto r1_ok = al_and(
        (!(al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r1)))),
        [&]() -> AlVal {
          return al_or(
            (d == r1),
            [&]() -> AlVal {
              return xa_be_a64_pp_dead_after_p(
                r1,
                tail,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                int64_t{32}
              );
            }
          );
        }
      );
      if (al_truthy(r0_ok) && (v0 == al_fx_sub(int64_t{0}, v1))) {
        return al_list(i1, i2, al_list(al_sym("csneg"), d, r1, r1, cc));
      } else if (al_truthy(r0_ok) && (v0 == al_fx_sub(int64_t{-1}, v1))) {
        return al_list(i1, i2, al_list(al_sym("csinv"), d, r1, r1, cc));
      } else if (al_truthy(r0_ok) && (v0 == al_fx_add(v1, int64_t{1}))) {
        return al_list(i1, i2, al_list(al_sym("csinc"), d, r1, r1, cc));
      } else if (al_truthy(r1_ok) && (v1 == al_fx_sub(int64_t{0}, v0))) {
        return al_list(i0, i2, al_list(al_sym("csneg"), d, r0, r0, inv));
      } else if (al_truthy(r1_ok) && (v1 == al_fx_sub(int64_t{-1}, v0))) {
        return al_list(i0, i2, al_list(al_sym("csinv"), d, r0, r0, inv));
      } else if (al_truthy(r1_ok) && (v1 == al_fx_add(v0, int64_t{1}))) {
        return al_list(i0, i2, al_list(al_sym("csinc"), d, r0, r0, inv));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
/// `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
// local
[[nodiscard]] AlVal xa_be_a64_post_peep_loop(auto xs, auto lbl_m, auto lin_m, auto flag_m, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("mvn-r")) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("and-r")) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_nth(int64_t{1}, ins);
        const auto d = al_nth(int64_t{1}, al_head(r1));
        const auto a = al_nth(int64_t{2}, al_head(r1));
        const auto b = al_nth(int64_t{3}, al_head(r1));
        return al_and(
          ((a == r) || (b == r)),
          [&]() -> AlVal {
            return al_and(
              (!((a == r) && (b == r))),
              [&]() -> AlVal {
                return al_or(
                  (d == r),
                  [&]() -> AlVal {
                    return xa_be_a64_pp_dead_after_p(
                      r,
                      al_tail(r1),
                      lbl_m,
                      lin_m,
                      call_use_m,
                      single_ret_p,
                      single_ret_p,
                      raw_mv_p,
                      int64_t{32}
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto a2 = al_head(r1);
      const auto other = al_if((al_nth(int64_t{3}, a2) == r), [&]() { return al_nth(int64_t{2}, a2); }, [&]() { return al_nth(int64_t{3}, a2); });
      return xa_be_a64_post_peep_loop(
        al_tail(r1),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(al_list(al_sym("bic-r"), al_nth(int64_t{1}, a2), other, s), acc)
      );
    } else if ((al_eq(op, al_sym("sbfm")) || al_eq(op, al_sym("ubfm"))) &&
      (al_nth(int64_t{3}, ins) == int64_t{0}) &&
      (al_nth(int64_t{2}, ins) < int64_t{31}) &&
      ((al_nth(int64_t{4}, ins) == int64_t{7}) ||
        (al_nth(int64_t{4}, ins) == int64_t{15}) ||
        (al_nth(int64_t{4}, ins) == int64_t{31})) &&
      al_is_pair(r1) &&
      al_truthy([&]() -> AlVal {
        const auto sb = xa_be_a64_pp_store_bits(al_head(al_head(r1)));
        return al_and(
          (sb > int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (sb <= al_fx_add(al_nth(int64_t{4}, ins), int64_t{1})),
              [&]() -> AlVal {
                return al_and(
                  (!(al_is_null(xa_be_a64_pp_retgt_store(al_head(r1), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins))))),
                  [&]() -> AlVal {
                    return xa_be_a64_pp_dead_after_p(
                      al_nth(int64_t{1}, ins),
                      al_tail(r1),
                      lbl_m,
                      lin_m,
                      call_use_m,
                      single_ret_p,
                      single_ret_p,
                      raw_mv_p,
                      int64_t{32}
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto nst = xa_be_a64_pp_retgt_store(al_head(r1), al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins));
      return xa_be_a64_post_peep_loop(
        al_tail(r1),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(nst, acc)
      );
    } else if (al_eq(op, al_sym("movz")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{0}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{0}) &&
      al_is_pair(r1) &&
      (!(al_is_null(xa_be_a64_pp_retgt_store(al_head(r1), al_nth(int64_t{1}, ins), int64_t{31})))) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        al_tail(r1),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))) {
      const auto nst = xa_be_a64_pp_retgt_store(al_head(r1), al_nth(int64_t{1}, ins), int64_t{31});
      return xa_be_a64_post_peep_loop(
        al_tail(r1),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(nst, acc)
      );
    } else if (al_eq(op, al_sym("cmp-i")) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("bcond")) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy([&]() -> AlVal {
        const auto sins = al_head(al_tail(r1));
        const auto r = al_nth(int64_t{1}, ins);
        const auto k = al_nth(int64_t{2}, ins);
        return al_and(
          al_eq(al_head(sins), al_sym("sub-i")),
          [&]() -> AlVal {
            return al_and(
              (al_nth(int64_t{1}, sins) == r),
              [&]() -> AlVal {
                return al_and(
                  (al_nth(int64_t{2}, sins) == r),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_nth(int64_t{3}, sins), k),
                      [&]() -> AlVal {
                        return xa_be_a64_pp_dead_at_lbl_p(r, al_nth(int64_t{2}, al_head(r1)), lbl_m, lin_m);
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }())) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto k = al_nth(int64_t{2}, ins);
      const auto br = al_head(r1);
      return xa_be_a64_post_peep_loop(
        al_tail(al_tail(r1)),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(br, al_cons(al_list(al_sym("subs-i"), r, r, k), acc))
      );
    } else if ((al_eq(op, al_sym("add-i")) || al_eq(op, al_sym("neg-r")) || al_eq(op, al_sym("mvn-r"))) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("csel")) &&
      (!(al_is_null(xa_be_a64_peep_fold_csel_op(ins, al_head(r1))))) &&
      (al_equal(al_nth(int64_t{1}, al_head(r1)), al_nth(int64_t{1}, ins)) ||
        al_truthy(xa_be_a64_pp_dead_after_p(
          al_nth(int64_t{1}, ins),
          al_tail(r1),
          lbl_m,
          lin_m,
          call_use_m,
          single_ret_p,
          single_ret_p,
          raw_mv_p,
          int64_t{32}
        )))) {
      return xa_be_a64_post_peep_loop(
        al_tail(r1),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(xa_be_a64_peep_fold_csel_op(ins, al_head(r1)), acc)
      );
    } else if ((al_eq(op, al_sym("movz")) || al_eq(op, al_sym("movn"))) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      (!(al_is_null(xa_be_a64_pp_fold_mov2_csel(
        ins,
        al_head(r1),
        al_head(al_tail(r1)),
        al_head(al_tail(al_tail(r1))),
        al_tail(al_tail(al_tail(r1))),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      ))))) {
      const auto rep = xa_be_a64_pp_fold_mov2_csel(
        ins,
        al_head(r1),
        al_head(al_tail(r1)),
        al_head(al_tail(al_tail(r1))),
        al_tail(al_tail(al_tail(r1))),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return xa_be_a64_post_peep_loop(
        al_tail(al_tail(al_tail(r1))),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        xa_rev_prepend(rep, acc)
      );
    } else if (al_eq(op, al_sym("add-i")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{16}) &&
      (al_nth(int64_t{1}, ins) < int64_t{26}) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        r1,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{48}
      ))) {
      return xa_be_a64_post_peep_loop(
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        acc
      );
    } else if (al_eq(op, al_sym("cset")) &&
      (al_nth(int64_t{1}, ins) < int64_t{31}) &&
      (xa_be_a64_cc_code(al_nth(int64_t{2}, ins)) < int64_t{14}) &&
      al_is_pair(r1) &&
      (al_eq(al_head(al_head(r1)), al_sym("cbz")) || al_eq(al_head(al_head(r1)), al_sym("cbnz"))) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), al_nth(int64_t{1}, ins)) &&
      al_truthy(xa_be_a64_pp_dead_at_lbl_p(
        al_nth(int64_t{1}, ins),
        al_nth(int64_t{2}, al_head(r1)),
        lbl_m,
        lin_m
      )) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        al_tail(r1),
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{32}
      ))) {
      const auto br = al_head(r1);
      const auto tgt = al_nth(int64_t{2}, br);
      const auto eff_cc = al_if(al_eq(al_head(br), al_sym("cbnz")), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return xa_be_a64_invert_cc(al_nth(int64_t{2}, ins)); });
      const auto c0_br = [&]() -> AlVal {
        if (al_is_pair(acc) &&
          (!al_is_null(flag_m)) &&
          al_truthy(xa_be_a64_peep_flags_dead_both_p(al_tail(r1), tgt, flag_m))) {
          return xa_be_a64_pp_cmp0_br(al_head(acc), eff_cc, tgt);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(c0_br)) {
        return xa_be_a64_post_peep_loop(
          al_tail(r1),
          lbl_m,
          lin_m,
          flag_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_cons(c0_br, al_tail(acc))
        );
      } else {
        return xa_be_a64_post_peep_loop(
          al_tail(r1),
          lbl_m,
          lin_m,
          flag_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_cons(al_list(al_sym("bcond"), eff_cc, tgt), acc)
        );
      }
    } else if (al_eq(op, al_sym("cset")) &&
      (!(al_is_null(xa_be_a64_pp_fold_cset_csel(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      ))))) {
      const auto ch = xa_be_a64_pp_fold_cset_csel(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      const auto out_xs = al_head(ch);
      const auto tail = al_tail(ch);
      const auto cs1 = al_head(out_xs);
      const auto cs2 = [&]() -> AlVal {
        if (al_is_null(al_tail(out_xs)) &&
          al_is_pair(acc) &&
          al_eq(al_head(cs1), al_sym("csel")) &&
          al_truthy([&]() -> AlVal {
            const auto p = al_head(acc);
            return al_and(
              (al_eq(al_head(p), al_sym("add-i")) ||
                al_eq(al_head(p), al_sym("neg-r")) ||
                al_eq(al_head(p), al_sym("mvn-r"))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(al_nth(int64_t{2}, p), al_nth(int64_t{1}, ins)))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_is_null(xa_be_a64_peep_fold_csel_op(p, cs1)))),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(al_nth(int64_t{1}, cs1), al_nth(int64_t{1}, p)),
                          [&]() -> AlVal {
                            return xa_be_a64_pp_dead_after_p(
                              al_nth(int64_t{1}, p),
                              tail,
                              lbl_m,
                              lin_m,
                              call_use_m,
                              single_ret_p,
                              single_ret_p,
                              raw_mv_p,
                              int64_t{32}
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
          return xa_be_a64_peep_fold_csel_op(al_head(acc), cs1);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(cs2)) {
        return xa_be_a64_post_peep_loop(
          tail,
          lbl_m,
          lin_m,
          flag_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          al_cons(cs2, al_tail(acc))
        );
      } else {
        return xa_be_a64_post_peep_loop(
          tail,
          lbl_m,
          lin_m,
          flag_m,
          call_use_m,
          single_ret_p,
          raw_mv_p,
          xa_rev_prepend(out_xs, acc)
        );
      }
    } else if ((al_eq(op, al_sym("and-bm")) || al_eq(op, al_sym("and-bm0")) || al_eq(op, al_sym("and-r"))) &&
      (!(al_is_null(xa_be_a64_pp_fold_and_cmp0(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      ))))) {
      const auto rw = xa_be_a64_pp_fold_and_cmp0(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return xa_be_a64_post_peep_loop(
        al_tail(rw),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(al_head(rw), acc)
      );
    } else if (al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ubfm"))) {
          return true;
        } else {
          return nullptr;
        }
      }()) &&
      (al_nth(int64_t{1}, ins) < int64_t{29}) &&
      al_truthy(xa_be_a64_pp_dead_after_p(
        al_nth(int64_t{1}, ins),
        r1,
        lbl_m,
        lin_m,
        call_use_m,
        single_ret_p,
        single_ret_p,
        raw_mv_p,
        int64_t{160}
      ))) {
      return xa_be_a64_post_peep_loop(
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        acc
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto cg = xa_be_a64_pp_try_cset_gap(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return (!al_is_null(cg));
    }())) {
      const auto cg = xa_be_a64_pp_try_cset_gap(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return xa_be_a64_post_peep_loop(
        al_tail(cg),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        xa_rev_prepend(al_head(cg), acc)
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto ex = xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
      return (!al_is_null(ex));
    }())) {
      const auto ex = xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
      return xa_be_a64_post_peep_loop(
        al_cons(al_head(ex), al_tail(ex)),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        acc
      );
    } else if (al_truthy([&]() -> AlVal {
      const auto em = xa_be_a64_pp_ext_multi(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return (!al_is_null(em));
    }())) {
      const auto em = xa_be_a64_pp_ext_multi(
        ins,
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p
      );
      return xa_be_a64_post_peep_loop(
        al_tail(em),
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        xa_rev_prepend(al_head(em), acc)
      );
    } else {
      return xa_be_a64_post_peep_loop(
        r1,
        lbl_m,
        lin_m,
        flag_m,
        call_use_m,
        single_ret_p,
        raw_mv_p,
        al_cons(ins, acc)
      );
    }
  }
}

/// True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames).
// local
[[nodiscard]] AlVal xa_be_a64_compact_exit_trap_p(auto tgt) {
  return (al_is_str(tgt) &&
    (al_equal(tgt, "rt_prim_oob") ||
      al_equal(tgt, "rt_prim_oob_val") ||
      al_equal(tgt, "rt_div_zero") ||
      al_equal(tgt, "rt_fx_ovf") ||
      al_equal(tgt, "rt_err_i64raw_ovf") ||
      al_equal(tgt, "rt_err_type") ||
      al_equal(tgt, "rt_err_pair") ||
      al_equal(tgt, "rt_err_not_num") ||
      al_equal(tgt, "rt_err_i64_val") ||
      al_equal(tgt, "rt_err_arity") ||
      al_equal(tgt, "rt_sb_stack_err") ||
      al_equal(tgt, "rt_sb_cap_err") ||
      al_equal(tgt, "rt_sandbox_fuel_err") ||
      al_equal(tgt, "rt_gc_oom")));
}

/// Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
/// requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
/// no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
// local
[[nodiscard]] AlVal xa_be_a64_compact_scan(auto xs, auto ipra_lbl_m, auto pro_cnt) {
  if (al_is_null(xs)) {
    return (pro_cnt == int64_t{1});
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    if (al_equal(ins, sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
      if (pro_cnt == int64_t{0}) {
        return xa_be_a64_compact_scan(al_tail(r1), ipra_lbl_m, int64_t{1});
      } else {
        return nullptr;
      }
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      if (pro_cnt == int64_t{1}) {
        return xa_be_a64_compact_scan(al_tail(r1), ipra_lbl_m, pro_cnt);
      } else {
        return nullptr;
      }
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})) ||
      al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) ||
      al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt);
    } else if (al_eq(op, al_sym("blr")) || al_eq(op, al_sym("svc"))) {
      return nullptr;
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_head(al_tail(ins));
      if (al_truthy(xa_be_a64_compact_exit_trap_p(tgt)) ||
        ((!al_is_null(ipra_lbl_m)) && al_has(ipra_lbl_m, tgt))) {
        return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_chk_neg_fp_p(ins))) {
      return nullptr;
    } else if (al_truthy([&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("add-i12"))) {
        return (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{2}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{1}, ins), int64_t{29}) ||
          al_equal(al_nth(int64_t{2}, ins), int64_t{29}));
      } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
        return (al_equal(al_nth(int64_t{2}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{2}, ins), int64_t{29}));
      } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
        return (al_equal(al_nth(int64_t{3}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{3}, ins), int64_t{29}));
      } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
        return (al_equal(al_nth(int64_t{1}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{2}, ins), int64_t{31}) ||
          al_equal(al_nth(int64_t{1}, ins), int64_t{29}) ||
          al_equal(al_nth(int64_t{2}, ins), int64_t{29}));
      } else {
        return nullptr;
      }
    }())) {
      return nullptr;
    } else {
      return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt);
    }
  }
}

/// Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
/// before `(ldp-post 29 30 31 2)` only after the prologue has matched.
// local
[[nodiscard]] AlVal xa_be_a64_compact_strip_loop(auto xs, auto pro_seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    if ((!al_truthy(pro_seen)) &&
      al_equal(ins, sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
      return xa_be_a64_compact_strip_loop(al_tail(r1), true, acc);
    } else if (al_truthy(pro_seen) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_compact_strip_loop(r1, pro_seen, acc);
    } else {
      return xa_be_a64_compact_strip_loop(r1, pro_seen, al_cons(ins, acc));
    }
  }
}

/// Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
/// frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
// local
[[nodiscard]] AlVal xa_be_a64_compact_raw_frame(auto ir, auto no_tc_p, auto noguard_p, auto counted_p, auto has_fp, auto ipra_lbl_m) {
  const auto ir0 = xa_be_a64_elide_pure_leaf_frame(ir, no_tc_p, noguard_p, counted_p, has_fp);
  if (!(al_eq(ir0, ir))) {
    return ir0;
  } else if (al_truthy(no_tc_p) &&
    al_truthy(noguard_p) &&
    (!al_truthy(counted_p)) &&
    (!al_truthy(has_fp)) &&
    al_truthy(xa_be_a64_compact_scan(ir, ipra_lbl_m, int64_t{0}))) {
    return xa_be_a64_compact_strip_loop(ir, nullptr, nullptr);
  } else {
    return ir;
  }
}

/// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
[[nodiscard]] AlVal xa_be_a64_no_mv_fwd_blks_p(auto blks, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt") ||
      al_equal(top, "tailcall.clo") ||
      al_equal(top, "h.catch-ret")) {
      return nullptr;
    } else {
      return xa_be_a64_no_mv_fwd_blks_p(blks, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions.
// local
[[nodiscard]] AlVal xa_be_a64_pp_fix_ret_live(auto rblks, auto acc) {
  if (al_is_null(rblks)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(rblks);
    return xa_be_a64_pp_fix_ret_live(
      al_tail(rblks),
      al_cons([&]() -> AlVal {
        if (al_nth(int64_t{5}, b) == int64_t{536346879}) {
          return al_list(
            al_nth(int64_t{0}, b),
            al_nth(int64_t{1}, b),
            al_nth(int64_t{2}, b),
            al_nth(int64_t{3}, b),
            al_nth(int64_t{4}, b),
            int64_t{536346625},
            al_nth(int64_t{6}, b)
          );
        } else {
          return b;
        }
      }(), acc)
    );
  }
}

/// Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
/// `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
// local
[[nodiscard]] AlVal xa_be_a64_post_peep_ex(auto ir, auto call_use_m, auto single_ret_p, auto raw_mv_p, auto safe_min, auto fp_only) {
  const auto sp0 = xa_be_a64_peep_split_blks_ex(
    ir,
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    int64_t{477630463},
    int64_t{477626369},
    call_use_m,
    raw_mv_p,
    nullptr,
    AlMap{},
    nullptr
  );
  const auto ladr_p = al_nth(int64_t{2}, sp0);
  if (al_truthy(ladr_p)) {
    return ir;
  } else {
    const auto ir0a = xa_be_a64_pp_val_cse(ir);
    const auto ir0 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir0a, safe_min));
    const auto sp = [&]() -> AlVal {
      if (al_eq(ir0, ir)) {
        return sp0;
      } else {
        return xa_be_a64_peep_split_blks_ex(
          ir0,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{477630463},
          int64_t{477626369},
          call_use_m,
          raw_mv_p,
          nullptr,
          AlMap{},
          nullptr
        );
      }
    }();
    const auto rev_blks0 = al_nth(int64_t{0}, sp);
    const auto rev_blks = al_if(al_truthy(single_ret_p), [&]() { return xa_be_a64_pp_fix_ret_live(rev_blks0, nullptr); }, [&]() { return rev_blks0; });
    const auto lbl_m = al_nth(int64_t{1}, sp);
    const auto lin_m = xa_be_a64_peep_live_solve(
      rev_blks,
      lbl_m,
      AlMap{},
      int64_t{477626369},
      call_use_m,
      int64_t{8}
    );
    const auto flag_m = al_nth(int64_t{1}, xa_be_a64_peep_label_info_ex(ir0, AlMap{}, AlMap{}, AlMap{}, AlMap{}, AlMap{}));
    const auto ir1 = xa_be_a64_post_peep_loop(
      ir0,
      lbl_m,
      lin_m,
      flag_m,
      call_use_m,
      single_ret_p,
      raw_mv_p,
      nullptr
    );
    const auto ir2 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir1, safe_min));
    const auto ir3 = xa_be_a64_pp_fold_dead_fp_st(xa_be_a64_pp_re_pair(ir2, fp_only, safe_min), safe_min);
    const auto ir4 = xa_be_a64_rot_run(ir3);
    const auto sp2 = xa_be_a64_peep_split_blks_ex(
      ir4,
      int64_t{0},
      nullptr,
      nullptr,
      nullptr,
      int64_t{0},
      int64_t{0},
      int64_t{477630463},
      int64_t{477626369},
      call_use_m,
      raw_mv_p,
      nullptr,
      AlMap{},
      nullptr
    );
    const auto rb2 = al_if(al_truthy(single_ret_p), [&]() { return xa_be_a64_pp_fix_ret_live(al_nth(int64_t{0}, sp2), nullptr); }, [&]() { return al_nth(int64_t{0}, sp2); });
    const auto lm2 = al_nth(int64_t{1}, sp2);
    const auto li2 = xa_be_a64_peep_live_solve(rb2, lm2, AlMap{}, int64_t{477626369}, call_use_m, int64_t{8});
    const auto ir5 = xa_be_a64_pp_hoist_base_off(ir4, lm2, li2, call_use_m, single_ret_p, raw_mv_p);
    const auto sp3 = [&]() -> AlVal {
      if (al_eq(ir5, ir4)) {
        return sp2;
      } else {
        return xa_be_a64_peep_split_blks_ex(
          ir5,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{477630463},
          int64_t{477626369},
          call_use_m,
          raw_mv_p,
          nullptr,
          AlMap{},
          nullptr
        );
      }
    }();
    const auto lm3 = al_if(al_eq(ir5, ir4), [&]() { return lm2; }, [&]() { return al_nth(int64_t{1}, sp3); });
    const auto li3 = [&]() -> AlVal {
      if (al_eq(ir5, ir4)) {
        return li2;
      } else {
        return xa_be_a64_peep_live_solve(
          al_if(al_truthy(single_ret_p), [&]() { return xa_be_a64_pp_fix_ret_live(al_nth(int64_t{0}, sp3), nullptr); }, [&]() { return al_nth(int64_t{0}, sp3); }),
          lm3,
          AlMap{},
          int64_t{477626369},
          call_use_m,
          int64_t{8}
        );
      }
    }();
    const auto ir6 = xa_be_a64_pp_hoist_arg_base(ir5, lm3, li3, call_use_m, single_ret_p, raw_mv_p);
    const auto sp4 = [&]() -> AlVal {
      if (al_eq(ir6, ir5)) {
        return sp3;
      } else {
        return xa_be_a64_peep_split_blks_ex(
          ir6,
          int64_t{0},
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{477630463},
          int64_t{477626369},
          call_use_m,
          raw_mv_p,
          nullptr,
          AlMap{},
          nullptr
        );
      }
    }();
    const auto lm4 = al_if(al_eq(ir6, ir5), [&]() { return lm3; }, [&]() { return al_nth(int64_t{1}, sp4); });
    const auto li4 = [&]() -> AlVal {
      if (al_eq(ir6, ir5)) {
        return li3;
      } else {
        return xa_be_a64_peep_live_solve(
          al_if(al_truthy(single_ret_p), [&]() { return xa_be_a64_pp_fix_ret_live(al_nth(int64_t{0}, sp4), nullptr); }, [&]() { return al_nth(int64_t{0}, sp4); }),
          lm4,
          AlMap{},
          int64_t{477626369},
          call_use_m,
          int64_t{8}
        );
      }
    }();
    return xa_be_a64_pp_hoist_seg_base(ir6, lm4, li4, call_use_m, single_ret_p, raw_mv_p);
  }
}

/// Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`.
// local
[[nodiscard]] AlVal xa_be_a64_post_peep(auto ir, auto call_use_m, auto single_ret_p, auto raw_mv_p) {
  return xa_be_a64_post_peep_ex(ir, call_use_m, single_ret_p, raw_mv_p, int64_t{0}, nullptr);
}

/// Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_lane(auto is, auto i, auto k, auto ety, auto dst, auto off, auto base_d, auto uses) {
  const auto ia = al_vec_ref(is, i);
  const auto ib = al_vec_ref(is, al_fx_add(i, int64_t{1}));
  const auto ic = al_vec_ref(is, al_fx_add(i, int64_t{2}));
  const auto f = al_vec_ref(is, al_fx_add(i, int64_t{3}));
  const auto st = al_vec_ref(is, al_fx_add(i, int64_t{4}));
  const auto a = xa_be_a64_fmls_extract(ia, k, ety, uses);
  const auto b = xa_be_a64_fmls_extract(ib, k, ety, uses);
  const auto c = xa_be_a64_fmls_extract(ic, k, ety, uses);
  const auto sd = xa_be_a64_fmls_single_dst(f, ety, uses);
  const auto delta = al_fx_add(base_d, al_fx_mul(k, (al_equal(ety, "f64") ? int64_t{8} : int64_t{4})));
  if (al_truthy(a) &&
    al_truthy(b) &&
    al_truthy(c) &&
    al_truthy(sd) &&
    al_equal(xa_air_inst_op(f), "l.fmsub") &&
    al_equal(xa_air_inst_args(f), al_list(al_tail(a), al_tail(b), al_tail(c))) &&
    al_equal(xa_air_inst_op(st), "l.storex") &&
    al_is_null(xa_air_inst_attrs(st)) &&
    al_equal(xa_air_inst_args(st), al_list(
      al_list(al_sym("imm-type"), ety),
      dst,
      off,
      sexp(al_sym("imm-i"), int64_t{1}),
      al_list(al_sym("imm-i"), delta),
      sd
    ))) {
    return al_list(al_head(a), al_head(b), al_head(c));
  } else {
    return nullptr;
  }
}

/// Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_single_dst(auto ins, auto ety, auto uses) {
  const auto ds = xa_air_inst_dsts(ins);
  const auto nm = xa_air_v_dst_name(al_head(ds));
  if (al_is_pair(ds) &&
    al_is_null(al_tail(ds)) &&
    al_equal(xa_air_v_dst_type(al_head(ds)), ety) &&
    al_equal(al_get(uses, nm), int64_t{1})) {
    return al_list(al_sym("var"), nm);
  } else {
    return nullptr;
  }
}

/// Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_extract(auto ins, auto k, auto ety, auto uses) {
  if (al_equal(xa_air_inst_op(ins), "v.extract")) {
    const auto as = xa_air_inst_args(ins);
    const auto v = al_nth(int64_t{1}, as);
    const auto d = xa_be_a64_fmls_single_dst(ins, ety, uses);
    if (al_truthy(d) &&
      al_eq(xa_air_v_op_tag(v), al_sym("var")) &&
      al_equal(as, al_list(al_list(al_sym("imm-type"), ety), v, al_list(al_sym("imm-i"), k)))) {
      return al_cons(v, d);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Require the same ordered inputs, base and offset for all contiguous lane stores.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_lanes_p(auto is, auto i, auto k, auto n, auto ety, auto dst, auto off, auto base_d, auto uses, auto args) {
  return al_or(
    (k == n),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_be_a64_fmls_lane(is, i, k, ety, dst, off, base_d, uses), args),
        [&]() -> AlVal {
          return xa_be_a64_fmls_lanes_p(
            is,
            al_fx_add(i, int64_t{5}),
            al_fx_add(k, int64_t{1}),
            n,
            ety,
            dst,
            off,
            base_d,
            uses,
            args
          );
        }
      );
    }
  );
}

/// Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
/// preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_group(auto is, auto i, auto vt, auto uses, auto tid) {
  const auto f = al_vec_ref(is, al_fx_add(i, int64_t{3}));
  const auto st = al_vec_ref(is, al_fx_add(i, int64_t{4}));
  const auto sa = xa_air_inst_args(st);
  const auto ety = xa_air_v_dst_type(al_head(xa_air_inst_dsts(f)));
  const auto n = [&]() -> AlVal {
    if (al_equal(ety, "f64")) {
      return int64_t{2};
    } else if (al_equal(ety, "f32")) {
      return int64_t{4};
    } else {
      return int64_t{0};
    }
  }();
  const auto ty = al_list(al_sym("vec"), ety, n);
  const auto has_st = (al_equal(xa_air_inst_op(st), "l.storex") &&
    (xa_list_len(sa) == int64_t{6}) &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, sa)), al_sym("imm-i")));
  const auto dst = al_if(al_truthy(has_st), [&]() { return al_nth(int64_t{1}, sa); }, [&]() { return nullptr; });
  const auto off = al_if(al_truthy(has_st), [&]() { return al_nth(int64_t{2}, sa); }, [&]() { return nullptr; });
  const auto base_d = al_if(al_truthy(has_st), [&]() { return xa_air_v_op_arg1(al_nth(int64_t{4}, sa)); }, [&]() { return int64_t{-1}; });
  const auto as = [&]() -> AlVal {
    if (al_truthy(has_st) &&
      al_is_int(base_d) &&
      (!al_is_f64(base_d)) &&
      al_truthy(xa_air_l_fixnum_fits(base_d)) &&
      (base_d >= int64_t{0}) &&
      (base_d <= int64_t{4095}) &&
      (n > int64_t{0}) &&
      (al_fx_add(i, al_fx_mul(n, int64_t{5})) <= al_len(is)) &&
      al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(dst, vt), "val")) &&
      al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(off, vt), "i64"))) {
      return xa_be_a64_fmls_lane(is, i, int64_t{0}, ety, dst, off, base_d, uses);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(as) &&
    al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(int64_t{0}, as), vt), ty)) &&
    al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(int64_t{1}, as), vt), ty)) &&
    al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(int64_t{2}, as), vt), ty)) &&
    al_truthy(xa_be_a64_fmls_lanes_p(
      is,
      al_fx_add(i, int64_t{5}),
      int64_t{1},
      n,
      ety,
      dst,
      off,
      base_d,
      uses,
      as
    ))) {
    const auto nm = xa_air_v_dst_name(al_head(xa_air_inst_dsts(f)));
    const auto op = xa_air_mk_inst(
      al_list(al_list(nm, ty)),
      "v.a64.fmls",
      as,
      nullptr,
      xa_air_inst_src(f),
      nullptr
    );
    if (base_d == int64_t{0}) {
      const auto ss = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(al_list(al_sym("imm-type"), ty), dst, off, al_list(al_sym("var"), nm)),
        nullptr,
        nullptr,
        nullptr
      );
      return al_cons(tid, al_list(al_fx_mul(n, int64_t{5}), op, ss));
    } else if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
      const auto ss = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(
          al_list(al_sym("imm-type"), ty),
          dst,
          al_list(al_sym("imm-i"), (xa_air_v_op_arg1(off) + base_d)),
          al_list(al_sym("var"), nm)
        ),
        nullptr,
        nullptr,
        nullptr
      );
      return al_cons(tid, al_list(al_fx_mul(n, int64_t{5}), op, ss));
    } else {
      const auto fr = xa_air_opt_fresh_var("_a64_fmls_off_", tid, vt);
      const auto onm = al_head(fr);
      const auto oa = xa_air_mk_inst(
        al_list(al_list(onm, "i64")),
        "l.add",
        al_list(off, al_list(al_sym("imm-i"), base_d)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto ss = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(
          al_list(al_sym("imm-type"), ty),
          dst,
          al_list(al_sym("var"), onm),
          al_list(al_sym("var"), nm)
        ),
        nullptr,
        nullptr,
        nullptr
      );
      return al_cons(al_tail(fr), al_list(al_fx_mul(n, int64_t{5}), oa, op, ss));
    }
  } else {
    return nullptr;
  }
}

/// Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_candidate_p(auto is, auto i) {
  return ((al_fx_add(i, int64_t{10}) <= al_len(is)) &&
    al_equal(xa_air_inst_op(al_vec_ref(is, i)), "v.extract") &&
    al_equal(xa_air_inst_op(al_vec_ref(is, al_fx_add(i, int64_t{3}))), "l.fmsub"));
}

/// Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_walk(auto bs, auto b, auto i, auto vt, auto uses, auto tid, auto changed) {
  if (b == al_len(bs)) {
    if (al_truthy(changed)) {
      return bs;
    } else {
      return nullptr;
    }
  } else {
    const auto blk = al_vec_ref(bs, b);
    const auto is = xa_air_blk_insts(blk);
    if (i == al_len(is)) {
      return xa_be_a64_fmls_walk(bs, al_fx_add(b, int64_t{1}), int64_t{0}, vt, uses, tid, changed);
    } else if (!(al_truthy(xa_be_a64_fmls_candidate_p(is, i)))) {
      return xa_be_a64_fmls_walk(bs, b, al_fx_add(i, int64_t{1}), vt, uses, tid, changed);
    } else {
      const auto um = al_if(al_truthy(uses), [&]() { return uses; }, [&]() { return xa_air_opt_count_uses_blks(bs, int64_t{0}, al_len(bs), AlMap{}); });
      const auto gr = xa_be_a64_fmls_group(is, i, vt, um, tid);
      if (al_is_null(gr)) {
        return xa_be_a64_fmls_walk(bs, b, al_fx_add(i, int64_t{1}), vt, um, tid, changed);
      } else {
        const auto r = al_tail(gr);
        const auto out = xa_be_a64_fmls_replace(is, i, r);
        const auto bb = xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          out,
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
        return xa_be_a64_fmls_walk(
          al_vec_set(bs, b, bb),
          b,
          al_fx_add(i, xa_list_len(al_tail(r))),
          vt,
          um,
          al_head(gr),
          true
        );
      }
    }
  }
}

/// Replace the verified run and retain the surrounding instruction order.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_replace(auto is, auto i, auto r) {
  return xa_air_list_to_vec(
    xa_rev_prepend(
      xa_air_opt_vec_to_rev_list(is, int64_t{0}, i, nullptr),
      xa_append_fast(
        al_tail(r),
        al_reverse(xa_air_opt_vec_to_rev_list(is, al_fx_add(i, al_head(r)), al_len(is), nullptr))
      )
    )
  );
}

/// Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges.
// local
[[nodiscard]] AlVal xa_be_a64_fmls_combine(auto fn) {
  const auto bs = xa_air_fn_blocks(fn);
  const auto out = xa_be_a64_fmls_walk(
    bs,
    int64_t{0},
    int64_t{0},
    xa_air_fn_valtbl(fn),
    nullptr,
    int64_t{0},
    nullptr
  );
  if (al_truthy(out)) {
    return xa_air_opt_rebuild_fn_bi(fn, out, xa_air_fn_blkidx(fn));
  } else {
    return fn;
  }
}

/// MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
/// after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
/// to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
[[nodiscard]] AlVal xa_be_a64_ra_remat_nhr_ipra(auto air_fn00, auto fast_ra_p, auto check_p, auto target, auto fn_lbl_map, auto nhr_m, auto ipra_m, auto csp_on) {
  const auto air_fn0 = xa_be_a64_neon_f32_quiet_fn(xa_be_a64_fmls_combine(xa_air_l_r1w_fn(xa_be_a64_neon_w256_fn(air_fn00))));
  const auto air_fn = al_if(al_truthy(fast_ra_p), [&]() { return air_fn0; }, [&]() { return xa_air_ra_remat_presplit(air_fn0, target); });
  const auto mir0 = xa_be_a64_ipra_apply(
    xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, csp_on),
    air_fn,
    ipra_m
  );
  const auto ra0 = al_if(al_truthy(fast_ra_p), [&]() { return xa_air_ra_allocate_fast_opts(al_nth(int64_t{0}, mir0), target, check_p); }, [&]() { return xa_air_ra_allocate_opts(al_nth(int64_t{0}, mir0), target, check_p); });
  const auto fn1 = al_if(al_truthy(fast_ra_p), [&]() { return nullptr; }, [&]() { return xa_air_ra_remat_fn(air_fn, al_nth(int64_t{0}, mir0), ra0, target); });
  if (al_is_null(fn1)) {
    return al_list(air_fn, mir0, ra0);
  } else {
    const auto mir1 = xa_be_a64_ipra_apply(
      xa_be_a64_build_mir_with_scan_nhr_csp(fn1, target, fn_lbl_map, nhr_m, csp_on),
      fn1,
      ipra_m
    );
    const auto ra1 = xa_air_ra_allocate_opts(al_nth(int64_t{0}, mir1), target, check_p);
    if (al_truthy(xa_air_ra_remat_better_p(ra0, ra1))) {
      return al_list(fn1, mir1, ra1);
    } else {
      return al_list(air_fn, mir0, ra0);
    }
  }
}

/// `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls.
[[nodiscard]] AlVal xa_be_a64_ra_remat_nhr(auto air_fn0, auto fast_ra_p, auto check_p, auto target, auto fn_lbl_map, auto nhr_m) {
  return xa_be_a64_ra_remat_nhr_ipra(
    air_fn0,
    fast_ra_p,
    check_p,
    target,
    fn_lbl_map,
    nhr_m,
    nullptr,
    true
  );
}

/// MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers.
[[nodiscard]] AlVal xa_be_a64_ra_remat_ipra(auto air_fn0, auto fast_ra_p, auto check_p, auto target, auto fn_lbl_map, auto ipra_m) {
  return xa_be_a64_ra_remat_nhr_ipra(
    air_fn0,
    fast_ra_p,
    check_p,
    target,
    fn_lbl_map,
    nullptr,
    ipra_m,
    true
  );
}

/// MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
/// their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
/// spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
/// allocator does neither.
[[nodiscard]] AlVal xa_be_a64_ra_remat(auto air_fn0, auto fast_ra_p, auto check_p, auto target, auto fn_lbl_map) {
  return xa_be_a64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, nullptr);
}

/// True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame.
[[nodiscard]] AlVal xa_be_a64_remat_st_loop(auto srcs, auto tx, auto ta) {
  if (al_is_null(srcs)) {
    return true;
  } else {
    const auto f = al_tail(xa_air_parse_func(al_head(xa_std_parse_lisp(al_head(srcs)))));
    if (al_truthy(xa_air_ra_bs_remat_ok_p(
        f,
        xa_be_x64_build_mir(f, tx),
        xa_be_x64_ra_remat(f, nullptr, true, tx, nullptr),
        tx
      )) &&
      al_truthy(xa_air_ra_bs_remat_ok_p(
        f,
        xa_be_a64_build_mir_with_scan(f, ta, nullptr),
        xa_be_a64_ra_remat(f, nullptr, true, ta, nullptr),
        ta
      ))) {
      return xa_be_a64_remat_st_loop(al_tail(srcs), tx, ta);
    } else {
      return nullptr;
    }
  }
}

/// Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets.
[[nodiscard]] AlVal xa_be_a64_remat_selftest() {
  const auto srcs = al_list(xa_air_ra_bs_remat_src(), xa_air_ra_bs_remat_src2());
  return al_list(
    xa_be_a64_remat_st_loop(srcs, xa_air_ra_target_x64(), xa_air_ra_target_a64()),
    "remat",
    xa_list_len(srcs)
  );
}

/// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`.
[[nodiscard]] AlVal xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nhr, auto ipra) {
  const auto fattrs = xa_air_fn_attrs(air_l_fn0);
  if (al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))) {
    const auto fname = xa_air_fn_name(air_l_fn0);
    return xa_air_ok(
      al_list(
        xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)),
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast"))
      )
    );
  } else if (al_truthy(xa_air_v_has_attr_p(fattrs, "a64-media-hw"))) {
    const auto fname = xa_air_fn_name(air_l_fn0);
    return xa_air_ok(
      al_list(
        xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)),
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast"))
      )
    );
  } else if (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) &&
    al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) &&
    al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani")) {
    return xa_air_ok(
      al_list(
        xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map)),
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast"))
      )
    );
  } else {
    return xa_be_a64_compile_air_fn_sv_ipra(
      air_l_fn0,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      sv_m,
      nhr,
      ipra,
      nullptr
    );
  }
}

/// Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
/// extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
/// function itself, which the dump prints as its AIR-L.
[[nodiscard]] AlVal xa_be_a64_compile_fn_ev(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto target, auto sv_m, auto nhr) {
  const auto fattrs = xa_air_fn_attrs(air_l_fn0);
  if (al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))) {
    const auto fname = xa_air_fn_name(air_l_fn0);
    const auto ir = xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map));
    return xa_air_ok(
      al_list(
        ir,
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast")),
        xa_be_a64_mir_dump_ev(air_l_fn0, ir),
        air_l_fn0
      )
    );
  } else if (al_truthy(xa_air_v_has_attr_p(fattrs, "a64-media-hw"))) {
    const auto fname = xa_air_fn_name(air_l_fn0);
    const auto ir = xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map));
    return xa_air_ok(
      al_list(
        ir,
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast")),
        xa_be_a64_mir_dump_ev(air_l_fn0, ir),
        air_l_fn0
      )
    );
  } else if (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) &&
    al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) &&
    al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani")) {
    const auto ir = xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map));
    return xa_air_ok(
      al_list(
        ir,
        cmod,
        al_list(int64_t{0}, int64_t{0}, int64_t{0}, al_sym("fast")),
        xa_be_a64_mir_dump_ev(air_l_fn0, ir),
        air_l_fn0
      )
    );
  } else {
    return xa_be_a64_compile_air_fn_sv_ipra(
      air_l_fn0,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      true,
      target,
      sv_m,
      nhr,
      nullptr,
      true
    );
  }
}

/// `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map).
[[nodiscard]] AlVal xa_be_a64_compile_fn_with_tgt_sv_nhr(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nhr) {
  return xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nhr,
    nullptr
  );
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state.
[[nodiscard]] AlVal xa_be_a64_compile_fn_with_tgt_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto ipra) {
  return xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nullptr,
    ipra
  );
}

/// Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state.
// local
[[nodiscard]] AlVal xa_be_a64_compile_air_fn_sv_ipra(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m, auto nhr, auto ipra, auto ev_p) {
  const auto air_l_fn0b = al_if(al_truthy(fast_ra_p), [&]() { return air_l_fn0; }, [&]() { return xa_be_a64_hoist_loop_consts(air_l_fn0); });
  const auto ipra_m = al_if(al_is_null(ipra), [&]() { return nullptr; }, [&]() { return al_at_c<1>(ipra); });
  const auto ipra_lbl_m = al_if(al_is_null(ipra), [&]() { return nullptr; }, [&]() { return al_at_c<2>(ipra); });
  const auto rm = xa_be_a64_ra_remat_nhr_ipra(
    air_l_fn0b,
    fast_ra_p,
    check_p,
    target,
    fn_lbl_map,
    xa_be_a64_nhr_resolve(nhr, air_l_fn0b, cmod, fast_ra_p),
    ipra_m,
    xa_be_a64_csp_mode_ok_p(cmod, fast_ra_p, fn_lbl_map)
  );
  const auto air_l_fn = al_nth(int64_t{0}, rm);
  const auto mir_res = al_nth(int64_t{1}, rm);
  const auto mfn = al_nth(int64_t{0}, mir_res);
  const auto vmap = al_nth(int64_t{1}, mir_res);
  const auto bmap = al_nth(int64_t{3}, mir_res);
  const auto clo_self_vids = al_nth(int64_t{4}, mir_res);
  const auto fscan = al_nth(int64_t{5}, mir_res);
  const auto call_use_m = xa_be_a64_ipra_patch_cuse(al_nth(int64_t{6}, mir_res), ipra_lbl_m);
  const auto ra_res = al_nth(int64_t{2}, rm);
  const auto ra_chk = al_if(al_truthy(check_p), [&]() { return xa_air_ra_check_result(mfn, target, ra_res); }, [&]() { return al_list(true, nullptr); });
  if (al_is_null(al_nth(int64_t{0}, ra_chk))) {
    return xa_air_err(al_cat("Post-RA check failed in ", al_cat(xa_air_fn_name(air_l_fn), al_cat(": ", xa_be_a64_join_errs(al_nth(int64_t{1}, ra_chk))))));
  } else {
    const auto fname = xa_air_fn_name(air_l_fn);
    const auto noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "noguard");
    const auto blks = xa_air_fn_blocks(air_l_fn);
    const auto nblks = xa_air_v_nblks(blks);
    const auto bl_res = xa_be_a64_reserve_blk_lbls(nblks, cmod);
    const auto blk_lbl_map = al_head(bl_res);
    const auto cmod1 = al_tail(bl_res);
    const auto loc_map = al_or(
      xa_air_ra_res_loc_vec(ra_res),
      [&]() -> AlVal {
        return xa_air_ra_res_loc_map(ra_res);
      }
    );
    const auto n_vregs = al_len(xa_air_ra_mfn_vregs(mfn));
    const auto use_cnt_m = al_cons(vmap, xa_be_a64_count_fn_uses_v(blks, nblks, vmap, n_vregs));
    const auto has_sw = al_nth(int64_t{2}, fscan);
    const auto has_fp = al_nth(int64_t{3}, fscan);
    const auto bjoin_m0 = xa_be_a64_build_bool_joins(blks, int64_t{0}, nblks, use_cnt_m, AlMap{});
    const auto bjoin_m = al_if((al_len(bjoin_m0) == int64_t{0}), [&]() { return nullptr; }, [&]() { return bjoin_m0; });
    const auto emit_ord0 = xa_be_a64_partition_cold_order_ex(
      xa_air_ra_res_order(ra_res),
      blks,
      bjoin_m,
      nullptr,
      nullptr
    );
    const auto emit_ord = al_head(xa_air_opt_loop_layout(emit_ord0, blks, bmap, nullptr, nullptr));
    const auto leaf_plan = xa_be_leaf_c_abi_plan(data_map);
    const auto leaf_cabi_p = (!al_is_null(leaf_plan));
    const auto fr0 = xa_be_a64_build_frame_with_scan(
      air_l_fn,
      mfn,
      ra_res,
      al_nth(int64_t{2}, mir_res),
      fscan,
      leaf_cabi_p
    );
    const auto em0r = xa_be_a64_emit_fn_body_ex(
      air_l_fn,
      ra_res,
      loc_map,
      vmap,
      fr0,
      target,
      clo_self_vids,
      fn_lbl_map,
      data_map,
      blk_lbl_map,
      bmap,
      use_cnt_m,
      bjoin_m,
      emit_ord,
      has_sw,
      cmod1,
      ev_p
    );
    const auto em0 = xa_be_a64_ev_strip_em(ev_p, em0r);
    const auto need_retry = al_and(
      xa_be_a64_fr_frameless_p(fr0),
      [&]() -> AlVal {
        return xa_be_a64_ir_uses_neg_fp_p(al_head(em0));
      }
    );
    const auto fr = [&]() -> AlVal {
      if (al_truthy(need_retry)) {
        return xa_be_a64_build_frame_with_scan(
          air_l_fn,
          mfn,
          ra_res,
          al_nth(int64_t{2}, mir_res),
          fscan,
          true
        );
      } else {
        return fr0;
      }
    }();
    const auto emr = [&]() -> AlVal {
      if (al_truthy(need_retry)) {
        return xa_be_a64_emit_fn_body_ex(
          air_l_fn,
          ra_res,
          loc_map,
          vmap,
          fr,
          target,
          clo_self_vids,
          fn_lbl_map,
          data_map,
          blk_lbl_map,
          bmap,
          use_cnt_m,
          bjoin_m,
          emit_ord,
          has_sw,
          cmod1,
          ev_p
        );
      } else {
        return em0r;
      }
    }();
    const auto em = al_if(al_truthy(need_retry), [&]() { return xa_be_a64_ev_strip_em(ev_p, emr); }, [&]() { return em0; });
    const auto safe_slot_min = [&]() -> AlVal {
      if (al_truthy(has_fp)) {
        return int64_t{0};
      } else if (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) {
        return xa_be_a64_fr_tmp3(fr);
      } else {
        return int64_t{-1000000000};
      }
    }();
    const auto isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr");
    const auto raw_mv_p = xa_air_int_fn_raw_mv_p(air_l_fn);
    const auto bp_lbls = xa_be_a64_bp_lbl_map(blks, int64_t{0}, nblks, blk_lbl_map, AlMap{});
    const auto ir_pre = al_if(al_truthy(isr_p), [&]() { return al_head(em); }, [&]() { return xa_be_a64_peep_pre(al_head(em)); });
    const auto ir_peep = [&]() -> AlVal {
      if (al_truthy(isr_p)) {
        return ir_pre;
      } else {
        return xa_be_a64_peephole_core_sv_bp(
          ir_pre,
          safe_slot_min,
          has_sw,
          call_use_m,
          sv_m,
          raw_mv_p,
          bp_lbls
        );
      }
    }();
    const auto ir_tco = al_if((al_truthy(isr_p) || al_truthy(raw_mv_p) || al_truthy(leaf_cabi_p)), [&]() { return ir_peep; }, [&]() { return xa_be_a64_peep_sibling_tco(ir_peep, fr, has_fp, sv_m); });
    const auto ir_rcs = al_if((al_truthy(isr_p) || al_truthy(leaf_cabi_p)), [&]() { return ir_tco; }, [&]() { return xa_be_a64_remap_callee_saved_ex(ir_tco, fr, clo_self_vids, has_fp, call_use_m, raw_mv_p); });
    const auto ir_dss = al_if(al_truthy(isr_p), [&]() { return ir_rcs; }, [&]() { return xa_be_a64_dead_slot_stores(ir_rcs, fr, safe_slot_min, has_fp); });
    const auto ir_trim = xa_be_a64_trim_frame(ir_dss, fr);
    const auto ir_ccsw = [&]() -> AlVal {
      if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
        return ir_trim;
      } else {
        return xa_be_a64_cold_call_sw_ex(
          ir_trim,
          fr,
          clo_self_vids,
          has_fp,
          call_use_m,
          raw_mv_p,
          al_tail(em)
        );
      }
    }();
    const auto sw_res = [&]() -> AlVal {
      if (al_truthy(isr_p) ||
        al_truthy(leaf_cabi_p) ||
        (al_truthy(raw_mv_p) &&
          al_truthy(xa_be_a64_ir_has_exact_op_p(
            ir_ccsw,
            sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224})
          )))) {
        return al_cons(ir_ccsw, al_tail(em));
      } else {
        return xa_be_a64_shrink_wrap(ir_ccsw, fr, noguard_p, has_fp, al_tail(em));
      }
    }();
    const auto ir_scm = al_if(al_truthy(isr_p), [&]() { return al_head(sw_res); }, [&]() { return xa_be_a64_peep_sink_cold_mov(al_head(sw_res)); });
    const auto ir_thr = xa_be_a64_peep_thread_jmps_late(ir_scm, bp_lbls);
    const auto has_vol = xa_be_a64_fn_has_vol_p(blks, int64_t{0}, nblks);
    const auto ir_post = al_if(al_truthy(isr_p), [&]() { return ir_thr; }, [&]() { return xa_be_a64_peep_post(ir_thr); });
    const auto ir_pair = [&]() -> AlVal {
      if (al_truthy(leaf_cabi_p)) {
        return ir_post;
      } else {
        return xa_be_a64_peep_pair_ldst_bp(
          ir_post,
          al_or(has_vol, [&]() -> AlVal { return isr_p; }),
          bp_lbls
        );
      }
    }();
    const auto ir_relo = al_if(al_truthy(isr_p), [&]() { return ir_pair; }, [&]() { return xa_be_a64_peep_final_reloads(ir_pair, safe_slot_min, nullptr); });
    const auto no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "no-tc");
    const auto single_ret_p = al_and(
      no_tc_p,
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(raw_mv_p)),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(xa_air_fn_rets(air_l_fn)) <= int64_t{1}),
              [&]() -> AlVal {
                return xa_be_a64_no_mv_fwd_blks_p(blks, int64_t{0}, nblks);
              }
            );
          }
        );
      }
    );
    const auto ir_pp = [&]() -> AlVal {
      if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
        return ir_relo;
      } else {
        return xa_be_a64_strip_sv_nomv(
          xa_be_a64_post_peep_ex(
            ir_relo,
            call_use_m,
            single_ret_p,
            raw_mv_p,
            safe_slot_min,
            al_or(has_vol, [&]() -> AlVal { return isr_p; })
          ),
          air_l_fn
        );
      }
    }();
    const auto new_cmod = al_tail(sw_res);
    const auto n_gc_slots = xa_be_a64_fr_n_tot(fr);
    const auto tot_bytes = xa_be_a64_fr_tot_below(fr);
    const auto ir_list = [&]() -> AlVal {
      if (al_truthy(isr_p) || al_truthy(leaf_cabi_p)) {
        return ir_pp;
      } else {
        return xa_be_a64_compact_raw_frame(
          ir_pp,
          no_tc_p,
          noguard_p,
          xa_be_a64_fr_counted_p(fr),
          has_fp,
          ipra_lbl_m
        );
      }
    }();
    const auto min_guard = al_if(al_truthy(xa_be_a64_fr_frameless_p(fr)), [&]() { return int64_t{0}; }, [&]() { return al_fx_add(tot_bytes, int64_t{16}); });
    const auto chk = [&]() -> AlVal {
      if (al_truthy(check_p)) {
        return xa_be_a64_check_ir_full(
          ir_list,
          xa_be_a64_fr_counted_p(fr),
          n_gc_slots,
          noguard_p,
          min_guard
        );
      } else {
        return al_cons(true, nullptr);
      }
    }();
    const auto dfin = xa_dws_a64_finish_fn(
      ir_list,
      al_tail(em),
      xa_be_a64_fn_lbl(fname, fn_lbl_map),
      air_l_fn,
      loc_map,
      vmap,
      fr,
      (!(al_eq(ir_rcs, ir_tco))),
      (!(al_eq(ir_list, ir_pp))),
      new_cmod,
      ev_p
    );
    if (al_is_null(al_head(chk))) {
      return xa_air_err(al_cat("Post-emission A64 IR check failed in ", al_cat(fname, al_cat(": ", xa_be_a64_join_errs(al_tail(chk))))));
    } else {
      return xa_air_ok(
        xa_be_a64_ev_payload(
          ev_p,
          al_head(dfin),
          al_tail(dfin),
          al_list(
            n_vregs,
            n_gc_slots,
            tot_bytes,
            xa_air_ra_res_mode(ra_res),
            al_if(al_truthy(leaf_cabi_p), [&]() { return xa_be_a64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr); }, [&]() { return nullptr; })
          ),
          std::vector<AlVal>{
            air_l_fn,
            mfn,
            ra_res,
            emit_ord,
            fn_lbl_map,
            al_head(emr),
            al_head(em),
            vmap,
            loc_map,
            blk_lbl_map,
            xa_be_a64_own_chain(
              ev_p,
              [&]() -> AlVal {
                if (al_truthy(ev_p)) {
                  return al_tail(xa_be_a64_ev_split(
                    al_head(emr),
                    int64_t{-1},
                    int64_t{-1},
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr
                  ));
                } else {
                  return nullptr;
                }
              }(),
              al_list(
                al_head(em),
                ir_pre,
                ir_peep,
                ir_tco,
                ir_rcs,
                ir_dss,
                ir_trim,
                ir_ccsw,
                al_head(sw_res),
                ir_scm,
                ir_thr,
                ir_post,
                ir_pair,
                ir_relo,
                ir_pp,
                ir_list
              )
            ),
            nullptr,
            fr,
          }
        )
      );
    }
  }
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`.
[[nodiscard]] AlVal xa_be_a64_compile_fn_with_tgt_sv(auto air_l_fn0, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto sv_m) {
  return xa_be_a64_compile_fn_with_tgt_ipra(
    air_l_fn0,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    sv_m,
    nullptr
  );
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
/// full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
[[nodiscard]] AlVal xa_be_a64_compile_fn_with_tgt(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target) {
  return xa_be_a64_compile_fn_with_tgt_sv(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    nullptr
  );
}

/// Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target.
[[nodiscard]] AlVal xa_be_a64_compile_fn_opts(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p) {
  return xa_be_a64_compile_fn_with_tgt(
    air_l_fn,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    xa_air_ra_target_a64()
  );
}

/// Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled.
[[nodiscard]] AlVal xa_be_a64_compile_fn(auto air_l_fn, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p) {
  return xa_be_a64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, true);
}

/// Build a lookup map from AIR module `(data name kind payload)` declarations.
[[nodiscard]] AlVal xa_be_a64_build_data_map_loop(auto entries, auto dm) {
  if (al_is_null(entries)) {
    return dm;
  } else {
    const auto d = al_head(entries);
    return xa_be_a64_build_data_map_loop(
      al_tail(entries),
      al_put(dm, al_str(al_nth(int64_t{0}, d)), al_list(al_str(al_nth(int64_t{1}, d)), al_nth(int64_t{2}, d)))
    );
  }
}

/// Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`.
// local
[[nodiscard]] AlVal xa_be_a64_compile_mod_loop_ipra(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto ipra, auto acc) {
  if (al_is_null(funcs)) {
    return xa_air_ok(al_list(al_reverse(acc), cmod));
  } else {
    const auto fn = al_head(funcs);
    const auto res = xa_be_a64_compile_fn_with_tgt_ipra(
      fn,
      fn_lbl_map,
      data_map,
      cmod,
      fast_ra_p,
      check_p,
      target,
      nullptr,
      ipra
    );
    if (al_truthy(xa_air_err_p(res))) {
      return res;
    } else {
      const auto payload = al_tail(res);
      const auto fn_ir = al_nth(int64_t{0}, payload);
      const auto cmod1 = al_nth(int64_t{1}, payload);
      const auto ipra1 = xa_be_a64_ipra_record(ipra, fn, fn_ir);
      return xa_be_a64_compile_mod_loop_ipra(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        cmod1,
        fast_ra_p,
        check_p,
        target,
        ipra1,
        al_cons(xa_be_a64_ipra_align(fn_ir, fn, ipra), acc)
      );
    }
  }
}

/// Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`.
[[nodiscard]] AlVal xa_be_a64_compile_mod_loop_with_tgt(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto target, auto acc) {
  return xa_be_a64_compile_mod_loop_ipra(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    target,
    xa_be_a64_ipra_init(funcs),
    acc
  );
}

/// Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once.
[[nodiscard]] AlVal xa_be_a64_compile_mod_loop_opts(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto check_p, auto acc) {
  return xa_be_a64_compile_mod_loop_with_tgt(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    fast_ra_p,
    check_p,
    xa_air_ra_target_a64(),
    acc
  );
}

/// Compile a module's functions sequentially with post-RA and post-emission checks enabled.
[[nodiscard]] AlVal xa_be_a64_compile_mod_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto fast_ra_p, auto acc) {
  return xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, true, acc);
}

/// Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation.
[[nodiscard]] AlVal xa_be_a64_cmod_chunk_init(auto mod, auto base_id) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  const auto nv = al_put(al_put(al_put(al_put(al_put(al_put(al_put(v, int64_t{5}, nullptr), int64_t{7}, nullptr), int64_t{9}, nullptr), int64_t{11}, nullptr), int64_t{12}, nullptr), int64_t{13}, nullptr), int64_t{23}, xa_dws_dbg_worker(al_at_c<23>(v), base_id));
  return al_cons(nullptr, al_cons(nullptr, al_cons(base_id, nv)));
}

/// Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`.
[[nodiscard]] AlVal xa_be_a64_cmod_merge_final(auto mod, auto new_id, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  const auto v1 = al_put(al_put(al_put(al_put(v, int64_t{6}, syms), int64_t{7}, symord), int64_t{8}, strs), int64_t{9}, strord);
  const auto v2 = al_put(al_put(al_put(al_put(v1, int64_t{10}, bigs), int64_t{11}, bigord), int64_t{12}, quos), int64_t{13}, data);
  return al_cons(nullptr, al_cons(nullptr, al_cons(new_id, al_put(v2, int64_t{5}, nullptr))));
}

/// Split the first `k` items off a work list to partition functions across parallel compiler workers.
[[nodiscard]] AlVal xa_be_a64_par_take_drop(auto xs, auto k, auto acc) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return al_cons(al_reverse(acc), xs);
  } else {
    return xa_be_a64_par_take_drop(al_tail(xs), (k - int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map.
[[nodiscard]] AlVal xa_be_a64_par_merge_intern(auto ord, auto tbl) {
  if (al_is_null(ord)) {
    return tbl;
  } else {
    const auto it = al_head(ord);
    const auto t0 = al_if(al_is_null(tbl), [&]() { return AlMap{}; }, [&]() { return tbl; });
    if (!(al_has(t0, al_tail(it)))) {
      return xa_be_a64_par_merge_intern(al_tail(ord), al_put(t0, al_tail(it), al_head(it)));
    } else {
      return xa_be_a64_par_merge_intern(al_tail(ord), t0);
    }
  }
}

/// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`.
[[nodiscard]] AlVal xa_be_a64_par_split_tasks_sv(auto funcs, auto k, auto nworkers, auto q, auto r, auto id0, auto id_step, auto cmod, auto fn_lbl_map, auto data_map, auto fast_ra_p, auto check_p, auto sv_m, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ck = (q + ((k < r) ? int64_t{1} : int64_t{0}));
    const auto pr = xa_be_a64_par_take_drop(funcs, ck, nullptr);
    const auto task = al_list(
      (id0 + ((k + int64_t{1}) * id_step)),
      al_head(pr),
      cmod,
      fn_lbl_map,
      data_map,
      fast_ra_p,
      check_p,
      sv_m
    );
    return xa_be_a64_par_split_tasks_sv(
      al_tail(pr),
      (k + int64_t{1}),
      nworkers,
      q,
      r,
      id0,
      id_step,
      cmod,
      fn_lbl_map,
      data_map,
      fast_ra_p,
      check_p,
      sv_m,
      al_cons(task, acc)
    );
  }
}

/// Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges.
[[nodiscard]] AlVal xa_be_a64_par_split_tasks(auto funcs, auto k, auto nworkers, auto q, auto r, auto id0, auto id_step, auto cmod, auto fn_lbl_map, auto data_map, auto fast_ra_p, auto check_p, auto acc) {
  return xa_be_a64_par_split_tasks_sv(
    funcs,
    k,
    nworkers,
    q,
    r,
    id0,
    id_step,
    cmod,
    fn_lbl_map,
    data_map,
    fast_ra_p,
    check_p,
    nullptr,
    acc
  );
}

/// Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists.
[[nodiscard]] AlVal xa_be_a64_par_compile_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto cmod = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto fast_ra_p = al_nth(int64_t{5}, task);
  const auto check_p = al_nth(int64_t{6}, task);
  const auto m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
  return xa_be_a64_compile_mod_loop_opts(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    fast_ra_p,
    check_p,
    nullptr
  );
}

/// Merge parallel worker IR lists and intern tables back into deterministic order.
[[nodiscard]] AlVal xa_be_a64_par_merge_res(auto res_vec, auto idx, auto nchunks, auto cmod, auto new_id, auto irs_rev, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  if (idx >= nchunks) {
    return xa_air_ok(
      al_list(
        al_reverse(irs_rev),
        xa_be_a64_cmod_merge_final(
          cmod,
          new_id,
          syms,
          symord,
          strs,
          strord,
          bigs,
          bigord,
          quos,
          data
        )
      )
    );
  } else {
    const auto cr = al_at(res_vec, idx);
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      const auto pl = al_tail(cr);
      const auto cirs = al_nth(int64_t{0}, pl);
      const auto cm = al_nth(int64_t{1}, pl);
      const auto csymord = xa_cmod_xcmsymord(cm);
      const auto cstrord = xa_cmod_xcmstrord(cm);
      const auto cbigord = xa_cmod_xcmbigord(cm);
      const auto cquos = xa_cmod_xcmquos(cm);
      const auto cdata = xa_cmod_xcmdata(cm);
      return xa_be_a64_par_merge_res(
        res_vec,
        al_fx_add(idx, int64_t{1}),
        nchunks,
        xa_dws_merge_dbg_cm(cmod, cm),
        new_id,
        xa_rev_prepend(cirs, irs_rev),
        xa_be_a64_par_merge_intern(csymord, syms),
        xa_append_fast(csymord, symord),
        xa_be_a64_par_merge_intern(cstrord, strs),
        xa_append_fast(cstrord, strord),
        xa_be_a64_par_merge_intern(cbigord, bigs),
        xa_append_fast(cbigord, bigord),
        xa_append_fast(cquos, quos),
        xa_append_fast(cdata, data)
      );
    }
  }
}

/// True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`).
[[nodiscard]] AlVal xa_be_a64_ev_has_body_lbl_p(auto iv, auto j, auto lim, auto tgt, auto seen) {
  if (j >= lim) {
    return nullptr;
  } else if (al_eq(al_head(al_at(iv, j)), al_sym("lbl"))) {
    if (al_equal(al_nth(int64_t{1}, al_at(iv, j)), tgt)) {
      return seen;
    } else {
      return xa_be_a64_ev_has_body_lbl_p(iv, al_fx_add(j, int64_t{1}), lim, tgt, seen);
    }
  } else {
    return xa_be_a64_ev_has_body_lbl_p(iv, al_fx_add(j, int64_t{1}), lim, tgt, true);
  }
}

/// Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`.
[[nodiscard]] AlVal xa_be_a64_ev_sw_join_scan(auto iv, auto j, auto lim, auto n) {
  if (j >= lim) {
    return nullptr;
  } else {
    const auto ins = al_at(iv, j);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("b"))) {
      return al_and(
        (al_fx_add(j, int64_t{1}) < n),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_head(al_at(iv, al_fx_add(j, int64_t{1}))), al_sym("lbl")),
            [&]() -> AlVal {
              return xa_be_a64_ev_has_body_lbl_p(
                iv,
                al_fx_add(j, int64_t{2}),
                al_if((al_fx_add(j, int64_t{256}) < n), [&]() { return al_fx_add(j, int64_t{256}); }, [&]() { return n; }),
                al_nth(int64_t{1}, ins),
                nullptr
              );
            }
          );
        }
      );
    } else if (al_truthy(al_member(op, sexp(al_sym("bl"), al_sym("blr"), al_sym("brk"), al_sym("ret"), al_sym("lbl")))) ||
      al_truthy(xa_be_a64_ev_br_p(ins))) {
      return nullptr;
    } else {
      return xa_be_a64_ev_sw_join_scan(iv, al_fx_add(j, int64_t{1}), lim, n);
    }
  }
}

/// True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`).
[[nodiscard]] AlVal xa_be_a64_ev_sw_join_p(auto iv, auto p, auto n) {
  return al_and(
    (p > int64_t{4}),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_be_a64_ev_stub_after_p(iv, al_fx_add(p, int64_t{1}), n)))),
        [&]() -> AlVal {
          return xa_be_a64_ev_sw_join_scan(
            iv,
            al_fx_add(p, int64_t{1}),
            al_if((al_fx_add(p, int64_t{100}) < n), [&]() { return al_fx_add(p, int64_t{100}); }, [&]() { return n; }),
            n
          );
        }
      );
    }
  );
}

/// Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`.
[[nodiscard]] AlVal xa_be_a64_ev_last_dup_loop(auto v, auto s, auto hi, auto fb) {
  const auto j = xa_be_a64_ev_last_nonaddr(v, s, hi);
  if (j < int64_t{0}) {
    return fb;
  } else if (al_truthy(al_member(al_head(al_at(v, j)), sexp(al_sym("mov-rr"), al_sym("fmov-dd"))))) {
    return xa_be_a64_ev_last_dup_loop(
      v,
      s,
      j,
      al_if((fb < int64_t{0}), [&]() { return j; }, [&]() { return fb; })
    );
  } else {
    return j;
  }
}

/// Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`.
[[nodiscard]] AlVal xa_be_a64_ev_hot_blks(auto ov, auto j, auto n, auto m) {
  if (j >= n) {
    return m;
  } else {
    const auto k = xa_be_a64_ev_pos_key(al_at(ov, j));
    return xa_be_a64_ev_hot_blks(
      ov,
      al_fx_add(j, int64_t{1}),
      n,
      al_if(al_is_pair(k), [&]() { return al_put(m, al_head(k), true); }, [&]() { return m; })
    );
  }
}

