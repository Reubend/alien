// [Alien pure view (cpp) | 148 fns, 0 structs | 0 effectful]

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
template <std::size_t I, typename C> inline auto al_at_c(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { std::tuple_size<D>::value; }) {
    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);
    else return AlVal{};
  } else { return al_at(c, static_cast<int64_t>(I)); }
}
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

[[nodiscard]] AlVal xa_be_leaf_nojt_arms(auto bs, auto i, auto valtbl, auto a64_p, auto acc);
[[nodiscard]] AlVal xa_be_leaf_nojt_bmap(auto bs, auto i, auto m);
[[nodiscard]] AlVal xa_be_leaf_nojt_succs(auto tm);
[[nodiscard]] AlVal xa_be_leaf_nojt_reach_p(auto bs, auto bmap, auto work, auto seen, auto target);
[[nodiscard]] AlVal xa_be_leaf_nojt_max_arms();
[[nodiscard]] AlVal xa_be_leaf_tag_seg(auto xs, auto old, auto ops, auto tag);
[[nodiscard]] AlVal xa_be_leaf_tag_seg_acc(auto xs, auto old, auto ops, auto tag, auto acc);
[[nodiscard]] AlVal xa_be_leaf_last(auto xs);
[[nodiscard]] AlVal xa_be_leaf_butlast(auto xs);
[[nodiscard]] AlVal xa_be_x64_leaf_push_list(auto cs, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_pop_rev(auto cs, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_spill_p(auto ins, auto mo);
[[nodiscard]] AlVal xa_be_x64_leaf_stk_p(auto ins, auto mo, auto win64_p);
[[nodiscard]] AlVal xa_be_x64_leaf_mir_mem_regs(auto ins, auto op, auto rmask, auto win64_p);
[[nodiscard]] AlVal xa_be_x64_leaf_unframe_exits(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_remap_stk_desc_loop(auto stk_desc, auto delta, auto body, auto code, auto isa, auto scratch, auto lbls, auto bail, auto pused, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_param_homes_loop(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto fr, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_chk_cls_loop(auto cls_list, auto tags, auto win64_p, auto l_slow, auto use_bias, auto acc);
[[nodiscard]] AlVal xa_be_leaf_has_op_blks(auto bs, auto i, auto ops);
[[nodiscard]] AlVal xa_be_leaf_has_op_insts(auto xs, auto i, auto ops);
[[nodiscard]] AlVal xa_be_leaf_addr_tag_p(auto tags);
[[nodiscard]] AlVal xa_be_x64_leaf_u_try_plain(auto c);
[[nodiscard]] AlVal xa_be_x64_leaf_u_try_opt(auto d, auto flbl, auto idx, auto td, auto untag_p);
[[nodiscard]] AlVal xa_be_leaf_win64_t2_p(auto td);
[[nodiscard]] AlVal xa_be_x64_leaf_u_assemble(auto c_sym, auto params, auto r, auto td, auto tags, auto stk_cls);
[[nodiscard]] AlVal xa_be_x64_leaf_final_ok_p(auto fast, auto d, auto tier, auto c_sym);
[[nodiscard]] AlVal xa_be_leaf_mir_cap_ok_p(auto fast, auto n);
[[nodiscard]] AlVal xa_be_leaf_prefix_eq_p(auto code, auto i, auto xs);
[[nodiscard]] AlVal xa_be_x64_leaf_final_scan(auto code, auto i, auto lbls, auto d, auto epi_n, auto bail, auto slow);
[[nodiscard]] AlVal xa_be_x64_leaf_g_early(auto rcode, auto slow, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_code_pushes(auto code, auto i, auto acc);
[[nodiscard]] AlVal xa_be_x64_leaf_code_alloc(auto code);
[[nodiscard]] AlVal xa_be_x64_leaf_code_alloc_at(auto code, auto i);
[[nodiscard]] AlVal xa_be_x64_leaf_epi_indep_p(auto code, auto p, auto rpushes, auto alloc);
[[nodiscard]] AlVal xa_be_x64_leaf_epi_pops_p(auto code, auto p, auto pushes, auto alloc);

/// Private bailout label of export c-sym (a dot label: never a symbol).
[[nodiscard]] AlVal xa_be_leaf_bail_lbl(auto c_sym) {
  return al_cat(".Lleaf_bail_", c_sym);
}

/// Local non-dot fast-body symbol of export c-sym.
[[nodiscard]] AlVal xa_be_leaf_fast_lbl(auto c_sym) {
  return al_cat("xa_lf_fast_", c_sym);
}

/// Local non-dot general-trampoline symbol of export c-sym.
[[nodiscard]] AlVal xa_be_leaf_slow_lbl(auto c_sym) {
  return al_cat("xa_lf_slow_", c_sym);
}

/// The data map handed to the backend by the clone compilers only: a symbol key no user data label can spell, so the
/// `no-tc` attribute alone (privileged runtime routines carry it too) never enables `leaf_bail` lowering.
[[nodiscard]] AlVal xa_be_leaf_ctx_data_map(auto c_sym, auto plan) {
  return al_put(AlMap{}, al_sym("xa-leaf-clone-ctx"), std::vector<AlVal>{al_sym("leaf-ctx"), c_sym, xa_be_leaf_bail_lbl(c_sym), plan});
}

/// lfn with the codegen-only `leaf-nojt` function attribute, added at the clone compile after the translation validator
/// and the `("no-tc" "noguard")` attribute check: the backends lower its switches of at most xa-be-leaf-nojt-max-arms
/// arms as compare chains instead of a jump table (whose table is cmod data the clone compile declines, and whose
/// indirect branch the clone MIR checks reject), so a small dense `case` still compiles to a register-only clone.
/// The attribute is added only while the jump-table switches of lfn total at most that many arms and none of them lies
/// on a CFG cycle, so the converted switches add at most one maximal switch's worth of chained compares per call (switches
/// that were compare chains already are unchanged); larger, more numerous or
/// looping switches keep their jump tables (and so the general path), where the chains would cost more than the entry
/// saves. a64-p picks the AArch64 jump-table rule. The clone stays subject to every independent MIR check.
[[nodiscard]] AlVal xa_be_leaf_nojt_fn(auto lfn, auto a64_p) {
  if (xa_be_leaf_nojt_arms(
    xa_air_fn_blocks(lfn),
    int64_t{0},
    xa_air_fn_valtbl(lfn),
    a64_p,
    int64_t{0}
  ) > xa_be_leaf_nojt_max_arms()) {
    return lfn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(lfn),
      xa_air_fn_params(lfn),
      xa_air_fn_rets(lfn),
      xa_air_fn_effects(lfn),
      xa_air_fn_caps(lfn),
      xa_air_fn_blocks(lfn),
      xa_air_fn_valtbl(lfn),
      xa_air_fn_valord(lfn),
      xa_air_fn_blkidx(lfn),
      al_cons("leaf-nojt", xa_air_fn_attrs(lfn))
    );
  }
}

/// Total arms of the jump-table switches in blocks i.. of bs (acc running), under the x86-64 or AArch64 rule; a
/// jump-table switch on a CFG cycle counts as over budget. Stops at the first excess, so at most 4 cycle walks run
/// (every jump-table switch has at least 4 arms).
[[nodiscard]] AlVal xa_be_leaf_nojt_arms(auto bs, auto i, auto valtbl, auto a64_p, auto acc) {
  if (i >= xa_air_v_nblks(bs)) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(bs, i);
    const auto tm = xa_air_blk_term(blk);
    const auto ji = [&]() -> AlVal {
      if ((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "switch")) {
        if (al_truthy(a64_p)) {
          return xa_be_a64_switch_jtbl_info(xa_air_term_args(tm), valtbl);
        } else {
          return xa_be_x64_switch_jtbl_info(xa_air_term_args(tm), valtbl);
        }
      } else {
        return nullptr;
      }
    }();
    const auto nacc = al_if(al_is_null(ji), [&]() { return acc; }, [&]() { return al_fx_add(acc, xa_list_len(al_nth(int64_t{4}, ji))); });
    if (nacc > xa_be_leaf_nojt_max_arms()) {
      return nacc;
    } else if ((!al_is_null(ji)) &&
      al_truthy(xa_be_leaf_nojt_reach_p(
        bs,
        xa_be_leaf_nojt_bmap(bs, int64_t{0}, AlMap{}),
        xa_be_leaf_nojt_succs(tm),
        AlMap{},
        xa_air_blk_name(blk)
      ))) {
      return al_fx_add(xa_be_leaf_nojt_max_arms(), int64_t{1});
    } else {
      return xa_be_leaf_nojt_arms(bs, al_fx_add(i, int64_t{1}), valtbl, a64_p, nacc);
    }
  }
}

/// Map block name -> index for blocks i.. of bs.
[[nodiscard]] AlVal xa_be_leaf_nojt_bmap(auto bs, auto i, auto m) {
  if (i >= xa_air_v_nblks(bs)) {
    return m;
  } else {
    return xa_be_leaf_nojt_bmap(
      bs,
      al_fx_add(i, int64_t{1}),
      al_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), i)
    );
  }
}

/// Successor block names of terminator tm (every jump, br and switch target; none for ret, trap or a missing term).
[[nodiscard]] AlVal xa_be_leaf_nojt_succs(auto tm) {
  if (al_is_null(tm)) {
    return nullptr;
  } else {
    return xa_air_ipa_fwd_names(xa_be_leaf_iv_term_refs(tm), nullptr);
  }
}

/// True when block target is reachable from the worklist of block names (seen: names already expanded). An unknown
/// name counts as reaching target, so a malformed CFG keeps the jump tables.
[[nodiscard]] AlVal xa_be_leaf_nojt_reach_p(auto bs, auto bmap, auto work, auto seen, auto target) {
  if (al_is_null(work)) {
    return nullptr;
  } else if (al_equal(al_head(work), target)) {
    return true;
  } else if (al_has(seen, al_head(work))) {
    return xa_be_leaf_nojt_reach_p(bs, bmap, al_tail(work), seen, target);
  } else if (!(al_has(bmap, al_head(work)))) {
    return true;
  } else {
    return xa_be_leaf_nojt_reach_p(
      bs,
      bmap,
      xa_append_fast(
        xa_be_leaf_nojt_succs(xa_air_blk_term(xa_air_v_blk_at(bs, al_get(bmap, al_head(work))))),
        al_tail(work)
      ),
      al_put(seen, al_head(work), true),
      target
    );
  }
}

/// True when air-fn carries the `leaf-nojt` attribute set by xa-be-leaf-nojt-fn.
[[nodiscard]] AlVal xa_be_leaf_nojt_p(auto air_fn) {
  return xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "leaf-nojt");
}

/// Most arms a `leaf-nojt` switch lowers as a compare chain, and most jump-table arms a clone may convert in total.
[[nodiscard]] AlVal xa_be_leaf_nojt_max_arms() {
  return int64_t{16};
}

/// Jump-table metadata ji (arms in slot 4) as a `leaf-nojt` fn sees it: nil (compare chain) for small switches.
[[nodiscard]] AlVal xa_be_leaf_nojt_jinfo(auto nojt, auto ji) {
  if (al_truthy(nojt) &&
    (!al_is_null(ji)) &&
    (xa_list_len(al_nth(int64_t{4}, ji)) <= xa_be_leaf_nojt_max_arms())) {
    return nullptr;
  } else {
    return ji;
  }
}

/// The clone context `#(leaf-ctx c-sym bail-lbl plan)` carried by data-map, or nil outside a clone compile.
[[nodiscard]] AlVal xa_be_leaf_ctx_of(auto data_map) {
  if (al_is_map(data_map) && al_has(data_map, al_sym("xa-leaf-clone-ctx"))) {
    const auto c = al_get(data_map, al_sym("xa-leaf-clone-ctx"));
    if (al_is_vec(c) &&
      (al_len(c) == int64_t{4}) &&
      al_eq(al_at_c<0>(c), al_sym("leaf-ctx")) &&
      al_is_str(al_at_c<2>(c))) {
      return c;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Lower `(trap "leaf_bail")` on x86-64: an unconditional `jmp .Lleaf_bail_<c-sym>` inside a clone context, else the
/// hard compiler error.
[[nodiscard]] AlVal xa_be_x64_leaf_bail_lower(auto data_map, auto st) {
  const auto c = xa_be_leaf_ctx_of(data_map);
  if (al_is_null(c)) {
    throw std::runtime_error(al_str("x86-64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context"));
  } else {
    return xa_be_x64_emit(al_list(int64_t{7}, al_at_c<2>(c)), st);
  }
}

/// Lower `(trap "leaf_bail")` on AArch64: `b .Lleaf_bail_<c-sym>` inside a clone context, else the hard error.
[[nodiscard]] AlVal xa_be_a64_leaf_bail_lower(auto data_map, auto st) {
  const auto c = xa_be_leaf_ctx_of(data_map);
  if (al_is_null(c)) {
    throw std::runtime_error(al_str("aarch64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context"));
  } else {
    return xa_be_a64_emit(al_list(al_sym("b"), al_at_c<2>(c)), st);
  }
}

/// Per-division identity tags (Section 3.4 (a)-(d); Sol R2-H1). Inside an explicit clone context ONLY, the selector tags
/// the division it just emitted (the newest `div-r`/`idiv-r`, resp. `sdiv`/`udiv`, between the code accumulator of st1
/// and the shared tail of st0) with `(xa-div name aloc bloc)`: the AIR division's SSA destination name, which keys the
/// validator's per-division witness record, and the resolved locations of its dividend and divisor operands
/// (`(gpr . r)`, `(mem . off)`, `(imm . word)`, or `(unk)`). The MIR verifier matches each MIR division to its own record
/// and binds the divisor and dividend registers to those locations; the clone drivers strip every tag before encoding,
/// and outside a clone context st1 is returned unchanged (ordinary codegen is byte-identical).
[[nodiscard]] AlVal xa_be_leaf_tag_div(auto data_map, auto ops, auto d0, auto aloc, auto bloc, auto st0, auto st1) {
  if (al_is_null(xa_be_leaf_ctx_of(data_map)) || al_is_null(d0)) {
    return st1;
  } else {
    return al_cons(xa_be_leaf_tag_seg(
      al_head(st1),
      al_head(st0),
      ops,
      al_list(al_sym("xa-div"), xa_air_v_dst_name(d0), aloc, bloc)
    ), al_tail(st1));
  }
}

/// Copy of the newest-first accumulator segment xs down to the shared tail old, the newest instruction whose opcode is
/// in ops gaining the trailing tag.
[[nodiscard]] AlVal xa_be_leaf_tag_seg(auto xs, auto old, auto ops, auto tag) {
  return xa_be_leaf_tag_seg_acc(xs, old, ops, tag, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_tag_seg_acc(auto xs, auto old, auto ops, auto tag, auto acc) {
  if (al_is_null(xs) || al_eq(xs, old)) {
    return xa_rev_prepend(acc, xs);
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), ops))) {
    return xa_rev_prepend(acc, al_cons(xa_append_fast(al_head(xs), al_list(tag)), al_tail(xs)));
  } else {
    return xa_be_leaf_tag_seg_acc(al_tail(xs), old, ops, tag, al_cons(al_head(xs), acc));
  }
}

/// Tag location of AIR operand op whose register / slot resolution is xloc (nil for an immediate).
[[nodiscard]] AlVal xa_be_leaf_op_tag_loc(auto op, auto xloc) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(op)) &&
    (!al_is_f64(xa_air_v_op_arg1(op)))) {
    return al_cons(al_sym("imm"), al_tail(xa_be_leaf_iv_word(xa_air_v_op_arg1(op))));
  } else if (al_is_pair(xloc) &&
    al_truthy(xa_be_x64_leaf_in_p(al_head(xloc), sexp(al_sym("gpr"), al_sym("mem")))) &&
    al_is_int(al_tail(xloc))) {
    return al_cons(al_head(xloc), al_tail(xloc));
  } else {
    return al_list(al_sym("unk"));
  }
}

/// x86-64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
[[nodiscard]] AlVal xa_be_x64_leaf_tag_div(auto data_map, auto d0, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto st0, auto st1) {
  if (al_is_null(xa_be_leaf_ctx_of(data_map))) {
    return st1;
  } else {
    return xa_be_leaf_tag_div(
      data_map,
      sexp(int64_t{65}, int64_t{66}, int64_t{238}),
      d0,
      xa_be_leaf_op_tag_loc(
        op_a,
        al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr); }, [&]() { return nullptr; })
      ),
      xa_be_leaf_op_tag_loc(
        op_b,
        al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr); }, [&]() { return nullptr; })
      ),
      st0,
      st1
    );
  }
}

/// AArch64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
[[nodiscard]] AlVal xa_be_a64_leaf_tag_div(auto data_map, auto d0, auto op_a, auto op_b, auto loc_map, auto vmap, auto fr, auto st0, auto st1) {
  if (al_is_null(xa_be_leaf_ctx_of(data_map))) {
    return st1;
  } else {
    return xa_be_leaf_tag_div(
      data_map,
      sexp(al_sym("sdiv"), al_sym("udiv"), al_sym("udiv32")),
      d0,
      xa_be_leaf_op_tag_loc(
        op_a,
        al_if(al_eq(xa_air_v_op_tag(op_a), al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr); }, [&]() { return nullptr; })
      ),
      xa_be_leaf_op_tag_loc(
        op_b,
        al_if(al_eq(xa_air_v_op_tag(op_b), al_sym("var")), [&]() { return xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr); }, [&]() { return nullptr; })
      ),
      st0,
      st1
    );
  }
}

/// True when x is a division identity tag `(xa-div name aloc bloc)`.
[[nodiscard]] AlVal xa_be_leaf_div_tag_p(auto x) {
  return (al_is_pair(x) &&
    al_eq(al_head(x), al_sym("xa-div")) &&
    (xa_list_len(x) == int64_t{4}) &&
    al_is_str(al_nth(int64_t{1}, x)) &&
    al_is_pair(al_nth(int64_t{2}, x)) &&
    al_is_pair(al_nth(int64_t{3}, x)));
}

/// Rebuilt AArch64 3-register instruction new keeping the division identity tag of the instruction old it replaces, so a
/// copy-propagation or move fold carries the identity to the MIR verifier (which re-proves the operand binding).
[[nodiscard]] AlVal xa_be_leaf_keep_div_tag(auto old, auto new_) {
  if ((xa_list_len(old) == int64_t{5}) &&
    al_truthy(xa_be_leaf_div_tag_p(al_nth(int64_t{4}, old)))) {
    return xa_append_fast(new_, al_list(al_nth(int64_t{4}, old)));
  } else {
    return new_;
  }
}

/// MIR list xs with every division identity tag removed (the instruction's last element), for final encoding.
[[nodiscard]] AlVal xa_be_leaf_strip_div_tags(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(al_head(xs))))) {
    return xa_be_leaf_strip_div_tags(al_tail(xs), al_cons(xa_be_leaf_butlast(al_head(xs)), acc));
  } else {
    return xa_be_leaf_strip_div_tags(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_be_leaf_last(al_tail(xs));
  }
}

[[nodiscard]] AlVal xa_be_leaf_butlast(auto xs) {
  return al_reverse(al_tail(al_reverse(xs)));
}

/// Build a descriptor (see the file header).
[[nodiscard]] AlVal xa_be_leaf_mk_desc(auto isa, auto abi, auto framed_p, auto raw_p, auto cs, auto n, auto saves) {
  return std::vector<AlVal>{al_sym("leaf-frame"), isa, abi, framed_p, raw_p, cs, n, saves};
}

/// Descriptor accessors.
[[nodiscard]] AlVal xa_be_leaf_desc_isa(auto d) {
  return al_at_c<1>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_abi(auto d) {
  return al_at_c<2>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_framed_p(auto d) {
  return al_at_c<3>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_raw_p(auto d) {
  return al_at_c<4>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_cs(auto d) {
  return al_at_c<5>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_n(auto d) {
  return al_at_c<6>(d);
}

[[nodiscard]] AlVal xa_be_leaf_desc_saves(auto d) {
  return al_at_c<7>(d);
}

/// The frameless Tier-1 descriptor (no frame, packed entry).
[[nodiscard]] AlVal xa_be_leaf_frameless_desc(auto isa, auto abi) {
  return xa_be_leaf_mk_desc(isa, abi, nullptr, nullptr, nullptr, int64_t{0}, nullptr);
}

/// Round n up to a multiple of 16.
[[nodiscard]] AlVal xa_be_leaf_align16(auto n) {
  return (al_fx_add(n, int64_t{15}) & int64_t{-16});
}

/// Raw-argument save slots `(kind reg off)` for the argument registers `args` (`(kind . reg)` in ABI order), the
/// first at offset `top - 8` and each next 8 bytes lower.
[[nodiscard]] AlVal xa_be_leaf_save_slots(auto args, auto top, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_save_slots(
      al_tail(args),
      al_fx_sub(top, int64_t{8}),
      al_cons(al_list(al_head(al_head(args)), al_tail(al_head(args)), al_fx_sub(top, int64_t{8})), acc)
    );
  }
}

/// Extract the Wave 4A-3 `"leaf-c-abi"` plan `#(leaf-c-abi cls-list tags td)` from data-map, or nil.
[[nodiscard]] AlVal xa_be_leaf_c_abi_plan(auto data_map) {
  const auto c = xa_be_leaf_ctx_of(data_map);
  const auto p = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return al_at_c<3>(c); });
  if (al_is_vec(p) && (al_len(p) == int64_t{4}) && al_eq(al_at_c<0>(p), al_sym("leaf-c-abi"))) {
    return p;
  } else {
    return nullptr;
  }
}

/// True when any entry `(idx class slot sz)` of `cls-list` is passed on the caller stack (`"stack"`).
[[nodiscard]] AlVal xa_be_leaf_cls_has_stack_p(auto cls_list) {
  if (al_is_null(cls_list)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(cls_list)), "stack")) {
    return true;
  } else {
    return xa_be_leaf_cls_has_stack_p(al_tail(cls_list));
  }
}

/// Count `(ngpr . nfpr)` register-passed arguments in `cls-list` (never counts `"stack"` entries).
[[nodiscard]] AlVal xa_be_leaf_cls_reg_counts(auto cls_list, auto ng, auto nf) {
  if (al_is_null(cls_list)) {
    return al_cons(ng, nf);
  } else {
    const auto cls = al_nth(int64_t{1}, al_head(cls_list));
    return xa_be_leaf_cls_reg_counts(
      al_tail(cls_list),
      al_if(al_equal(cls, "gpr"), [&]() { return al_fx_add(ng, int64_t{1}); }, [&]() { return ng; }),
      al_if(al_equal(cls, "fpr"), [&]() { return al_fx_add(nf, int64_t{1}); }, [&]() { return nf; })
    );
  }
}

/// x86-64 descriptor with explicit `force-frame-p` (mandatory for Wave 4A-3 stack-arg leaves): pushes `cs` after
/// `push rbp`, then `sub rsp, n` holding the raw-argument slots right below the pushed registers and the `spill`
/// bytes of private RA spill slots below them, with `(8 + 8k + n) % 16 == 8` so the body runs with `rsp % 16 == 0`.
[[nodiscard]] AlVal xa_be_x64_leaf_mk_desc_ex(auto abi, auto cs, auto raw_p, auto args, auto spill, auto force_frame_p) {
  const auto k = xa_list_len(cs);
  const auto saves = al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_save_slots(args, al_fx_sub(int64_t{0}, al_fx_mul(int64_t{8}, k)), nullptr); }, [&]() { return nullptr; });
  const auto base = al_fx_add(spill, al_fx_mul(int64_t{8}, xa_list_len(saves)));
  const auto pad = (al_fx_sub(int64_t{16}, (al_fx_add(al_fx_mul(int64_t{8}, k), base) & int64_t{15})) & int64_t{15});
  return xa_be_leaf_mk_desc(
    "x86-64",
    abi,
    al_or(
      raw_p,
      [&]() -> AlVal {
        return al_or(
          al_is_pair(cs),
          [&]() -> AlVal {
            return al_or((spill > int64_t{0}), [&]() -> AlVal { return force_frame_p; });
          }
        );
      }
    ),
    raw_p,
    cs,
    al_fx_add(base, pad),
    saves
  );
}

/// AArch64 descriptor with explicit `spill` and `force-frame-p`: `n` (16-aligned) holds the `<cs>` pair slots at
/// `[x29, #-16]`, ..., the raw-argument slots right below them, and the `spill` bytes of private RA spill slots below.
[[nodiscard]] AlVal xa_be_a64_leaf_mk_desc_ex(auto cs, auto raw_p, auto args, auto spill, auto force_frame_p) {
  const auto cs_bytes = al_fx_mul(int64_t{16}, al_shr(al_fx_add(xa_list_len(cs), int64_t{1}), int64_t{1}));
  const auto saves = al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_save_slots(args, al_fx_sub(int64_t{0}, cs_bytes), nullptr); }, [&]() { return nullptr; });
  const auto n = xa_be_leaf_align16(al_fx_add(cs_bytes, al_fx_add(al_fx_mul(int64_t{8}, xa_list_len(saves)), spill)));
  return xa_be_leaf_mk_desc(
    "aarch64",
    "aapcs64",
    al_or(
      raw_p,
      [&]() -> AlVal {
        return al_or(
          al_is_pair(cs),
          [&]() -> AlVal {
            return al_or((spill > int64_t{0}), [&]() -> AlVal { return force_frame_p; });
          }
        );
      }
    ),
    raw_p,
    cs,
    n,
    saves
  );
}

/// True when register r appears at most once in xs.
[[nodiscard]] AlVal xa_be_leaf_uniq_p(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_has(seen, al_head(xs))) {
    return nullptr;
  } else {
    return xa_be_leaf_uniq_p(al_tail(xs), al_put(seen, al_head(xs), true));
  }
}

/// True when every save slot of `saves` is 8-byte aligned, inside `[lo, hi)`, and pairwise disjoint (distinct
/// offsets of 8-byte slots), and names each `(kind . reg)` once.
[[nodiscard]] AlVal xa_be_leaf_saves_ok_p(auto saves, auto lo, auto hi, auto offs, auto regs) {
  if (al_is_null(saves)) {
    return true;
  } else {
    const auto s = al_head(saves);
    const auto off = al_nth(int64_t{2}, s);
    const auto key = al_cat(al_str(al_nth(int64_t{0}, s)), ":", al_str(al_nth(int64_t{1}, s)));
    return al_and(
      al_is_int(off),
      [&]() -> AlVal {
        return al_and(
          ((off & int64_t{7}) == int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              (off >= lo),
              [&]() -> AlVal {
                return al_and(
                  (al_fx_add(off, int64_t{8}) <= hi),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_has(offs, off))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_has(regs, key))),
                          [&]() -> AlVal {
                            return al_and(
                              (al_eq(al_nth(int64_t{0}, s), al_sym("g")) || al_eq(al_nth(int64_t{0}, s), al_sym("f"))),
                              [&]() -> AlVal {
                                return xa_be_leaf_saves_ok_p(
                                  al_tail(saves),
                                  lo,
                                  hi,
                                  al_put(offs, off, true),
                                  al_put(regs, key, true)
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
}

/// Allowed callee-saved GPRs of a framed leaf: SysV rbx/r12..r15, Win64 also rdi/rsi, AArch64 x19..x27 ONLY.
[[nodiscard]] AlVal xa_be_leaf_cs_allowed(auto isa, auto abi) {
  if (al_equal(isa, "aarch64")) {
    return sexp(
      int64_t{19},
      int64_t{20},
      int64_t{21},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27}
    );
  } else if (al_equal(abi, "win64")) {
    return sexp(
      int64_t{3},
      int64_t{6},
      int64_t{7},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15}
    );
  } else {
    return sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15});
  }
}

/// True when every element of xs is in ys.
[[nodiscard]] AlVal xa_be_leaf_subset_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_head(xs), ys))) {
    return xa_be_leaf_subset_p(al_tail(xs), ys);
  } else {
    return nullptr;
  }
}

/// Check a descriptor (Section 3.6): allowed unique callee-saved set, `n` within 4096 B (Win64 Tier 2 within
/// 1024 B, its live-qualified cap, swept natively up to N = 1016 B; Section 7.7), ISA alignment (x86-64 `(8k + n) % 16 == 0`; AArch64 `n % 16 == 0`), save slots disjoint and inside the
/// private allocation below the callee-saved area, a frameless descriptor carrying nothing.
[[nodiscard]] AlVal xa_be_leaf_desc_ok_p(auto d, auto tier) {
  const auto isa = xa_be_leaf_desc_isa(d);
  const auto abi = xa_be_leaf_desc_abi(d);
  const auto cs = xa_be_leaf_desc_cs(d);
  const auto n = xa_be_leaf_desc_n(d);
  const auto k = xa_list_len(cs);
  const auto cs_bytes = al_if(al_equal(isa, "aarch64"), [&]() { return al_fx_mul(int64_t{16}, al_shr(al_fx_add(k, int64_t{1}), int64_t{1})); }, [&]() { return al_fx_mul(int64_t{8}, k); });
  if (!(al_is_vec(d) &&
    al_eq(al_at_c<0>(d), al_sym("leaf-frame")) &&
    al_is_int(n) &&
    (n >= int64_t{0}))) {
    return nullptr;
  } else if (!al_truthy(xa_be_leaf_desc_framed_p(d))) {
    return (al_is_null(cs) &&
      (n == int64_t{0}) &&
      al_is_null(xa_be_leaf_desc_saves(d)) &&
      (!al_truthy(xa_be_leaf_desc_raw_p(d))));
  } else {
    return al_and(
      xa_be_leaf_subset_p(cs, xa_be_leaf_cs_allowed(isa, abi)),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_uniq_p(cs, AlMap{}),
          [&]() -> AlVal {
            return al_and(
              (n <= ((al_equal(abi, "win64") && (tier == int64_t{2})) ? int64_t{1024} : int64_t{4096})),
              [&]() -> AlVal {
                return al_and(
                  (al_equal(isa, "aarch64") ? ((n & int64_t{15}) == int64_t{0}) : ((al_fx_add(al_fx_mul(int64_t{8}, k), n) & int64_t{15}) == int64_t{0})),
                  [&]() -> AlVal {
                    return al_and(
                      (al_equal(isa, "aarch64") ? (n >= cs_bytes) : true),
                      [&]() -> AlVal {
                        return al_and(
                          al_or(
                            xa_be_leaf_desc_raw_p(d),
                            [&]() -> AlVal {
                              return al_is_null(xa_be_leaf_desc_saves(d));
                            }
                          ),
                          [&]() -> AlVal {
                            return xa_be_leaf_saves_ok_p(
                              xa_be_leaf_desc_saves(d),
                              al_if(al_equal(isa, "aarch64"), [&]() { return al_fx_sub(int64_t{0}, n); }, [&]() { return al_fx_sub(int64_t{0}, al_fx_add(cs_bytes, n)); }),
                              al_fx_sub(int64_t{0}, cs_bytes),
                              AlMap{},
                              AlMap{}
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
}

/// Raw-argument registers `(kind . reg)` of params on x86-64 in ABI order: SysV GPRs rdi..r9 and xmm0..7; Win64
/// positional slots rcx/rdx/r8/r9 or xmm<pos>.
[[nodiscard]] AlVal xa_be_x64_leaf_arg_regs(auto params, auto win64_p, auto pos, auto gi, auto fi, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto f64_p = al_equal(xa_be_x64_param_fty(al_head(params)), "f64");
    return xa_be_x64_leaf_arg_regs(
      al_tail(params),
      win64_p,
      al_fx_add(pos, int64_t{1}),
      al_if(al_truthy(f64_p), [&]() { return gi; }, [&]() { return al_fx_add(gi, int64_t{1}); }),
      al_if(al_truthy(f64_p), [&]() { return al_fx_add(fi, int64_t{1}); }, [&]() { return fi; }),
      al_cons([&]() -> AlVal {
        if (al_truthy(f64_p) && al_truthy(win64_p)) {
          return al_cons(al_sym("f"), pos);
        } else if (al_truthy(f64_p)) {
          return al_cons(al_sym("f"), fi);
        } else if (al_truthy(win64_p)) {
          return al_cons(al_sym("g"), al_nth(pos, sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9})));
        } else {
          return al_cons(al_sym("g"), al_nth(gi, sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9})));
        }
      }(), acc)
    );
  }
}

/// Store (`store-p`) or reload every raw-argument slot of saves (base rbp): `mov [rbp+off], r` / `movsd [rbp+off], x`.
[[nodiscard]] AlVal xa_be_x64_leaf_slot_moves(auto saves, auto store_p, auto acc) {
  if (al_is_null(saves)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(saves);
    const auto g_p = al_eq(al_nth(int64_t{0}, s), al_sym("g"));
    const auto r = al_nth(int64_t{1}, s);
    const auto off = al_nth(int64_t{2}, s);
    return xa_be_x64_leaf_slot_moves(
      al_tail(saves),
      store_p,
      al_cons([&]() -> AlVal {
        if (al_truthy(store_p) && al_truthy(g_p)) {
          return al_list(int64_t{3}, int64_t{5}, off, r);
        } else if (al_truthy(store_p)) {
          return al_list(int64_t{96}, int64_t{5}, off, r);
        } else if (al_truthy(g_p)) {
          return al_list(int64_t{2}, r, int64_t{5}, off);
        } else {
          return al_list(int64_t{95}, r, int64_t{5}, off);
        }
      }(), acc)
    );
  }
}

/// Framed prologue: `push rbp; mov rbp, rsp; push <cs_1..k>; [sub rsp, n]` then the Tier-2 raw-argument saves.
[[nodiscard]] AlVal xa_be_x64_leaf_prologue(auto d) {
  return xa_append_fast(
    xa_append_fast(
      al_list(al_list(int64_t{18}, int64_t{5}), al_list(int64_t{1}, int64_t{5}, int64_t{4})),
      xa_be_x64_leaf_push_list(xa_be_leaf_desc_cs(d), nullptr)
    ),
    xa_append_fast(
      al_if((xa_be_leaf_desc_n(d) > int64_t{0}), [&]() { return al_list(al_list(int64_t{12}, int64_t{4}, xa_be_leaf_desc_n(d))); }, [&]() { return nullptr; }),
      al_if(al_truthy(xa_be_leaf_desc_raw_p(d)), [&]() { return xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(d), true, nullptr); }, [&]() { return nullptr; })
    )
  );
}

/// `push r` for each register of cs, in order.
[[nodiscard]] AlVal xa_be_x64_leaf_push_list(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_leaf_push_list(al_tail(cs), al_cons(al_list(int64_t{18}, al_head(cs)), acc));
  }
}

/// Framed epilogue ending in `tail`: `[add rsp, n;] pop <cs_k..1>; pop rbp; tail`, with nothing after the last pop.
[[nodiscard]] AlVal xa_be_x64_leaf_epilogue(auto d, auto tail) {
  return xa_append_fast(
    al_if((xa_be_leaf_desc_n(d) > int64_t{0}), [&]() { return al_list(al_list(int64_t{11}, int64_t{4}, xa_be_leaf_desc_n(d))); }, [&]() { return nullptr; }),
    xa_append_fast(
      xa_be_x64_leaf_pop_rev(xa_be_leaf_desc_cs(d), nullptr),
      al_list(al_list(int64_t{19}, int64_t{5}), tail)
    )
  );
}

/// `pop r` for each register of cs, in reverse push order (the last pushed register is popped first).
[[nodiscard]] AlVal xa_be_x64_leaf_pop_rev(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xa_be_x64_leaf_pop_rev(al_tail(cs), al_cons(al_list(int64_t{19}, al_head(cs)), acc));
  }
}

/// The Tier-2 bailout stub: restore every raw argument, tear the frame down, and `jmp xa_lf_slow_<c-sym>`.
[[nodiscard]] AlVal xa_be_x64_leaf_bail_stub(auto d, auto c_sym) {
  return al_cons(al_list(int64_t{0}, xa_be_leaf_bail_lbl(c_sym)), xa_append_fast(
    xa_be_x64_leaf_slot_moves(xa_be_leaf_desc_saves(d), nullptr, nullptr),
    xa_be_x64_leaf_epilogue(d, al_list(int64_t{7}, xa_be_leaf_slow_lbl(c_sym)))
  ));
}

/// Replace every `ret` of the swept clone body with the framed epilogue (frameless bodies are returned unchanged).
[[nodiscard]] AlVal xa_be_x64_leaf_frame_rets(auto body, auto d, auto acc) {
  if (al_is_null(body)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_be_leaf_desc_framed_p(d)) && al_equal(al_head(body), al_list(int64_t{21}))) {
    return xa_be_x64_leaf_frame_rets(
      al_tail(body),
      d,
      xa_rev_prepend(xa_be_x64_leaf_epilogue(d, al_list(int64_t{21})), acc)
    );
  } else {
    return xa_be_x64_leaf_frame_rets(al_tail(body), d, al_cons(al_head(body), acc));
  }
}

/// The complete `xa_lf_fast_<c-sym>` body: label, prologue (framed), the raw-entry packing `pack` (Tier-2 raw
/// convention), the clone with framed returns, and the bailout stub for Tier 2 only.
[[nodiscard]] AlVal xa_be_x64_leaf_fast_body(auto c_sym, auto body, auto d, auto tier, auto pack) {
  return al_cons(al_list(int64_t{0}, xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(
    al_if(al_truthy(xa_be_leaf_desc_framed_p(d)), [&]() { return xa_be_x64_leaf_prologue(d); }, [&]() { return nullptr; }),
    xa_append_fast(
      pack,
      xa_append_fast(
        xa_be_x64_leaf_frame_rets(body, d, nullptr),
        al_if((tier == int64_t{2}), [&]() { return xa_be_x64_leaf_bail_stub(d, c_sym); }, [&]() { return nullptr; })
      )
    )
  ));
}

/// GPR mask a leaf may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, Win64 rax/rcx/rdx/r8..r11, plus the allowed
/// callee-saved set when cs-p (a framed leaf saves exactly the ones it uses).
[[nodiscard]] AlVal xa_be_x64_leaf_rmask(auto win64_p, auto cs_p) {
  return ((al_truthy(win64_p) ? int64_t{3847} : int64_t{4039}) | [&]() -> AlVal {
    if (al_truthy(cs_p)) {
      if (al_truthy(win64_p)) {
        return int64_t{61640};
      } else {
        return int64_t{61448};
      }
    } else {
      return int64_t{0};
    }
  }());
}

/// Bit of GPR r when allowed by rmask, else -1.
[[nodiscard]] AlVal xa_be_x64_leaf_rbit(auto r, auto rmask) {
  if (al_is_int(r) &&
    (r >= int64_t{0}) &&
    (r <= int64_t{15}) &&
    (!((rmask & al_shl(int64_t{1}, r)) == int64_t{0}))) {
    return al_shl(int64_t{1}, r);
  } else {
    return int64_t{-1};
  }
}

/// OR of the bits of the GPR operands of ins at positions ps (all allowed), or -1.
[[nodiscard]] AlVal xa_be_x64_leaf_rbits(auto ins, auto ps, auto rmask, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto b = xa_be_x64_leaf_rbit(al_nth(al_head(ps), ins), rmask);
    if (b < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xa_be_x64_leaf_rbits(ins, al_tail(ps), rmask, (acc | b));
    }
  }
}

/// True when every XMM operand of ins at positions ps passes `xa-be-x64-leaf-xmm-ok-p` (xmm0..5 only on Win64).
[[nodiscard]] AlVal xa_be_x64_leaf_xmms_ok_p(auto ins, auto ps, auto win64_p) {
  return al_or(
    al_is_null(ps),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_xmm_ok_p(al_nth(al_head(ps), ins), win64_p),
        [&]() -> AlVal {
          return xa_be_x64_leaf_xmms_ok_p(ins, al_tail(ps), win64_p);
        }
      );
    }
  );
}

/// True when x is an int32 displacement or immediate.
[[nodiscard]] AlVal xa_be_x64_leaf_i32_p(auto x) {
  return (al_is_int(x) &&
    (!al_is_f64(x)) &&
    (x >= int64_t{-2147483648}) &&
    (x <= int64_t{2147483647}));
}

/// Displacement of an indexed SIB form (optional 5th field, default 0).
[[nodiscard]] AlVal xa_be_x64_leaf_idx_disp(auto ins) {
  if (xa_list_len(ins) > int64_t{4}) {
    return al_nth(int64_t{4}, ins);
  } else {
    return int64_t{0};
  }
}

/// True when r may be a SIB index (never rsp = 4; r12 = 12 is valid with REX.X = 1 per Intel SDM Vol 2 Table 2-3).
[[nodiscard]] AlVal xa_be_x64_leaf_idx_ok_p(auto r) {
  return (al_is_int(r) && (!(al_equal(r, int64_t{4}))));
}

/// Audited x86-64 leaf MIR allowlist (Section 3.3): return the mask of GPRs ins names, or -1 to fail closed.
/// Register-only integer and scalar SSE2 forms over the allowed GPRs and XMMs; with mem-p the base+disp, indexed SIB
/// and scalar SSE foreign loads/stores of the catalogue (int32 displacements, index never rsp (r12 allowed via
/// REX.X=1), no gs:/fs:, no RIP-relative write); multiply / divide forms (`cqo`, `mul`, `imul`, `div`, `idiv`; never
/// `div r32` 238); branches only to clone labels (keys of lm, the bailout label included).
[[nodiscard]] AlVal xa_be_x64_leaf_mir_regs(auto ins, auto lm, auto rmask, auto win64_p, auto mo) {
  const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
  const auto mem_p = al_if(al_is_vec(mo), [&]() { return al_at_c<0>(mo); }, [&]() { return mo; });
  if (!al_is_int(op)) {
    return int64_t{-1};
  } else if (al_truthy(xa_be_x64_leaf_spill_p(ins, mo))) {
    if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{3})))) {
      return xa_be_x64_leaf_rbits(
        ins,
        al_if((op == int64_t{2}), [&]() { return sexp(int64_t{1}); }, [&]() { return sexp(int64_t{3}); }),
        rmask,
        int64_t{0}
      );
    } else if (op == int64_t{142}) {
      if (al_is_int(al_nth(int64_t{3}, ins))) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    } else if (al_truthy(xa_be_x64_leaf_xmms_ok_p(
      ins,
      al_if((op == int64_t{95}), [&]() { return sexp(int64_t{1}); }, [&]() { return sexp(int64_t{3}); }),
      win64_p
    ))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_stk_p(ins, mo, win64_p))) {
    if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{38}, int64_t{135})))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}), rmask, int64_t{0});
    } else if (al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{1}), win64_p))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(int64_t{0}, int64_t{21}, int64_t{51}, int64_t{191}, int64_t{267}, int64_t{52})
  ))) {
    return int64_t{0};
  } else if ((op == int64_t{5}) || (op == int64_t{6})) {
    if (al_is_str(al_nth(int64_t{1}, ins)) && al_has(lm, al_nth(int64_t{2}, ins))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if ((op == int64_t{7}) || (op == int64_t{8})) {
    if (al_has(lm, al_nth(int64_t{1}, ins))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (op == int64_t{14}) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{1},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{37},
      int64_t{56},
      int64_t{69},
      int64_t{77},
      int64_t{78},
      int64_t{189},
      int64_t{139},
      int64_t{163},
      int64_t{263}
    )
  ))) {
    return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}), rmask, int64_t{0});
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{4},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{31},
      int64_t{32},
      int64_t{33},
      int64_t{34},
      int64_t{35},
      int64_t{36},
      int64_t{57},
      int64_t{58},
      int64_t{61},
      int64_t{62},
      int64_t{67},
      int64_t{137},
      int64_t{183},
      int64_t{138},
      int64_t{207},
      int64_t{141},
      int64_t{63},
      int64_t{64},
      int64_t{65},
      int64_t{66},
      int64_t{266}
    )
  ))) {
    return xa_be_x64_leaf_rbits(
      ins,
      sexp(int64_t{1}),
      rmask,
      [&]() -> AlVal {
        if (al_truthy(xa_be_x64_leaf_in_p(
          op,
          sexp(
            int64_t{57},
            int64_t{58},
            int64_t{67},
            int64_t{63},
            int64_t{64},
            int64_t{65},
            int64_t{66}
          )
        ))) {
          return int64_t{7};
        } else {
          return int64_t{0};
        }
      }()
    );
  } else if (op == int64_t{148}) {
    return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}, int64_t{3}), rmask, int64_t{0});
  } else if (op == int64_t{76}) {
    return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}, int64_t{3}), rmask, int64_t{0});
  } else if (op == int64_t{140}) {
    return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}), rmask, int64_t{0});
  } else if (op == int64_t{145}) {
    if (al_truthy(xa_be_x64_leaf_in_p(al_nth(int64_t{1}, ins), sexp(int64_t{8}, int64_t{16}, int64_t{32})))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}, int64_t{3}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (op == int64_t{16}) {
    if (al_equal(al_nth(int64_t{2}, ins), "rt_val_t")) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{79}, int64_t{92})))) {
    if (al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{1}), win64_p))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (op == int64_t{80}) {
    if (al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{2}), win64_p))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{83},
      int64_t{86},
      int64_t{87},
      int64_t{88},
      int64_t{89},
      int64_t{90},
      int64_t{91},
      int64_t{94},
      int64_t{152},
      int64_t{168},
      int64_t{184},
      int64_t{185},
      int64_t{195},
      int64_t{116},
      int64_t{117}
    )
  ))) {
    if (al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{1}, int64_t{2}), win64_p))) {
      return int64_t{0};
    } else {
      return int64_t{-1};
    }
  } else if (!al_truthy(mem_p)) {
    return int64_t{-1};
  } else {
    return xa_be_x64_leaf_mir_mem_regs(ins, op, rmask, win64_p);
  }
}

/// True when ins is a private RA spill or reload in the clone's own frame: `mov r, [rbp+off]` (2), `mov [rbp+off], r`
/// (3), `mov qword [rbp+off], imm32` (142), `movsd x, [rbp+off]` (95) or `movsd [rbp+off], x` (96) with off an 8-aligned
/// negative slot of the RA spill range `[lo, hi)` carried by mode mo `#(mem-p lo hi [stk-desc])`.
[[nodiscard]] AlVal xa_be_x64_leaf_spill_p(auto ins, auto mo) {
  return al_and(
    al_is_vec(mo),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(ins),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto op = al_head(ins);
            const auto base = [&]() -> AlVal {
              if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{95})))) {
                return al_nth(int64_t{2}, ins);
              } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{96}, int64_t{142})))) {
                return al_nth(int64_t{1}, ins);
              } else {
                return int64_t{-1};
              }
            }();
            const auto off = [&]() -> AlVal {
              if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{95})))) {
                return al_nth(int64_t{3}, ins);
              } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{96}, int64_t{142})))) {
                return al_nth(int64_t{2}, ins);
              } else {
                return nullptr;
              }
            }();
            return (al_equal(base, int64_t{5}) &&
              al_is_int(off) &&
              (off < int64_t{0}) &&
              ((off & int64_t{7}) == int64_t{0}) &&
              (off >= al_at_c<1>(mo)) &&
              (al_fx_add(off, int64_t{8}) <= al_at_c<2>(mo)));
          }();
        }
      );
    }
  );
}

/// True when ins is a read-only Wave 4A-3 caller-stack load `[rbp + 16 + slot]` matching an entry of `stk-desc`
/// carried in slot 3 of mode mo (never a store; pair adjacency and exact home/bounds are checked by
/// `xa-be-leaf-prefix-ok-ex-p`).
[[nodiscard]] AlVal xa_be_x64_leaf_stk_p(auto ins, auto mo, auto win64_p) {
  return al_and(
    al_is_vec(mo),
    [&]() -> AlVal {
      return al_and(
        (al_len(mo) > int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_at_c<3>(mo)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(ins),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto op = al_head(ins);
                    const auto base = al_if(al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{38}, int64_t{95}, int64_t{135}))), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return int64_t{-1}; });
                    const auto disp = al_if(al_equal(base, int64_t{5}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return int64_t{-1}; });
                    const auto e = al_if((al_is_int(disp) && (disp >= int64_t{16})), [&]() { return xa_be_leaf_stk_entry(al_at_c<3>(mo), disp); }, [&]() { return nullptr; });
                    return al_and(
                      (!al_is_null(e)),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_eq(al_nth(int64_t{3}, e), al_sym("dead")))),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto tag = al_nth(int64_t{1}, e);
                              const auto home = al_nth(int64_t{3}, e);
                              if (al_equal(tag, "raw-f64")) {
                                if (al_is_pair(home) && al_eq(al_head(home), al_sym("mem"))) {
                                  return ((op == int64_t{2}) && al_equal(al_nth(int64_t{1}, ins), int64_t{11}));
                                } else {
                                  return al_and(
                                    (op == int64_t{95}),
                                    [&]() -> AlVal {
                                      return xa_be_x64_leaf_xmm_ok_p(al_nth(int64_t{1}, ins), win64_p);
                                    }
                                  );
                                }
                              } else if (al_equal(tag, "raw-i32") || al_equal(tag, "raw-u32")) {
                                return (op == int64_t{135});
                              } else if (al_equal(tag, "raw-bool")) {
                                return (op == int64_t{38});
                              } else {
                                return (op == int64_t{2});
                              }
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
        }
      );
    }
  );
}

/// Foreign-memory half of `xa-be-x64-leaf-mir-regs` (Section 3.3 MIR catalogue).
[[nodiscard]] AlVal xa_be_x64_leaf_mir_mem_regs(auto ins, auto op, auto rmask, auto win64_p) {
  if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(int64_t{2}, int64_t{38}, int64_t{135}, int64_t{143}, int64_t{245})
  ))) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{39}, int64_t{136}, int64_t{144})))) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{2}, ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{3}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (op == int64_t{142}) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(
      int64_t{40},
      int64_t{42},
      int64_t{44},
      int64_t{120},
      int64_t{187},
      int64_t{246},
      int64_t{247}
    )
  ))) {
    if (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}, int64_t{3}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    op,
    sexp(int64_t{41}, int64_t{43}, int64_t{45}, int64_t{188}, int64_t{248})
  ))) {
    if (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_x64_leaf_i32_p(xa_be_x64_leaf_idx_disp(ins)))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}, int64_t{2}, int64_t{3}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{95}, int64_t{114})))) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{1}), win64_p))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{96}, int64_t{115})))) {
    if (al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{3}), win64_p))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{1}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{196}, int64_t{197})))) {
    if (al_truthy(xa_be_x64_leaf_idx_ok_p(al_nth(int64_t{3}, ins))) &&
      al_truthy(xa_be_x64_leaf_i32_p(al_nth(int64_t{4}, ins))) &&
      al_truthy(xa_be_x64_leaf_in_p(
        al_nth(int64_t{5}, ins),
        sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
      )) &&
      al_truthy(xa_be_x64_leaf_xmms_ok_p(ins, sexp(int64_t{1}), win64_p))) {
      return xa_be_x64_leaf_rbits(ins, sexp(int64_t{2}, int64_t{3}), rmask, int64_t{0});
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Scan one block up to its first ret/jmp: `(successors . falls-through-p)`, 'fail on a branch outside lm. A branch
/// to the bailout label `bail` is an exit (the stub is appended later, only for Tier 2).
[[nodiscard]] AlVal xa_be_x64_leaf_u_succs(auto xs, auto lm, auto bail, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(acc, true);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_equal(op, int64_t{21})) {
      return al_cons(acc, nullptr);
    } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
      if (al_equal(al_nth(int64_t{1}, ins), bail)) {
        return al_cons(acc, nullptr);
      } else if (al_has(lm, al_nth(int64_t{1}, ins))) {
        return al_cons(al_cons(al_nth(int64_t{1}, ins), acc), nullptr);
      } else {
        return al_sym("fail");
      }
    } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
      if (al_equal(al_nth(int64_t{2}, ins), bail)) {
        return xa_be_x64_leaf_u_succs(al_tail(xs), lm, bail, acc);
      } else if (al_has(lm, al_nth(int64_t{2}, ins))) {
        return xa_be_x64_leaf_u_succs(al_tail(xs), lm, bail, al_cons(al_nth(int64_t{2}, ins), acc));
      } else {
        return al_sym("fail");
      }
    } else {
      return xa_be_x64_leaf_u_succs(al_tail(xs), lm, bail, acc);
    }
  }
}

/// Unreachable-MIR sweep: mark every block reachable from wl (branches and fallthrough; bailout jumps are exits);
/// 'fail when a reachable block falls off the end or branches outside the clone.
[[nodiscard]] AlVal xa_be_x64_leaf_u_reach(auto wl, auto bm, auto nxt, auto lm, auto bail, auto seen) {
  if (al_is_null(wl)) {
    return seen;
  } else if (al_truthy(al_get(seen, al_head(wl)))) {
    return xa_be_x64_leaf_u_reach(al_tail(wl), bm, nxt, lm, bail, seen);
  } else if (!(al_has(bm, al_head(wl)))) {
    return al_sym("fail");
  } else {
    const auto sr = xa_be_x64_leaf_u_succs(al_get(bm, al_head(wl)), lm, bail, nullptr);
    if (al_eq(sr, al_sym("fail"))) {
      return al_sym("fail");
    } else if (al_truthy(al_tail(sr)) && (!(al_has(nxt, al_head(wl))))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_u_reach(
        xa_rev_prepend(
          al_head(sr),
          al_if(al_truthy(al_tail(sr)), [&]() { return al_cons(al_get(nxt, al_head(wl)), al_tail(wl)); }, [&]() { return al_tail(wl); })
        ),
        bm,
        nxt,
        lm,
        bail,
        al_put(seen, al_head(wl), true)
      );
    }
  }
}

/// Copy one reachable block up to its first ret/jmp (align16 padding kept after it), renaming branch targets through
/// lm (short branches widened), each instruction checked by `xa-be-x64-leaf-mir-regs`. Returns
/// `(rev-acc . used-mask)` or 'fail.
[[nodiscard]] AlVal xa_be_x64_leaf_u_emit_insts(auto xs, auto lm, auto rmask, auto win64_p, auto mem_p, auto dead, auto acc, auto used) {
  if (al_is_null(xs)) {
    return al_cons(acc, used);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_truthy(dead)) {
      return xa_be_x64_leaf_u_emit_insts(
        al_tail(xs),
        lm,
        rmask,
        win64_p,
        mem_p,
        true,
        [&]() -> AlVal {
          if (al_equal(ins, al_list(int64_t{51})) ||
            al_equal(ins, al_list(int64_t{191})) ||
            al_equal(ins, al_list(int64_t{267}))) {
            return al_cons(ins, acc);
          } else {
            return acc;
          }
        }(),
        used
      );
    } else {
      const auto m = xa_be_x64_leaf_mir_regs(ins, lm, rmask, win64_p, mem_p);
      if (m < int64_t{0}) {
        return al_sym("fail");
      } else if (al_equal(op, int64_t{21})) {
        return xa_be_x64_leaf_u_emit_insts(
          al_tail(xs),
          lm,
          rmask,
          win64_p,
          mem_p,
          true,
          al_cons(ins, acc),
          (used | m)
        );
      } else if (al_equal(op, int64_t{7}) || al_equal(op, int64_t{8})) {
        return xa_be_x64_leaf_u_emit_insts(
          al_tail(xs),
          lm,
          rmask,
          win64_p,
          mem_p,
          true,
          al_cons(al_list(int64_t{7}, al_get(lm, al_nth(int64_t{1}, ins))), acc),
          used
        );
      } else if (al_equal(op, int64_t{5}) || al_equal(op, int64_t{6})) {
        return xa_be_x64_leaf_u_emit_insts(
          al_tail(xs),
          lm,
          rmask,
          win64_p,
          mem_p,
          nullptr,
          al_cons(al_list(int64_t{5}, al_nth(int64_t{1}, ins), al_get(lm, al_nth(int64_t{2}, ins))), acc),
          used
        );
      } else {
        return xa_be_x64_leaf_u_emit_insts(
          al_tail(xs),
          lm,
          rmask,
          win64_p,
          mem_p,
          nullptr,
          al_cons(ins, acc),
          (used | m)
        );
      }
    }
  }
}

/// Emit the swept blocks in layout order under their clone labels: `(rev-acc . used-mask)` or 'fail.
[[nodiscard]] AlVal xa_be_x64_leaf_u_emit_blks(auto blks, auto seen, auto lm, auto rmask, auto win64_p, auto mem_p, auto acc, auto used) {
  if (al_is_null(blks)) {
    return al_cons(acc, used);
  } else if (al_is_null(al_get(seen, al_head(al_head(blks))))) {
    return xa_be_x64_leaf_u_emit_blks(al_tail(blks), seen, lm, rmask, win64_p, mem_p, acc, used);
  } else {
    const auto r = xa_be_x64_leaf_u_emit_insts(
      al_tail(al_head(blks)),
      lm,
      rmask,
      win64_p,
      mem_p,
      nullptr,
      al_cons(al_list(int64_t{0}, al_get(lm, al_head(al_head(blks)))), acc),
      used
    );
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_u_emit_blks(
        al_tail(blks),
        seen,
        lm,
        rmask,
        win64_p,
        mem_p,
        al_head(r),
        al_tail(r)
      );
    }
  }
}

/// Number of branches to the bailout label left in the swept stream (Tier 2 iff positive).
[[nodiscard]] AlVal xa_be_leaf_bail_refs(auto xs, auto bail, auto n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_is_pair(al_head(xs)) &&
    ((al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{5}, int64_t{6}))) &&
        al_equal(al_nth(int64_t{2}, al_head(xs)), bail)) ||
      (al_truthy(xa_be_x64_leaf_in_p(al_head(al_head(xs)), sexp(int64_t{7}, int64_t{8}))) &&
        al_equal(al_nth(int64_t{1}, al_head(xs)), bail)))) {
    return xa_be_leaf_bail_refs(al_tail(xs), bail, al_fx_add(n, int64_t{1}));
  } else {
    return xa_be_leaf_bail_refs(al_tail(xs), bail, n);
  }
}

/// Callee-saved registers (in cs-order) whose bit is set in used.
[[nodiscard]] AlVal xa_be_leaf_used_cs(auto order, auto used, auto acc) {
  if (al_is_null(order)) {
    return al_reverse(acc);
  } else if (!((used & al_shl(int64_t{1}, al_head(order))) == int64_t{0})) {
    return xa_be_leaf_used_cs(al_tail(order), used, al_cons(al_head(order), acc));
  } else {
    return xa_be_leaf_used_cs(al_tail(order), used, acc);
  }
}

/// Strip the RA-emitted frame of a spilling clone body: `push rbp; mov rbp, rsp; [push imm;] [sub rsp, S]` at entry and
/// `mov rsp, rbp; pop rbp; ret` at every exit (the canonical leaf template replaces both). Returns `#(body h s)` with
/// the RA spill slots in `[-(h + s), -h)` (h = 8 with the header push), `#(xs 0 0)` for a frameless body, or 'fail.
[[nodiscard]] AlVal xa_be_x64_leaf_ra_unframe(auto xs) {
  if (!(al_is_pair(xs) && al_equal(al_head(xs), al_list(int64_t{18}, int64_t{5})))) {
    return std::vector<AlVal>{xs, int64_t{0}, int64_t{0}};
  } else if (!(al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{1}, int64_t{5}, int64_t{4})))) {
    return al_sym("fail");
  } else {
    const auto r1 = al_tail(al_tail(xs));
    const auto h = ((al_is_pair(r1) && al_is_pair(al_head(r1)) && al_equal(al_head(al_head(r1)), int64_t{20})) ? int64_t{8} : int64_t{0});
    const auto r2 = al_if((h == int64_t{8}), [&]() { return al_tail(r1); }, [&]() { return r1; });
    const auto s = [&]() -> AlVal {
      if (al_is_pair(r2) &&
        al_is_pair(al_head(r2)) &&
        al_equal(al_head(al_head(r2)), int64_t{12}) &&
        al_equal(al_nth(int64_t{1}, al_head(r2)), int64_t{4}) &&
        al_is_int(al_nth(int64_t{2}, al_head(r2)))) {
        return al_nth(int64_t{2}, al_head(r2));
      } else {
        return int64_t{0};
      }
    }();
    const auto r3 = al_if((s > int64_t{0}), [&]() { return al_tail(r2); }, [&]() { return r2; });
    if ((!((s & int64_t{7}) == int64_t{0})) || (s > int64_t{2048})) {
      return al_sym("fail");
    } else {
      return std::vector<AlVal>{xa_be_x64_leaf_unframe_exits(r3, nullptr), h, s};
    }
  }
}

/// Replace every `mov rsp, rbp; pop rbp; ret` exit with a plain `ret`.
[[nodiscard]] AlVal xa_be_x64_leaf_unframe_exits(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), al_list(int64_t{1}, int64_t{4}, int64_t{5})) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_nth(int64_t{1}, xs), al_list(int64_t{19}, int64_t{5})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_nth(int64_t{2}, xs), al_list(int64_t{21}))) {
    return xa_be_x64_leaf_unframe_exits(
      al_tail(al_tail(al_tail(xs))),
      al_cons(al_list(int64_t{21}), acc)
    );
  } else {
    return xa_be_x64_leaf_unframe_exits(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Remap the private negative RA spill slot offsets of a clone body into the descriptor's private spill area: a slot
/// `off < 0` of the RA frame (header h) moves to `off + h - 8k - 8 * nsaves` below the callee-saved pushes and the
/// raw-argument slots. Positive `[rbp + 16 + slot]` caller-stack argument loads are NEVER modified.
[[nodiscard]] AlVal xa_be_x64_leaf_remap_spills(auto xs, auto delta, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    return xa_be_x64_leaf_remap_spills(
      al_tail(xs),
      delta,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{95}))) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, ins)) &&
          (al_nth(int64_t{3}, ins) < int64_t{0})) {
          return al_list(
            op,
            al_nth(int64_t{1}, ins),
            int64_t{5},
            al_fx_add(al_nth(int64_t{3}, ins), delta)
          );
        } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{96}, int64_t{142}))) &&
          al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
          al_is_int(al_nth(int64_t{2}, ins)) &&
          (al_nth(int64_t{2}, ins) < int64_t{0})) {
          return al_list(
            op,
            int64_t{5},
            al_fx_add(al_nth(int64_t{2}, ins), delta),
            al_nth(int64_t{3}, ins)
          );
        } else {
          return ins;
        }
      }(), acc)
    );
  }
}

/// Minimum negative `[rbp + off]` spill offset used in xs (0 if none).
[[nodiscard]] AlVal xa_be_x64_leaf_min_neg_rbp(auto xs, auto mn) {
  if (al_is_null(xs)) {
    return mn;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto off = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{95}))) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
        al_is_int(al_nth(int64_t{3}, ins)) &&
        (al_nth(int64_t{3}, ins) < int64_t{0})) {
        return al_nth(int64_t{3}, ins);
      } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{96}, int64_t{142}))) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{5}) &&
        al_is_int(al_nth(int64_t{2}, ins)) &&
        (al_nth(int64_t{2}, ins) < int64_t{0})) {
        return al_nth(int64_t{2}, ins);
      } else {
        return int64_t{0};
      }
    }();
    return xa_be_x64_leaf_min_neg_rbp(
      al_tail(xs),
      al_if((off < mn), [&]() { return off; }, [&]() { return mn; })
    );
  }
}

/// True when x86-64 MIR list xs references private slot `[rbp + off]`.
[[nodiscard]] AlVal xa_be_x64_leaf_uses_rbp_off_p(auto xs, auto off) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    return al_or(
      al_and(
        xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{95})),
        [&]() -> AlVal {
          return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) && al_equal(al_nth(int64_t{3}, ins), off));
        }
      ),
      [&]() -> AlVal {
        return al_and(
          xa_be_x64_leaf_in_p(op, sexp(int64_t{3}, int64_t{96}, int64_t{142})),
          [&]() -> AlVal {
            return (al_equal(al_nth(int64_t{1}, ins), int64_t{5}) && al_equal(al_nth(int64_t{2}, ins), off));
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_x64_leaf_uses_rbp_off_p(al_tail(xs), off);
  }
}

/// Verify `stk-desc` matches every `"stack"` entry of canonical classifier `cls-list` paired with `tags` in exact order.
[[nodiscard]] AlVal xa_be_leaf_stk_desc_matches_cls_p(auto stk_desc, auto cls_list, auto tags) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return al_is_null(stk_desc);
  } else if (!(al_equal(al_nth(int64_t{1}, al_head(cls_list)), "stack"))) {
    return xa_be_leaf_stk_desc_matches_cls_p(stk_desc, al_tail(cls_list), al_tail(tags));
  } else if (al_is_null(stk_desc)) {
    return nullptr;
  } else {
    const auto c = al_head(cls_list);
    const auto e = al_head(stk_desc);
    return al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(e) == int64_t{4}),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_nth(int64_t{0}, e), al_fx_add(int64_t{16}, al_nth(int64_t{2}, c))),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{1}, e), al_head(tags)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_nth(int64_t{2}, e), al_nth(int64_t{3}, c)),
                      [&]() -> AlVal {
                        return xa_be_leaf_stk_desc_matches_cls_p(al_tail(stk_desc), al_tail(cls_list), al_tail(tags));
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

/// True when any entry of `stk-desc` already has register home `(gpr . r)`.
[[nodiscard]] AlVal xa_be_leaf_stk_has_gpr_p(auto stk_desc, auto r) {
  if (al_is_null(stk_desc)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{3}, al_head(stk_desc)), al_cons(al_sym("gpr"), r))) {
    return true;
  } else {
    return xa_be_leaf_stk_has_gpr_p(al_tail(stk_desc), r);
  }
}

/// Locate the exact straight-line entry caller-stack load of `disp` for `tg` into scratch register `scratch`:
/// returns the index right after the load (or `raw-i32` pair), or -1 if absent before any branch/label/terminator.
[[nodiscard]] AlVal xa_be_leaf_promo_find_load(auto code, auto i, auto disp, auto tg, auto isa, auto scratch) {
  if (i >= al_len(code)) {
    return int64_t{-1};
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto x64_p = al_equal(isa, "x86-64");
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (!al_is_pair(ins)) {
      return int64_t{-1};
    } else if ((i > int64_t{0}) &&
      al_equal(op, al_if(al_truthy(x64_p), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); }))) {
      return int64_t{-1};
    } else if (al_truthy(x64_p) &&
      al_equal(tg, "raw-i32") &&
      al_equal(ins, al_list(int64_t{135}, scratch, int64_t{5}, disp))) {
      if ((al_fx_add(i, int64_t{1}) < al_len(code)) &&
        al_equal(al_vec_ref(code, al_fx_add(i, int64_t{1})), al_list(int64_t{145}, int64_t{32}, scratch, scratch))) {
        return al_fx_add(i, int64_t{2});
      } else {
        return int64_t{-1};
      }
    } else if (al_truthy(x64_p) &&
      al_equal(tg, "raw-u32") &&
      al_equal(ins, al_list(int64_t{135}, scratch, int64_t{5}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if (al_truthy(x64_p) &&
      al_equal(tg, "raw-bool") &&
      al_equal(ins, al_list(int64_t{38}, scratch, int64_t{5}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if (al_truthy(x64_p) &&
      (!(al_equal(tg, "raw-i32"))) &&
      (!(al_equal(tg, "raw-u32"))) &&
      (!(al_equal(tg, "raw-bool"))) &&
      al_equal(ins, al_list(int64_t{2}, scratch, int64_t{5}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if ((!al_truthy(x64_p)) &&
      al_equal(tg, "raw-i32") &&
      al_equal(ins, al_list(al_sym("ldrsw-x"), scratch, int64_t{29}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if ((!al_truthy(x64_p)) &&
      al_equal(tg, "raw-u32") &&
      al_equal(ins, al_list(al_sym("ldr-w"), scratch, int64_t{29}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if ((!al_truthy(x64_p)) &&
      al_equal(tg, "raw-bool") &&
      al_equal(ins, al_list(al_sym("ldr-b"), scratch, int64_t{29}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if ((!al_truthy(x64_p)) &&
      (!(al_equal(tg, "raw-i32"))) &&
      (!(al_equal(tg, "raw-u32"))) &&
      (!(al_equal(tg, "raw-bool"))) &&
      al_equal(ins, al_list(al_sym("ldr-x"), scratch, int64_t{29}, disp))) {
      return al_fx_add(i, int64_t{1});
    } else if (al_truthy(xa_be_leaf_mir_term_p(ins, isa)) ||
      (!(al_is_null(xa_be_leaf_mir_br_lbl(ins, isa))))) {
      return int64_t{-1};
    } else {
      return xa_be_leaf_promo_find_load(code, al_fx_add(i, int64_t{1}), disp, tg, isa, scratch);
    }
  }
}

/// Skip 0..fuel straight-line in-place scratch tag-conversion ops starting at index j.
[[nodiscard]] AlVal xa_be_leaf_promo_skip_conv(auto code, auto j, auto isa, auto fuel) {
  if ((j >= al_len(code)) || (fuel <= int64_t{0})) {
    return j;
  } else if (al_truthy(al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_leaf_x64_r11_conv_p(al_vec_ref(code, j)); }, [&]() { return xa_be_leaf_a64_x16_conv_p(al_vec_ref(code, j)); }))) {
    return xa_be_leaf_promo_skip_conv(
      code,
      al_fx_add(j, int64_t{1}),
      isa,
      al_fx_sub(fuel, int64_t{1})
    );
  } else {
    return j;
  }
}

/// True when `ins` is a read-only frame-pointer load (`[rbp + disp]` on x86-64, `[x29, #disp]` on AArch64) into a
/// non-frame register. Every other instruction touching `rbp`/`rsp` (x86-64) or `x29`/`x30`/`sp` (AArch64), including
/// ANY private stack store (GPR, FPR, vector, narrow, wide, pair, immediate, indexed, push, RMW, or address-taking
/// `lea`/`add` of `rbp`/`x29`/`sp`), is rejected by `xa-be-leaf-promo-priv-store-p`.
[[nodiscard]] AlVal xa_be_leaf_promo_fp_load_p(auto ins, auto isa) {
  return al_and(
    al_is_pair(ins),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = al_head(ins);
        if (al_equal(isa, "x86-64")) {
          return al_and(
            xa_be_x64_leaf_in_p(op, sexp(int64_t{2}, int64_t{38}, int64_t{95}, int64_t{135})),
            [&]() -> AlVal {
              return (al_equal(al_nth(int64_t{2}, ins), int64_t{5}) &&
                al_is_int(al_nth(int64_t{3}, ins)) &&
                ((op == int64_t{95}) || (!(al_truthy(xa_be_leaf_x64_fp_sp_p(al_nth(int64_t{1}, ins)))))));
            }
          );
        } else {
          return al_and(
            xa_be_x64_leaf_in_p(
              op,
              sexp(
                al_sym("ldr-x"),
                al_sym("ldr-w"),
                al_sym("ldrsw-x"),
                al_sym("ldr-b"),
                al_sym("ldr-d"),
                al_sym("ldur-x"),
                al_sym("ldur-d")
              )
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_nth(int64_t{2}, ins), int64_t{29}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_int(al_nth(int64_t{3}, ins)),
                    [&]() -> AlVal {
                      return al_or(
                        xa_be_x64_leaf_in_p(op, sexp(al_sym("ldr-d"), al_sym("ldur-d"))),
                        [&]() -> AlVal {
                          return (!(al_truthy(xa_be_leaf_a64_fp_sp_p(al_nth(int64_t{1}, ins)))));
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      }();
    }
  );
}

/// True when `ins` is ANY private stack store or other forbidden frame/stack-pointer access (GPR, FPR, vector,
/// narrow, wide, pair, immediate, indexed, push/pop/call/probe, RMW, or address-taking `lea`/`add` of `rbp`/`rsp`/
/// `x29`/`x30`/`sp`): rejects promotion unconditionally with zero copy-tracking heuristics (Sol-R3-H1 / Opus-R3-L1).
[[nodiscard]] AlVal xa_be_leaf_promo_priv_store_p(auto ins, auto isa) {
  if (!al_is_pair(ins)) {
    return true;
  } else if (al_truthy(xa_be_leaf_promo_fp_load_p(ins, isa))) {
    return nullptr;
  } else if (al_equal(isa, "x86-64")) {
    return xa_be_leaf_x64_touches_fp_sp_p(ins);
  } else {
    return xa_be_leaf_a64_touches_fp_sp_p(ins);
  }
}

/// Update scratch-liveness across known leaf MIR instruction `ins`: returns `'keep`, `'kill` (writes `scratch`),
/// or `'bad` on any unknown opcode (fail closed). No copy-alias heuristics are needed because ANY reachable private
/// stack store after the promoted load rejects promotion unconditionally.
[[nodiscard]] AlVal xa_be_leaf_promo_step(auto ins, auto isa, auto scratch) {
  if (!al_is_pair(ins)) {
    return al_sym("bad");
  } else {
    const auto op = al_head(ins);
    if (al_equal(isa, "x86-64")) {
      if (!al_is_int(op)) {
        return al_sym("bad");
      } else if (al_truthy(xa_be_x64_leaf_in_p(
        op,
        sexp(
          int64_t{0},
          int64_t{5},
          int64_t{6},
          int64_t{7},
          int64_t{8},
          int64_t{21},
          int64_t{51},
          int64_t{191},
          int64_t{267},
          int64_t{10},
          int64_t{13},
          int64_t{22},
          int64_t{28},
          int64_t{91},
          int64_t{3},
          int64_t{39},
          int64_t{136},
          int64_t{144},
          int64_t{142},
          int64_t{41},
          int64_t{43},
          int64_t{45},
          int64_t{188},
          int64_t{248},
          int64_t{96},
          int64_t{115},
          int64_t{83},
          int64_t{86},
          int64_t{87},
          int64_t{88},
          int64_t{89},
          int64_t{90},
          int64_t{94},
          int64_t{95},
          int64_t{114},
          int64_t{116},
          int64_t{117},
          int64_t{152},
          int64_t{168},
          int64_t{184},
          int64_t{185},
          int64_t{195},
          int64_t{196},
          int64_t{197},
          int64_t{79},
          int64_t{92}
        )
      ))) {
        return al_sym("keep");
      } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{63}, int64_t{64}, int64_t{65}, int64_t{66})))) {
        if (al_equal(scratch, int64_t{0}) || al_equal(scratch, int64_t{2})) {
          return al_sym("kill");
        } else {
          return al_sym("keep");
        }
      } else if (op == int64_t{52}) {
        if (al_equal(scratch, int64_t{2})) {
          return al_sym("kill");
        } else {
          return al_sym("keep");
        }
      } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp(int64_t{76}, int64_t{140}, int64_t{145})))) {
        if (al_equal(al_nth(int64_t{2}, ins), scratch)) {
          return al_sym("kill");
        } else {
          return al_sym("keep");
        }
      } else if (al_truthy(xa_be_x64_leaf_in_p(
        op,
        sexp(
          int64_t{1},
          int64_t{2},
          int64_t{4},
          int64_t{11},
          int64_t{12},
          int64_t{14},
          int64_t{16},
          int64_t{23},
          int64_t{24},
          int64_t{25},
          int64_t{26},
          int64_t{27},
          int64_t{29},
          int64_t{30},
          int64_t{31},
          int64_t{32},
          int64_t{33},
          int64_t{34},
          int64_t{35},
          int64_t{36},
          int64_t{37},
          int64_t{38},
          int64_t{40},
          int64_t{42},
          int64_t{44},
          int64_t{56},
          int64_t{57},
          int64_t{58},
          int64_t{61},
          int64_t{62},
          int64_t{67},
          int64_t{69},
          int64_t{77},
          int64_t{78},
          int64_t{80},
          int64_t{120},
          int64_t{135},
          int64_t{137},
          int64_t{138},
          int64_t{139},
          int64_t{141},
          int64_t{143},
          int64_t{148},
          int64_t{163},
          int64_t{183},
          int64_t{187},
          int64_t{189},
          int64_t{207},
          int64_t{245},
          int64_t{246},
          int64_t{247},
          int64_t{266}
        )
      ))) {
        if (al_equal(al_nth(int64_t{1}, ins), scratch)) {
          return al_sym("kill");
        } else {
          return al_sym("keep");
        }
      } else {
        return al_sym("bad");
      }
    } else if (!al_is_sym(op)) {
      return al_sym("bad");
    } else if (al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("lbl"),
        al_sym("nop"),
        al_sym("ret"),
        al_sym("b"),
        al_sym("bcond"),
        al_sym("cbz"),
        al_sym("cbnz"),
        al_sym("tbz"),
        al_sym("tbnz"),
        al_sym("cmp-i"),
        al_sym("cmn-i"),
        al_sym("cmp-i12"),
        al_sym("cmn-i12"),
        al_sym("tst-bm"),
        al_sym("tst-bm0"),
        al_sym("ccmp-i"),
        al_sym("cmp-r"),
        al_sym("cmp-r-asr63"),
        al_sym("tst-r"),
        al_sym("cmp-r-lsl"),
        al_sym("cmp-r-lsr"),
        al_sym("cmp-r-asr"),
        al_sym("tst-r-lsl"),
        al_sym("tst-r-lsr"),
        al_sym("tst-r-asr"),
        al_sym("str-x"),
        al_sym("str-w"),
        al_sym("str-h"),
        al_sym("str-b"),
        al_sym("stur-x"),
        al_sym("stur-w"),
        al_sym("stur-h"),
        al_sym("stur-b"),
        al_sym("str-rx"),
        al_sym("str-rw"),
        al_sym("str-rh"),
        al_sym("str-rb"),
        al_sym("stp-off"),
        al_sym("ldr-d"),
        al_sym("ldr-s"),
        al_sym("ldur-d"),
        al_sym("ldur-s"),
        al_sym("str-d"),
        al_sym("str-s"),
        al_sym("stur-d"),
        al_sym("stur-s"),
        al_sym("ldr-rd"),
        al_sym("ldr-rs"),
        al_sym("str-rd"),
        al_sym("str-rs"),
        al_sym("fadd-d"),
        al_sym("fsub-d"),
        al_sym("fmul-d"),
        al_sym("fdiv-d"),
        al_sym("fsqrt-d"),
        al_sym("frintm-d"),
        al_sym("frintp-d"),
        al_sym("frintz-d"),
        al_sym("fmov-dd"),
        al_sym("fcvt-ds"),
        al_sym("fcvt-sd"),
        al_sym("fmadd-d"),
        al_sym("fmsub-d"),
        al_sym("fcmp-d"),
        al_sym("fcsel-d"),
        al_sym("fmov-dx"),
        al_sym("scvtf-dx")
      )
    ))) {
      return al_sym("keep");
    } else if (al_eq(op, al_sym("ldp-off"))) {
      if (al_equal(al_nth(int64_t{1}, ins), scratch) || al_equal(al_nth(int64_t{2}, ins), scratch)) {
        return al_sym("kill");
      } else {
        return al_sym("keep");
      }
    } else if (al_truthy(xa_be_x64_leaf_in_p(
      op,
      sexp(
        al_sym("mov-rr"),
        al_sym("movz"),
        al_sym("movn"),
        al_sym("movk"),
        al_sym("neg-r"),
        al_sym("mvn-r"),
        al_sym("clz"),
        al_sym("rbit"),
        al_sym("rev"),
        al_sym("rev32"),
        al_sym("add-i"),
        al_sym("sub-i"),
        al_sym("add-i12"),
        al_sym("sub-i12"),
        al_sym("ror-i32"),
        al_sym("ror-i64"),
        al_sym("ubfm"),
        al_sym("sbfm"),
        al_sym("and-bm"),
        al_sym("orr-bm"),
        al_sym("eor-bm"),
        al_sym("and-bm0"),
        al_sym("orr-bm0"),
        al_sym("eor-bm0"),
        al_sym("add-r"),
        al_sym("sub-r"),
        al_sym("and-r"),
        al_sym("bic-r"),
        al_sym("orr-r"),
        al_sym("orn-r"),
        al_sym("eor-r"),
        al_sym("mul"),
        al_sym("smulh"),
        al_sym("umulh"),
        al_sym("lslv"),
        al_sym("lsrv"),
        al_sym("asrv"),
        al_sym("rorv"),
        al_sym("rorv32"),
        al_sym("sdiv"),
        al_sym("udiv"),
        al_sym("madd"),
        al_sym("msub"),
        al_sym("add-r-lsl"),
        al_sym("add-r-lsr"),
        al_sym("add-r-asr"),
        al_sym("sub-r-lsl"),
        al_sym("sub-r-lsr"),
        al_sym("sub-r-asr"),
        al_sym("and-r-lsl"),
        al_sym("and-r-lsr"),
        al_sym("and-r-asr"),
        al_sym("orr-r-lsl"),
        al_sym("orr-r-lsr"),
        al_sym("orr-r-asr"),
        al_sym("eor-r-lsl"),
        al_sym("eor-r-lsr"),
        al_sym("eor-r-asr"),
        al_sym("adds-r"),
        al_sym("subs-r"),
        al_sym("adds-i"),
        al_sym("subs-i"),
        al_sym("adds-i12"),
        al_sym("subs-i12"),
        al_sym("csel"),
        al_sym("csinc"),
        al_sym("csinv"),
        al_sym("csneg"),
        al_sym("cset"),
        al_sym("adr-ldr-x"),
        al_sym("fmov-xd"),
        al_sym("ldr-x"),
        al_sym("ldr-w"),
        al_sym("ldrsw-x"),
        al_sym("ldr-h"),
        al_sym("ldrsh-x"),
        al_sym("ldr-b"),
        al_sym("ldrsb-x"),
        al_sym("ldur-x"),
        al_sym("ldur-w"),
        al_sym("ldursw-x"),
        al_sym("ldur-h"),
        al_sym("ldursh-x"),
        al_sym("ldur-b"),
        al_sym("ldursb-x"),
        al_sym("ldr-rx"),
        al_sym("ldr-rw"),
        al_sym("ldr-rh"),
        al_sym("ldr-rb"),
        al_sym("ldrsw-rx"),
        al_sym("ldrsh-rx"),
        al_sym("ldrsb-rx")
      )
    ))) {
      if (al_equal(al_nth(int64_t{1}, ins), scratch)) {
        return al_sym("kill");
      } else {
        return al_sym("keep");
      }
    } else {
      return al_sym("bad");
    }
  }
}

/// Forward CFG walk from `j1` (right after a promoted candidate load + in-place conversions): visits EVERY instruction
/// reachable from `j1` (never stopping on scratch kill), rejects immediately on ANY private stack store (GPR, FPR,
/// vector, narrow, wide, pair, immediate, indexed, push, RMW, or any non-load access to `rbp`/`rsp`/`x29`/`x30`/`sp`)
/// or any unknown opcode / bad branch / fall-off, and requires `scratch` to actually be read before overwrite on at
/// least one path (blocking omitted/dead stores).
[[nodiscard]] AlVal xa_be_leaf_promo_walk(auto code, auto wl, auto isa, auto scratch, auto lbls, auto bail, auto seen, auto any_read) {
  if (al_is_null(wl)) {
    return any_read;
  } else {
    const auto i = al_head(al_head(wl));
    const auto live = al_tail(al_head(wl));
    const auto rest = al_tail(wl);
    const auto bit = (al_truthy(live) ? int64_t{2} : int64_t{1});
    if ((i < int64_t{0}) || (i >= al_len(code))) {
      return nullptr;
    } else {
      const auto old = al_if(al_has(seen, i), [&]() { return al_get(seen, i); }, [&]() { return int64_t{0}; });
      if (!((old & bit) == int64_t{0})) {
        return xa_be_leaf_promo_walk(code, rest, isa, scratch, lbls, bail, seen, any_read);
      } else {
        const auto seen1 = al_put(seen, i, (old | bit));
        const auto ins = al_vec_ref(code, i);
        const auto x64_p = al_equal(isa, "x86-64");
        const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
        if (!al_is_pair(ins)) {
          return nullptr;
        } else if (al_equal(op, al_if(al_truthy(x64_p), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); }))) {
          return xa_be_leaf_promo_walk(
            code,
            al_cons(al_cons(al_fx_add(i, int64_t{1}), live), rest),
            isa,
            scratch,
            lbls,
            bail,
            seen1,
            any_read
          );
        } else if (al_truthy(xa_be_leaf_promo_priv_store_p(ins, isa))) {
          return nullptr;
        } else {
          const auto rd_hit = al_and(
            live,
            [&]() -> AlVal {
              return al_if(al_truthy(x64_p), [&]() { return xa_be_x64_leaf_reads_reg_p(ins, scratch); }, [&]() { return xa_be_a64_leaf_reads_gpr_p(ins, scratch); });
            }
          );
          const auto ar1 = al_or(any_read, [&]() -> AlVal { return rd_hit; });
          const auto st = xa_be_leaf_promo_step(ins, isa, scratch);
          const auto live1 = al_and(live, [&]() -> AlVal { return al_eq(st, al_sym("keep")); });
          const auto l = xa_be_leaf_mir_br_lbl(ins, isa);
          const auto bail_p = ((!al_is_null(bail)) && al_equal(l, bail));
          if (al_eq(st, al_sym("bad"))) {
            return nullptr;
          } else if (al_truthy(xa_be_leaf_mir_term_p(ins, isa))) {
            if (al_is_null(l) || al_truthy(bail_p)) {
              return xa_be_leaf_promo_walk(code, rest, isa, scratch, lbls, bail, seen1, ar1);
            } else if (al_has(lbls, l)) {
              return xa_be_leaf_promo_walk(
                code,
                al_cons(al_cons(al_get(lbls, l), live1), rest),
                isa,
                scratch,
                lbls,
                bail,
                seen1,
                ar1
              );
            } else {
              return nullptr;
            }
          } else if (!al_is_null(l)) {
            if (al_truthy(bail_p)) {
              return xa_be_leaf_promo_walk(
                code,
                al_cons(al_cons(al_fx_add(i, int64_t{1}), live1), rest),
                isa,
                scratch,
                lbls,
                bail,
                seen1,
                ar1
              );
            } else if (al_has(lbls, l)) {
              return xa_be_leaf_promo_walk(
                code,
                al_cons(al_cons(al_fx_add(i, int64_t{1}), live1), al_cons(al_cons(al_get(lbls, l), live1), rest)),
                isa,
                scratch,
                lbls,
                bail,
                seen1,
                ar1
              );
            } else {
              return nullptr;
            }
          } else {
            return xa_be_leaf_promo_walk(
              code,
              al_cons(al_cons(al_fx_add(i, int64_t{1}), live1), rest),
              isa,
              scratch,
              lbls,
              bail,
              seen1,
              ar1
            );
          }
        }
      }
    }
  }
}

/// True iff a non-`raw-f64` spilled parameter whose RA slot disappeared from `code` is a genuine peephole-forwarded
/// scratch home: its exact caller-stack load into `scratch` sits in the straight-line entry prefix, NO private stack
/// store of any kind is reachable after the promoted load, and `scratch` is actually read before kill.
[[nodiscard]] AlVal xa_be_leaf_promo_forwarded_p(auto code, auto disp, auto tg, auto isa, auto scratch, auto lbls, auto bail) {
  const auto x64_p = al_equal(isa, "x86-64");
  const auto lbl0_p = ((al_len(code) > int64_t{0}) &&
    al_is_pair(al_at_c<0>(code)) &&
    al_equal(al_head(al_at_c<0>(code)), al_if(al_truthy(x64_p), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); })));
  const auto j0 = xa_be_leaf_promo_find_load(
    code,
    (al_truthy(lbl0_p) ? int64_t{1} : int64_t{0}),
    disp,
    tg,
    isa,
    scratch
  );
  if (j0 < int64_t{0}) {
    return nullptr;
  } else {
    const auto j1 = xa_be_leaf_promo_skip_conv(code, j0, isa, (al_truthy(x64_p) ? int64_t{4} : int64_t{3}));
    return xa_be_leaf_promo_walk(
      code,
      al_list(al_cons(j1, true)),
      isa,
      scratch,
      lbls,
      bail,
      AlMap{},
      nullptr
    );
  }
}

/// Remap any `(mem . ra-off)` spill homes in `stk-desc` by `delta` into final descriptor offsets; when a non-`raw-f64`
/// integer/bool/ptr RA spill slot was genuinely eliminated by peephole forwarding into scratch register `scratch`
/// (at most ONE promoted home per scratch register, ZERO reachable private stack stores after the promoted load, and
/// scratch actually read before kill), promote its exact home to `(gpr . scratch)`. Never promotes `raw-f64`.
[[nodiscard]] AlVal xa_be_leaf_remap_stk_desc_body_ex(auto stk_desc, auto delta, auto body, auto isa, auto scratch, auto bail) {
  const auto code = xa_air_list_to_vec(body);
  const auto lbls = xa_be_leaf_mir_labels(
    code,
    int64_t{0},
    al_if(al_equal(isa, "x86-64"), [&]() { return int64_t{0}; }, [&]() { return al_sym("lbl"); }),
    AlMap{}
  );
  const auto pused = xa_be_leaf_stk_has_gpr_p(stk_desc, scratch);
  return xa_be_leaf_remap_stk_desc_loop(
    stk_desc,
    delta,
    body,
    code,
    isa,
    scratch,
    lbls,
    bail,
    pused,
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_remap_stk_desc_loop(auto stk_desc, auto delta, auto body, auto code, auto isa, auto scratch, auto lbls, auto bail, auto pused, auto acc) {
  if (al_is_null(stk_desc)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(stk_desc);
    const auto disp = al_nth(int64_t{0}, e);
    const auto tg = al_nth(int64_t{1}, e);
    const auto h = al_nth(int64_t{3}, e);
    const auto promo = al_and(
      (!al_truthy(pused)),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(h),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_head(h), al_sym("mem")),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(tg, "raw-f64"))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(al_if(al_equal(isa, "x86-64"), [&]() { return xa_be_x64_leaf_uses_rbp_off_p(body, al_tail(h)); }, [&]() { return xa_be_a64_leaf_uses_fp_off_p(body, al_tail(h)); })))),
                      [&]() -> AlVal {
                        return xa_be_leaf_promo_forwarded_p(code, disp, tg, isa, scratch, lbls, bail);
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
    const auto h1 = [&]() -> AlVal {
      if (!(al_is_pair(h) && al_eq(al_head(h), al_sym("mem")))) {
        return h;
      } else if (al_truthy(promo)) {
        return al_cons(al_sym("gpr"), scratch);
      } else {
        return al_cons(al_sym("mem"), al_fx_add(al_tail(h), delta));
      }
    }();
    return xa_be_leaf_remap_stk_desc_loop(
      al_tail(stk_desc),
      delta,
      body,
      code,
      isa,
      scratch,
      lbls,
      bail,
      al_or(pused, [&]() -> AlVal { return promo; }),
      al_cons(al_list(disp, tg, al_nth(int64_t{2}, e), h1), acc)
    );
  }
}

/// x86-64 MIR clone of a unified leaf body with optional Wave 4A-3 caller-stack descriptor `stk-desc`.
[[nodiscard]] AlVal xa_be_x64_leaf_clone_u_ex(auto u_ir, auto flbl, auto c_sym, auto fixr, auto win64_p, auto cs_p, auto mem_p, auto spill_p, auto stk_desc) {
  const auto ir = xa_norm_insts(u_ir);
  const auto bail = xa_be_leaf_bail_lbl(c_sym);
  const auto stk_p = al_is_pair(stk_desc);
  const auto uf = al_if((al_is_pair(ir) && al_equal(al_head(ir), al_list(int64_t{0}, flbl))), [&]() { return xa_be_x64_leaf_ra_unframe(xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_tail(ir), nullptr), nullptr)); }, [&]() { return al_sym("fail"); });
  const auto body0 = [&]() -> AlVal {
    if (al_eq(uf, al_sym("fail")) ||
      ((!al_truthy(spill_p)) && (!al_truthy(stk_p)) && (al_at_c<2>(uf) > int64_t{0}))) {
      return al_sym("fail");
    } else {
      return al_at_c<0>(uf);
    }
  }();
  const auto mo = [&]() -> AlVal {
    if (al_eq(uf, al_sym("fail"))) {
      return mem_p;
    } else if ((al_at_c<2>(uf) > int64_t{0}) || al_truthy(stk_p)) {
      return std::vector<AlVal>{
        mem_p,
        al_fx_sub(int64_t{0}, al_fx_add(al_at_c<1>(uf), al_at_c<2>(uf))),
        al_fx_sub(int64_t{0}, al_at_c<1>(uf)),
        stk_desc,
      };
    } else {
      return mem_p;
    }
  }();
  const auto lm0 = [&]() -> AlVal {
    if (al_eq(body0, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_label_map(
        body0,
        flbl,
        al_cat(".Llf_", al_cat(c_sym, "_")),
        AlMap{},
        AlMap{}
      );
    }
  }();
  const auto lm = al_if((al_eq(lm0, al_sym("fail")) || al_has(lm0, bail)), [&]() { return al_sym("fail"); }, [&]() { return al_put(lm0, bail, bail); });
  const auto tails = al_if(al_eq(lm, al_sym("fail")), [&]() { return nullptr; }, [&]() { return al_put(xa_be_x64_leaf_label_tails(body0, AlMap{}), bail, al_list(al_list(int64_t{21}))); });
  const auto sh = al_if((al_eq(lm, al_sym("fail")) || al_truthy(xa_be_x64_leaf_refs_p(body0, flbl))), [&]() { return al_sym("fail"); }, [&]() { return xa_be_x64_leaf_strip_head(body0, fixr, nullptr, nullptr, tails); });
  const auto body = al_if(al_eq(sh, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return al_tail(sh); });
  const auto blks = al_if(al_eq(body, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_split(body, flbl, nullptr, nullptr); });
  const auto seen = [&]() -> AlVal {
    if (al_eq(body, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_u_reach(
        al_list(flbl),
        xa_be_x64_leaf_blk_map(blks, AlMap{}),
        xa_be_x64_leaf_next_map(blks, AlMap{}),
        lm,
        bail,
        AlMap{}
      );
    }
  }();
  const auto rmask = xa_be_x64_leaf_rmask(win64_p, cs_p);
  const auto r = [&]() -> AlVal {
    if (al_eq(seen, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_u_emit_blks(
        blks,
        seen,
        al_put(lm, flbl, al_cat(".Lleaf_", c_sym)),
        rmask,
        win64_p,
        mo,
        nullptr,
        int64_t{0}
      );
    }
  }();
  const auto fwd = al_if(al_eq(r, al_sym("fail")), [&]() { return nullptr; }, [&]() { return al_reverse(al_head(r)); });
  const auto mneg = al_if((al_truthy(stk_p) && (!(al_eq(r, al_sym("fail"))))), [&]() { return xa_be_x64_leaf_min_neg_rbp(fwd, int64_t{0}); }, [&]() { return int64_t{0}; });
  const auto spill1 = [&]() -> AlVal {
    if (!al_truthy(stk_p)) {
      if (al_eq(uf, al_sym("fail"))) {
        return int64_t{0};
      } else {
        return al_at_c<2>(uf);
      }
    } else if (mneg < int64_t{0}) {
      return al_fx_sub(al_fx_sub(int64_t{0}, al_at_c<1>(uf)), mneg);
    } else {
      return int64_t{0};
    }
  }();
  const auto h1 = [&]() -> AlVal {
    if (!al_truthy(stk_p)) {
      if (al_eq(uf, al_sym("fail"))) {
        return int64_t{0};
      } else {
        return al_at_c<1>(uf);
      }
    } else if (mneg < int64_t{0}) {
      return al_at_c<1>(uf);
    } else {
      return int64_t{0};
    }
  }();
  if ((!(al_eq(r, al_sym("fail")))) &&
    (al_truthy(spill_p) || (spill1 == int64_t{0})) &&
    al_truthy(xa_be_x64_leaf_ends_p(al_head(r))) &&
    ((!al_truthy(al_head(sh))) ||
      al_truthy(xa_be_x64_leaf_r11_dead_p(
        fwd,
        int64_t{11},
        al_put(xa_be_x64_leaf_label_tails(fwd, AlMap{}), bail, al_list(al_list(int64_t{21}))),
        AlMap{}
      )))) {
    return std::vector<AlVal>{
      fwd,
      ((xa_be_leaf_bail_refs(fwd, bail, int64_t{0}) > int64_t{0}) ? int64_t{2} : int64_t{1}),
      xa_be_leaf_used_cs(
        [&]() -> AlVal {
          if (al_truthy(win64_p)) {
            return sexp(
              int64_t{3},
              int64_t{6},
              int64_t{7},
              int64_t{12},
              int64_t{13},
              int64_t{14},
              int64_t{15}
            );
          } else {
            return sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15});
          }
        }(),
        al_tail(r),
        nullptr
      ),
      spill1,
      h1,
    };
  } else {
    return nullptr;
  }
}

/// True when every parameter has an admitted leaf C type (`i64`/`int`/`u64`/`c-ptr`/`i32`/`u32`/`bool`/`f64`).
[[nodiscard]] AlVal xa_be_leaf_c_params_ok_p(auto params) {
  if (al_is_null(params)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    return al_or(
      al_equal(fty, "f64"),
      [&]() -> AlVal {
        return al_or(al_equal(fty, "bool"), [&]() -> AlVal { return xa_be_x64_leaf_int_fty_p(fty); });
      }
    );
  }())) {
    return xa_be_leaf_c_params_ok_p(al_tail(params));
  } else {
    return nullptr;
  }
}

/// Unified x86-64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
/// signatures up to 16 total parameters via `xa-ffi-classify-args`.
[[nodiscard]] AlVal xa_be_x64_leaf_u_sig_p(auto params, auto ret_ty, auto win64_p) {
  return al_and(
    xa_be_x64_leaf_in_p(
      ret_ty,
      sexp("i64", "int", "u64", "i32", "u32", "bool", "void", "f64")
    ),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_c_params_ok_p(params),
        [&]() -> AlVal {
          return al_or(
            xa_be_x64_leaf_sig_ok_td_p(params, "i64", win64_p, int64_t{0}, int64_t{0}),
            [&]() -> AlVal {
              return (xa_list_len(params) <= int64_t{16});
            }
          );
        }
      );
    }
  );
}

/// Wave 4A-3 `"leaf-c-abi"` entry parameter split on x86-64 driven by `xa-ffi-classify-args`:
/// returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
[[nodiscard]] AlVal xa_be_x64_leaf_cabi_split(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto win64_p, auto reg_pairs, auto stk_loads) {
  if (al_is_null(params) || al_is_null(cls_list) || al_is_null(tags)) {
    return al_list(al_reverse(reg_pairs), al_reverse(stk_loads));
  } else {
    const auto p = al_head(params);
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    const auto sz = al_nth(int64_t{3}, e);
    const auto vid0 = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p));
    const auto vid = al_if(al_is_null(vid0), [&]() { return int64_t{-1}; }, [&]() { return vid0; });
    const auto live_p = al_and((vid >= int64_t{0}), [&]() -> AlVal { return xa_be_x64_live_vid_p(live_m, vid); });
    const auto loc = al_if(al_truthy(live_p), [&]() { return al_get(loc_map, vid); }, [&]() { return nullptr; });
    if (al_equal(cls, "gpr")) {
      const auto src = al_nth(slot, al_if(al_truthy(win64_p), [&]() { return sexp("rcx", "rdx", "r8", "r9"); }, [&]() { return sexp("rdi", "rsi", "rdx", "rcx", "r8", "r9"); }));
      return xa_be_x64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        win64_p,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, src), reg_pairs); }),
        stk_loads
      );
    } else if (al_equal(cls, "fpr")) {
      const auto src = al_nth(slot, sexp("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"));
      return xa_be_x64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        win64_p,
        al_if(al_is_null(loc), [&]() { return reg_pairs; }, [&]() { return al_cons(al_cons(loc, src), reg_pairs); }),
        stk_loads
      );
    } else if (al_equal(cls, "stack")) {
      return xa_be_x64_leaf_cabi_split(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        win64_p,
        reg_pairs,
        al_if(al_is_null(loc), [&]() { return stk_loads; }, [&]() { return al_cons(al_list(slot, sz, tg, loc), stk_loads); })
      );
    } else {
      throw std::runtime_error(al_str(al_cat("x64 leaf-c-abi: unexpected arg class: ", al_str(cls))));
    }
  }
}

/// Emit read-only per-tag caller-stack loads `[rbp + 16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.5, 3.8).
[[nodiscard]] AlVal xa_be_x64_leaf_cabi_load_stk(auto stk_loads, auto fr, auto st) {
  if (al_is_null(stk_loads)) {
    return st;
  } else {
    const auto it = al_head(stk_loads);
    const auto slot = al_nth(int64_t{0}, it);
    const auto tg = al_nth(int64_t{2}, it);
    const auto xloc = xa_be_x64_resolve_loc(al_nth(int64_t{3}, it), fr);
    const auto disp = al_fx_add(int64_t{16}, slot);
    const auto gpr_p = al_eq(al_head(xloc), al_sym("gpr"));
    const auto xmm_p = al_eq(al_head(xloc), al_sym("xmm"));
    const auto r = al_if(al_truthy(gpr_p), [&]() { return al_tail(xloc); }, [&]() { return int64_t{11}; });
    const auto st1 = [&]() -> AlVal {
      if (al_equal(tg, "raw-f64")) {
        if (al_truthy(xmm_p)) {
          return xa_be_x64_emit(al_list(int64_t{95}, al_tail(xloc), int64_t{5}, disp), st);
        } else {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, int64_t{11}, int64_t{5}, disp), _x_th_1);
          return xa_be_x64_store_gpr(xloc, int64_t{11}, _x_th_2);
        }
      } else if (al_equal(tg, "raw-i32")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{135}, int64_t{11}, int64_t{5}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{145}, int64_t{32}, r, int64_t{11}), _x_th_2);
          return xa_be_x64_emit(al_list(int64_t{34}, r, int64_t{3}), _x_th_3);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_x64_store_gpr(xloc, int64_t{11}, s0);
        }
      } else if (al_equal(tg, "raw-u32")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{135}, r, int64_t{5}, disp), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{34}, r, int64_t{3}), _x_th_2);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_x64_store_gpr(xloc, int64_t{11}, s0);
        }
      } else if (al_equal(tg, "raw-bool")) {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{38}, r, int64_t{5}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_be_x64_emit(al_list(int64_t{28}, r, r), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_be_x64_emit(al_list(int64_t{140}, "ne", r), _x_th_3);
          return xa_be_x64_emit(al_list(int64_t{141}, r), _x_th_4);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_x64_store_gpr(xloc, int64_t{11}, s0);
        }
      } else if (al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) {
        const auto s0 = xa_be_x64_emit(al_list(int64_t{2}, r, int64_t{5}, disp), st);
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_x64_store_gpr(xloc, int64_t{11}, s0);
        }
      } else {
        const auto s0 = [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = st;
          [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit(al_list(int64_t{2}, r, int64_t{5}, disp), _x_th_1);
          return xa_be_x64_emit(al_list(int64_t{34}, r, int64_t{3}), _x_th_2);
        }();
        if (al_truthy(gpr_p)) {
          return s0;
        } else {
          return xa_be_x64_store_gpr(xloc, int64_t{11}, s0);
        }
      }
    }();
    return xa_be_x64_leaf_cabi_load_stk(al_tail(stk_loads), fr, st1);
  }
}

/// Emit x86-64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[rbp + 16 + slot]` loads.
[[nodiscard]] AlVal xa_be_x64_emit_entry_params_leaf_c_abi(auto air_fn, [[maybe_unused]] auto ra_res, auto loc_map, auto vmap, auto fr, [[maybe_unused]] auto target, auto clo_self_vids, auto plan, auto st) {
  const auto params = xa_air_fn_params(air_fn);
  const auto live_m = xa_be_x64_fr_live_m(fr);
  const auto win64_p = xa_tgt_win64_abi_p(al_at_c<3>(plan));
  const auto sp = xa_be_x64_leaf_cabi_split(
    params,
    al_at_c<1>(plan),
    al_at_c<2>(plan),
    loc_map,
    vmap,
    live_m,
    win64_p,
    nullptr,
    nullptr
  );
  const auto reg_pairs = xa_append_fast(
    al_nth(int64_t{0}, sp),
    xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, nullptr)
  );
  const auto movs = al_if(al_is_null(reg_pairs), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_parcopy_fr(reg_pairs, fr); });
  if (al_is_pair(movs) && al_eq(al_head(movs), al_sym("err"))) {
    throw std::runtime_error(al_str(al_cat("x64 leaf-c-abi parcopy error: ", al_nth(int64_t{1}, movs))));
  } else {
    [[maybe_unused]] const auto _x_th_1 = st;
    [[maybe_unused]] const auto _x_th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, _x_th_1);
    return xa_be_x64_leaf_cabi_load_stk(al_nth(int64_t{1}, sp), fr, _x_th_2);
  }
}

/// Build the initial caller-stack descriptor `(disp tag sz home)` from exact RA locations for a `"leaf-c-abi"` clone:
/// `'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)` (never erased to `'reg`).
[[nodiscard]] AlVal xa_be_x64_leaf_param_homes(auto air_fn, auto plan, auto loc_map, auto vmap, auto fr) {
  return xa_be_x64_leaf_param_homes_loop(
    xa_air_fn_params(air_fn),
    al_at_c<1>(plan),
    al_at_c<2>(plan),
    loc_map,
    vmap,
    xa_be_x64_fr_live_m(fr),
    fr,
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_param_homes_loop(auto params, auto cls_list, auto tags, auto loc_map, auto vmap, auto live_m, auto fr, auto acc) {
  if (al_is_null(params) || al_is_null(cls_list) || al_is_null(tags)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    if (!(al_equal(al_nth(int64_t{1}, e), "stack"))) {
      return xa_be_x64_leaf_param_homes_loop(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        fr,
        acc
      );
    } else {
      const auto vid0 = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(al_head(params)));
      const auto vid = al_if(al_is_null(vid0), [&]() { return int64_t{-1}; }, [&]() { return vid0; });
      const auto loc = al_if(((vid >= int64_t{0}) && al_truthy(xa_be_x64_live_vid_p(live_m, vid))), [&]() { return al_get(loc_map, vid); }, [&]() { return nullptr; });
      const auto xloc = al_if(al_is_null(loc), [&]() { return nullptr; }, [&]() { return xa_be_x64_resolve_loc(loc, fr); });
      const auto home = [&]() -> AlVal {
        if (al_is_null(xloc)) {
          return al_sym("dead");
        } else if (al_eq(al_head(xloc), al_sym("mem"))) {
          return al_cons(al_sym("mem"), al_tail(xloc));
        } else if (al_eq(al_head(xloc), al_sym("gpr"))) {
          return al_cons(al_sym("gpr"), al_tail(xloc));
        } else if (al_eq(al_head(xloc), al_sym("xmm"))) {
          return al_cons(al_sym("fpr"), al_tail(xloc));
        } else {
          return al_sym("bad");
        }
      }();
      return xa_be_x64_leaf_param_homes_loop(
        al_tail(params),
        al_tail(cls_list),
        al_tail(tags),
        loc_map,
        vmap,
        live_m,
        fr,
        al_cons(al_list(al_fx_add(int64_t{16}, al_nth(int64_t{2}, e)), tg, al_nth(int64_t{3}, e), home), acc)
      );
    }
  }
}

/// Raw-argument register list `(kind . reg)` for Tier-2 `arg_save`, driven by `cls-list` (never saves `"stack"` slots).
[[nodiscard]] AlVal xa_be_x64_leaf_arg_regs_cls(auto cls_list, auto win64_p, auto acc) {
  if (al_is_null(cls_list)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(cls_list);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    return xa_be_x64_leaf_arg_regs_cls(
      al_tail(cls_list),
      win64_p,
      [&]() -> AlVal {
        if (al_equal(cls, "gpr")) {
          return al_cons(al_cons(al_sym("g"), al_nth(slot, al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); }))), acc);
        } else if (al_equal(cls, "fpr")) {
          return al_cons(al_cons(al_sym("f"), slot), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Register-passed tagged fixnum GPRs from `cls-list` and `tags` (excludes `"fpr"` and `"stack"` entries).
[[nodiscard]] AlVal xa_be_x64_leaf_fix_regs_cls(auto cls_list, auto tags, auto win64_p, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    const auto regs = al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); });
    return xa_be_x64_leaf_fix_regs_cls(
      al_tail(cls_list),
      al_tail(tags),
      win64_p,
      [&]() -> AlVal {
        if (al_equal(al_nth(int64_t{1}, e), "gpr") &&
          al_truthy(al_member(tg, sexp("tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32")))) {
          return al_cons(al_nth(al_nth(int64_t{2}, e), regs), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Count `tagged-61-signed` parameters in `tags` (for 2^60 bias amortization).
[[nodiscard]] AlVal xa_be_leaf_cnt_tag61(auto tags, auto n) {
  if (al_is_null(tags)) {
    return n;
  } else if (al_equal(al_head(tags), "tagged-61-signed")) {
    return xa_be_leaf_cnt_tag61(al_tail(tags), al_fx_add(n, int64_t{1}));
  } else {
    return xa_be_leaf_cnt_tag61(al_tail(tags), n);
  }
}

/// Classifier-driven x86-64 `c-sym` entry checks (register GPRs and read-only `[rsp + 8 + slot]` stack args) onto
/// reversed `acc`, branching `jne l-slow` immediately on failure while preserving `r11`, `rsp`, and all arg regs.
[[nodiscard]] AlVal xa_be_x64_leaf_chk_cls(auto cls_list, auto tags, auto win64_p, auto l_slow, auto acc) {
  const auto use_bias = (xa_be_leaf_cnt_tag61(tags, int64_t{0}) >= int64_t{2});
  const auto a0 = al_if(al_truthy(use_bias), [&]() { return al_cons(al_list(int64_t{4}, int64_t{10}, int64_t{1152921504606846976LL}), acc); }, [&]() { return acc; });
  return xa_be_x64_leaf_chk_cls_loop(cls_list, tags, win64_p, l_slow, use_bias, a0);
}

[[nodiscard]] AlVal xa_be_x64_leaf_chk_cls_loop(auto cls_list, auto tags, auto win64_p, auto l_slow, auto use_bias, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto cls = al_nth(int64_t{1}, e);
    const auto slot = al_nth(int64_t{2}, e);
    const auto tg = al_head(tags);
    const auto regs = al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); });
    const auto a1 = [&]() -> AlVal {
      if (al_equal(cls, "gpr")) {
        const auto reg = al_nth(slot, regs);
        if (al_truthy(use_bias) && al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{148}, int64_t{0}, reg, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{61}), _x_th_2);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_3);
        } else if (al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{34}, int64_t{0}, int64_t{3}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{36}, int64_t{0}, int64_t{3}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{27}, int64_t{0}, reg), _x_th_4);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_5);
        } else if (al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr") ||
          al_equal(tg, "raw-ptr56")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{1}, int64_t{0}, reg), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
            int64_t{35},
            int64_t{0},
            (al_equal(tg, "tagged-60-unsigned") ? int64_t{60} : int64_t{56})
          ), _x_th_2);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_3);
        } else {
          return acc;
        }
      } else if (al_equal(cls, "stack")) {
        const auto disp = al_fx_add(int64_t{8}, slot);
        if (al_truthy(use_bias) && al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{4}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{148}, int64_t{0}, int64_t{0}, int64_t{10}, int64_t{0}, int64_t{0}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{35}, int64_t{0}, int64_t{61}), _x_th_3);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_4);
        } else if (al_equal(tg, "tagged-61-signed")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{4}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{1}, int64_t{10}, int64_t{0}), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{34}, int64_t{10}, int64_t{3}), _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{36}, int64_t{10}, int64_t{3}), _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{27}, int64_t{10}, int64_t{0}), _x_th_5);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_6);
        } else if (al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr") ||
          al_equal(tg, "raw-ptr56")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{2}, int64_t{0}, int64_t{4}, disp), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
            int64_t{35},
            int64_t{0},
            (al_equal(tg, "tagged-60-unsigned") ? int64_t{60} : int64_t{56})
          ), _x_th_2);
          return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_3);
        } else {
          return acc;
        }
      } else {
        return acc;
      }
    }();
    return xa_be_x64_leaf_chk_cls_loop(
      al_tail(cls_list),
      al_tail(tags),
      win64_p,
      l_slow,
      use_bias,
      a1
    );
  }
}

/// Classifier-driven in-place register tagging for x86-64 `"leaf-c-abi"` (tags `"gpr"` regs in place; `"fpr"` and
/// `"stack"` entries are untouched).
[[nodiscard]] AlVal xa_be_x64_leaf_tag_cls(auto cls_list, auto tags, auto win64_p, auto acc) {
  if (al_is_null(cls_list) || al_is_null(tags)) {
    return acc;
  } else {
    const auto e = al_head(cls_list);
    const auto tg = al_head(tags);
    const auto regs = al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); });
    const auto a1 = [&]() -> AlVal {
      if (!(al_equal(al_nth(int64_t{1}, e), "gpr"))) {
        return acc;
      } else {
        const auto reg = al_nth(al_nth(int64_t{2}, e), regs);
        if (al_equal(tg, "tagged-61-signed") ||
          al_equal(tg, "tagged-60-unsigned") ||
          al_equal(tg, "tagged-56-ptr")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), acc);
        } else if (al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) {
          return acc;
        } else if (al_equal(tg, "raw-bool")) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{141}, reg), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{28}, reg, reg), _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{140}, "ne", reg), _x_th_3);
          return al_cons(al_list(int64_t{141}, reg), _x_th_4);
        } else if (al_equal(tg, "raw-i32")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{145}, int64_t{32}, reg, reg), acc));
        } else if (al_equal(tg, "raw-u32")) {
          return al_cons(al_list(int64_t{34}, reg, int64_t{3}), al_cons(al_list(int64_t{56}, reg, reg), acc));
        } else {
          return acc;
        }
      }
    }();
    return xa_be_x64_leaf_tag_cls(al_tail(cls_list), al_tail(tags), win64_p, a1);
  }
}

/// Framed-leaf RA target: the volatile set first, then the allowed callee-saved GPRs as allocatable scratch (the leaf
/// template saves exactly the ones the body uses), rbp/rsp pinned; Win64 keeps xmm0..5 only.
[[nodiscard]] AlVal xa_be_x64_leaf_ra_tgt_cs(auto win64_p) {
  if (al_truthy(win64_p)) {
    return xa_air_ra_mk_target(
      "x86-64",
      nullptr,
      nullptr,
      al_list(
        "rax",
        "rcx",
        "rdx",
        "r8",
        "r9",
        "r10",
        "rbx",
        "rsi",
        "rdi",
        "r12",
        "r13",
        "r14",
        "r15"
      ),
      al_list("xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"),
      nullptr,
      al_list("rbp", "rsp"),
      al_list("r11"),
      int64_t{8},
      al_list("rcx", "rdx", "r8", "r9"),
      al_list("rax", "rdx", "rcx", "r8")
    );
  } else {
    return xa_air_ra_mk_target(
      "x86-64",
      nullptr,
      nullptr,
      al_list(
        "rax",
        "rcx",
        "rdx",
        "rsi",
        "rdi",
        "r8",
        "r9",
        "r10",
        "rbx",
        "r12",
        "r13",
        "r14",
        "r15"
      ),
      al_list(
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14"
      ),
      nullptr,
      al_list("rbp", "rsp"),
      al_list("r11", "xmm15"),
      int64_t{8},
      al_list("rdi", "rsi", "rdx", "rcx", "r8", "r9"),
      al_list("rax", "rdx", "rcx", "r8")
    );
  }
}

/// Compile lfn under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: returns `(cons ir homes)`
/// or nil (any compile error or `.rodata` cmod data declines).
[[nodiscard]] AlVal xa_be_x64_leaf_u_compile_plan(auto lfn, auto flbl, auto c_sym, auto ra_tgt, auto td, auto plan) {
  const auto fm = al_put(AlMap{}, xa_air_fn_name(lfn), al_list(flbl, ""));
  const auto cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
    xa_be_leaf_nojt_fn(lfn, nullptr),
    fm,
    xa_be_leaf_ctx_data_map(c_sym, plan),
    xa_cmod_new(),
    nullptr,
    true,
    ra_tgt,
    AlMap{},
    td,
    nullptr,
    nullptr
  );
  if (al_truthy(xa_air_err_p(cr)) ||
    (!(al_is_null(xa_cmod_xcmdata(al_nth(int64_t{1}, al_tail(cr))))))) {
    return nullptr;
  } else {
    const auto meta = al_nth(int64_t{2}, al_tail(cr));
    const auto homes = al_if((al_is_pair(meta) && (xa_list_len(meta) > int64_t{5})), [&]() { return al_nth(int64_t{5}, meta); }, [&]() { return nullptr; });
    return al_cons(al_nth(int64_t{0}, al_tail(cr)), homes);
  }
}

/// True when some AIR instruction of f has an opcode in ops.
[[nodiscard]] AlVal xa_be_leaf_fn_has_op_p(auto f, auto ops) {
  return xa_be_leaf_has_op_blks(xa_air_fn_blocks(f), int64_t{0}, ops);
}

[[nodiscard]] AlVal xa_be_leaf_has_op_blks(auto bs, auto i, auto ops) {
  if (i >= xa_air_v_nblks(bs)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_has_op_insts(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), int64_t{0}, ops))) {
    return true;
  } else {
    return xa_be_leaf_has_op_blks(bs, al_fx_add(i, int64_t{1}), ops);
  }
}

[[nodiscard]] AlVal xa_be_leaf_has_op_insts(auto xs, auto i, auto ops) {
  if (i >= xa_air_v_ninsts(xs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(al_str(xa_air_inst_op(xa_air_v_inst_at(xs, i))), ops))) {
    return true;
  } else {
    return xa_be_leaf_has_op_insts(xs, al_fx_add(i, int64_t{1}), ops);
  }
}

/// Foreign-memory admission for the MIR allowlist (Section 3.3): the clone performs `l.load*`/`l.store*`/`l.memcpy`
/// only through `l.i64.to.ptr` under the `ffi` capability, and some C parameter carries an address-capable
/// representation tag (`tagged-56-ptr`, `raw-ptr56`, `tagged-61-signed`, `tagged-60-unsigned`, `raw-u64-mod`). Otherwise every
/// memory instruction in the clone MIR fails closed.
[[nodiscard]] AlVal xa_be_leaf_mem_ok_p(auto lfn, auto tags) {
  return al_and(
    xa_be_leaf_fn_has_op_p(lfn, sexp("l.i64.to.ptr")),
    [&]() -> AlVal {
      return al_and(
        xa_air_cap_allowed_p(xa_air_cap_bit("ffi"), xa_air_fn_caps(lfn)),
        [&]() -> AlVal {
          return xa_be_leaf_addr_tag_p(tags);
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_addr_tag_p(auto tags) {
  if (al_is_null(tags)) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(tags), sexp(
    "tagged-56-ptr",
    "raw-ptr56",
    "tagged-61-signed",
    "tagged-60-unsigned",
    "raw-u64-mod"
  )))) {
    return true;
  } else {
    return xa_be_leaf_addr_tag_p(al_tail(tags));
  }
}

/// Clone the compiled body and run the independent MIR checks: division reaching-definition / reaching-flag proof FIRST
/// (matching each division by its identity tag to the validator's per-division witness record in wits, proving zero
/// `#DE` on every path), then prefix classification for Tier 2 (verified non-trapping divisions are replayable in PRE).
/// Returns `#(body tier cs spill h stk-desc div-ok)` with every division identity tag stripped for encoding, or nil.
[[nodiscard]] AlVal xa_be_x64_leaf_u_clone_checked_ex(auto ir_h, auto flbl, auto c_sym, auto fixr, auto win64_p, auto cs_p, auto mem_p, auto spill_p, auto wits) {
  const auto ir = al_if(al_is_pair(ir_h), [&]() { return al_head(ir_h); }, [&]() { return nullptr; });
  const auto homes = al_if(al_is_pair(ir_h), [&]() { return al_tail(ir_h); }, [&]() { return nullptr; });
  const auto r = al_if(al_is_null(ir), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_clone_u_ex(ir, flbl, c_sym, fixr, win64_p, cs_p, mem_p, spill_p, homes); });
  const auto div_ok = al_and(
    (!al_is_null(r)),
    [&]() -> AlVal {
      return xa_be_x64_leaf_div_ok_p(al_at_c<0>(r), wits, fixr);
    }
  );
  if (al_truthy(div_ok) &&
    (al_is_pair(homes) ||
      (al_at_c<1>(r) == int64_t{1}) ||
      al_truthy(xa_be_leaf_prefix_ok_ex2_p(
        xa_air_list_to_vec(al_at_c<0>(r)),
        "x86-64",
        xa_be_leaf_bail_lbl(c_sym),
        nullptr,
        int64_t{-4096},
        int64_t{0},
        nullptr,
        true
      )))) {
    return std::vector<AlVal>{
      xa_be_leaf_strip_div_tags(al_at_c<0>(r), nullptr),
      al_at_c<1>(r),
      al_at_c<2>(r),
      al_at_c<3>(r),
      al_at_c<4>(r),
      homes,
      true,
    };
  } else {
    return nullptr;
  }
}

/// Unified x86-64 leaf of export d (target label flbl) for target td: `#(leaf-clone fast desc tier tags cls-list)`
/// where fast is the complete `xa_lf_fast_<c-sym>` instruction list, or nil to keep the general trampoline.
/// Wave 4A-3 stack-arg signatures compile strictly framed under `"leaf-c-abi"` (volatile target first, then cs).
/// Win64 Tier 2 is opt-in through `--win64-leaf-tier2` (Section 7.7, qualified live on Windows 11 build 22631); without
/// it a Win64 Tier-2 outcome declines. Its `N <= 1024 B` cap (swept live up to 1016 B) is enforced by
/// `xa-be-leaf-desc-ok-p`. A backend decline of a clone with untagging steps is retried without them; a Win64-default
/// Tier-2 refusal is retried only for an R9g-carrying untag script, as a backstop to the AIR-level strictly-better-tier
/// fallback in `xa-be-leaf-ub-finish-pick`.
[[nodiscard]] AlVal xa_be_x64_leaf_u_try(auto d, auto flbl, auto idx, auto td) {
  const auto r = xa_be_x64_leaf_u_try_opt(d, flbl, idx, td, true);
  if (al_eq(al_head(r), al_sym("t2-refused"))) {
    if (al_eq(al_tail(r), al_sym("r9g"))) {
      return xa_be_x64_leaf_u_try_plain(al_head(xa_be_x64_leaf_u_try_opt(d, flbl, idx, td, nullptr)));
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_head(r)) && al_truthy(al_tail(r))) {
    return xa_be_x64_leaf_u_try_plain(al_head(xa_be_x64_leaf_u_try_opt(d, flbl, idx, td, nullptr)));
  } else {
    return al_head(r);
  }
}

/// A no-untag attempt's clone, with the Win64 Tier-2 refusal marker mapped to nil.
[[nodiscard]] AlVal xa_be_x64_leaf_u_try_plain(auto c) {
  if (al_eq(c, al_sym("t2-refused"))) {
    return nullptr;
  } else {
    return c;
  }
}

/// One driver attempt with the untagging passes enabled only when untag-p: `(clone . retry)`, clone nil on a backend
/// decline or 't2-refused when only the Win64 Tier-2 opt-in refused it, retry from
/// `xa-be-leaf-unbox-air-wits-mod-data-opt`. Declines of an untagged clone are retried without the untagging passes;
/// a Win64 Tier-2 refusal only when untagging also added an R9g bailout (otherwise the clone without it is Tier 2 too).
[[nodiscard]] AlVal xa_be_x64_leaf_u_try_opt(auto d, auto flbl, auto idx, auto td, auto untag_p) {
  const auto params = xa_ffi_exp_params(d);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  const auto c_sym = xa_ffi_exp_c_sym(d);
  const auto td0 = al_if(al_is_null(td), [&]() { return xa_tgt_lookup("x86-64-linux"); }, [&]() { return td; });
  const auto win64_p = xa_tgt_win64_abi_p(td0);
  const auto hit = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(idx, flbl); });
  const auto ok = al_and(
    al_is_pair(hit),
    [&]() -> AlVal {
      return al_and(
        xa_be_x64_leaf_u_sig_p(params, ret_ty, win64_p),
        [&]() -> AlVal {
          return al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d))));
        }
      );
    }
  );
  const auto cls_list = al_if(al_truthy(ok), [&]() { return xa_ffi_classify_args(params, td0, int64_t{0}); }, [&]() { return nullptr; });
  const auto has_stk_p = al_and(ok, [&]() -> AlVal { return xa_be_leaf_cls_has_stack_p(cls_list); });
  const auto u = [&]() -> AlVal {
    if (al_truthy(ok) && ((!al_truthy(has_stk_p)) || (xa_list_len(params) <= int64_t{16}))) {
      return xa_be_leaf_unbox_air_wits_mod_data_opt(
        al_head(hit),
        al_if(al_truthy(xa_be_leaf_fn_has_calls_p(al_head(hit))), [&]() { return xa_be_leaf_idx_fn_map(idx); }, [&]() { return nullptr; }),
        params,
        ret_ty,
        xa_be_leaf_idx_mod_data(idx),
        untag_p
      );
    } else {
      return nullptr;
    }
  }();
  return al_cons([&]() -> AlVal {
    if (al_is_null(u)) {
      return nullptr;
    } else {
      const auto lfn = al_nth(int64_t{0}, u);
      const auto tags = al_nth(int64_t{1}, u);
      const auto wits = al_nth(int64_t{2}, u);
      const auto plan = al_if(al_truthy(has_stk_p), [&]() { return std::vector<AlVal>{al_sym("leaf-c-abi"), cls_list, tags, td0}; }, [&]() { return nullptr; });
      const auto eps = xa_be_leaf_entry_params(params, tags);
      const auto fixr = [&]() -> AlVal {
        if (al_truthy(has_stk_p)) {
          return xa_be_x64_leaf_fix_regs_cls(cls_list, tags, win64_p, nullptr);
        } else {
          return xa_be_x64_leaf_fix_regs_tags(
            eps,
            al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); }),
            int64_t{0},
            nullptr
          );
        }
      }();
      const auto mem_p = xa_be_leaf_mem_ok_p(lfn, tags);
      const auto vtgt = al_if(al_truthy(win64_p), [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }, [&]() { return xa_be_x64_leaf_ra_tgt_sysv(); });
      const auto r0 = xa_be_x64_leaf_u_clone_checked_ex(
        xa_be_x64_leaf_u_compile_plan(lfn, flbl, c_sym, vtgt, td, plan),
        flbl,
        c_sym,
        fixr,
        win64_p,
        nullptr,
        mem_p,
        nullptr,
        wits
      );
      const auto r1 = [&]() -> AlVal {
        if (al_is_null(r0)) {
          return xa_be_x64_leaf_u_clone_checked_ex(
            xa_be_x64_leaf_u_compile_plan(
              lfn,
              flbl,
              c_sym,
              xa_be_x64_leaf_ra_tgt_cs(win64_p),
              td,
              plan
            ),
            flbl,
            c_sym,
            fixr,
            win64_p,
            true,
            mem_p,
            true,
            wits
          );
        } else {
          return r0;
        }
      }();
      const auto r2 = [&]() -> AlVal {
        if (al_is_null(r1)) {
          return xa_be_x64_leaf_u_clone_checked_ex(
            xa_be_x64_leaf_u_compile_plan(lfn, flbl, c_sym, vtgt, td, plan),
            flbl,
            c_sym,
            fixr,
            win64_p,
            nullptr,
            mem_p,
            true,
            wits
          );
        } else {
          return r1;
        }
      }();
      if (al_is_null(r2)) {
        return nullptr;
      } else if (al_truthy(win64_p) &&
        (al_at_c<1>(r2) == int64_t{2}) &&
        (!al_truthy(xa_be_leaf_win64_t2_p(td0)))) {
        return al_sym("t2-refused");
      } else {
        return xa_be_x64_leaf_u_assemble(
          c_sym,
          params,
          r2,
          td0,
          tags,
          al_if(al_truthy(has_stk_p), [&]() { return cls_list; }, [&]() { return nullptr; })
        );
      }
    }
  }(), al_and(al_is_pair(u), [&]() -> AlVal { return al_nth(int64_t{3}, u); }));
}

/// Win64 Tier-2 bailout leaves are opt-in (Section 7.7): true when the target descriptor's implementation chain carries
/// `"win64-leaf-tier2"`, which the object CLI adds for `--win64-leaf-tier2` (`xa-tgt-with-win64-leaf-tier2`).
[[nodiscard]] AlVal xa_be_leaf_win64_t2_p(auto td) {
  return al_and(
    al_is_pair(td),
    [&]() -> AlVal {
      return xa_tgt_impl_has_p(al_nth(int64_t{7}, td), "win64-leaf-tier2");
    }
  );
}

/// Build the descriptor and the `xa_lf_fast_<c-sym>` body from a checked clone result r, verify the caller-stack
/// prefix exception on the final remapped stream (Section 3.5) and the final-stream structural check;
/// returns `#(leaf-clone fast desc tier tags cls-list)` or nil.
[[nodiscard]] AlVal xa_be_x64_leaf_u_assemble(auto c_sym, auto params, auto r, auto td, auto tags, auto stk_cls) {
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto abi = (al_truthy(win64_p) ? "win64" : "sysv");
  const auto tier = al_at_c<1>(r);
  const auto raw_p = (tier == int64_t{2});
  const auto has_stk_p = (!al_is_null(stk_cls));
  const auto eps = xa_be_leaf_entry_params(params, tags);
  const auto args = al_if(al_truthy(has_stk_p), [&]() { return xa_be_x64_leaf_arg_regs_cls(stk_cls, win64_p, nullptr); }, [&]() { return xa_be_x64_leaf_arg_regs(params, win64_p, int64_t{0}, int64_t{0}, int64_t{0}, nullptr); });
  const auto desc = xa_be_x64_leaf_mk_desc_ex(abi, al_at_c<2>(r), raw_p, args, al_at_c<3>(r), has_stk_p);
  const auto k = xa_list_len(al_at_c<2>(r));
  const auto ns = xa_list_len(xa_be_leaf_desc_saves(desc));
  const auto delta = al_fx_sub(al_at_c<4>(r), al_fx_mul(int64_t{8}, al_fx_add(k, ns)));
  const auto body0 = al_at_c<0>(r);
  const auto body1 = al_if((al_at_c<3>(r) > int64_t{0}), [&]() { return xa_be_x64_leaf_remap_spills(body0, delta, nullptr); }, [&]() { return body0; });
  const auto stk_desc = [&]() -> AlVal {
    if (al_truthy(has_stk_p)) {
      return xa_be_leaf_remap_stk_desc_body_ex(
        al_at_c<5>(r),
        delta,
        body0,
        "x86-64",
        int64_t{11},
        al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_bail_lbl(c_sym); }, [&]() { return nullptr; })
      );
    } else {
      return nullptr;
    }
  }();
  const auto flo = al_fx_sub(int64_t{0}, al_fx_add(al_fx_mul(int64_t{8}, k), xa_be_leaf_desc_n(desc)));
  const auto fhi = al_fx_sub(int64_t{0}, al_fx_mul(int64_t{8}, al_fx_add(k, ns)));
  const auto div_ok = al_and((al_len(r) > int64_t{6}), [&]() -> AlVal { return al_at_c<6>(r); });
  const auto stk_ok = al_or(
    (!al_truthy(has_stk_p)),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_desc_framed_p(desc),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_stk_desc_matches_cls_p(stk_desc, stk_cls, tags),
            [&]() -> AlVal {
              return xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(body1),
                "x86-64",
                al_if(al_truthy(raw_p), [&]() { return xa_be_leaf_bail_lbl(c_sym); }, [&]() { return nullptr; }),
                stk_desc,
                flo,
                fhi,
                win64_p,
                div_ok
              );
            }
          );
        }
      );
    }
  );
  const auto pack = [&]() -> AlVal {
    if (!al_truthy(raw_p)) {
      return nullptr;
    } else if (al_truthy(has_stk_p)) {
      return al_reverse(xa_be_x64_leaf_tag_cls(stk_cls, tags, win64_p, nullptr));
    } else {
      return al_reverse(xa_be_x64_leaf_tag_args_td(eps, int64_t{0}, int64_t{0}, int64_t{0}, win64_p, nullptr));
    }
  }();
  const auto fast = xa_be_x64_leaf_fast_body(c_sym, body1, desc, tier, pack);
  if (al_truthy(stk_ok) &&
    al_truthy(xa_be_leaf_desc_ok_p(desc, tier)) &&
    al_truthy(xa_be_x64_leaf_final_ok_p(fast, desc, tier, c_sym))) {
    return std::vector<AlVal>{al_sym("leaf-clone"), fast, desc, tier, tags, stk_cls};
  } else {
    return nullptr;
  }
}

/// Final-stream structural check of `xa_lf_fast_<c-sym>` (Section 3.6): the exact prologue for a framed body, every
/// `ret` and the bailout `jmp xa_lf_slow_<c-sym>` IMMEDIATELY preceded by the exact epilogue (zero instructions in
/// between), the bailout label defined exactly once iff Tier 2 and named only by in-clone branches, no stack probe
/// (op 182), no branch to an undefined label, and nothing but the frame code touching rsp/rbp (the allowlist already
/// excluded both from the clone body).
[[nodiscard]] AlVal xa_be_x64_leaf_final_ok_p(auto fast, auto d, auto tier, auto c_sym) {
  const auto code = xa_air_list_to_vec(fast);
  const auto lbls = xa_be_leaf_mir_labels(code, int64_t{0}, int64_t{0}, AlMap{});
  const auto bail = xa_be_leaf_bail_lbl(c_sym);
  const auto slow = xa_be_leaf_slow_lbl(c_sym);
  const auto pro = al_if(al_truthy(xa_be_leaf_desc_framed_p(d)), [&]() { return xa_be_x64_leaf_prologue(d); }, [&]() { return nullptr; });
  const auto epi_n = al_fx_add(xa_list_len(xa_be_leaf_desc_cs(d)), ((xa_be_leaf_desc_n(d) > int64_t{0}) ? int64_t{2} : int64_t{1}));
  return al_and(
    al_equal(al_at_c<0>(code), al_list(int64_t{0}, xa_be_leaf_fast_lbl(c_sym))),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_mir_cap_ok_p(fast, int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_prefix_eq_p(code, int64_t{1}, pro),
            [&]() -> AlVal {
              return al_and(
                ((tier == int64_t{2}) ? al_has(lbls, bail) : (!(al_has(lbls, bail)))),
                [&]() -> AlVal {
                  return xa_be_x64_leaf_final_scan(code, int64_t{0}, lbls, d, epi_n, bail, slow);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Section 6.3 per-export MIR cap (Sol R1 C4): the complete `xa_lf_fast_<c-sym>` body AFTER frame expansion (prologue,
/// Tier-2 raw saves and packing, clone, epilogues, bailout stub) holds at most 2048 MIR instructions, labels excluded
/// (alignment padding counts). Separate from the 2048-byte RA spill bound.
[[nodiscard]] AlVal xa_be_leaf_mir_max() {
  return int64_t{2048};
}

[[nodiscard]] AlVal xa_be_leaf_mir_cap_ok_p(auto fast, auto n) {
  if (n > xa_be_leaf_mir_max()) {
    return nullptr;
  } else if (al_is_null(fast)) {
    return true;
  } else if (al_is_pair(al_head(fast)) &&
    (al_equal(al_head(al_head(fast)), int64_t{0}) ||
      al_eq(al_head(al_head(fast)), al_sym("lbl")))) {
    return xa_be_leaf_mir_cap_ok_p(al_tail(fast), n);
  } else {
    return xa_be_leaf_mir_cap_ok_p(al_tail(fast), al_fx_add(n, int64_t{1}));
  }
}

/// True when the instructions of code from index i begin with the list xs.
[[nodiscard]] AlVal xa_be_leaf_prefix_eq_p(auto code, auto i, auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (i >= al_len(code)) {
    return nullptr;
  } else if (al_equal(al_vec_ref(code, i), al_head(xs))) {
    return xa_be_leaf_prefix_eq_p(code, al_fx_add(i, int64_t{1}), al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Walk the fast body: branches resolve to defined labels (or the slow symbol from the stub), no op 182, and each
/// `ret` / `jmp slow` of a framed body sits right after the exact epilogue of length epi-n.
[[nodiscard]] AlVal xa_be_x64_leaf_final_scan(auto code, auto i, auto lbls, auto d, auto epi_n, auto bail, auto slow) {
  if (i >= al_len(code)) {
    return true;
  } else {
    const auto ins = al_vec_ref(code, i);
    const auto op = al_head(ins);
    const auto l = xa_be_leaf_mir_br_lbl(ins, "x86-64");
    return al_and(
      (!(al_equal(op, int64_t{182}))),
      [&]() -> AlVal {
        return al_and(
          (al_is_null(l) || al_has(lbls, l) || (al_equal(l, slow) && al_equal(op, int64_t{7}))),
          [&]() -> AlVal {
            return al_and(
              [&]() -> AlVal {
                if (al_truthy(xa_be_leaf_desc_framed_p(d)) &&
                  (al_equal(op, int64_t{21}) || (al_equal(op, int64_t{7}) && al_equal(l, slow)))) {
                  return al_and(
                    (i >= epi_n),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_prefix_eq_p(code, al_fx_sub(i, epi_n), xa_be_x64_leaf_epilogue(d, ins)),
                        [&]() -> AlVal {
                          return xa_be_x64_leaf_epi_indep_p(
                            code,
                            al_fx_sub(i, int64_t{1}),
                            xa_be_x64_leaf_code_pushes(code, int64_t{3}, nullptr),
                            xa_be_x64_leaf_code_alloc(code)
                          );
                        }
                      );
                    }
                  );
                } else {
                  return (!(al_equal(op, int64_t{7}) && al_equal(l, slow)));
                }
              }(),
              [&]() -> AlVal {
                return xa_be_x64_leaf_final_scan(code, al_fx_add(i, int64_t{1}), lbls, d, epi_n, bail, slow);
              }
            );
          }
        );
      }
    );
  }
}

/// Assemble the three-symbol x86-64 leaf of export c-sym (Section 3.6): `c-sym` (frameless guard: the RIP-relative
/// `rt_lib_init_state` load first, then each per-tag entry check ending in its own flag-setting op and `jne
/// xa_lf_slow_<c-sym>`, so an argument that fails its entry check leaves after that check alone (the Section 6.3
/// forced-slow no-regression rule), then `init_state ^ 1`, `rt_lib_err_active`, and the `rt_lib_init_errbuf` byte OR-ed
/// into r11 with the final `jne`; the checks use r11/r10/rax/r9 (r9 only on SysV) and never touch an argument register;
/// Tier 1 then packs the arguments), `xa_lf_fast_<c-sym>` (the clone record's fast body), and `xa_lf_slow_<c-sym>` (the
/// general trampoline), contiguous and in that order.
[[nodiscard]] AlVal xa_be_x64_leaf_emit_tramp3(auto c_sym, auto alien_fn, auto params, auto ret_ty, auto on_err, auto cl, auto td, auto tags) {
  const auto eps = xa_be_leaf_entry_params(params, tags);
  const auto win64_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_win64_abi_p(td); });
  const auto tc_r15_p = al_and((!al_is_null(td)), [&]() -> AlVal { return xa_tgt_tc_r15_p(td); });
  const auto l_slow = xa_be_leaf_slow_lbl(c_sym);
  const auto raw_p = xa_be_leaf_desc_raw_p(al_at_c<2>(cl));
  const auto stk_cls = al_if((al_len(cl) > int64_t{5}), [&]() { return al_at_c<5>(cl); }, [&]() { return nullptr; });
  const auto slow0 = [&]() -> AlVal {
    if (al_truthy(win64_p)) {
      return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err);
    } else {
      return xa_be_x64_emit_export_c_tramp_sysv_v2_err(
        c_sym,
        alien_fn,
        params,
        ret_ty,
        tc_r15_p,
        on_err
      );
    }
  }();
  const auto g0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{0}, c_sym), al_list(int64_t{51}));
    return al_cons(al_list(int64_t{16}, int64_t{11}, "rt_lib_init_state"), _x_th_1);
  }();
  const auto ga = [&]() -> AlVal {
    if (!al_is_null(stk_cls)) {
      return xa_be_x64_leaf_chk_cls(stk_cls, tags, win64_p, l_slow, g0);
    } else {
      return xa_append_fast(
        xa_be_x64_leaf_g_early(
          xa_be_x64_leaf_chk_args_td(eps, win64_p, nullptr),
          l_slow,
          nullptr
        ),
        g0
      );
    }
  }();
  const auto g1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = ga;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{33}, int64_t{11}, int64_t{1}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{16}, int64_t{0}, "rt_lib_err_active"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_lib_init_errbuf"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{31}, int64_t{10}, int64_t{255}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{10}), _x_th_6);
    return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_7);
  }();
  const auto g2 = [&]() -> AlVal {
    if (al_truthy(raw_p)) {
      return g1;
    } else if (!al_is_null(stk_cls)) {
      return xa_be_x64_leaf_tag_cls(stk_cls, tags, win64_p, g1);
    } else {
      return xa_be_x64_leaf_tag_args_td(eps, int64_t{0}, int64_t{0}, int64_t{0}, win64_p, g1);
    }
  }();
  if (al_equal(al_head(slow0), al_list(int64_t{0}, c_sym))) {
    return xa_rev_prepend(
      g2,
      al_cons(al_list(int64_t{51}), xa_append_fast(
        al_at_c<1>(cl),
        al_cons(al_list(int64_t{51}), al_cons(al_list(int64_t{0}, l_slow), al_tail(slow0)))
      ))
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-emit-tramp3: general trampoline must start at its C symbol: ", c_sym)));
  }
}

/// The reversed entry-check stream rcode with every check's final `or r11, rax` / `or r11, r9` (each check's result is
/// zero iff its argument passes, and the op before it sets ZF from that result: `shr`, or the `xor` of the 61-bit
/// round trip) replaced by `jne slow`, in the same reversed order.
[[nodiscard]] AlVal xa_be_x64_leaf_g_early(auto rcode, auto slow, auto acc) {
  if (al_is_null(rcode)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(rcode), al_list(int64_t{25}, int64_t{11}, int64_t{0})) ||
    al_equal(al_head(rcode), al_list(int64_t{25}, int64_t{11}, int64_t{9}))) {
    return xa_be_x64_leaf_g_early(
      al_tail(rcode),
      slow,
      al_cons(al_list(int64_t{5}, "ne", slow), acc)
    );
  } else {
    return xa_be_x64_leaf_g_early(al_tail(rcode), slow, al_cons(al_head(rcode), acc));
  }
}

/// True when fn names a framed leaf fast body (`xa_lf_fast_*`).
[[nodiscard]] AlVal xa_obj_x64_leaf_fast_p(auto fn) {
  return (al_is_str(fn) &&
    (al_len(fn) > int64_t{11}) &&
    al_string_eq_at(fn, int64_t{0}, "xa_lf_fast_"));
}

/// True when the reversed unwind op list holds an 8-byte alloc (a `push imm`, op 20, in the prologue).
[[nodiscard]] AlVal xa_obj_x64_unw_has_alloc_p(auto ops) {
  if (al_is_null(ops)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(ops)), al_sym("alloc"))) {
    return true;
  } else {
    return xa_obj_x64_unw_has_alloc_p(al_tail(ops));
  }
}

/// Close an rbp frame at its first non-push instruction ins (ending at prolog offset rel): for an `xa_lf_fast_*`
/// leaf whose prologue holds no `push imm` and whose first non-push is `sub rsp, N` (N > 0), the record is exactly
/// `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` with the prolog ending after `sub rsp, N`, a fixed
/// RSP-relative frame (FrameRegister = 0) and NO `SET_FPREG` (rsp never moves between prolog and epilogue); every other
/// frame (and a leaf with N = 0) keeps `xa-obj-x64-unw-fp-close`. Returns `(prolog-end . reversed-ops)`.
[[nodiscard]] AlVal xa_obj_x64_leaf_unw_close(auto fn, auto ins, auto ops, auto pro, auto rel, auto nk) {
  if (al_truthy(xa_obj_x64_leaf_fast_p(fn)) &&
    al_equal(al_head(ins), int64_t{12}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{4}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, ins) > int64_t{0}) &&
    ((al_nth(int64_t{2}, ins) & int64_t{7}) == int64_t{0}) &&
    (!al_truthy(xa_obj_x64_unw_has_alloc_p(ops)))) {
    return al_cons(rel, al_cons(al_list(al_sym("alloc"), rel, al_nth(int64_t{2}, ins)), ops));
  } else {
    return al_cons(pro, xa_obj_x64_unw_fp_close(fn, ops, pro, nk));
  }
}

/// Pushes `(r ...)` of a framed fast body read back from its code (after `push rbp; mov rbp, rsp`, from index i).
[[nodiscard]] AlVal xa_be_x64_leaf_code_pushes(auto code, auto i, auto acc) {
  if ((i < al_len(code)) && al_equal(al_head(al_vec_ref(code, i)), int64_t{18})) {
    return xa_be_x64_leaf_code_pushes(
      code,
      al_fx_add(i, int64_t{1}),
      al_cons(al_nth(int64_t{1}, al_vec_ref(code, i)), acc)
    );
  } else {
    return acc;
  }
}

/// The `sub rsp, N` allocation of a framed fast body read back from its code (0 when absent).
[[nodiscard]] AlVal xa_be_x64_leaf_code_alloc(auto code) {
  return xa_be_x64_leaf_code_alloc_at(
    code,
    al_fx_add(int64_t{3}, xa_list_len(xa_be_x64_leaf_code_pushes(code, int64_t{3}, nullptr)))
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_code_alloc_at(auto code, auto i) {
  const auto ins = al_if((i < al_len(code)), [&]() { return al_vec_ref(code, i); }, [&]() { return nullptr; });
  if (al_is_pair(ins) &&
    al_equal(al_head(ins), int64_t{12}) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{4})) {
    return al_nth(int64_t{2}, ins);
  } else {
    return int64_t{0};
  }
}

/// Independent epilogue check ending at index p (the instruction right before `ret` / `jmp slow`): `pop rbp`, then the
/// pops of rpushes (the pushes in reverse push order, last pushed first, as read from the prologue), then
/// `add rsp, alloc` when the prologue allocated.
[[nodiscard]] AlVal xa_be_x64_leaf_epi_indep_p(auto code, auto p, auto rpushes, auto alloc) {
  return al_and(
    (p >= int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_vec_ref(code, p), al_list(int64_t{19}, int64_t{5})),
        [&]() -> AlVal {
          return xa_be_x64_leaf_epi_pops_p(code, al_fx_sub(p, int64_t{1}), al_reverse(rpushes), alloc);
        }
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_x64_leaf_epi_pops_p(auto code, auto p, auto pushes, auto alloc) {
  if (al_is_null(pushes)) {
    return ((alloc == int64_t{0}) ||
      ((p >= int64_t{0}) &&
        al_equal(al_vec_ref(code, p), al_list(int64_t{11}, int64_t{4}, alloc))));
  } else if ((p >= int64_t{0}) && al_equal(al_vec_ref(code, p), al_list(int64_t{19}, al_head(pushes)))) {
    return xa_be_x64_leaf_epi_pops_p(code, al_fx_sub(p, int64_t{1}), al_tail(pushes), alloc);
  } else {
    return nullptr;
  }
}

/// Map boxed `!ffi` zero-copy crypto runtime label `rtn` (with exact arity `n`) to its `no-tc` kernel label, or nil.
[[nodiscard]] AlVal xa_be_leaf_zc_rt_target(auto rtn, auto n) {
  if ((n == int64_t{4}) && al_equal(rtn, "rt_ffi_zc_sha256")) {
    return "rt_zc_sha256_raw";
  } else if ((n == int64_t{6}) && al_equal(rtn, "rt_ffi_zc_hmac_sha256")) {
    return "rt_zc_hmac_sha256_raw";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_aes128_gcm_seal")) {
    return "rt_zc_aes128_gcm_seal_ctx";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_aes128_gcm_open")) {
    return "rt_zc_aes128_gcm_open_ctx";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_aes256_gcm_seal")) {
    return "rt_zc_aes256_gcm_seal_ctx";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_aes256_gcm_open")) {
    return "rt_zc_aes256_gcm_open_ctx";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_chacha20_poly1305_seal")) {
    return "rt_zc_chacha20_poly1305_seal_ctx";
  } else if ((n == int64_t{12}) && al_equal(rtn, "rt_ffi_zc_chacha20_poly1305_open")) {
    return "rt_zc_chacha20_poly1305_open_ctx";
  } else {
    return nullptr;
  }
}

/// True when `params` is a non-empty list of alternating `(c-ptr, i64)` pairs.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_params_ok_p(auto params) {
  if (al_is_null(params)) {
    return true;
  } else if (al_is_null(al_tail(params))) {
    return nullptr;
  } else if (al_equal(xa_be_x64_param_fty(al_head(params)), "c-ptr") &&
    al_equal(xa_be_x64_param_fty(al_head(al_tail(params))), "i64")) {
    return xa_be_leaf_zc_params_ok_p(al_tail(al_tail(params)));
  } else {
    return nullptr;
  }
}

/// Build name -> block map for AIR-L function blocks `blks` from index `i` to `nb`.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_blk_map(auto blks, auto i, auto nb, auto acc) {
  if (i >= nb) {
    return acc;
  } else {
    const auto b = xa_air_v_blk_at(blks, i);
    return xa_be_leaf_zc_blk_map(
      blks,
      al_fx_add(i, int64_t{1}),
      nb,
      al_put(acc, al_str(xa_air_blk_name(b)), b)
    );
  }
}

/// Extract SSA variable name from AIR operand `o` (resolved through `alias`), or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_var(auto o, auto alias) {
  if (al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("var"))) {
    const auto nm = al_str(xa_air_v_op_arg1(o));
    const auto hit = al_get(alias, nm);
    if (al_is_null(hit)) {
      return nm;
    } else {
      return hit;
    }
  } else {
    return nullptr;
  }
}

/// Extract integer immediate from AIR operand `o`, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_immi(auto o) {
  if (al_is_pair(o) &&
    al_eq(xa_air_v_op_tag(o), al_sym("imm-i")) &&
    al_is_int(xa_air_v_op_arg1(o))) {
    return xa_air_v_op_arg1(o);
  } else {
    return nullptr;
  }
}

/// Extract symbol string from an `imm-sym` AIR operand, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_sym(auto o) {
  if (al_is_pair(o) && al_eq(xa_air_v_op_tag(o), al_sym("imm-sym"))) {
    return al_str(xa_air_v_op_arg1(o));
  } else {
    return nullptr;
  }
}

/// Extract target block name from a zero-arg `(blk-ref name nil)` terminator operand, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_bref(auto r) {
  if (al_is_pair(r) && al_eq(al_head(r), al_sym("blk-ref")) && al_is_null(al_nth(int64_t{2}, r))) {
    return al_str(al_nth(int64_t{1}, r));
  } else {
    return nullptr;
  }
}

/// Extract single destination variable name of AIR instruction `ins`, or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_dst1(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
    return al_str(xa_air_v_param_name(al_head(ds)));
  } else {
    return nullptr;
  }
}

/// True when `cargs` match entry parameter names `pnames` in exact order through `alias`.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_args_ok_p(auto cargs, auto pnames, auto alias) {
  if (al_is_null(cargs) && al_is_null(pnames)) {
    return true;
  } else if (al_is_null(cargs) || al_is_null(pnames)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_zc_var(al_head(cargs), alias), al_head(pnames))) {
    return xa_be_leaf_zc_args_ok_p(al_tail(cargs), al_tail(pnames), alias);
  } else {
    return nullptr;
  }
}

/// Consume leading pure alias instructions (`h.refine`/`l.copy`) in `insts` from `i` to `n`; returns `(next-i . alias)`.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_skip_alias(auto insts, auto i, auto n, auto alias) {
  if (i >= n) {
    return al_cons(i, alias);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto d = xa_be_leaf_zc_dst1(ins);
    const auto sv = al_if((al_is_pair(args) && (al_equal(op, "h.refine") || al_equal(op, "l.copy"))), [&]() { return xa_be_leaf_zc_var(al_head(args), alias); }, [&]() { return nullptr; });
    if ((!al_is_null(d)) && (!al_is_null(sv))) {
      return xa_be_leaf_zc_skip_alias(insts, al_fx_add(i, int64_t{1}), n, al_put(alias, d, sv));
    } else {
      return al_cons(i, alias);
    }
  }
}

/// True when `big-b` is the exact BigInt (`tag == 6`) companion block of an `int` guard diamond targeting `ok-nm`.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_int_big_ok_p(auto bmap, auto big_nm, auto ok_nm, auto tg_nm) {
  const auto bb = al_get(bmap, big_nm);
  if (al_is_null(bb) || (!al_is_null(xa_air_blk_params(bb)))) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(bb);
    const auto tm = xa_air_blk_term(bb);
    const auto targs = xa_air_term_args(tm);
    if (!((xa_air_v_ninsts(is) == int64_t{1}) &&
      al_equal(al_str(xa_air_term_op(tm)), "br") &&
      (xa_list_len(targs) == int64_t{3}))) {
      return nullptr;
    } else {
      const auto i0 = xa_air_v_inst_at(is, int64_t{0});
      const auto d0 = xa_be_leaf_zc_dst1(i0);
      const auto a0 = xa_air_inst_args(i0);
      const auto tb = xa_be_leaf_zc_bref(al_nth(int64_t{1}, targs));
      const auto fb = xa_be_leaf_zc_bref(al_nth(int64_t{2}, targs));
      const auto trp = al_if(al_is_null(fb), [&]() { return nullptr; }, [&]() { return al_get(bmap, fb); });
      return ((!al_is_null(d0)) &&
        al_equal(al_str(xa_air_inst_op(i0)), "l.eq") &&
        (xa_list_len(a0) == int64_t{2}) &&
        al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, a0), AlMap{}), tg_nm) &&
        al_equal(xa_be_leaf_zc_immi(al_nth(int64_t{1}, a0)), int64_t{6}) &&
        al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, targs), AlMap{}), d0) &&
        al_equal(tb, ok_nm) &&
        (!al_is_null(trp)) &&
        al_is_null(xa_air_blk_params(trp)) &&
        (xa_air_v_ninsts(xa_air_blk_insts(trp)) == int64_t{0}) &&
        al_equal(al_str(xa_air_term_op(xa_air_blk_term(trp))), "trap"));
    }
  }
}

/// Check whether block `blk` starting at instruction `i` is a sound `int` (`tag == 0 || tag == 6`) parameter guard
/// diamond on a member of `pset`; returns the next block name `ok-nm` or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_int_guard_next(auto bmap, auto blk, auto i, auto n, auto pset, auto alias) {
  const auto is = xa_air_blk_insts(blk);
  const auto tm = xa_air_blk_term(blk);
  const auto targs = xa_air_term_args(tm);
  if (!((al_fx_sub(n, i) == int64_t{3}) &&
    al_equal(al_str(xa_air_term_op(tm)), "br") &&
    (xa_list_len(targs) == int64_t{3}))) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(is, i);
    const auto i1 = xa_air_v_inst_at(is, al_fx_add(i, int64_t{1}));
    const auto i2 = xa_air_v_inst_at(is, al_fx_add(i, int64_t{2}));
    const auto d0 = xa_be_leaf_zc_dst1(i0);
    const auto d1 = xa_be_leaf_zc_dst1(i1);
    const auto d2 = xa_be_leaf_zc_dst1(i2);
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto pv = al_if((al_equal(al_str(xa_air_inst_op(i0)), "l.val.bits") && (xa_list_len(a0) == int64_t{1})), [&]() { return xa_be_leaf_zc_var(al_nth(int64_t{0}, a0), alias); }, [&]() { return nullptr; });
    const auto ok_nm = xa_be_leaf_zc_bref(al_nth(int64_t{1}, targs));
    const auto big_nm = xa_be_leaf_zc_bref(al_nth(int64_t{2}, targs));
    if ((!al_is_null(pv)) &&
      (!(al_is_null(al_get(pset, pv)))) &&
      (!al_is_null(d0)) &&
      (!al_is_null(d1)) &&
      (!al_is_null(d2)) &&
      al_equal(al_str(xa_air_inst_op(i1)), "l.and") &&
      (xa_list_len(a1) == int64_t{2}) &&
      al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, a1), AlMap{}), d0) &&
      al_equal(xa_be_leaf_zc_immi(al_nth(int64_t{1}, a1)), int64_t{7}) &&
      al_equal(al_str(xa_air_inst_op(i2)), "l.eq") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, a2), AlMap{}), d1) &&
      al_equal(xa_be_leaf_zc_immi(al_nth(int64_t{1}, a2)), int64_t{0}) &&
      al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, targs), AlMap{}), d2) &&
      (!al_is_null(ok_nm)) &&
      (!al_is_null(big_nm)) &&
      al_truthy(xa_be_leaf_zc_int_big_ok_p(bmap, big_nm, ok_nm, d1))) {
      return ok_nm;
    } else {
      return nullptr;
    }
  }
}

/// Walk `lfn` blocks from `blk` verifying only sound `int` param guards + exact forwarding `call.rt`/`tailcall.rt`
/// to a `rt_ffi_zc_*` kernel; returns `(rt-zc-sym . nparams)` or nil.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_walk(auto bmap, auto blk, auto pnames, auto pset, auto nparams, auto alias, auto fuel) {
  if (al_is_null(blk) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto is = xa_air_blk_insts(blk);
    const auto n = xa_air_v_ninsts(is);
    const auto sk = xa_be_leaf_zc_skip_alias(is, int64_t{0}, n, alias);
    const auto i = al_head(sk);
    const auto al1 = al_tail(sk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_str(xa_air_term_op(tm));
    const auto targs = xa_air_term_args(tm);
    if ((i == n) && al_equal(top, "jmp") && (xa_list_len(targs) == int64_t{1})) {
      const auto nx = xa_be_leaf_zc_bref(al_nth(int64_t{0}, targs));
      const auto nb = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_get(bmap, nx); });
      if ((!al_is_null(nb)) && al_is_null(xa_air_blk_params(nb))) {
        return xa_be_leaf_zc_walk(bmap, nb, pnames, pset, nparams, al1, al_fx_sub(fuel, int64_t{1}));
      } else {
        return nullptr;
      }
    } else if ((i == n) && al_equal(top, "tailcall.rt") && al_is_pair(targs)) {
      const auto tgt = xa_be_leaf_zc_rt_target(xa_be_leaf_zc_sym(al_head(targs)), nparams);
      if ((!al_is_null(tgt)) && al_truthy(xa_be_leaf_zc_args_ok_p(al_tail(targs), pnames, al1))) {
        return al_cons(tgt, nparams);
      } else {
        return nullptr;
      }
    } else if (i < n) {
      const auto ins = xa_air_v_inst_at(is, i);
      const auto iop = al_str(xa_air_inst_op(ins));
      if (al_equal(iop, "call.rt")) {
        const auto ia = xa_air_inst_args(ins);
        const auto rd = xa_be_leaf_zc_dst1(ins);
        const auto tgt = al_if(al_is_pair(ia), [&]() { return xa_be_leaf_zc_rt_target(xa_be_leaf_zc_sym(al_head(ia)), nparams); }, [&]() { return nullptr; });
        const auto sk2 = xa_be_leaf_zc_skip_alias(is, al_fx_add(i, int64_t{1}), n, al1);
        if ((!al_is_null(rd)) &&
          (!al_is_null(tgt)) &&
          (al_head(sk2) == n) &&
          al_equal(top, "ret") &&
          (xa_list_len(targs) == int64_t{1}) &&
          al_equal(xa_be_leaf_zc_var(al_nth(int64_t{0}, targs), al_tail(sk2)), rd) &&
          al_truthy(xa_be_leaf_zc_args_ok_p(al_tail(ia), pnames, al1))) {
          return al_cons(tgt, nparams);
        } else {
          return nullptr;
        }
      } else {
        const auto nx = xa_be_leaf_zc_int_guard_next(bmap, blk, i, n, pset, al1);
        const auto nb = al_if(al_is_null(nx), [&]() { return nullptr; }, [&]() { return al_get(bmap, nx); });
        if ((!al_is_null(nb)) && al_is_null(xa_air_blk_params(nb))) {
          return xa_be_leaf_zc_walk(bmap, nb, pnames, pset, nparams, al1, al_fx_sub(fuel, int64_t{1}));
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect string names of AIR parameter list `ps` into a list and membership map `(pnames . pset)`.
// local
[[nodiscard]] AlVal xa_be_leaf_zc_pnames(auto ps, auto nacc, auto macc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(nacc), macc);
  } else {
    const auto nm = al_str(xa_air_v_param_name(al_head(ps)));
    return xa_be_leaf_zc_pnames(al_tail(ps), al_cons(nm, nacc), al_put(macc, nm, true));
  }
}

/// Match an `export-c` descriptor `d` whose AIR-L target `flbl` in `idx` is an exact zero-copy crypto forwarder
/// with alternating `(c-ptr, i64)` params returning `i64`; returns `(rt-zc-sym . nparams)` or nil.
[[nodiscard]] AlVal xa_be_leaf_zc_crypto_match(auto d, auto flbl, auto idx) {
  const auto hit = al_if(al_is_null(idx), [&]() { return nullptr; }, [&]() { return al_get(idx, flbl); });
  const auto params = xa_ffi_exp_params(d);
  const auto nparams = xa_list_len(params);
  const auto ret_ty = al_str(xa_ffi_exp_ret(d));
  if (!(al_is_pair(hit) &&
    ((nparams == int64_t{4}) || (nparams == int64_t{6}) || (nparams == int64_t{12})) &&
    (al_equal(ret_ty, "i64") || al_equal(ret_ty, "int")) &&
    al_truthy(xa_be_leaf_zc_params_ok_p(params)) &&
    al_equal(al_string_downcase(al_str(xa_air_fn_name(al_head(hit)))), al_string_downcase(al_str(xa_ffi_exp_alien_fn(d)))))) {
    return nullptr;
  } else {
    const auto lfn = al_head(hit);
    const auto blks = xa_air_fn_blocks(lfn);
    const auto nb = xa_air_v_nblks(blks);
    const auto eblk = al_if((nb > int64_t{0}), [&]() { return xa_air_v_blk_at(blks, int64_t{0}); }, [&]() { return nullptr; });
    const auto ep = al_if(al_is_null(eblk), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(eblk); });
    const auto pm = xa_be_leaf_zc_pnames(ep, nullptr, AlMap{});
    if (!(xa_list_len(al_head(pm)) == nparams)) {
      return nullptr;
    } else {
      return xa_be_leaf_zc_walk(
        xa_be_leaf_zc_blk_map(blks, int64_t{0}, nb, AlMap{}),
        eblk,
        al_head(pm),
        al_tail(pm),
        nparams,
        AlMap{},
        int64_t{64}
      );
    }
  }
}

/// Build the SysV x86-64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
/// frameless 1-instruction tail jump for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
// local
[[nodiscard]] AlVal xa_be_x64_leaf_zc_fast_body(auto c_sym, auto rt_zc_sym, auto nparams) {
  if (nparams <= int64_t{6}) {
    return al_list(al_list(int64_t{0}, xa_be_leaf_fast_lbl(c_sym)), al_list(int64_t{7}, rt_zc_sym));
  } else {
    const auto d = xa_be_leaf_mk_desc("x86-64", "sysv", true, nullptr, nullptr, int64_t{96}, nullptr);
    return al_cons(al_list(int64_t{0}, xa_be_leaf_fast_lbl(c_sym)), xa_append_fast(
      xa_be_x64_leaf_prologue(d),
      xa_append_fast(
        al_list(
          al_list(int64_t{3}, int64_t{5}, int64_t{-96}, int64_t{7}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-88}, int64_t{6}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-80}, int64_t{2}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-72}, int64_t{1}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{9}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{16}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{10}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{32}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{40}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{48}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{56}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-8}, int64_t{10}),
          al_list(int64_t{1}, int64_t{7}, int64_t{4}),
          al_list(int64_t{9}, rt_zc_sym)
        ),
        xa_be_x64_leaf_epilogue(d, al_list(int64_t{21}))
      )
    ));
  }
}

/// Emit the 3-symbol TC-free x86-64 SysV leaf trampoline (`--lib-tc=gs` and `--lib-tc=r15`) for a zero-copy crypto
/// forwarder export `d`, or nil on Win64 / non-matching exports (preserving general trampoline fallback).
[[nodiscard]] AlVal xa_be_x64_leaf_zc_tramp_try(auto d, auto flbl, auto idx, auto td) {
  const auto td0 = al_if(al_is_null(td), [&]() { return xa_tgt_lookup("x86-64-linux"); }, [&]() { return td; });
  const auto m = al_if(al_truthy(xa_tgt_win64_abi_p(td0)), [&]() { return nullptr; }, [&]() { return xa_be_leaf_zc_crypto_match(d, flbl, idx); });
  if (al_is_null(m)) {
    return nullptr;
  } else {
    const auto c_sym = xa_ffi_exp_c_sym(d);
    const auto params = xa_ffi_exp_params(d);
    const auto ret_ty = al_str(xa_ffi_exp_ret(d));
    const auto on_err = xa_ffi_exp_on_error(d);
    const auto tc_r15_p = xa_tgt_tc_r15_p(td0);
    const auto l_slow = xa_be_leaf_slow_lbl(c_sym);
    const auto slow0 = xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, flbl, params, ret_ty, tc_r15_p, on_err);
    const auto g1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(int64_t{0}, c_sym), al_list(int64_t{51}));
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(int64_t{16}, int64_t{11}, "rt_lib_init_state"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(int64_t{33}, int64_t{11}, int64_t{1}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(int64_t{16}, int64_t{0}, "rt_lib_err_active"), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(int64_t{16}, int64_t{10}, "rt_lib_init_errbuf"), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(int64_t{31}, int64_t{10}, int64_t{255}), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(int64_t{25}, int64_t{11}, int64_t{10}), _x_th_7);
      return al_cons(al_list(int64_t{5}, "ne", l_slow), _x_th_8);
    }();
    const auto fast = xa_be_x64_leaf_zc_fast_body(c_sym, al_head(m), al_tail(m));
    if (al_equal(al_head(slow0), al_list(int64_t{0}, c_sym))) {
      return xa_rev_prepend(
        g1,
        al_cons(al_list(int64_t{51}), xa_append_fast(
          fast,
          al_cons(al_list(int64_t{51}), al_cons(al_list(int64_t{0}, l_slow), al_tail(slow0)))
        ))
      );
    } else {
      throw std::runtime_error(al_str(al_cat("xa-be-x64-leaf-zc-tramp-try: general trampoline must start at its C symbol: ", c_sym)));
    }
  }
}

